// SPDX-License-Identifier: Apache-2.0
// Primary audio HAL of the Nexus 5 (legacy interface, loaded by n5audiohal). Sound card: kernel 7.3 msm8974 + wcd9320,
// PCM 0 = playback (MultiMedia1), PCM 1 = capture (MultiMedia2). While there is no sound card it plays into nothing
// at the right speed, so that audioserver runs and Bluetooth audio works.
#include <dlfcn.h>
#include <errno.h>
#include <pthread.h>
#include <sched.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <hardware/audio.h>
#include <log/log.h>
#undef LOG_TAG
#define LOG_TAG "n5audio"
#define RATE 48000
#define OUT_FRAMES 960
#define IN_FRAMES 960
// Second output for games and instruments: PCM 6 = MultiMedia3, 3 x 10 ms (the kernel takes no block below 480 frames). Measured speaker ->
// microphone: 123, 132, 142 ms with 2, 3, 4 blocks, 270 ms on the normal output; no breaks with 2 and 3. The audio
// processor mixes it with PCM 0. Only with a device tree that has this channel; otherwise the output does not open and all is as before.
#define FAST_DEV 6
#define FAST_FRAMES 480
#define FAST_COUNT fast_count()

struct pcm; struct mixer; struct mixer_ctl;
struct out { struct audio_stream_out s; uint64_t written; int64_t start; pthread_mutex_t m; audio_devices_t dev; bool on; struct pcm* pcm; bool fast; unsigned seen; int rt; };
struct in { struct audio_stream_in s; uint64_t read; int64_t start; pthread_mutex_t m; audio_devices_t dev; bool on; uint32_t rate; audio_channel_mask_t ch; struct pcm* pcm; int16_t* buf; size_t bufsz; float gain; audio_source_t src; int64_t at, low; uint64_t atf; int64_t slew; int blk; };
struct dev { struct audio_hw_device d; bool mic_mute; pthread_mutex_t m; unsigned next_patch; };

#include <sys/system_properties.h>
static unsigned fast_count(void) { static unsigned n; if (!n) { char v[PROP_VALUE_MAX] = ""; __system_property_get("debug.n5.audio.fast", v); n = atoi(v); if (n < 2 || n > 8) n = 3; } return n; }
static int64_t now_ns(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1000000000LL + t.tv_nsec; }
// tinyalsa of the GSI (the version with int returns and byte counts)
struct pcm_config { unsigned channels, rate, period_size, period_count; int format; unsigned start_threshold, stop_threshold, silence_threshold, rest[8]; };
#define PCM_OUT 0
#define PCM_IN 0x10000000
static struct {
    struct pcm* (*open)(unsigned, unsigned, unsigned, struct pcm_config*); int (*close)(struct pcm*); int (*ready)(struct pcm*);
    int (*write)(struct pcm*, const void*, unsigned); int (*read)(struct pcm*, void*, unsigned); const char* (*err)(struct pcm*);
    int (*ts)(struct pcm*, unsigned*, struct timespec*); unsigned (*size)(struct pcm*);
    struct mixer* (*mopen)(unsigned); void (*mclose)(struct mixer*); struct mixer_ctl* (*ctl)(struct mixer*, const char*);
    int (*set)(struct mixer_ctl*, unsigned, int); int (*sete)(struct mixer_ctl*, const char*); unsigned (*num)(struct mixer_ctl*); int (*prep)(struct pcm*); int (*start)(struct pcm*); int (*fd)(struct pcm*);
} ta;
static pthread_mutex_t mixm = PTHREAD_MUTEX_INITIALIZER;
static audio_devices_t out_dev = AUDIO_DEVICE_OUT_SPEAKER, in_dev = AUDIO_DEVICE_IN_BUILTIN_MIC;
static bool mic_muted;
static volatile unsigned out_gen;   // counts the changes of the output device; every output restarts once for each
static struct out* volatile outs[2];   // [0] normal, [1] fast
static pthread_mutex_t outsm = PTHREAD_MUTEX_INITIALIZER;
static bool have_fast(void) { return !access("/proc/device-tree/soc/sound/mm3-dai-link", F_OK) || !access("/proc/device-tree/sound/mm3-dai-link", F_OK); }

static bool ta_load(void) {
    static int st; // 0 not tried, 1 ready, -1 missing
    if (!st) {
        void* h = dlopen("libtinyalsa.so", RTLD_NOW); st = -1;
        if (!h) { ALOGE("libtinyalsa: %s", dlerror()); return false; }
#define S(f, n) if (!(ta.f = (typeof(ta.f))dlsym(h, n))) { ALOGE("libtinyalsa: no %s", n); return false; }
        S(open, "pcm_open") S(close, "pcm_close") S(ready, "pcm_is_ready") S(write, "pcm_write") S(read, "pcm_read") S(err, "pcm_get_error")
        S(ts, "pcm_get_htimestamp") S(size, "pcm_get_buffer_size") S(mopen, "mixer_open") S(mclose, "mixer_close") S(ctl, "mixer_get_ctl_by_name")
        S(set, "mixer_ctl_set_value") S(sete, "mixer_ctl_set_enum_by_string") S(num, "mixer_ctl_get_num_values") S(prep, "pcm_prepare") S(start, "pcm_start") S(fd, "pcm_get_poll_fd")
        st = 1;
    }
    return st > 0;
}

// Mixer settings; s = enum name, or NULL for the number v. Levels: 84 = 0 dB for the digital volumes.
struct ctl { const char* n; const char* s; int v; };
static const struct ctl all_off[] = { { "RX7 MIX1 INP1", "ZERO" }, { "RX7 MIX1 INP2", "ZERO" }, { "DAC1 Switch", 0, 0 }, { "HPHL DAC Switch", 0, 0 },
    { "RX1 MIX1 INP1", "ZERO" }, { "RX1 MIX1 INP2", "ZERO" }, { "RX2 MIX1 INP1", "ZERO" }, { "CLASS_H_DSM MUX", "ZERO" }, {} };
