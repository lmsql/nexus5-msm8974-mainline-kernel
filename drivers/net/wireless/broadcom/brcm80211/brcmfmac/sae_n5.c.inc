// SPDX-License-Identifier: ISC
/* WPA3-SAE for the BCM4339 firmware 6.37.39.113, which has PMF but no SAE.
 *
 * Based on our earlier work for bcmdhd (LineageOS 23.2). A 112 byte patch in unused chip RAM lets the
 * firmware send one action frame as an Authentication frame and copies received Authentication frames
 * to a ring that we read. wpa_supplicant does the SAE exchange through cfg80211 external auth; then we
 * join with open authentication and the new PMKID, as for a cached PMK.
 * Included by cfg80211.c. Any other firmware build is left alone.
 */
#define SAE_CODE	0x180040
#define SAE_FLAG	0x180140	/* 1: send the next action frame as auth; the firmware sets it to 2 */
#define SAE_COUNT	0x180144	/* received auth frames in the ring */
#define SAE_RING	0x180200
#define SAE_SLOTS	6
#define SAE_SLOT_LEN	256
#define SAE_TX_HOOK	0x1892c0
#define SAE_RX_HOOK	0x18cacc
#define SAE_AKM_HOOK	0x18c948
#define SAE_AKM_CODE	0x1800b0	/* right after sae_code */
#define SAE_POLL_MS	10
#define SAE_RETRY_MS	300
#define SAE_TIMEOUT_MS	4000
#define SAE_MAX_TX	10
#define SAE_DWELL_MS	120
#define SAE_MAX_JOIN	10

static const u8 sae_code[112] = {
	0x18, 0xb4, 0x17, 0x4c, 0x23, 0x68, 0x01, 0x2b, 0x04, 0xd1, 0xd0, 0x29, 0x02, 0xd1, 0xb0, 0x21,
	0x02, 0x23, 0x23, 0x60, 0x18, 0xbc, 0x34, 0xf0, 0x58, 0xb9, 0xf0, 0xb5, 0x14, 0x69, 0x95, 0x8a,
	0xa6, 0x79, 0x10, 0x4f, 0x33, 0x09, 0x07, 0xeb, 0x83, 0x07, 0x3b, 0x68, 0x01, 0x33, 0x3b, 0x60,
	0xb0, 0x2e, 0x14, 0xd1, 0x0c, 0x4e, 0x37, 0x68, 0x06, 0x2f, 0x10, 0xd2, 0x0b, 0x4e, 0x06, 0xeb,
	0x07, 0x26, 0x26, 0xf8, 0x02, 0x5b, 0xfc, 0x2d, 0x88, 0xbf, 0xfc, 0x25, 0x14, 0xf8, 0x01, 0x3b,
	0x06, 0xf8, 0x01, 0x3b, 0x01, 0x3d, 0xf9, 0xd1, 0x01, 0x37, 0x03, 0x4e, 0x37, 0x60, 0xf0, 0xbd,
	0x40, 0x01, 0x18, 0x00, 0x50, 0x01, 0x18, 0x00, 0x44, 0x01, 0x18, 0x00, 0x00, 0x02, 0x18, 0x00,
};
static const u8 sae_tx_old[4] = { 0x2b, 0xf0, 0x23, 0xb8 }, sae_tx_new[4] = { 0xf6, 0xf7, 0xbe, 0xbe };
/* akmhook: cmp r3,#8; bne 1f; movs r3,#2; movs r2,#1; 1: uxtb r2,r2; cmp r2,#1; b.w 0x18c94c */
static const u8 sae_akm_code[16] = {
	0x08, 0x2b, 0x01, 0xd1, 0x02, 0x23, 0x01, 0x22, 0xd2, 0xb2, 0x01, 0x2a, 0x0c, 0xf0, 0x46, 0xbc,
};
static const u8 sae_akm_old[4] = { 0xd2, 0xb2, 0x01, 0x2a }, sae_akm_new[4] = { 0xf3, 0xf7, 0xb2, 0xbb };
static const u8 sae_rx_old[4] = { 0x2d, 0xe9, 0xf0, 0x43 }, sae_rx_new[4] = { 0xf3, 0xf7, 0xc5, 0xba };

#define SAE_PLCP_LEN	6
#define SAE_HDR_LEN	(2 + SAE_PLCP_LEN)

enum brcmf_sae_state { SAE_IDLE, SAE_AUTH, SAE_JOIN };

struct brcmf_sae {
	struct brcmf_cfg80211_info *cfg;
	struct brcmf_if *ifp;
	struct mutex lock;		/* everything below */
	struct delayed_work work;
	struct cfg80211_ops ops;	/* the functions we replaced */
	enum brcmf_sae_state state;
	struct cfg80211_connect_params sme;
	struct ieee80211_channel *chan;
	u8 bssid[ETH_ALEN], ssid[IEEE80211_MAX_SSID_LEN];
	u8 *ie;
	bool asked, auth_ok;
	u32 seen;			/* frames taken from the ring */
	u8 *tx;				/* last auth frame from user space */
	size_t tx_len;
	int tx_count, joins;
	unsigned long next_tx, deadline;
	u16 last_seq;
	bool have_seq;
	bool again, rejoin;		/* the last join may be repeated / is scheduled */
	int again_ms;
	bool roam_changed;
	u32 roam_saved;
	u8 slot[SAE_SLOT_LEN] __aligned(4);
};
static int sae_ram(struct brcmf_sae *s, bool write, u32 addr, void *buf, uint len)
{
	struct brcmf_bus *bus = s->cfg->pub->bus_if;

	return bus->ops->ramrw ? bus->ops->ramrw(bus->dev, write, addr, buf, len) : -EOPNOTSUPP;
}

static int sae_ram_set(struct brcmf_sae *s, u32 addr, u32 val)
{
	__le32 v = cpu_to_le32(val);

	return sae_ram(s, true, addr, &v, sizeof(v));
}

/* Returns 0 only when the firmware is the known build and the patch was read back correctly. */
static int sae_patch(struct brcmf_sae *s)
{
	u8 *buf = kzalloc(256, GFP_KERNEL);
	u8 hook[4];
	int err;

	if (!buf)
		return -ENOMEM;
	err = sae_ram(s, false, SAE_TX_HOOK, hook, 4);
	if (!err && !memcmp(hook, sae_tx_new, 4)) {
		err = sae_ram(s, false, SAE_RX_HOOK, hook, 4);
		if (!err && memcmp(hook, sae_rx_new, 4))
			err = -ENODEV;
		goto out;		/* already done */
	}
	if (!err && memcmp(hook, sae_tx_old, 4))
		err = -ENODEV;
	if (!err)
		err = sae_ram(s, false, SAE_RX_HOOK, hook, 4);
	if (!err && memcmp(hook, sae_rx_old, 4))
		err = -ENODEV;
	if (!err)
		err = sae_ram(s, false, SAE_CODE, buf, sizeof(sae_code));
	if (!err && memchr_inv(buf, 0, sizeof(sae_code)))
		err = -ENODEV;
	if (err)
		goto out;

	memcpy(buf, sae_code, sizeof(sae_code));
	err = sae_ram(s, true, SAE_CODE, buf, sizeof(sae_code));
	memset(buf, 0, 256);
	if (!err)
		err = sae_ram(s, false, SAE_CODE, buf, sizeof(sae_code));
	if (!err && memcmp(buf, sae_code, sizeof(sae_code)))
		err = -EIO;
	memset(buf, 0, 256);
	if (!err)
		err = sae_ram(s, true, SAE_FLAG, buf, 0xc0);
	if (!err) {
		memcpy(hook, sae_tx_new, 4);
		err = sae_ram(s, true, SAE_TX_HOOK, hook, 4);
	}
	if (!err) {
		memcpy(hook, sae_rx_new, 4);
		err = sae_ram(s, true, SAE_RX_HOOK, hook, 4);
	}
out:
	if (!err) {
		/* SAE-only networks; a firmware where this place differs keeps working for mixed networks */
		int e = sae_ram(s, false, SAE_AKM_HOOK, hook, 4);

		if (!e && !memcmp(hook, sae_akm_old, 4)) {
			memcpy(buf, sae_akm_code, sizeof(sae_akm_code));
			e = sae_ram(s, true, SAE_AKM_CODE, buf, sizeof(sae_akm_code));
			memset(buf, 0, 256);
			if (!e)
				e = sae_ram(s, false, SAE_AKM_CODE, buf, sizeof(sae_akm_code));
			if (!e && memcmp(buf, sae_akm_code, sizeof(sae_akm_code)))
				e = -EIO;
			if (!e) {
				memcpy(hook, sae_akm_new, 4);
				e = sae_ram(s, true, SAE_AKM_HOOK, hook, 4);
			}
			pr_info("brcmfmac: SAE: hook for SAE-only networks: %d\n", e);
		} else if (e || memcmp(hook, sae_akm_new, 4)) {
			pr_warn("brcmfmac: SAE: no hook for SAE-only networks (%d, %4ph)\n", e, hook);
		}
	}
	kfree(buf);
	return err;
}