static const struct ctl front[] = { { "SLIM RX1 MUX", "AIF1_PB" }, { "SLIM RX2 MUX", "AIF1_PB" }, { "SLIMBUS_0_RX Audio Mixer MultiMedia1", 0, 1 }, {} };
static const struct ctl front_fast[] = { { "SLIMBUS_0_RX Audio Mixer MultiMedia3", 0, 1 }, {} };
// The codec adds left and right for the two mono outputs, hence 6 dB less than the original software.
static const struct ctl speaker[] = { { "RX7 Digital Volume", 0, 82 }, { "SPK DRV Volume", 0, 6 }, { "RX7 MIX1 INP1", "RX1" }, { "RX7 MIX1 INP2", "RX2" }, {} };
static const struct ctl earpiece[] = { { "RX1 Digital Volume", 0, 78 }, { "EAR PA Gain", "POS_6_DB" }, { "RX1 MIX1 INP1", "RX1" }, { "RX1 MIX1 INP2", "RX2" },
    { "CLASS_H_DSM MUX", "DSM_HPHL_RX1" }, { "DAC1 Switch", 0, 1 }, {} };
static const struct ctl phones[] = { { "RX1 Digital Volume", 0, 83 }, { "RX2 Digital Volume", 0, 83 }, { "HPHL Volume", 0, 15 }, { "HPHR Volume", 0, 15 },
    { "RX1 MIX1 INP1", "RX1" }, { "RX2 MIX1 INP1", "RX2" }, { "CLASS_H_DSM MUX", "DSM_HPHL_RX1" }, { "HPHL DAC Switch", 0, 1 }, {} };
// Headphones while the speaker plays too (ringtone): the stock levels, lower than for headphones alone.
static const struct ctl phones_both[] = { { "RX1 Digital Volume", 0, 81 }, { "RX2 Digital Volume", 0, 81 }, { "HPHL Volume", 0, 12 }, { "HPHR Volume", 0, 12 }, {} };
// Left = main microphone at the bottom, right = second one. DEC6, which the original software uses, stays silent here.
static const struct ctl mics[] = { { "SLIM TX7 MUX", "DEC7" }, { "DEC7 MUX", "ADC1" }, { "SLIM TX8 MUX", "DEC4" }, { "DEC4 MUX", "ADC3" },
    { "ADC1 Volume", 0, 16 }, { "DEC7 Volume", 0, 86 }, { "ADC3 Volume", 0, 13 }, { "DEC4 Volume", 0, 99 },
    { "SLIM TX7", 0, 1 }, { "SLIM TX8", 0, 1 }, { "MultiMedia2 Mixer SLIMBUS_0_TX", 0, 1 }, {} };
static const struct ctl headset_mic[] = { { "SLIM TX7 MUX", "DEC5" }, { "SLIM TX8 MUX", "DEC5" }, { "DEC5 MUX", "ADC2" }, { "ADC2 Volume", 0, 16 }, { "DEC5 Volume", 0, 90 },
    { "SLIM TX7", 0, 1 }, { "SLIM TX8", 0, 1 }, { "MultiMedia2 Mixer SLIMBUS_0_TX", 0, 1 }, {} };