static void sae_reset(struct brcmf_sae *s)
{
	if (s->state == SAE_AUTH) {
		brcmf_fil_bsscfg_int_set(s->ifp, "sendup_mgmt", 0);
		clear_bit(BRCMF_SCAN_STATUS_SUPPRESS, &s->cfg->scan_status);
	}
	s->state = SAE_IDLE;
	s->again = false;
	s->rejoin = false;
	s->asked = false;
	s->auth_ok = false;
	kfree(s->ie);
	kfree(s->tx);
	s->ie = NULL;
	s->tx = NULL;
	s->tx_len = 0;
}

static void sae_fail(struct brcmf_sae *s)
{
	sae_reset(s);
	set_bit(BRCMF_VIF_STATUS_CONNECTING, &s->ifp->vif->sme_state);
	brcmf_bss_connect_done(s->cfg, s->ifp->ndev, NULL, false);
}

static int sae_join(struct brcmf_sae *s)
{
	struct cfg80211_connect_params sme = s->sme;

	s->again = false;
	s->rejoin = false;
	s->joins++;
	return s->ops.connect(s->cfg->wiphy, s->ifp->ndev, &sme);
}

static int sae_send(struct brcmf_sae *s)
{
	struct ieee80211_mgmt *mgmt = (struct ieee80211_mgmt *)s->tx;
	struct brcmf_fil_af_params_le *af;
	size_t len = s->tx_len - DOT11_MGMT_HDR_LEN;
	int err;

	af = kzalloc(sizeof(*af), GFP_KERNEL);
	if (!af)
		return -ENOMEM;
	if (test_bit(BRCMF_SCAN_STATUS_BUSY, &s->cfg->scan_status))
		brcmf_abort_scanning(s->cfg);
	af->channel = cpu_to_le32(ieee80211_frequency_to_channel(s->chan->center_freq));
	af->dwell_time = cpu_to_le32(SAE_DWELL_MS);
	memcpy(af->bssid, mgmt->bssid, ETH_ALEN);
	memcpy(af->action_frame.da, mgmt->da, ETH_ALEN);
	af->action_frame.len = cpu_to_le16(len);
	af->action_frame.packet_id = cpu_to_le32(0x5ae0 + s->tx_count);
	memcpy(af->action_frame.data, s->tx + DOT11_MGMT_HDR_LEN, len);

	err = sae_ram_set(s, SAE_FLAG, 1);
	if (!err)
		err = brcmf_fil_bsscfg_data_set(s->ifp, "actframe", af, sizeof(*af));
	if (err)
		sae_ram_set(s, SAE_FLAG, 0);
	kfree(af);
	return err;
}