// Recording a call (kernel with the voice record port): the audio processor mixes both directions of the call into a port of
// its own, which the capture stream reads instead of the microphones. Kernels without these controls keep the microphones.
static const struct ctl rec_on[] = { { "MultiMedia2 Mixer SLIMBUS_0_TX", 0, 0 }, { "MultiMedia2 Mixer VOICE_RECORD_RX", 0, 1 }, { "CS-Voice Record", 0, 1 }, {} };
static const struct ctl rec_off[] = { { "CS-Voice Record", 0, 0 }, { "MultiMedia2 Mixer VOICE_RECORD_RX", 0, 0 }, {} };
static bool rec_call;
static bool apply(struct mixer* m, const struct ctl* c);
static bool rec_there(struct mixer* m) { return ta.ctl(m, rec_on[1].n) && ta.ctl(m, rec_on[2].n); }
static bool apply(struct mixer* m, const struct ctl* c) {
    for (; c->n; c++) {
        struct mixer_ctl* k = ta.ctl(m, c->n); int e = -1;
        if (k && c->s) e = ta.sete(k, c->s);
        else if (k) for (unsigned i = 0; i < ta.num(k); i++) e = ta.set(k, i, c->v);
        if (e) { ALOGE("mixer: %s = %s/%d fails (%s)", c->n, c->s ? c->s : "", c->v, k ? "value" : "no such control"); if (!k) return false; }
    }
    return true;
}
#include <sound/asound.h>
#include <sys/ioctl.h>
// The two CS-Voice PCMs of a call. Open + prepare starts the voice session in the audio processor; START makes the codec enable
// its SLIMbus channels (wcd9320_trigger). A playback stream with nothing queued refuses to start and this PCM has no buffer
// to write to, so the write position is moved forward instead.
static struct pcm *call_rx, *call_tx;
static void voice_pcms(bool on) {
    if (!on) { if (call_rx) ta.close(call_rx); if (call_tx) ta.close(call_tx); call_rx = call_tx = NULL; return; }
    struct pcm_config c = { .channels = 1, .rate = 8000, .period_size = 1024, .period_count = 2 };   // all the voice driver takes
    call_rx = ta.open(0, 2, PCM_OUT, &c); call_tx = ta.open(0, 2, PCM_IN, &c);
    for (int i = 0; i < 2; i++) {
        struct pcm* p = i ? call_tx : call_rx;
        if (!p || !ta.ready(p)) { ALOGE("call: %s: %s", i ? "capture" : "playback", p ? ta.err(p) : "no memory"); continue; }
        if (ta.prep(p)) { ALOGE("call: prepare %s: %s", i ? "capture" : "playback", ta.err(p)); continue; }
        if (!i) { unsigned long fr = c.period_size; if (ioctl(ta.fd(p), SNDRV_PCM_IOCTL_FORWARD, &fr)) ALOGE("call: forward: %s", strerror(errno)); }
        if (ta.start(p)) ALOGE("call: start %s: %s", i ? "capture" : "playback", ta.err(p));
    }
}
// Call volume. The speech of a SIM call goes from the audio processor straight to the codec, so Android's own volume never
// touches it: the codec's digital volume of the active output is lowered from its route level, up to 30 dB at the bottom step.
static float vvol = 1.0f;
static void voice_gain(struct mixer* m) {
    if (!call_rx && !call_tx) return;
    int cut = (int)((1.0f - vvol) * 30 + 0.5f);
    bool ph = out_dev & (AUDIO_DEVICE_OUT_WIRED_HEADSET | AUDIO_DEVICE_OUT_WIRED_HEADPHONE);
    /* top step = the stock voice-handset / voice-speaker levels (mixer_paths.xml: RX1 84; RX7 94 with SPK DRV 8) */ const struct ctl ear[] = { { "RX1 Digital Volume", 0, 84 - cut }, {} }, hp[] = { { "RX1 Digital Volume", 0, 83 - cut }, { "RX2 Digital Volume", 0, 83 - cut }, {} }, spk[] = { { "RX7 Digital Volume", 0, 94 - cut }, { "SPK DRV Volume", 0, 8 }, {} };
    if (ph) apply(m, hp); else if (out_dev & AUDIO_DEVICE_OUT_EARPIECE) apply(m, ear);
    if (out_dev & AUDIO_DEVICE_OUT_SPEAKER) apply(m, spk);
}
// The microphones of a call. Android names only the output of a call, so the microphone follows from it: the headset's own, else ours.
// At the ear the audio processor takes both of ours, the second one to remove the noise around, with the calibration of the original
// software (kernel control below, loads n5-voice-handset.bin) and its levels (mixer_paths.xml: all four at their defaults). Without that
// control or file, and on the speaker, one microphone as before. debug.n5.audio.dualmic = 0 turns it off, from the next call or switch.
static const struct ctl voice_cal[] = { { "CS-Voice Handset Calibration", 0, 1 }, {} };
static const struct ctl two_mics[] = { { "ADC1 Volume", 0, 13 }, { "DEC7 Volume", 0, 84 }, { "ADC3 Volume", 0, 13 }, { "DEC4 Volume", 0, 84 }, {} };
static bool call_mics(struct mixer* m) {
    char v[PROP_VALUE_MAX] = ""; __system_property_get("debug.n5.audio.dualmic", v);
    struct mixer_ctl* k = ta.ctl(m, voice_cal[0].n); bool ear = (out_dev & AUDIO_DEVICE_OUT_EARPIECE) && !(out_dev & ~AUDIO_DEVICE_OUT_EARPIECE) && strcmp(v, "0");
    bool ok = apply(m, out_dev & AUDIO_DEVICE_OUT_WIRED_HEADSET ? headset_mic : mics);
    int e = k ? ta.set(k, 0, ear) : -1; if (ear && !e) ok = apply(m, two_mics) && ok;
    ALOGI("call: %s", ear && !e ? "two microphones, noise reduction" : ear && k ? "one microphone, no calibration" : "one microphone");
    return ok;
}
static audio_devices_t routed;   // the output that the codec is set to
static bool route(bool in) {
    struct mixer* m = ta_load() ? ta.mopen(0) : NULL; if (!m) return false;
    pthread_mutex_lock(&mixm); bool ok;
    if (in && rec_call && rec_there(m)) { ok = apply(m, rec_on); ALOGI("call recording: %s", ok ? "on" : "refused"); if (!ok) { apply(m, rec_off); rec_call = false; } }
    else if (in) { if (rec_there(m)) apply(m, rec_off); rec_call = false; ok = call_rx || call_tx ? call_mics(m) : apply(m, in_dev == AUDIO_DEVICE_IN_WIRED_HEADSET ? headset_mic : mics); }
    else {
        ok = true;
        // the codec does not take a new output route under a running stream (silent afterwards): a call's streams pause around it
        bool incall = routed != out_dev && (call_rx || call_tx); if (incall) { voice_pcms(false); ALOGI("call: streams restart for device 0x%x", out_dev); }
        if (routed != out_dev) ok = apply(m, all_off);
        routed = out_dev;
        ok = ok && apply(m, front); if (ok && have_fast()) apply(m, front_fast);
        if (out_dev & (AUDIO_DEVICE_OUT_WIRED_HEADSET | AUDIO_DEVICE_OUT_WIRED_HEADPHONE)) ok = ok && apply(m, phones) && (!(out_dev & AUDIO_DEVICE_OUT_SPEAKER) || apply(m, phones_both));
        else if (out_dev & AUDIO_DEVICE_OUT_EARPIECE) ok = ok && apply(m, earpiece);
        if (out_dev & AUDIO_DEVICE_OUT_SPEAKER) ok = ok && apply(m, speaker);
        if (!ok) routed = 0;
        if (incall) { call_mics(m); if (rec_call) apply(m, rec_on); voice_pcms(true); }
        if (ok) voice_gain(m);
    }
    pthread_mutex_unlock(&mixm); ta.mclose(m);
    return ok;
}
// Android names the output of a call after the call has begun, and often nothing plays then that would bring the new route with its next
// write. So the call takes it itself, unless an output runs: that one stops first and sets the route when it starts again (o_write).
static void call_follow(void) {
    if ((!call_rx && !call_tx) || routed == out_dev) return;
    bool plays = false; pthread_mutex_lock(&outsm); for (int i = 0; i < 2; i++) if (outs[i] && outs[i]->pcm) plays = true; pthread_mutex_unlock(&outsm);
    if (!plays) route(false);
}
static struct pcm* start_dev(bool in, unsigned dev, unsigned rate, unsigned period, unsigned count) {
    if (!route(in)) { ALOGE("%s %u: no route for device 0x%x", in ? "capture" : "playback", dev, in ? in_dev : out_dev); return NULL; }
    struct pcm_config c = { .channels = 2, .rate = rate, .period_size = period, .period_count = count };
    // The audio processor takes several blocks at once, so a small buffer is empty for a moment on every round. That is no underrun: both
    // outputs run on, and a real gap is just silence. Until 29 Dec 2026 the normal output stopped then: right after a change of the output it
    // could start, stop 12 ms later and start again, and the speaker stayed silent until the next change (3 of 25 unplugs).
    if (!in) { c.start_threshold = count * period; c.stop_threshold = 0x40000000; }
    struct pcm* p = ta.open(0, dev, in ? PCM_IN : PCM_OUT, &c);
    if (p && ta.ready(p)) { ALOGI("%s %u started, %u Hz, %u x %u", in ? "capture" : "playback", dev, rate, count, period); return p; }
    ALOGE("%s: %s", in ? "capture" : "playback", p ? ta.err(p) : "no memory");
    if (p) ta.close(p);
    return NULL;
}
static struct pcm* start_pcm(bool in, unsigned rate, unsigned period) { return start_dev(in, in ? 1 : 0, rate, period, 4); }
// The codec stays silent when its output route changes under a running stream, so an output that starts on a new device first waits
// until the other one has closed its old stream too (it does so at its next write).
static void wait_other(struct out* o) {
    for (int i = 0; i < 25; i++) {
        pthread_mutex_lock(&outsm); struct out* q = outs[!o->fast]; bool old = q && q->pcm && q->seen != out_gen; pthread_mutex_unlock(&outsm);
        if (!old) return;
        usleep(10000);
    }
    ALOGE("the other output did not stop for device 0x%x", out_dev);
}

// The fast stream must get its first blocks at once: when the second one comes late (the mixer is slow on its first rounds), the audio
// processor never begins and the write fails after 100 ms. So all blocks but one are filled with silence here.
static struct pcm* start_fast(void) {
    static const char quiet[8 * FAST_FRAMES * 4]; struct pcm* p = start_dev(false, FAST_DEV, RATE, FAST_FRAMES, FAST_COUNT);
    if (p && ta.write(p, quiet, (FAST_COUNT - 1) * FAST_FRAMES * 4)) { ALOGE("fast start: %s", ta.err(p)); ta.close(p); p = NULL; }
    return p;
}

static void sleep_until(int64_t t) { int64_t d = t - now_ns(); if (d > 0) usleep(d / 1000); }

static uint32_t o_rate(const struct audio_stream* s) { return RATE; }
static int no_set(struct audio_stream* s, uint32_t r) { return -ENOSYS; }
static size_t o_buf(const struct audio_stream* s) { return (((const struct out*)s)->fast ? FAST_FRAMES : OUT_FRAMES) * 4; }
static audio_channel_mask_t o_ch(const struct audio_stream* s) { return AUDIO_CHANNEL_OUT_STEREO; }
static audio_format_t fmt(const struct audio_stream* s) { return AUDIO_FORMAT_PCM_16_BIT; }
static int no_fmt(struct audio_stream* s, audio_format_t f) { return -ENOSYS; }
static int no_dump(const struct audio_stream* s, int fd) { return 0; }
static audio_devices_t no_dev(const struct audio_stream* s) { return AUDIO_DEVICE_NONE; }
static int no_setdev(struct audio_stream* s, audio_devices_t d) { return 0; }
static int no_par(struct audio_stream* s, const char* kv) { return 0; }
static char* no_getpar(const struct audio_stream* s, const char* k) { return strdup(""); }
static int no_fx(const struct audio_stream* s, effect_handle_t e) { return 0; }