/* Hands new Authentication frames of our AP to wpa_supplicant. */
static void sae_receive(struct brcmf_sae *s)
{
	struct ieee80211_mgmt *mgmt = (struct ieee80211_mgmt *)(s->slot + SAE_HDR_LEN);
	__le32 v;
	u32 count;
	int len;

	if (sae_ram(s, false, SAE_COUNT, &v, sizeof(v)))
		return;
	count = min_t(u32, le32_to_cpu(v), SAE_SLOTS);
	while (s->seen < count) {
		if (sae_ram(s, false, SAE_RING + s->seen * SAE_SLOT_LEN, s->slot, SAE_SLOT_LEN))
			return;
		s->seen++;
		len = min_t(int, get_unaligned_le16(s->slot), SAE_SLOT_LEN - 4) - SAE_PLCP_LEN - FCS_LEN;
		if (len < (int)offsetof(struct ieee80211_mgmt, u.auth.variable) ||
		    !ieee80211_is_auth(mgmt->frame_control) ||
		    !ether_addr_equal(mgmt->sa, s->bssid) ||
		    !ether_addr_equal(mgmt->da, s->ifp->mac_addr) ||
		    le16_to_cpu(mgmt->u.auth.auth_alg) != WLAN_AUTH_SAE)
			continue;
		if (s->have_seq && s->last_seq == le16_to_cpu(mgmt->seq_ctrl))
			continue;	/* retransmission */
		s->have_seq = true;
		s->last_seq = le16_to_cpu(mgmt->seq_ctrl);
		brcmf_info("SAE: received seq %d status %d, %d bytes\n",
			   le16_to_cpu(mgmt->u.auth.auth_transaction),
			   le16_to_cpu(mgmt->u.auth.status_code), len);
		s->tx_count = SAE_MAX_TX;	/* answered: do not repeat our frame */
		s->deadline = jiffies + msecs_to_jiffies(SAE_TIMEOUT_MS);
		cfg80211_rx_mgmt(&s->ifp->vif->wdev, s->chan->center_freq, 0, (u8 *)mgmt, len,
				 NL80211_RXMGMT_FLAG_EXTERNAL_AUTH);
	}
	if (s->seen >= SAE_SLOTS && !sae_ram_set(s, SAE_COUNT, 0))
		s->seen = 0;
}

/* Asks user space for the exchange. cfg80211 knows its socket only after connect() has returned. */
static void sae_ask(struct brcmf_sae *s)
{
	struct cfg80211_external_auth_params p = {};
	int err;

	if (!READ_ONCE(s->ifp->vif->wdev.conn_owner_nlportid))
		return;
	p.action = NL80211_EXTERNAL_AUTH_START;
	p.key_mgmt_suite = WLAN_AKM_SUITE_SAE;
	p.ssid.ssid_len = s->sme.ssid_len;
	memcpy(p.ssid.ssid, s->ssid, s->sme.ssid_len);
	memcpy(p.bssid, s->bssid, ETH_ALEN);
	err = cfg80211_external_auth_request(s->ifp->ndev, &p, GFP_KERNEL);
	brcmf_info("SAE: start on %d MHz (%d)\n", s->chan->center_freq, err);
	s->asked = !err;
}

static void brcmf_sae_work(struct work_struct *w)
{
	struct brcmf_sae *s = container_of(w, struct brcmf_sae, work.work);

	mutex_lock(&s->lock);
	if (s->state == SAE_AUTH) {
		if (!s->asked)
			sae_ask(s);
		if (s->tx && s->tx_count < SAE_MAX_TX && time_after_eq(jiffies, s->next_tx)) {
			int err = sae_send(s);

			/* Busy while it still listens after our previous frame: ask again soon. */
			if (err != -EBADE)
				s->tx_count++;
			s->next_tx = jiffies + msecs_to_jiffies(err ? 2 * SAE_POLL_MS : SAE_RETRY_MS);
			if (err != -EBADE)
				brcmf_info("SAE: sent seq %d, try %d (%d)\n",
				   get_unaligned_le16(s->tx + DOT11_MGMT_HDR_LEN + 2), s->tx_count, err);
		}
		if (!s->auth_ok)
			sae_receive(s);
		if (time_after(jiffies, s->deadline)) {
			brcmf_info("SAE: timeout\n");
			sae_fail(s);
		}
	} else if (s->state == SAE_JOIN && s->rejoin) {
		brcmf_info("SAE: join again, try %d\n", s->joins + 1);
		if (sae_join(s))
			sae_fail(s);
	}
	if (s->state == SAE_AUTH)
		schedule_delayed_work(&s->work, msecs_to_jiffies(SAE_POLL_MS));
	mutex_unlock(&s->lock);
}