static int o_standby(struct audio_stream* s) { struct out* o = (struct out*)s; pthread_mutex_lock(&o->m); if (o->pcm) { ta.close(o->pcm); o->pcm = NULL; ALOGI("playback stopped"); } o->on = false; pthread_mutex_unlock(&o->m); call_follow(); return 0; }
static uint32_t o_lat(const struct audio_stream_out* s) { return (((const struct out*)s)->fast ? FAST_COUNT * FAST_FRAMES : 4 * OUT_FRAMES) * 1000 / RATE; }
static int o_vol(struct audio_stream_out* s, float l, float r) { return -ENOSYS; }
static ssize_t o_write(struct audio_stream_out* s, const void* b, size_t n) {
    struct out* o = (struct out*)s; size_t f = n / 4;
    if (o->fast && o->rt != gettid()) {   // a block lasts 10 ms: this thread must not wait behind ordinary work
        struct sched_param sp = { .sched_priority = 3 }; o->rt = gettid();
        if (sched_setscheduler(0, SCHED_FIFO | 0x40000000 /* not for children */, &sp)) ALOGE("fast output: no real-time priority: %s", strerror(errno));
    }
    pthread_mutex_lock(&o->m);
    int64_t t = now_ns();
    // The output changed while the stream runs (a call: speaker, earpiece and back within 0.2 s): the codec stays silent after such a
    // switch on a running stream, so close it and let it start again on the new route, as after a standby.
    if (o->seen != out_gen) { o->seen = out_gen; if (o->pcm) { ta.close(o->pcm); o->pcm = NULL; o->on = false; ALOGI("playback restarts on device 0x%x", out_dev); } }
    if (!o->on && !o->pcm) {
        wait_other(o);
        o->pcm = o->fast ? start_fast() : start_pcm(false, RATE, OUT_FRAMES);
    }
    if (o->pcm) {
        o->on = true;
        if (!ta.write(o->pcm, b, n)) { o->written += f; pthread_mutex_unlock(&o->m); return n; }
        if (o->fast) {   // a stream that got stuck: begin again at once
            ALOGE("fast write: %s, starts again", ta.err(o->pcm)); ta.close(o->pcm); o->pcm = start_fast();
            if (o->pcm && !ta.write(o->pcm, b, n)) { o->written += f; pthread_mutex_unlock(&o->m); return n; }
            if (!o->pcm) { o->start = 0; goto quiet; }
        }
        // the card is gone (the ADSP stopped) or the stream broke: keep the time, try again after the next standby
        ALOGE("write: %s", ta.err(o->pcm)); ta.close(o->pcm); o->pcm = NULL; o->start = 0;
    }
quiet:
    if (!o->on || o->start + (int64_t)(o->written * 1000000000ULL / RATE) < t - 200000000LL) {
        o->on = true; o->start = t - (int64_t)(o->written * 1000000000ULL / RATE);
    }
    o->written += f;
    int64_t until = o->start + (int64_t)(o->written * 1000000000ULL / RATE);
    pthread_mutex_unlock(&o->m);
    sleep_until(until);
    return n;
}
static int o_render(const struct audio_stream_out* s, uint32_t* f) { *f = ((const struct out*)s)->written; return 0; }
static int o_next(const struct audio_stream_out* s, int64_t* t) { return -EINVAL; }
static int o_pos(const struct audio_stream_out* s, uint64_t* f, struct timespec* t) {
    struct out* o = (struct out*)s; unsigned avail;
    pthread_mutex_lock(&o->m);
    *f = o->written;
    if (o->pcm && !ta.ts(o->pcm, &avail, t)) { uint64_t q = ta.size(o->pcm) - avail; *f = o->written > q ? o->written - q : 0; }
    clock_gettime(CLOCK_MONOTONIC, t); pthread_mutex_unlock(&o->m); return 0;
}

static uint32_t i_rate(const struct audio_stream* s) { return ((const struct in*)s)->rate; }
static audio_channel_mask_t i_ch(const struct audio_stream* s) { return ((const struct in*)s)->ch; }
static size_t i_fsz(const struct in* i) { return 2 * audio_channel_count_from_in_mask(i->ch); }
static size_t i_buf(const struct audio_stream* s) { const struct in* i = (const struct in*)s; return i->rate / 50 * i_fsz(i); }
static int i_standby(struct audio_stream* s) { struct in* i = (struct in*)s; pthread_mutex_lock(&i->m); i->blk = -1; if (i->pcm) { ta.close(i->pcm); i->pcm = NULL; ALOGI("capture stopped"); if (rec_call) { struct mixer* m = ta.mopen(0); if (m) { pthread_mutex_lock(&mixm); apply(m, rec_off); pthread_mutex_unlock(&mixm); ta.mclose(m); } rec_call = false; ALOGI("call recording: off"); } } i->on = false; pthread_mutex_unlock(&i->m); return 0; }
static int i_gain(struct audio_stream_in* s, float g) { return 0; }
// The microphones are quiet: raise speech towards a peak of 14000, at most 18 dB, down at once and up by 4 dB a second.
static void level(struct in* i, int16_t* p, size_t n) {
    int peak = 0; for (size_t k = 0; k < n; k++) { int a = p[k] < 0 ? -p[k] : p[k]; if (a > peak) peak = a; }
    if (i->gain < 1) i->gain = 4;
    float want = peak ? 14000.f / peak : 8; if (want > 8) want = 8; if (want < 1) want = 1;
    float from = i->gain;
    if (want < from) i->gain = want; else if (peak > 150 && from * 1.01f <= want) i->gain = from * 1.01f;   // silence does not raise it
    float g = want < from && peak * from > 32000 ? i->gain : from, d = (i->gain - g) / (n ? n : 1);
    for (size_t k = 0; k < n; k++, g += d) { float v = p[k] * g; p[k] = v > 32767 ? 32767 : v < -32768 ? -32768 : (int16_t)v; }
}
// The hardware hands blocks over up to 10 ms late and then two at once, but records at a steady rate. The time stamp follows
// that rate, 20 ms before the first block arrived, and moves by at most 0.2 ms a block towards the earliest arrivals.
static void stamp(struct in* i, size_t f, int64_t now) {
    int64_t at = i->at + (int64_t)(f * 1000000000ULL / i->rate) + i->slew, late = now - at;
    i->atf = i->read;
    if (!i->at || i->blk < 0 || late > 200000000) { i->at = now - 20000000; i->slew = 0; i->low = INT64_MAX; i->blk = 0; return; }
    if (late < 0) { at = now; late = 0; }                      // never in the future
    if (late < i->low) i->low = late;
    if (++i->blk == 50) { int64_t d = (i->low - 5000000) / 50; i->slew = d > 200000 ? 200000 : d < -200000 ? -200000 : d; i->low = INT64_MAX; i->blk = 0; }
    i->at = at;
}
static ssize_t i_read(struct audio_stream_in* s, void* b, size_t n) {
    struct in* i = (struct in*)s; int64_t t = now_ns(); size_t f = n / i_fsz(i);
    unsigned nc = audio_channel_count_from_in_mask(i->ch);
    pthread_mutex_lock(&i->m);
    if (!i->on && !i->pcm) {
        rec_call = (call_rx || call_tx) && (i->src == AUDIO_SOURCE_VOICE_CALL || i->src == AUDIO_SOURCE_VOICE_UPLINK || i->src == AUDIO_SOURCE_VOICE_DOWNLINK || i->dev == AUDIO_DEVICE_IN_TELEPHONY_RX);
        i->pcm = start_pcm(true, i->rate, i->rate / 50);
    }
    if (i->pcm && i->bufsz < f * 4) { free(i->buf); i->buf = malloc(f * 4); i->bufsz = i->buf ? f * 4 : 0; }
    if (i->pcm && i->bufsz) {
        i->on = true;
        int64_t before = now_ns();
        if (!ta.read(i->pcm, i->buf, f * 4)) {
            int16_t* o = b; int64_t after = now_ns(); i->read += f;
            stamp(i, f, after);
            (void)before;
            for (size_t k = 0; k < f; k++) for (unsigned c = 0; c < nc; c++) *o++ = mic_muted ? 0 : i->buf[2 * k + c];
            level(i, b, f * nc);
            pthread_mutex_unlock(&i->m); return n;
        }
        ALOGE("read: %s", ta.err(i->pcm)); ta.close(i->pcm); i->pcm = NULL; i->start = t - (int64_t)(i->read * 1000000000ULL / i->rate);
    }
    pthread_mutex_unlock(&i->m);
    if (!i->on) { i->on = true; i->start = t - (int64_t)(i->read * 1000000000ULL / i->rate); }
    i->read += f; i->at = i->start + (int64_t)(i->read * 1000000000ULL / i->rate); i->atf = i->read; sleep_until(i->at);
    memset(b, 0, n);
    return n;
}
static uint32_t i_lost(struct audio_stream_in* s) { return 0; }
static int i_pos(const struct audio_stream_in* s, int64_t* f, int64_t* t) { const struct in* i = (const struct in*)s; *f = i->at ? i->atf : i->read; *t = i->at ? i->at : now_ns(); return 0; }