/* Firmware roaming cannot do SAE with a new AP. */
static void sae_set_roaming(struct brcmf_sae *s, struct brcmf_if *ifp, bool sae)
{
	if (sae && !s->roam_changed) {
		if (brcmf_fil_iovar_int_get(ifp, "roam_off", &s->roam_saved))
			return;
		s->roam_changed = !brcmf_fil_iovar_int_set(ifp, "roam_off", 1);
	} else if (!sae && s->roam_changed) {
		brcmf_fil_iovar_int_set(ifp, "roam_off", s->roam_saved);
		s->roam_changed = false;
	}
}

/* Offset of the PMKID count in the RSN element, 0 if the element is broken or too short. */
static size_t sae_pmkid_offset(const u8 *rsn)
{
	size_t len = rsn[1] + 2, off = 2 + 2 + 4;
	int n;

	for (n = 0; n < 2; n++) {		/* pairwise ciphers, then AKMs */
		if (off + 2 > len)
			return 0;
		off += 2 + 4 * get_unaligned_le16(rsn + off);
	}
	off += 2;				/* capabilities */
	return off > len ? 0 : off;
}

static int brcmf_sae_connect(struct wiphy *wiphy, struct net_device *ndev, struct cfg80211_connect_params *sme)
{
	struct brcmf_cfg80211_info *cfg = wiphy_to_cfg(wiphy);
	struct brcmf_if *ifp = netdev_priv(ndev);
	struct brcmf_sae *s = cfg->sae;
	const u8 *bssid = sme->bssid ? sme->bssid : sme->bssid_hint;
	struct ieee80211_channel *chan = sme->channel ? sme->channel : sme->channel_hint;
	const u8 *rsn = cfg80211_find_ie(WLAN_EID_RSN, sme->ie, sme->ie_len);
	bool sae = sme->crypto.n_akm_suites && sme->crypto.akm_suites[0] == WLAN_AKM_SUITE_SAE;
	struct cfg80211_bss *bss;
	size_t off = 0;
	int err = 0;

	if (ifp->vif != cfg->p2p.bss_idx[P2PAPI_BSSCFG_PRIMARY].vif || !rsn || sme->key_len ||
	    sme->crypto.psk || !sme->ssid)
		return sae ? -EOPNOTSUPP : s->ops.connect(wiphy, ndev, sme);
	if (!check_vif_up(ifp->vif))
		return -EIO;

	mutex_lock(&s->lock);
	sae_reset(s);
	s->ifp = ifp;
	s->sme = *sme;
	s->joins = 0;
	s->ie = kmemdup(sme->ie, sme->ie_len, GFP_KERNEL);
	if (!s->ie) {
		err = -ENOMEM;
		goto out;
	}
	s->sme.ie = s->ie;
	memcpy(s->ssid, sme->ssid, sme->ssid_len);
	s->sme.ssid = s->ssid;
	s->sme.prev_bssid = NULL;
	if (sae && (!bssid || !chan)) {
		bss = cfg80211_get_bss(wiphy, chan, bssid, sme->ssid, sme->ssid_len,
				       IEEE80211_BSS_TYPE_ESS, IEEE80211_PRIVACY_ANY);
		if (!bss) {
			err = -ENOENT;
			goto out;
		}
		memcpy(s->bssid, bss->bssid, ETH_ALEN);
		chan = bss->channel;
		cfg80211_put_bss(wiphy, bss);
		bssid = s->bssid;
	} else if (bssid) {
		memcpy(s->bssid, bssid, ETH_ALEN);
	}
	s->sme.bssid = bssid ? s->bssid : NULL;
	s->sme.bssid_hint = NULL;
	s->sme.channel = chan;
	s->sme.channel_hint = NULL;
	s->chan = chan;
	sae_set_roaming(s, ifp, sae);
	if (!sae)
		goto join;

	/* The RSN element keeps the real AKM. For the firmware this is a cached PMK. */
	s->sme.auth_type = NL80211_AUTHTYPE_OPEN_SYSTEM;
	s->sme.crypto.wpa_versions = NL80211_WPA_VERSION_2;
	s->sme.crypto.akm_suites[0] = WLAN_AKM_SUITE_PSK;
	off = sae_pmkid_offset(rsn);
	if (!off) {
		err = -EINVAL;
		goto out;
	}
	if (off + 2 <= rsn[1] + 2 && get_unaligned_le16(rsn + off))
		goto join;

	err = sae_patch(s);		/* also after a firmware restart */
	if (!err)
		err = sae_ram_set(s, SAE_FLAG, 0);
	if (!err)
		err = sae_ram_set(s, SAE_COUNT, 0);
	if (err)
		goto out;
	s->seen = 0;
	s->have_seq = false;
	s->state = SAE_AUTH;
	set_bit(BRCMF_SCAN_STATUS_SUPPRESS, &cfg->scan_status);
	brcmf_fil_bsscfg_int_set(ifp, "sendup_mgmt", 1);
	s->deadline = jiffies + msecs_to_jiffies(SAE_TIMEOUT_MS);
	set_bit(BRCMF_VIF_STATUS_CONNECTING, &ifp->vif->sme_state);
	mod_delayed_work(system_wq, &s->work, msecs_to_jiffies(SAE_POLL_MS));
	goto out;
join:
	s->state = SAE_JOIN;
	err = sae_join(s);
out:
	if (err)
		sae_reset(s);
	mutex_unlock(&s->lock);
	return err;
}