static uint32_t d_sup(const struct audio_hw_device* d) { return 0; }
static int d_ok(const struct audio_hw_device* d) { return 0; }
static int d_vol(struct audio_hw_device* d, float v) { if (v < 0) v = 0; if (v > 1) v = 1; vvol = v; ALOGI("call: volume %.2f", v); struct mixer* m = ta_load() ? ta.mopen(0) : NULL; if (m) { pthread_mutex_lock(&mixm); voice_gain(m); pthread_mutex_unlock(&mixm); ta.mclose(m); } return 0; }
static int d_mvol(struct audio_hw_device* d, float v) { return -ENOSYS; }
static int d_gmvol(struct audio_hw_device* d, float* v) { return -ENOSYS; }
// Voice call (kernel with the q6voice drivers: PCM device 2 "CS-Voice"). The modem and the audio processor exchange the
// speech themselves; we only connect them to the codec and keep the two CS-Voice PCMs open for the length of the call
// (the voice session starts when they are prepared). Without that PCM or its mixer controls nothing happens.
static const struct ctl voice_on[] = { { "SLIMBUS_0_RX Voice Mixer CS-Voice", 0, 1 }, { "CS-Voice Capture Mixer SLIMBUS_0_TX", 0, 1 }, {} };
static const struct ctl voice_off[] = { { "SLIMBUS_0_RX Voice Mixer CS-Voice", 0, 0 }, { "CS-Voice Capture Mixer SLIMBUS_0_TX", 0, 0 }, {} };
static void call_mute(struct mixer* m);
static void call(bool on) {
    if (!ta_load()) return;
    struct mixer* m = ta.mopen(0); if (!m) return;
    bool there = ta.ctl(m, voice_on[0].n) && ta.ctl(m, voice_on[1].n);
    if (!there) { ta.mclose(m); if (on) ALOGE("call: this kernel has no voice path"); return; }
    if (!on) {
        pthread_mutex_lock(&mixm); voice_pcms(false); apply(m, voice_off); pthread_mutex_unlock(&mixm); ta.mclose(m);
        route(false);   /* back to the media levels */
        ALOGI("call: voice path closed"); return;
    }
    ta.mclose(m);
    if (call_rx || call_tx) return;
    if (!route(false) || !route(true)) ALOGE("call: codec route fails");
    m = ta.mopen(0); pthread_mutex_lock(&mixm); apply(m, voice_on); call_mics(m); call_mute(m); voice_pcms(true); pthread_mutex_unlock(&mixm); ta.mclose(m);
    m = ta.mopen(0); if (m) { pthread_mutex_lock(&mixm); voice_gain(m); pthread_mutex_unlock(&mixm); ta.mclose(m); }
    ALOGI("call: voice path open (playback %d, capture %d)", call_rx && ta.ready(call_rx), call_tx && ta.ready(call_tx));
}
// The mute button of a call: the speech does not pass through here, so the audio processor silences it (kernel control, as stock).
// The kernel keeps the state for the next start of the call's streams. Called with mixm held.
static void call_mute(struct mixer* m) {
    struct mixer_ctl* k = ta.ctl(m, "CS-Voice TX Mute"); if (!k) return;
    int e = ta.set(k, 0, mic_muted); if (e) ALOGE("call: microphone %s fails", mic_muted ? "mute" : "unmute"); else ALOGI("call: microphone %s", mic_muted ? "muted" : "on");
}
static int d_mode(struct audio_hw_device* d, audio_mode_t m) {
    static audio_mode_t last = AUDIO_MODE_NORMAL;
    if ((m == AUDIO_MODE_IN_CALL) != (last == AUDIO_MODE_IN_CALL)) call(m == AUDIO_MODE_IN_CALL);
    last = m; return 0;
}
static int d_smic(struct audio_hw_device* d, bool b) {
    ((struct dev*)d)->mic_mute = mic_muted = b;
    struct mixer* m = ta_load() ? ta.mopen(0) : NULL; if (m) { pthread_mutex_lock(&mixm); call_mute(m); pthread_mutex_unlock(&mixm); ta.mclose(m); }
    return 0;
}
static int d_gmic(const struct audio_hw_device* d, bool* b) { *b = ((const struct dev*)d)->mic_mute; return 0; }
static int d_par(struct audio_hw_device* d, const char* kv) { return 0; }
static char* d_gpar(const struct audio_hw_device* d, const char* k) { return strdup(""); }
static size_t d_ibuf(const struct audio_hw_device* d, const struct audio_config* c) {
    // The programs' own buffer is made twice this. With one period a video loses sound as soon as the processor is slowed down by heat:
    // eight of them, 320 ms. The stream itself still delivers every 20 ms (i_buf).
    return c->sample_rate / 50 * 8 * 2 * audio_channel_count_from_in_mask(c->channel_mask);
}
static int d_dump(const struct audio_hw_device* d, int fd) { return 0; }
static int d_mmute(struct audio_hw_device* d, bool b) { return -ENOSYS; }
static int d_gmmute(struct audio_hw_device* d, bool* b) { return -ENOSYS; }