static int brcmf_sae_mgmt_tx(struct wiphy *wiphy, struct wireless_dev *wdev,
			     struct cfg80211_mgmt_tx_params *params, u64 cookie)
{
	struct brcmf_cfg80211_info *cfg = wiphy_to_cfg(wiphy);
	const struct ieee80211_mgmt *mgmt = (const struct ieee80211_mgmt *)params->buf;
	struct brcmf_sae *s = cfg->sae;
	size_t len = params->len;
	int err = -EINVAL;

	if (!ieee80211_is_auth(mgmt->frame_control))
		return s->ops.mgmt_tx(wiphy, wdev, params, cookie);

	mutex_lock(&s->lock);
	if (s->state == SAE_AUTH && ether_addr_equal(mgmt->da, s->bssid) && len > DOT11_MGMT_HDR_LEN + 6 &&
	    len <= DOT11_MGMT_HDR_LEN + BRCMF_FIL_ACTION_FRAME_SIZE) {
		kfree(s->tx);
		s->tx = kmemdup(params->buf, len, GFP_KERNEL);
		s->tx_len = len;
		s->tx_count = 0;
		s->next_tx = jiffies;
		s->deadline = jiffies + msecs_to_jiffies(SAE_TIMEOUT_MS);
		err = s->tx ? 0 : -ENOMEM;
		mod_delayed_work(system_wq, &s->work, 0);
	}
	mutex_unlock(&s->lock);
	if (!err)
		cfg80211_mgmt_tx_status(wdev, cookie, params->buf, len, true, GFP_KERNEL);
	return err;
}
/* Puts exactly this PMKID in the RSN element of the saved IEs. */
static int sae_add_pmkid(struct brcmf_sae *s, const u8 *pmkid)
{
	const u8 *ie = s->ie, *end = ie + s->sme.ie_len, *tail;
	const u8 *rsn = cfg80211_find_ie(WLAN_EID_RSN, ie, s->sme.ie_len);
	size_t off = rsn ? sae_pmkid_offset(rsn) : 0, head;
	u8 *out, *p;

	if (!off)
		return -EINVAL;
	tail = rsn + off;
	if (off + 2 <= rsn[1] + 2)
		tail += 2;			/* the count, which is 0 here */
	out = kmalloc(s->sme.ie_len + 18, GFP_KERNEL);
	if (!out)
		return -ENOMEM;
	head = tail - ie - (tail - (rsn + off));
	memcpy(out, ie, head);
	p = out + head;
	put_unaligned_le16(1, p);
	memcpy(p + 2, pmkid, WLAN_PMKID_LEN);
	p += 18;
	memcpy(p, tail, end - tail);
	out[rsn - ie + 1] = rsn[1] + 18 - (tail - (rsn + off));
	s->sme.ie_len = p + (end - tail) - out;
	kfree(s->ie);
	s->ie = out;
	s->sme.ie = out;
	return 0;
}

/* Exchange done and PMKID known: associate. */
static void sae_finish(struct brcmf_sae *s, const u8 *pmkid)
{
	int err = sae_add_pmkid(s, pmkid);

	brcmf_fil_bsscfg_int_set(s->ifp, "sendup_mgmt", 0);
	clear_bit(BRCMF_SCAN_STATUS_SUPPRESS, &s->cfg->scan_status);
	s->state = SAE_JOIN;
	if (!err)
		err = sae_join(s);
	brcmf_info("SAE: accepted, associating (%d)\n", err);
	if (err)
		sae_fail(s);
}

static int brcmf_sae_external_auth(struct wiphy *wiphy, struct net_device *ndev,
				   struct cfg80211_external_auth_params *params)
{
	struct brcmf_sae *s = wiphy_to_cfg(wiphy)->sae;

	mutex_lock(&s->lock);
	if (s->state == SAE_AUTH) {
		if (params->status != WLAN_STATUS_SUCCESS) {
			brcmf_info("SAE: user space reports status %d\n", params->status);
			sae_fail(s);
		} else {
			s->auth_ok = true;	/* the PMKID may follow in set_pmksa */
			if (params->pmkid)
				sae_finish(s, params->pmkid);
		}
	}
	mutex_unlock(&s->lock);
	return 0;
}

static int brcmf_sae_set_pmksa(struct wiphy *wiphy, struct net_device *ndev, struct cfg80211_pmksa *pmksa)
{
	struct brcmf_sae *s = wiphy_to_cfg(wiphy)->sae;
	int err = s->ops.set_pmksa(wiphy, ndev, pmksa);

	mutex_lock(&s->lock);
	if (s->state == SAE_AUTH && s->auth_ok && pmksa->bssid && ether_addr_equal(pmksa->bssid, s->bssid))
		sae_finish(s, pmksa->pmkid);
	mutex_unlock(&s->lock);
	return err;
}

static int brcmf_sae_disconnect(struct wiphy *wiphy, struct net_device *ndev, u16 reason)
{
	struct brcmf_sae *s = wiphy_to_cfg(wiphy)->sae;

	mutex_lock(&s->lock);
	if (s->ifp == netdev_priv(ndev))
		sae_reset(s);
	mutex_unlock(&s->lock);
	return s->ops.disconnect(wiphy, ndev, reason);
}

/* The AP may put the association off (status 30, PMF SA query) or miss it. */
static s32 brcmf_sae_assoc_event(struct brcmf_if *ifp, const struct brcmf_event_msg *e, void *data)
{
	struct brcmf_sae *s = ifp->drvr->config->sae;
	const u8 *ti;

	mutex_lock(&s->lock);
	if (s->state == SAE_JOIN && s->ifp == ifp && e->status != BRCMF_E_STATUS_SUCCESS) {
		brcmf_info("SAE: association event %d status %d reason %d\n", e->event_code, e->status, e->reason);
		if (e->status == BRCMF_E_STATUS_NO_ACK) {
			s->again = true;
			s->again_ms = 200;
		} else if (e->status == BRCMF_E_STATUS_FAIL && e->reason == WLAN_STATUS_ASSOC_REJECTED_TEMPORARILY) {
			s->again = true;
			s->again_ms = 1000;
			ti = cfg80211_find_ie(WLAN_EID_TIMEOUT_INTERVAL, data, e->datalen);
			if (ti && ti[1] == 5 && ti[2] == WLAN_TIMEOUT_ASSOC_COMEBACK && get_unaligned_le32(ti + 3) < 3000)
				s->again_ms = get_unaligned_le32(ti + 3) * 33 / 32 + 20;
		}
	}
	mutex_unlock(&s->lock);
	return 0;
}