static int d_oout(struct audio_hw_device* d, audio_io_handle_t h, audio_devices_t dev, audio_output_flags_t fl, struct audio_config* c,
                  struct audio_stream_out** so, const char* addr) {
    *so = NULL; bool fast = fl & AUDIO_OUTPUT_FLAG_FAST;
    if (fast && !have_fast()) { ALOGI("no fast output: this kernel has no MultiMedia3"); return -ENODEV; }
    if ((c->sample_rate && c->sample_rate != RATE) || (c->format && c->format != AUDIO_FORMAT_PCM_16_BIT) ||
        (c->channel_mask && c->channel_mask != AUDIO_CHANNEL_OUT_STEREO)) {
        c->sample_rate = RATE; c->format = AUDIO_FORMAT_PCM_16_BIT; c->channel_mask = AUDIO_CHANNEL_OUT_STEREO;
        return -EINVAL;
    }
    c->sample_rate = RATE; c->format = AUDIO_FORMAT_PCM_16_BIT; c->channel_mask = AUDIO_CHANNEL_OUT_STEREO;
    struct out* o = calloc(1, sizeof *o); if (!o) return -ENOMEM;
    pthread_mutex_init(&o->m, NULL); o->dev = dev; o->fast = fast; o->seen = out_gen;
    pthread_mutex_lock(&outsm); outs[fast] = o; pthread_mutex_unlock(&outsm);
    o->s.common = (struct audio_stream){ .get_sample_rate = o_rate, .set_sample_rate = no_set, .get_buffer_size = o_buf, .get_channels = o_ch,
        .get_format = fmt, .set_format = no_fmt, .standby = o_standby, .dump = no_dump, .get_device = no_dev, .set_device = no_setdev,
        .set_parameters = no_par, .get_parameters = no_getpar, .add_audio_effect = no_fx, .remove_audio_effect = no_fx };
    o->s.get_latency = o_lat; o->s.set_volume = o_vol; o->s.write = o_write; o->s.get_render_position = o_render;
    o->s.get_next_write_timestamp = o_next; o->s.get_presentation_position = o_pos;
    *so = &o->s; ALOGI("output %d open, device 0x%x%s", h, dev, fast ? ", fast" : "");
    return 0;
}
static void d_cout(struct audio_hw_device* d, struct audio_stream_out* s) {
    o_standby(&s->common); pthread_mutex_lock(&outsm); for (int i = 0; i < 2; i++) if (outs[i] == (struct out*)s) outs[i] = NULL; pthread_mutex_unlock(&outsm); free(s);
}
static int d_oin(struct audio_hw_device* d, audio_io_handle_t h, audio_devices_t dev, struct audio_config* c, struct audio_stream_in** si,
                 audio_input_flags_t fl, const char* addr, audio_source_t src) {
    *si = NULL;
    if (c->format != AUDIO_FORMAT_PCM_16_BIT || audio_channel_count_from_in_mask(c->channel_mask) < 1 || audio_channel_count_from_in_mask(c->channel_mask) > 2) {
        c->format = AUDIO_FORMAT_PCM_16_BIT; c->channel_mask = AUDIO_CHANNEL_IN_MONO; c->sample_rate = RATE;
        return -EINVAL;
    }
    struct in* i = calloc(1, sizeof *i); if (!i) return -ENOMEM;
    pthread_mutex_init(&i->m, NULL); i->rate = c->sample_rate ? c->sample_rate : RATE; i->ch = c->channel_mask; i->dev = dev; i->src = src;
    i->s.common = (struct audio_stream){ .get_sample_rate = i_rate, .set_sample_rate = no_set, .get_buffer_size = i_buf, .get_channels = i_ch,
        .get_format = fmt, .set_format = no_fmt, .standby = i_standby, .dump = no_dump, .get_device = no_dev, .set_device = no_setdev,
        .set_parameters = no_par, .get_parameters = no_getpar, .add_audio_effect = no_fx, .remove_audio_effect = no_fx };
    i->s.set_gain = i_gain; i->s.read = i_read; i->s.get_input_frames_lost = i_lost; i->s.get_capture_position = i_pos;
    *si = &i->s; ALOGI("input %d open, device 0x%x, %u Hz", h, dev, i->rate);
    return 0;
}
static void d_cin(struct audio_hw_device* d, struct audio_stream_in* s) { i_standby(&s->common); free(((struct in*)s)->buf); free(s); }
// The two microphones that Android lists: what is not measured is said to be unknown.
static int d_mics(const struct audio_hw_device* d, struct audio_microphone_characteristic_t* a, size_t* n) {
    size_t room = *n; *n = room < 2 ? room : 2;
    for (size_t k = 0; k < *n; k++) {
        memset(&a[k], 0, sizeof(a[k])); strcpy(a[k].device_id, k ? "second_mic" : "main_mic"); a[k].id = (int)k + 1; a[k].device = AUDIO_DEVICE_IN_BUILTIN_MIC;
        strcpy(a[k].address, k ? "back" : "bottom"); a[k].channel_mapping[k] = AUDIO_MICROPHONE_CHANNEL_MAPPING_DIRECT; a[k].location = AUDIO_MICROPHONE_LOCATION_MAINBODY;
        a[k].index_in_the_group = (unsigned)k; a[k].sensitivity = AUDIO_MICROPHONE_SENSITIVITY_UNKNOWN; a[k].max_spl = AUDIO_MICROPHONE_SPL_UNKNOWN; a[k].min_spl = AUDIO_MICROPHONE_SPL_UNKNOWN;
        a[k].directionality = AUDIO_MICROPHONE_DIRECTIONALITY_UNKNOWN;
        a[k].geometric_location.x = a[k].geometric_location.y = a[k].geometric_location.z = AUDIO_MICROPHONE_COORDINATE_UNKNOWN;
        a[k].orientation.x = a[k].orientation.y = a[k].orientation.z = AUDIO_MICROPHONE_COORDINATE_UNKNOWN;
    }
    return 0;
}
static int d_patch(struct audio_hw_device* d, unsigned ns, const struct audio_port_config* src, unsigned nk, const struct audio_port_config* snk, audio_patch_handle_t* h) {
    struct dev* v = (struct dev*)d;
    pthread_mutex_lock(&v->m); if (*h == AUDIO_PATCH_HANDLE_NONE) *h = ++v->next_patch; pthread_mutex_unlock(&v->m);
    audio_devices_t to = 0;
    for (unsigned i = 0; i < nk; i++) if (snk[i].type == AUDIO_PORT_TYPE_DEVICE) to |= snk[i].ext.device.type;
    for (unsigned i = 0; i < ns; i++) if (src[i].type == AUDIO_PORT_TYPE_DEVICE) { in_dev = src[i].ext.device.type; ALOGI("patch %d from device 0x%x", *h, in_dev); }
    if (to) { ALOGI("patch %d to device 0x%x", *h, to); if (to != out_dev) { out_dev = to; out_gen++; } call_follow(); }   // the route follows when the stream starts again (o_write), in a quiet call at once
    return 0;
}
static int d_unpatch(struct audio_hw_device* d, audio_patch_handle_t h) { return 0; }
static int d_port(struct audio_hw_device* d, struct audio_port* p) { return -ENOSYS; }
static int d_port7(struct audio_hw_device* d, struct audio_port_v7* p) { return -ENOSYS; }
static int d_pcfg(struct audio_hw_device* d, const struct audio_port_config* c) { return 0; }
static int d_dfx(struct audio_hw_device* d, audio_port_handle_t p, effect_handle_t e) { return -ENOSYS; }
static int d_close(struct hw_device_t* d) { free(d); return 0; }