/* Called for events that end a connection attempt. True: nothing to report (yet). */
static bool brcmf_sae_retry(struct brcmf_if *ifp, const struct brcmf_event_msg *e)
{
	struct brcmf_sae *s = ifp->drvr->config->sae;
	bool hold = false;

	if (!s || !test_bit(BRCMF_VIF_STATUS_CONNECTING, &ifp->vif->sme_state))
		return false;
	mutex_lock(&s->lock);
	if (s->ifp != ifp || s->state == SAE_IDLE)
		goto out;
	if (s->state == SAE_AUTH || s->rejoin) {
		hold = true;		/* left over from the previous association */
	} else if (e->event_code == BRCMF_E_DEAUTH && e->reason == WLAN_REASON_CLASS3_FRAME_FROM_NONASSOC_STA) {
		hold = true;		/* from our own firmware */
	} else if (e->event_code == BRCMF_E_SET_SSID && s->again && s->joins < SAE_MAX_JOIN) {
		hold = true;
		s->rejoin = true;
		mod_delayed_work(system_wq, &s->work, msecs_to_jiffies(s->again_ms));
	} else {
		sae_reset(s);
	}
out:
	mutex_unlock(&s->lock);
	return hold;
}

/* Before the wiphy features are set. The host does all handshakes then, not the firmware. */
static void brcmf_sae_init(struct brcmf_if *ifp)
{
	struct brcmf_cfg80211_info *cfg = ifp->drvr->config;
	struct cfg80211_ops *ops = ifp->drvr->ops;
	struct brcmf_sae *s;
	int err;

	if (brcmf_feat_is_enabled(ifp, BRCMF_FEAT_SAE) || brcmf_feat_is_enabled(ifp, BRCMF_FEAT_SAE_EXT) ||
	    !brcmf_feat_is_enabled(ifp, BRCMF_FEAT_MFP) || ifp->drvr->bus_if->chip != BRCM_CC_4339_CHIP_ID)
		return;
	s = kzalloc(sizeof(*s), GFP_KERNEL);
	if (!s)
		return;
	s->cfg = cfg;
	s->ifp = ifp;
	mutex_init(&s->lock);
	INIT_DELAYED_WORK(&s->work, brcmf_sae_work);
	err = sae_patch(s);
	brcmf_info("SAE: firmware patch %s (%d)\n", err ? "not applied" : "active", err);
	if (err) {
		kfree(s);
		return;
	}
	s->ops = *ops;
	ops->connect = brcmf_sae_connect;
	ops->disconnect = brcmf_sae_disconnect;
	ops->mgmt_tx = brcmf_sae_mgmt_tx;
	ops->set_pmksa = brcmf_sae_set_pmksa;
	ops->external_auth = brcmf_sae_external_auth;
	cfg->sae = s;
	brcmf_fweh_register(ifp->drvr, BRCMF_E_ASSOC, brcmf_sae_assoc_event);
	brcmf_fil_iovar_int_set(ifp, "sup_wpa", 0);
	ifp->drvr->feat_flags &= ~BIT(BRCMF_FEAT_FWSUP);
	cfg->wiphy->features |= NL80211_FEATURE_SAE;
}

static void brcmf_sae_exit(struct brcmf_cfg80211_info *cfg)
{
	struct brcmf_sae *s = cfg->sae;

	if (!s)
		return;
	brcmf_fweh_unregister(cfg->pub, BRCMF_E_ASSOC);
	mutex_lock(&s->lock);
	s->state = SAE_IDLE;
	sae_reset(s);
	mutex_unlock(&s->lock);
	cancel_delayed_work_sync(&s->work);
	cfg->sae = NULL;
	kfree(s);
}