static int mod_open(const struct hw_module_t* m, const char* name, struct hw_device_t** out) {
    if (strcmp(name, AUDIO_HARDWARE_INTERFACE)) return -EINVAL;
    struct dev* v = calloc(1, sizeof *v); if (!v) return -ENOMEM;
    pthread_mutex_init(&v->m, NULL);
    struct audio_hw_device* d = &v->d;
    d->common.tag = HARDWARE_DEVICE_TAG; d->common.version = AUDIO_DEVICE_API_VERSION_3_0; d->common.module = (struct hw_module_t*)m; d->common.close = d_close;
    d->get_supported_devices = d_sup; d->init_check = d_ok; d->set_voice_volume = d_vol; d->set_master_volume = d_mvol; d->get_master_volume = d_gmvol;
    d->set_mode = d_mode; d->set_mic_mute = d_smic; d->get_mic_mute = d_gmic; d->set_parameters = d_par; d->get_parameters = d_gpar;
    d->get_input_buffer_size = d_ibuf; d->open_output_stream = d_oout; d->close_output_stream = d_cout; d->open_input_stream = d_oin;
    d->close_input_stream = d_cin; d->get_microphones = d_mics; d->dump = d_dump; d->set_master_mute = d_mmute; d->get_master_mute = d_gmmute;
    d->create_audio_patch = d_patch; d->release_audio_patch = d_unpatch; d->get_audio_port = d_port; d->set_audio_port_config = d_pcfg;
    d->add_device_effect = d_dfx; d->remove_device_effect = d_dfx; d->get_audio_port_v7 = d_port7;
    *out = &d->common; ALOGI("ready");
    return 0;
}
static struct hw_module_methods_t methods = { .open = mod_open };
__attribute__((visibility("default"))) struct audio_module HAL_MODULE_INFO_SYM = { .common = { .tag = HARDWARE_MODULE_TAG,
    .module_api_version = AUDIO_MODULE_API_VERSION_0_1, .hal_api_version = HARDWARE_HAL_API_VERSION, .id = AUDIO_HARDWARE_MODULE_ID,
    .name = "Nexus 5 audio", .author = "nexus5", .methods = &methods } };
