/* SPDX-License-Identifier: GPL-2.0-only */
/* Copyright (c) 2013, The LG Electronics. All rights reserved. */
/* Made by mkseq.py from lgit_ois_onsemi.[ch] of Google's msm 3.4 kernel. */

#define FS_SEL      2
#define EXE_END     0x02 /* Execute End (Adjust OK) */
#define EXE_HXADJ   0x06 /* Adjust NG : X Hall NG (Gain or Offset) */
#define EXE_HYADJ   0x0A /* Adjust NG : Y Hall NG (Gain or Offset) */
#define EXE_LXADJ   0x12 /* Adjust NG : X Loop NG (Gain) */
#define EXE_LYADJ   0x22 /* Adjust NG : Y Loop NG (Gain) */
#define EXE_OCADJ   0x42 /* Adjust NG : OSC Clock NG */
#define EXE_GYRADJ  0x82 /* Adjust NG : Gyro Offset NG */
#define EXE_ERR     0x99 /* Execute Error End */

#define SUCCESS     0x00 /* Success */
#define FAILURE     0x01 /* Failure */

#ifndef ON
#define ON          0x01 /* ON */
#define OFF         0x00 /* OFF */
#endif

#define X_DIR       0x00 /* X Direction */
#define Y_DIR       0x01 /* Y Direction */

#define NOP_TIME    0.00004166F

/* Adjust Parameter */
#define DAHLXO_INI       0xE6C7
#define DAHLXB_INI       0x2C73
#define DAHLYO_INI       0xF1DA
#define DAHLYB_INI       0x37B1

#define LXGAIN_INI       0x5E78
#define LYGAIN_INI       0x57BA

#define BIAS_CUR         0x11 /* 1.12mA */
#define AMP_GAIN         0x44 /* x150 */
#define BIAS_CUR_OFSET   0x00 /* 0.00mA */

#define OSC_INI          0x91 /* VDD=3.0V */

/* 0.55 (0.755 86Ax FwGT) */
#define GYRLMT_S1        0x3E0BED31 /* 0.136648 */
#define GYRLMT_S2        0x3E0BED31 /* 0.136648 */

/* 1.0 */
#define GYRA12_HGH_DPS   0x3DB851EC /* 0.09 */
#define GYRA12_MID_DPS   0x38D1B717 /* 0.0001 */

#define GYRA34_HGH_DPS   0x3DB851EC /* 0.09 */
#define GYRA34_MID_DPS   0x38D1B717 /* 0.0001 */

#define GYRA12_HGH_DEG   0x3E06FD65 /* 0.131826 */
#define GYRA12_MID_DEG   0x3CCCCCCD /* 0.025 */

#define GYRA34_HGH_DEG   0x3E06FD65 /* 0.131826 */
#define GYRA34_MID_DEG   0x3CCCCCCD /* 0.025 */

#define GYRB12_HGH       0x3E40D0CE /* 0.188297 */
#define GYRB12_MID       0x38D1B717 /* 0.0001 */

#define GYRB34_HGH       0x3E40D0CE /* 0.188297 */
#define GYRB34_MID       0x38D1B717 /* 0.0001 */

#define TRI_LEVEL        0x00000000 /* 0.000 */
#define TRI_HIGH         0x3E99999A /* 0.3 */
#define TIMELOW          0x5B /* 2s */
#define TIMEMID          0x01 /* 17.50ms */
#define TIMEHGH          0x01 /* */
#define TIMEBSE          0xFF /* 21.84ms */
#define XMONADR          GXXFZ
#define YMONADR          GYXFZ
#define GANADR           gxlens
#define XMINGAIN         0x00000000
#define XMAXGAIN         0x3F800000
#define YMINGAIN         0x00000000
#define YMAXGAIN         0x3F800000
#define XSTEPUP          0x3CF00000 /* 0.029296 about 3msec */
#define XSTEPDN          0xB9B2F4F1 /* -0.000341333 about 250msec */
#define YSTEPUP          0x3CF00000 /* 0.029296 about 3msec */
#define YSTEPDN          0xB9B2F4F1 /* -0.000341333 about 250msec */

/* Digital Gyro offset Initial value */
#define DGYRO_OFST_XH    0x00
#define DGYRO_OFST_XL    0x00
#define DGYRO_OFST_YH    0x00
#define DGYRO_OFST_YL    0x00

#define MECCEN_X         0x0000
#define MECCEN_Y         0x0000

#define GXGAIN_INI       0x3ECD188F
#define GYGAIN_INI       0x3EDA4DD3

#define GYROFF_HIGH      0x4000
#define GYROFF_LOW       0xC000

#define HAL_MAX_HIGH     0x1000
#define HAL_MIN_LOW      0xF000

#define E2POFST          0x0900

/* EEPROM Address Define 0000_01FF */
/****************** page ******************/
/* X Axis Hall Data */

#define CENTER_HALL_AD_X    (0x0000 + E2POFST) /* X Center Hall A/D */
#define MAX_HALL_BEFORE_X   (0x0002 + E2POFST) /* X Max Hall Adjust Value Before */
#define MAX_HALL_AFTER_X    (0x0004 + E2POFST) /* X Max Hall Adjust Value After */
#define MIN_HALL_BEFORE_X   (0x0006 + E2POFST) /* X Min Hall Adjust Value Before */
#define MIN_HALL_AFTER_X    (0x0008 + E2POFST) /* X Min Hall Adjust Value After */
#define HALL_BIAS_X         (0x000A + E2POFST) /* X Hall Bias */
#define HALL_OFFSET_X       (0x000C + E2POFST) /* X Hall Offset */
#define HALL_AD_OFFSET_X    (0x000E + E2POFST) /* X Hall A/D Offset */
/****************** page ******************/
/* Y Axis Hall Data */

#define CENTER_HALL_AD_Y    (0x0010 + E2POFST) /* Y Center Hall A/D */
#define MAX_HALL_BEFORE_Y   (0x0012 + E2POFST) /* Y Max Hall Adjust Value Before */
#define MAX_HALL_AFTER_Y    (0x0014 + E2POFST) /* Y Max Hall Adjust Value After */
#define MIN_HALL_BEFORE_Y   (0x0016 + E2POFST) /* Y Min Hall Adjust Value Before */
#define MIN_HALL_AFTER_Y    (0x0018 + E2POFST) /* Y Min Hall Adjust Value After */
#define HALL_BIAS_Y         (0x001A + E2POFST) /* Y Hall Bias */
#define HALL_OFFSET_Y       (0x001C + E2POFST) /* Y Hall Offset */
#define HALL_AD_OFFSET_Y    (0x001E + E2POFST) /* Y Hall A/D Offset */
/****************** page ******************/
/* Loop Gain Status */
#define LOOP_GAIN_STATUS_X  (0x0020 + E2POFST)
#define LOOP_GAIN_STATUS_Y  (0x0022 + E2POFST)
/* LENS CENTER FINAL */
#define LENS_CENTER_FINAL_X (0x0024 + E2POFST)
#define LENS_CENTER_FINAL_Y (0x0026 + E2POFST)
/* Loop Gain Adjust Result */
#define LOOP_GAIN_X         (0x0028 + E2POFST)
#define LOOP_GAIN_Y         (0x002A + E2POFST)
/* Gyro A/D Offset */
#define GYRO_AD_OFFSET_X    (0x002C + E2POFST)
#define GYRO_AD_OFFSET_Y    (0x002E + E2POFST)
/****************** page ******************/
/* Adjustment Completion Flag */
#define ADJ_COMP_FLAG       (0x0030 + E2POFST)
/* Gyro GAIN */
#define GYRO_GAIN_X         (0x0032 + E2POFST)
#define GYRO_GAIN_Y         (0x0036 + E2POFST)

/* OSC VALUE */
#define OSC_CLK_VAL         (0x003A + E2POFST) /* 2Byte Setting */

/* F/W Version Information */
#define SYSTEM_VERSION_INFO (0x003E + E2POFST)
#define FILTER_VERSION_INFO (0x003F + E2POFST)
#define SUCCESS_OIS_CAL     (0x0040 + E2POFST)

/****************** page ******************/

/* Hall Register Data Table */
struct STHALREG {
	unsigned short UsRegAdd;
	unsigned char UcRegDat;
};

/* Hall Filter Coefficient Table */
struct STHALFIL {
	unsigned short UsRamAdd;
	unsigned short UsRamDat;
};

/* Gyro Filter Coefficient Table */
struct STGYRFIL {
	unsigned short UsRamAdd;
	u32 UlRamDat;
};



typedef struct STCALDAT {
	unsigned short UsAdjCompF;
	struct {
		unsigned short UsHlxGan; /* Hall Gain Value */
		unsigned short UsHlxOff; /* Hall Offset Value */
		unsigned short UsAdxOff; /* Hall A/D Offset Value */

		unsigned short UsHlyGan; /* Hall Gain Value */
		unsigned short UsHlyOff; /* Hall Offset Value */
		unsigned short UsAdyOff; /* Hall A/D Offset Value */
	} StHalAdj;

	struct {
		unsigned short UsLxgVal; /* Loop Gain X */
		unsigned short UsLygVal; /* Loop Gain Y */
	} StLopGan;

	struct {
		unsigned short UsLsxVal; /* Lens Center X */
		unsigned short UsLsyVal; /* Lens Center Y */
	} StLenCen;

	struct {
		unsigned short UsGxoVal; /* Gyro A/D Offset X */
		unsigned short UsGyoVal; /* Gyro A/D Offset Y */
	} StGvcOff;

	u32 UlGxgVal;      /* Gyro Zoom Coefficient Value */
	u32 UlGygVal;      /* Gyro Zoom Coefficient ValuePRO */

	unsigned short UsOscVal;     /* OSC value */
	unsigned short UsVerDat;     /* Version Information */

} stCalDat;


/*
 * OisDef.h Code START
 */
#define LCXFC               0x0001
#define LCX1INADD           0x0002
#define LCX1OUTADD          0x0003
#define LCX2INADD           0x0004
#define LCX2OUTADD          0x0005
#define LCYFC               0x0006
#define LCY1INADD           0x0007
#define LCY1OUTADD          0x0008
#define LCY2INADD           0x0009
#define LCY2OUTADD          0x000A
#define PRAJFC4             0x000B
#define PRTBLX              0x000C
#define GVFEN               0x000D
#define GVFDS               0x000E
#define GVFX                0x000F
#define DASCEN              0x0010
#define DASCDS              0x0011
#define GYINFC2             0x0012
#define LXEQFC3             0x0013
#define LYEQFC3             0x0014
#define AJTA2               0x0015
#define PWMFRQSPX           0x0060
#define PWMFRQSPY           0x0061
#define PWMPERIODX          0x0062
#define PWMPERIODY          0x0063
#define STROBEFCX           0x0064
#define STROBEDLYX          0x0065
#define STROBEFCY           0x0066
#define STROBEDLYY          0x0067
#define DRVFC2              0x0068
#define LNFC2               0x0069
#define DRIFFC              0x006E
#define DRIFTIME            0x006F
#define DRVFC               0x0070
#define DRVSELX             0x0071
#define DRVSELY             0x0072
#define PWMA                0x0074
#define PWMFC               0x0075
#define PWMDLY1             0x0076
#define PWMDLY2             0x0077
#define LNA                 0x0078
#define LNFC                0x0079
#define LNSMTHX             0x007A
#define LNSMTHY             0x007B
#define PCLKNUM1            0x007C
#define PCLKNUM2            0x007D
#define GEPWMFC             0x007E
#define GEPWMDLY            0x007F
#define ADS4ADD             0x0080
#define ADS4FC              0x0081
#define LSVFC1              0x0082
#define LXEQFC2             0x0083
#define LXEQEN              0x0084
#define LXEQFC              0x0085
#define HXSFT               0x0086
#define LXX1                0x0087
#define LXX2                0x0088
#define LXX3                0x0089
#define LXSC1               0x008A
#define LXSC2               0x008B
#define LXSC3               0x008C
#define LYEQFC2             0x008D
#define LYEQEN              0x008E
#define LYEQFC              0x008F
#define HYSFT               0x0090
#define LYX1                0x0091
#define LYX2                0x0092
#define LYX3                0x0093
#define LYSC1               0x0094
#define LYSC2               0x0095
#define LYSC3               0x0096
#define SSSEN               0x0097
#define SSSFC1              0x0098
#define SSSFC2              0x0099
#define SSSFC3              0x009A
#define SEOEN               0x009B
#define SEOFC1              0x009C
#define SEOFC2              0x009D
#define GNEQEN              0x009E
#define GNEQFC              0x009F
#define GNX1                0x00A0
#define GNX2                0x00A1
#define GNINADD             0x00A2
#define GNOUTADD            0x00A3
#define GDPXFC              0x00A4
#define GDPX1INADD          0x00A5
#define GDPX1OUTADD         0x00A6
#define GDPX2INADD          0x00A7
#define GDPX2OUTADD         0x00A8
#define GDPX3INADD          0x00A9
#define GDPX3OUTADD         0x00AA
#define GDPYFC              0x00AB
#define GDPY1INADD          0x00AC
#define GDPY1OUTADD         0x00AD
#define GDPY2INADD          0x00AE
#define GDPY2OUTADD         0x00AF
#define GDPY3INADD          0x00B0
#define GDPY3OUTADD         0x00B1
#define FFXEN               0x00B2
#define FFXFC               0x00B3
#define FFXDS               0x00B4
#define FFXX                0x00B5
#define FFXSOF              0x00B6
#define FXINADD             0x00B7
#define FXOUTADD            0x00B8
#define FFYEN               0x00B9
#define FFYFC               0x00BA
#define FFYDS               0x00BB
#define FFYX                0x00BC
#define FFYSOF              0x00BD
#define FYINADD             0x00BE
#define FYOUTADD            0x00BF
#define MSF1EN              0x00C0
#define MSF1SOF             0x00C1
#define MS1INADD            0x00C2
#define MS1OUTADD           0x00C3
#define MSF2EN              0x00C4
#define MSF2SOF             0x00C5
#define MS2INADD            0x00C6
#define MS2OUTADD           0x00C7
#define MSFDS               0x00C8
#define MSMA                0x00C9
#define MSMPLNSL            0x00CA
#define MSMPLNSH            0x00CB
#define MSMPLNL             0x00CC
#define MSMPLNH             0x00CD
#define RTXADD              0x00CE
#define AJTA                0x00CF
#define AJWAIT              0x00D0
#define AJTIMEOUT           0x00D1
#define AJSTATUS            0x00D2
#define AJNUM               0x00D3
#define PRVFADD             0x00D4
#define PRAJEN              0x00D5
#define PRAJFC1             0x00D6
#define PRAJFC2             0x00D7
#define PRAJFC3             0x00D8
#define PRAJSR              0x00D9
#define GYINFC              0x00DA
#define SWEN                0x00DB
#define SWSR                0x00DC
#define SWFC1               0x00DD
#define SWFC2               0x00DE
#define SWFC3               0x00DF
#define SWFC4               0x00E0
#define SWFC5               0x00E1
#define SWSEL               0x00E2
#define SINXADD             0x00E3
#define SINYADD             0x00E4
#define MDLY1ADD            0x00E5
#define MDLY2ADD            0x00E6
#define HLXOADD             0x00E7
#define RTYADD              0x00E8
#define LOGEN               0x00E9
#define LOGFC1              0x00EA
#define LOGFC2              0x00EB
#define DCOMPFC             0x00EC
#define DCOMPEN             0x00ED
#define DLYCLR              0x00EE
#define DLYCLR2             0x00EF
#define TIMERA              0x00F0
#define TIMERBL             0x00F1
#define TIMERBH             0x00F2
#define TIMERCTL            0x00F3
#define PWMMONFC            0x00F4
#define DAMONFC             0x00F5
#define FCSW                0x00F6
#define FCSW2               0x00F7
#define FLGM                0x00F8
#define FLGIST              0x00F9
#define FLGIM2              0x00FA
#define FLGIST2             0x00FB
#define SVMONA              0x00FC
#define SVMONB              0x00FD
#define SVMONC              0x00FE
#define SVMOND              0x00FF
#define GEQON               0x0100
#define GEQSW               0x0101
#define GSHAKEON            0x0102
#define GRAMINITON          0x0103
#define GSHTON              0x0104
#define GCPUOPEON           0x0105
#define G2NDCEFON0          0x0106
#define G2NDCEFON1          0x0107
#define GADJGANGO           0x0108
#define GPANON              0x0109
#define GPANSTTFRCE         0x010A
#define GGENHPSGO           0x010B
#define GGSRVOFSTGO         0x010C
#define GSLWGANGO           0x010D
#define GSLWFFCGO           0x010E
#define GSTPGO              0x010F
#define GDWNSMP1            0x0110
#define GDWNSMP2            0x0111
#define GDWNSMP3            0x0112
#define GADMEANON           0x0113
#define GVREFADD            0x0114
#define GSHTMOD             0x0115
#define GLMT3MOD            0x0116
#define GLMT3SEL            0x0117
#define GCPUOPE1ADD         0x0118
#define GCPUOPE2ADD         0x0119
#define GRAMACCMOD          0x011A
#define GRAMDLYMOD          0x011B
#define GGADON              0x011C
#define GGADSMP0            0x011D
#define GGADSMP1            0x011E
#define GGADSMPT            0x011F
#define GLEVGXADD           0x0120
#define GLEVTMRLOWGX        0x0121
#define GLEVTMRMIDGX        0x0122
#define GLEVTMRHGHGX        0x0123
#define GLEVGYADD           0x0124
#define GLEVTMRLOWGY        0x0125
#define GLEVTMRMIDGY        0x0126
#define GLEVTMRHGHGY        0x0127
#define GLEVTMR             0x0128
#define GLEVFILMOD          0x0129
#define GADJGANADD          0x012A
#define GADJGANGXMOD        0x012B
#define GADJGANGYMOD        0x012C
#define GADJGANLNK          0x012D
#define GSLWGANADD          0x012E
#define GSLWFFCMOD          0x012F
#define GPANADDA            0x0130
#define GPANADDB            0x0131
#define GPANTRSON0          0x0132
#define GPANTRSON1          0x0133
#define GPANSTT1DWNSMP0     0x0134
#define GPANSTT1DWNSMP1     0x0135
#define GPANSTT2DWNSMP0     0x0136
#define GPANSTT2DWNSMP1     0x0137
#define GPANSTT3DWNSMP0     0x0138
#define GPANSTT3DWNSMP1     0x0139
#define GPANSTT4DWNSMP0     0x013A
#define GPANSTT4DWNSMP1     0x013B
#define GPANSTT2TMR0        0x013C
#define GPANSTT2TMR1        0x013D
#define GPANSTT4TMR0        0x013E
#define GPANSTT4TMR1        0x013F
#define GPANSTT21JUG0       0x0140
#define GPANSTT21JUG1       0x0141
#define GPANSTT31JUG0       0x0142
#define GPANSTT31JUG1       0x0143
#define GPANSTT41JUG0       0x0144
#define GPANSTT41JUG1       0x0145
#define GPANSTT12JUG0       0x0146
#define GPANSTT12JUG1       0x0147
#define GPANSTT13JUG0       0x0148
#define GPANSTT13JUG1       0x0149
#define GPANSTT23JUG0       0x014A
#define GPANSTT23JUG1       0x014B
#define GPANSTT43JUG0       0x014C
#define GPANSTT43JUG1       0x014D
#define GPANSTT34JUG0       0x014E
#define GPANSTT34JUG1       0x014F
#define GPANSTT24JUG0       0x0150
#define GPANSTT24JUG1       0x0151
#define GPANSTT42JUG0       0x0152
#define GPANSTT42JUG1       0x0153
#define GPANSTTSETGYRO      0x0154
#define GPANSTTSETGAIN      0x0155
#define GPANSTTSETISTP      0x0156
#define GPANSTTSETI1FTR     0x0157
#define GPANSTTSETI2FTR     0x0158
#define GPANSTTSETL2FTR     0x0159
#define GPANSTTSETL3FTR     0x015A
#define GPANSTTSETL4FTR     0x015B
#define GPANSTTSETHPS       0x015C
#define GPANSTTXXXTH        0x015D
#define GMEANAUTO           0x015E
#define GPANSTT3MOD         0x015F
#define GPANSTT1LEVTMR      0x0160
#define GPANSTT2LEVTMR      0x0161
#define GPANSTT3LEVTMR      0x0162
#define GPANSTT4LEVTMR      0x0163
#define GPANLEVABS          0x0164
#define GSTILMOD            0x0165
#define GPLAYON             0x0166
#define GPANFILMOD          0x0167
#define GPANSTTSETILHLD     0x0168
#define GHPSACT             0x0169
#define GPANHPSTMR0         0x016A
#define GPANHPSTMR1         0x016B
#define GGENHPSTMR0         0x016C
#define GGENHPSTMR1         0x016D
#define GGENSETHPSTMR       0x016E
#define GHPSMOD             0x016F
#define GDPI1ADD0           0x0170
#define GDPI1ADD1           0x0171
#define GDPO1ADD0           0x0172
#define GDPO1ADD1           0x0173
#define GDPI2ADD0           0x0174
#define GDPI2ADD1           0x0175
#define GDPO2ADD0           0x0176
#define GDPO2ADD1           0x0177
#define GPOSCOEF            0x0178
#define GLSEL               0x017A
#define GHCHR               0x017B
#define GDWNSMP4            0x017D
#define GPINMON1            0x0180
#define GPINMON2            0x0181
#define GPINMON3            0x0182
#define GPINMON4            0x0183
#define GDLYMON10           0x0184
#define GDLYMON11           0x0185
#define GDLYMON20           0x0186
#define GDLYMON21           0x0187
#define GDLYMON30           0x0188
#define GDLYMON31           0x0189
#define GDLYMON40           0x018A
#define GDLYMON41           0x018B
#define GINTMSK             0x018C
#define GCPUINTMOD          0x018D
#define GSINTST             0x018F
#define GFRCAD              0x0190
#define GFRCADEN            0x0191
#define GADRES              0x0192
#define GTSTGMON            0x0193
#define GFRAC               0x019A
#define GFL2FXLMT           0x019B
#define GEXPLMTH            0x019C
#define GEXPLMTL            0x019D
#define GRAMACCTM0          0x019E
#define GRAMACCTM1          0x019F
#define GXPANFIL            0x01F0
#define GYPANFIL            0x01F1
#define GXPANRAW            0x01F2
#define GYPANRAW            0x01F3
#define GXPANFIL0           0x01F4
#define GYPANFIL0           0x01F5
#define GXPANRAW0           0x01F6
#define GYPANRAW0           0x01F7
#define GPANSTATE           0x01F8
#define GXPANLEV            0x01F9
#define GYPANLEV            0x01FA
#define GLEVJUGE            0x01FB
#define GHPS                0x01FC
#define GRAMACC             0x01FD
#define GFLG                0x01FE
#define GINT                0x01FF
#define CLKTST              0x020A
#define CLKON               0x020B
#define EEPDIV              0x0210
#define SRVDIV              0x0211
#define PWMDIV              0x0212
#define TSTDIV              0x0213
#define GIFDIV              0x0214
#define CALDIV              0x0215
#define P0LEV0              0x0220
#define P0LEV1              0x0221
#define P0DIR0              0x0222
#define P0DIR1              0x0223
#define P0PON0              0x0224
#define P0PON1              0x0225
#define P0PUD0              0x0226
#define P0PUD1              0x0227
#define IOP0SEL             0x0230
#define IOP1SEL             0x0231
#define IOP2SEL             0x0232
#define IOP3SEL             0x0233
#define IOP4SEL             0x0234
#define IOP5SEL             0x0235
#define IOP6SEL             0x0236
#define IOP7SEL             0x0237
#define IOP8SEL             0x0238
#define BSYSEL              0x0240
#define SPIMD3              0x0248
#define TSTREG              0x024F
#define I2CSEL              0x0250
#define SRMODE              0x0251
#define EEPMODE             0x0252
#define SASTREG             0x0253
#define SASTENB             0x0254
#define SASTDAT             0x0255
#define SASTREV             0x0256
#define AFSTREG             0x0257
#define AFSTENB             0x0258
#define AFSTDAT             0x0259
#define AFSTREV             0x025A
#define STBB                0x0260
#define CMSDAC              0x0261
#define OPGSEL              0x0262
#define OSCSTOP             0x0263
#define OSCSET              0x0264
#define OSCCNTEN            0x0265
#define LDO_C_SET           0x0266
#define VGA_SET             0x0267
#define RSTRLSCNTL          0x0268
#define RSTRLSCNTH          0x0269
#define EXTCLKLOW           0x026A
#define OSCCK_CNTR0         0x026B
#define OSCCK_CNTR1         0x026C
#define EXTCNTEN            0x026D
#define DACOFST             0x026E
#define MONSELA             0x0270
#define MONSELB             0x0271
#define MONSELC             0x0272
#define MONSELD             0x0273
#define CmMonTst            0x0274
#define SOFRES1             0x0278
#define SOFRES2             0x0279
#define CVER                0x027E
#define TESTRD              0x027F
#define E2ACC               0x0280
#define E2L                 0x0281
#define E2H                 0x0282
#define E2DAT0              0x0283
#define E2DAT1              0x0284
#define E2DAT2              0x0285
#define E2DAT3              0x0286
#define E2SRT               0x0291
#define GRSEL               0x0380
#define GRINI               0x0381
#define SLOWMODE            0x04
#define GRACC               0x0382
#define GRADR0              0x0383
#define GRADR1              0x0384
#define GRADR2              0x0385
#define GRADR3              0x0386
#define GRADR4              0x0387
#define GRADR5              0x0388
#define GRADR6              0x0389
#define GSETDT              0x038A
#define RDSEL               0x038B
#define REVB7               0x038C
#define HPSM                0x038D
#define PANAM               0x038E
#define SPIM                0x038F
#define GRADT0H             0x0390
#define GRADT0L             0x0391
#define GRADT1H             0x0392
#define GRADT1L             0x0393
#define GRADT2H             0x0394
#define GRADT2L             0x0395
#define GRADT3H             0x0396
#define GRADT3L             0x0397
#define GRADT4H             0x0398
#define GRADT4L             0x0399
#define GRADT5H             0x039A
#define GRADT5L             0x039B
#define GRADT6H             0x039C
#define GRADT6L             0x039D
#define IZAH                0x03A0
#define IZAL                0x03A1
#define IZBH                0x03A2
#define IZBL                0x03A3
#define GRINT               0x03B0
#define HPS0AD              0x03B1
#define HPS0DAT             0x03B2
#define HPS1AD              0x03B3
#define HPS1DAT             0x03B4
#define HPS2AD              0x03B5
#define HPS2DAT             0x03B6
#define GRFLG0              0x03B8
#define GRFLG1              0x03B9
#define HPSWAIT             0x03BA
#define SLVA                0x03C0
#define DGSTAT0             0x03C1
#define DGSTAT1             0x03C2
#define BURST               0x03D0
#define SVTR_100            0x1100
#define HXIDAT              0x1101
#define ADHXOFF             0x1102
#define ADHXI0              0x1103
#define HYIDAT              0x1104
#define ADHYOFF             0x1105
#define ADHYI0              0x1106
#define GYXIDAT             0x1107
#define ADGXOFF             0x1108
#define ADGYXI              0x1109
#define GYYIDAT             0x110A
#define ADGYOFF             0x110B
#define ADGYYI              0x110C
#define SAD4DAT             0x110D
#define ADSAD4OFF           0x110E
#define ADSAD4              0x110F
#define GYRMON1             0x1110
#define GYRMON2             0x1111
#define GYRMON3             0x1112
#define GYRMON4             0x1113
#define DAHLXO              0x1114
#define DAHLXB              0x1115
#define DAHLYO              0x1116
#define DAHLYB              0x1117
#define HLXBINI             0x1118
#define HLYBINI             0x1119
#define HLXBOG              0x111A
#define HLYBOG              0x111B
#define VFINI               0x111C
#define VFN0                0x111D
#define VFN1                0x111E
#define VFLMT               0x111F
#define HXSMSTP             0x1120
#define HXINTRH1            0x1121
#define HXINTRH2            0x1122
#define HXSEPT1             0x1123
#define HXSEPT2             0x1124
#define HXSEPT3             0x1125
#define HXDCIN              0x1126
#define HXINOD              0x1127
#define hxinog              0x1128
#define HXIN                0x1129
#define LXRIZ1              0x112A
#define LXRIZ2              0x112B
#define LXGZF               0x112C
#define Z1LXGZF             0x112D
#define Z2LXGZF             0x112E
#define LXDZ1               0x112F
#define LXDZ2               0x1130
#define LXDZ3               0x1131
#define LXDZ4               0x1132
#define LXEZ1               0x1133
#define LXEZ2               0x1134
#define LXEZ3               0x1135
#define LXEZ4               0x1136
#define LXDZO               0x1137
#define LXPZO               0x1138
#define LXUZ1               0x1139
#define LXUZ2               0x113A
#define LXUZ3               0x113B
#define LXUZ4               0x113C
#define LXIZ1               0x113D
#define LXIZ2               0x113E
#define LXIZ3               0x113F
#define LXIZ4               0x1140
#define LXJZ1               0x1141
#define LXJZ2               0x1142
#define LXJZ3               0x1143
#define LXJZ4               0x1144
#define LXIZO               0x1145
#define LXC1                0x1146
#define LXC2                0x1147
#define LXDX                0x1148
#define LXGZB               0x1149
#define LXDOBZ              0x114A
#define LXFZF               0x114B
#define LXSZ1               0x114C
#define LXSZ2               0x114D
#define LXOZ1               0x114E
#define LXOZ2               0x114F
#define LXOZ3               0x1150
#define LXOZ4               0x1151
#define LXPZ1               0x1152
#define LXPZ2               0x1153
#define LXPZ3               0x1154
#define LXPZ4               0x1155
#define LXFZB               0x1156
#define LXLMT               0x1157
#define LXLMT2              0x1158
#define LXLMTSD             0x1159
#define LXDODAT             0x115A
#define PLXOFF              0x115B
#define PLXDO               0x115C
#define HXTMP               0x115D
#define HXSMTMP             0x115E
#define LXLMTTMP            0x115F
#define HYSMSTP             0x1160
#define HYINTRH1            0x1161
#define HYINTRH2            0x1162
#define HYSEPT1             0x1163
#define HYSEPT2             0x1164
#define HYSEPT3             0x1165
#define HYDCIN              0x1166
#define HYINOD              0x1167
#define hyinog              0x1168
#define HYIN                0x1169
#define LYRIZ1              0x116A
#define LYRIZ2              0x116B
#define LYGZF               0x116C
#define Z1LYGZF             0x116D
#define Z2LYGZF             0x116E
#define LYDZ1               0x116F
#define LYDZ2               0x1170
#define LYDZ3               0x1171
#define LYDZ4               0x1172
#define LYEZ1               0x1173
#define LYEZ2               0x1174
#define LYEZ3               0x1175
#define LYEZ4               0x1176
#define LYDZO               0x1177
#define LYPZO               0x1178
#define LYUZ1               0x1179
#define LYUZ2               0x117A
#define LYUZ3               0x117B
#define LYUZ4               0x117C
#define LYIZ1               0x117D
#define LYIZ2               0x117E
#define LYIZ3               0x117F
#define LYIZ4               0x1180
#define LYJZ1               0x1181
#define LYJZ2               0x1182
#define LYJZ3               0x1183
#define LYJZ4               0x1184
#define LYIZO               0x1185
#define LYC1                0x1186
#define LYC2                0x1187
#define LYDX                0x1188
#define LYGZB               0x1189
#define LYDOBZ              0x118A
#define LYFZF               0x118B
#define LYSZ1               0x118C
#define LYSZ2               0x118D
#define LYOZ1               0x118E
#define LYOZ2               0x118F
#define LYOZ3               0x1190
#define LYOZ4               0x1191
#define LYPZ1               0x1192
#define LYPZ2               0x1193
#define LYPZ3               0x1194
#define LYPZ4               0x1195
#define LYFZB               0x1196
#define LYLMT               0x1197
#define LYLMT2              0x1198
#define LYLMTSD             0x1199
#define LYDODAT             0x119A
#define PLYOFF              0x119B
#define PLYDO               0x119C
#define HYTMP               0x119D
#define HYSMTMP             0x119E
#define LYLMTTMP            0x119F
#define GOFF                0x11A0
#define GDZ1                0x11A1
#define GDZ2                0x11A2
#define GEZ1                0x11A3
#define GEZ2                0x11A4
#define GUZ1                0x11A5
#define GUZ2                0x11A6
#define GIZ1                0x11A7
#define GIZ2                0x11A8
#define GJZ1                0x11A9
#define GJZ2                0x11AA
#define GHDO                0x11AB
#define GNLMT               0x11AC
#define GC1                 0x11AD
#define GC2                 0x11AE
#define GDX                 0x11AF
#define GDOFFSET            0x11B0
#define GOZ1                0x11B1
#define GOZ2                0x11B2
#define FFXAZ1              0x11B3
#define FFXAZ2              0x11B4
#define FFXAZ3              0x11B5
#define FFXAZ4              0x11B6
#define FFXBZ1              0x11B7
#define FFXBZ2              0x11B8
#define FFXBZ3              0x11B9
#define FFXBZ4              0x11BA
#define FFX45Y              0x11BB
#define FFY45X              0x11BC
#define FFYAZ1              0x11BD
#define FFYAZ2              0x11BE
#define FFYAZ3              0x11BF
#define FFYAZ4              0x11C0
#define FFYBZ1              0x11C1
#define FFYBZ2              0x11C2
#define FFYBZ3              0x11C3
#define FFYBZ4              0x11C4
#define MS1AZ1              0x11C5
#define MS1AZ2              0x11C6
#define MS1AZ3              0x11C7
#define MS1AZ4              0x11C8
#define MS1BZ1              0x11C9
#define MS1BZ2              0x11CA
#define MS1BZ3              0x11CB
#define MS1BZ4              0x11CC
#define MS2AZ1              0x11CD
#define MS2AZ2              0x11CE
#define MS2AZ3              0x11CF
#define MS2AZ4              0x11D0
#define MS2BZ1              0x11D1
#define MS2BZ2              0x11D2
#define MS2BZ3              0x11D3
#define MS2BZ4              0x11D4
#define WAVXO               0x11D5
#define WAVYO               0x11D6
#define LXCFIN              0x11D7
#define LYCFIN              0x11D8
#define C3A                 0x11D9
#define C3B                 0x11DA
#define C3XDAT              0x11DB
#define SCMP1               0x11DC
#define SCMP2               0x11DD
#define SCMP3               0x11DE
#define SCMP4               0x11DF
#define gdpx1g              0x11E0
#define gdpx2g              0x11E1
#define gdpx3g              0x11E2
#define gdpy1g              0x11E3
#define gdpy2g              0x11E4
#define gdpy3g              0x11E5
#define VFDZ                0x11E6
#define VFMZ                0x11E7
#define HLXBTMP             0x11E8
#define HLYBTMP             0x11E9
#define LXDOIN              0x11EA
#define LYDOIN              0x11EB
#define XRT                 0x11EC
#define YRT                 0x11ED
#define RDO1DAT             0x11EE
#define RDO2DAT             0x11EF
#define DLY00               0x11F0
#define DLY01               0x11F1
#define DLY02               0x11F2
#define DLY03               0x11F3
#define LXADOIN             0x11F4
#define LYADOIN             0x11F9
#define HLXOIN1             0x11FE
#define HLYOIN1             0x11FF
#define MSAVAC2L            0x1200
#define MSAVAC2H            0x1201
#define MSAV2               0x1202
#define MSAVAC1L            0x1203
#define MSAVAC1H            0x1204
#define MSAV1               0x1205
#define MSAVCNT             0x1206
#define MSCMAX              0x1207
#define MSCMIN              0x1208
#define MSCCT               0x1209
#define MSCAP               0x120A
#define MSSMAX              0x120B
#define MSSMIN              0x120C
#define MSSCTACL            0x120D
#define MSSCTACH            0x120E
#define MSSCTAV             0x120F
#define MSSAPACL            0x1210
#define MSSAPACH            0x1211
#define MSSAPAV             0x1212
#define MSSMAXACL           0x1213
#define MSSMAXACH           0x1214
#define MSSMAXAV            0x1215
#define MSSMINACL           0x1216
#define MSSMINACH           0x1217
#define MSSMINAV            0x1218
#define MSSCNT              0x1219
#define LXOLMT              0x121A
#define LYOLMT              0x121B
#define AJCTMAX             0x121C
#define AJCTMIN             0x121D
#define AJAPMAX             0x121E
#define AJAPMIN             0x121F
#define AJAVMAX             0x1220
#define AJAVMIN             0x1221
#define AJLPMAX             0x1222
#define AJLPMIN             0x1223
#define AJHOFFD             0x1224
#define AJHGAIND            0x1225
#define AJPRGD              0x1226
#define AJLPGD              0x1227
#define AJCT2MAX            0x1228
#define AJCT2MIN            0x1229
#define AJAP2MAX            0x122A
#define AJAP2MIN            0x122B
#define SC3TRL              0x122C
#define SC3TRH              0x122D
#define SC4TRL              0x122E
#define SC4TRH              0x122F
#define XLOG00              0x1230
#define XLOG01              0x1231
#define XLOG02              0x1232
#define XLOG03              0x1233
#define XLOG04              0x1234
#define XLOG05              0x1235
#define XLOG06              0x1236
#define XLOG07              0x1237
#define XLOG08              0x1238
#define XLOG09              0x1239
#define XLOG10              0x123A
#define XLOG11              0x123B
#define XLOG12              0x123C
#define XLOG13              0x123D
#define XLOG14              0x123E
#define XLOG15              0x123F
#define XLOG16              0x1240
#define XLOG17              0x1241
#define XLOG18              0x1242
#define XLOG19              0x1243
#define XLOG20              0x1244
#define XLOG21              0x1245
#define XLOG22              0x1246
#define XLOG23              0x1247
#define XLOG24              0x1248
#define XLOG25              0x1249
#define XLOG26              0x124A
#define XLOG27              0x124B
#define XLOG28              0x124C
#define XLOG29              0x124D
#define XLOG30              0x124E
#define XLOG31              0x124F
#define XLOG32              0x1250
#define XLOG33              0x1251
#define XLOG34              0x1252
#define XLOG35              0x1253
#define XLOG36              0x1254
#define XLOG37              0x1255
#define XLOG38              0x1256
#define XLOG39              0x1257
#define XLOG40              0x1258
#define XLOG41              0x1259
#define XLOG42              0x125A
#define XLOG43              0x125B
#define XLOG44              0x125C
#define XLOG45              0x125D
#define XLOG46              0x125E
#define XLOG47              0x125F
#define YLOG00              0x1260
#define YLOG01              0x1261
#define YLOG02              0x1262
#define YLOG03              0x1263
#define YLOG04              0x1264
#define YLOG05              0x1265
#define YLOG06              0x1266
#define YLOG07              0x1267
#define YLOG08              0x1268
#define YLOG09              0x1269
#define YLOG10              0x126A
#define YLOG11              0x126B
#define YLOG12              0x126C
#define YLOG13              0x126D
#define YLOG14              0x126E
#define YLOG15              0x126F
#define YLOG16              0x1270
#define YLOG17              0x1271
#define YLOG18              0x1272
#define YLOG19              0x1273
#define YLOG20              0x1274
#define YLOG21              0x1275
#define YLOG22              0x1276
#define YLOG23              0x1277
#define YLOG24              0x1278
#define YLOG25              0x1279
#define YLOG26              0x127A
#define YLOG27              0x127B
#define YLOG28              0x127C
#define YLOG29              0x127D
#define YLOG30              0x127E
#define YLOG31              0x127F
#define YLOG32              0x1280
#define YLOG33              0x1281
#define YLOG34              0x1282
#define YLOG35              0x1283
#define YLOG36              0x1284
#define YLOG37              0x1285
#define YLOG38              0x1286
#define YLOG39              0x1287
#define YLOG40              0x1288
#define YLOG41              0x1289
#define YLOG42              0x128A
#define YLOG43              0x128B
#define YLOG44              0x128C
#define YLOG45              0x128D
#define YLOG46              0x128E
#define YLOG47              0x128F
#define WAVD00              0x1290
#define WAVD01              0x1291
#define WAVD02              0x1292
#define WAVD03              0x1293
#define WAVD04              0x1294
#define WAVD05              0x1295
#define WAVD06              0x1296
#define WAVD07              0x1297
#define WAVD08              0x1298
#define WAVD09              0x1299
#define WAVD10              0x129A
#define WAVD11              0x129B
#define WAVD12              0x129C
#define WAVD13              0x129D
#define WAVD14              0x129E
#define WAVD15              0x129F
#define WAVD16              0x12A0
#define WAVD17              0x12A1
#define WAVD18              0x12A2
#define WAVD19              0x12A3
#define WAVD20              0x12A4
#define WAVD21              0x12A5
#define WAVD22              0x12A6
#define WAVD23              0x12A7
#define WAVD24              0x12A8
#define MSCMAX2             0x12A9
#define MSCMIN2             0x12AA
#define MSCCT2              0x12AB
#define MSCAP2              0x12AC
#define XAP                 0x12AD
#define YAP                 0x12AE
#define IOROCX00            0x12B0
#define IOROCX01            0x12B1
#define IOROCX02            0x12B2
#define IOROCX03            0x12B3
#define IOROCX04            0x12B4
#define IOROCX05            0x12B5
#define IOROCX06            0x12B6
#define IOROCX07            0x12B7
#define IOROCX08            0x12B8
#define IOROCX09            0x12B9
#define IOROCX0A            0x12BA
#define IOROCX0B            0x12BB
#define IOROCX0C            0x12BC
#define IOROCX0D            0x12BD
#define IOROCX0E            0x12BE
#define IOROCX0F            0x12BF
#define IOROCY00            0x12C0
#define IOROCY01            0x12C1
#define IOROCY02            0x12C2
#define IOROCY03            0x12C3
#define IOROCY04            0x12C4
#define IOROCY05            0x12C5
#define IOROCY06            0x12C6
#define IOROCY07            0x12C7
#define IOROCY08            0x12C8
#define IOROCY09            0x12C9
#define IOROCY0A            0x12CA
#define IOROCY0B            0x12CB
#define IOROCY0C            0x12CC
#define IOROCY0D            0x12CD
#define IOROCY0E            0x12CE
#define IOROCY0F            0x12CF
#define LXSEOLMT            0x12D0
#define LYSEOLMT            0x12D1
#define LCX1A0              0x12D2
#define LCX1A1              0x12D3
#define LCX1A2              0x12D4
#define LCX1A3              0x12D5
#define LCX1A4              0x12D6
#define LCX1A5              0x12D7
#define LCX1A6              0x12D8
#define LCX2A0              0x12D9
#define LCX2A1              0x12DA
#define LCX2A2              0x12DB
#define LCX2A3              0x12DC
#define LCX2A4              0x12DD
#define LCX2A5              0x12DE
#define LCX2A6              0x12DF
#define PZXPCNTD            0x12F0
#define PZYPCNTD            0x12F1
#define LCY1A0              0x12F2
#define LCY1A1              0x12F3
#define LCY1A2              0x12F4
#define LCY1A3              0x12F5
#define LCY1A4              0x12F6
#define LCY1A5              0x12F7
#define LCY1A6              0x12F8
#define LCY2A0              0x12F9
#define LCY2A1              0x12FA
#define LCY2A2              0x12FB
#define LCY2A3              0x12FC
#define LCY2A4              0x12FD
#define LCY2A5              0x12FE
#define LCY2A6              0x12FF
#define SVTR_300            0x1300
#define hx0g                0x1301
#define hxslp1              0x1302
#define hxslp2              0x1303
#define hxslp3              0x1304
#define lxria               0x1305
#define lxrib               0x1306
#define lxiric              0x1307
#define lxggf               0x1308
#define lxag                0x1309
#define lxdgh               0x130A
#define lxpgh               0x130B
#define lxdgi               0x130C
#define lxda                0x130D
#define lxdb                0x130E
#define lxdc                0x130F
#define lxdd                0x1310
#define lxde                0x1311
#define lxea                0x1312
#define lxeb                0x1313
#define lxec                0x1314
#define lxed                0x1315
#define lxee                0x1316
#define lxdgo               0x1317
#define lxpgi               0x1318
#define lxpgo               0x1319
#define lxua                0x131A
#define lxub                0x131B
#define lxuc                0x131C
#define lxud                0x131D
#define lxue                0x131E
#define lxia                0x131F
#define lxib                0x1320
#define lxic                0x1321
#define lxid                0x1322
#define lxie                0x1323
#define lxja                0x1324
#define lxjb                0x1325
#define lxjc                0x1326
#define lxjd                0x1327
#define lxje                0x1328
#define lxigo               0x1329
#define lxgain              0x132A
#define lxxg                0x132B
#define lxggb               0x132C
#define lxdobg              0x132D
#define lxfgf               0x132E
#define lxsa                0x132F
#define lxsb                0x1330
#define lxsc                0x1331
#define lxoa                0x1332
#define lxob                0x1333
#define lxoc                0x1334
#define lxod                0x1335
#define lxoe                0x1336
#define lxpa                0x1337
#define lxpb                0x1338
#define lxpc                0x1339
#define lxpd                0x133A
#define lxpe                0x133B
#define pzgxp               0x133C
#define pzgxm               0x133D
#define lxfgb               0x133E
#define plxg                0x133F
#define c3sin               0x1340
#define hy0g                0x1341
#define hyslp1              0x1342
#define hyslp2              0x1343
#define hyslp3              0x1344
#define lyria               0x1345
#define lyrib               0x1346
#define lyiric              0x1347
#define lyggf               0x1348
#define lyag                0x1349
#define lydgh               0x134A
#define lypgh               0x134B
#define lydgi               0x134C
#define lyda                0x134D
#define lydb                0x134E
#define lydc                0x134F
#define lydd                0x1350
#define lyde                0x1351
#define lyea                0x1352
#define lyeb                0x1353
#define lyec                0x1354
#define lyed                0x1355
#define lyee                0x1356
#define lydgo               0x1357
#define lypgi               0x1358
#define lypgo               0x1359
#define lyua                0x135A
#define lyub                0x135B
#define lyuc                0x135C
#define lyud                0x135D
#define lyue                0x135E
#define lyia                0x135F
#define lyib                0x1360
#define lyic                0x1361
#define lyid                0x1362
#define lyie                0x1363
#define lyja                0x1364
#define lyjb                0x1365
#define lyjc                0x1366
#define lyjd                0x1367
#define lyje                0x1368
#define lyigo               0x1369
#define lygain              0x136A
#define lyxg                0x136B
#define lyggb               0x136C
#define lydobg              0x136D
#define lyfgf               0x136E
#define lysa                0x136F
#define lysb                0x1370
#define lysc                0x1371
#define lyoa                0x1372
#define lyob                0x1373
#define lyoc                0x1374
#define lyod                0x1375
#define lyoe                0x1376
#define lypa                0x1377
#define lypb                0x1378
#define lypc                0x1379
#define lypd                0x137A
#define lype                0x137B
#define pzgyp               0x137C
#define pzgym               0x137D
#define lyfgb               0x137E
#define plyg                0x137F
#define gag                 0x1380
#define gda                 0x1381
#define gdb                 0x1382
#define gdc                 0x1383
#define gea                 0x1384
#define geb                 0x1385
#define gec                 0x1386
#define gdg                 0x1387
#define gua                 0x1388
#define gub                 0x1389
#define guc                 0x138A
#define gia                 0x138B
#define gib                 0x138C
#define gic                 0x138D
#define gja                 0x138E
#define gjb                 0x138F
#define gjc                 0x1390
#define gngain              0x1391
#define gxg                 0x1392
#define goa                 0x1393
#define gob                 0x1394
#define goc                 0x1395
#define ffxag               0x1396
#define ffxaa               0x1397
#define ffxab               0x1398
#define ffxac               0x1399
#define ffxad               0x139A
#define ffxae               0x139B
#define ffxba               0x139C
#define ffxbb               0x139D
#define ffxbc               0x139E
#define ffxbd               0x139F
#define ffxbe               0x13A0
#define ffxgain             0x13A1
#define ffrt                0x13A2
#define ffyag               0x13A3
#define ffyaa               0x13A4
#define ffyab               0x13A5
#define ffyac               0x13A6
#define ffyad               0x13A7
#define ffyae               0x13A8
#define ffyba               0x13A9
#define ffybb               0x13AA
#define ffybc               0x13AB
#define ffybd               0x13AC
#define ffybe               0x13AD
#define ffygain             0x13AE
#define ms1aa               0x13AF
#define ms1ab               0x13B0
#define ms1ac               0x13B1
#define ms1ad               0x13B2
#define ms1ae               0x13B3
#define ms1ba               0x13B4
#define ms1bb               0x13B5
#define ms1bc               0x13B6
#define ms1bd               0x13B7
#define ms1be               0x13B8
#define ms2aa               0x13B9
#define ms2ab               0x13BA
#define ms2ac               0x13BB
#define ms2ad               0x13BC
#define ms2ae               0x13BD
#define ms2ba               0x13BE
#define ms2bb               0x13BF
#define ms2bc               0x13C0
#define ms2bd               0x13C1
#define ms2be               0x13C2
#define wavxg               0x13C3
#define wavyg               0x13C4
#define msav                0x13C5
#define va                  0x13C6
#define varcp               0x13C7
#define vakix               0x13C8
#define vakiy               0x13C9
#define lxggf2              0x13CA
#define lxag2               0x13CB
#define lxda2               0x13CC
#define lxdb2               0x13CD
#define lxdc2               0x13CE
#define lxdd2               0x13CF
#define lxde2               0x13D0
#define lxea2               0x13D1
#define lxeb2               0x13D2
#define lxec2               0x13D3
#define lxed2               0x13D4
#define lxee2               0x13D5
#define lxdgo2              0x13D6
#define lxpgo2              0x13D7
#define lxia2               0x13D8
#define lxib2               0x13D9
#define lxic2               0x13DA
#define lxid2               0x13DB
#define lxie2               0x13DC
#define lxja2               0x13DD
#define lxjb2               0x13DE
#define lxjc2               0x13DF
#define lxjd2               0x13E0
#define lxje2               0x13E1
#define lxigo2              0x13E2
#define lxgain2             0x13E3
#define lxggb2              0x13E4
#define lyggf2              0x13E5
#define lyag2               0x13E6
#define lyda2               0x13E7
#define lydb2               0x13E8
#define lydc2               0x13E9
#define lydd2               0x13EA
#define lyde2               0x13EB
#define lyea2               0x13EC
#define lyeb2               0x13ED
#define lyec2               0x13EE
#define lyed2               0x13EF
#define lyee2               0x13F0
#define lydgo2              0x13F1
#define lypgo2              0x13F2
#define lyia2               0x13F3
#define lyib2               0x13F4
#define lyic2               0x13F5
#define lyid2               0x13F6
#define lyie2               0x13F7
#define lyja2               0x13F8
#define lyjb2               0x13F9
#define lyjc2               0x13FA
#define lyjd2               0x13FB
#define lyje2               0x13FC
#define lyigo2              0x13FD
#define lygain2             0x13FE
#define lyggb2              0x13FF
#define gxgyro              0x1800
#define gxgma               0x1801
#define gxgmc               0x1802
#define gxi1a               0x1803
#define gxi1b               0x1804
#define gxi1c               0x1805
#define gxgmb               0x1806
#define gxigain1            0x1807
#define gxlmt4H0            0x1808
#define gxlmt4H1            0x1809
#define gxi2a               0x180A
#define gxi2b               0x180B
#define gxi2c               0x180C
#define gxggain3            0x180D
#define gxigain3            0x180E
#define gxx2x4f             0x180F
#define gxadj               0x1810
#define gxgain              0x1811
#define gxh1a               0x1812
#define gxh1b               0x1813
#define gxh1c               0x1814
#define gxh2a               0x1815
#define gxh2b               0x1816
#define gxh2c               0x1817
#define gxl1a               0x1818
#define gxl1b               0x1819
#define gxl1c               0x181A
#define gxhgain1            0x181B
#define gxlgain1            0x181C
#define gxl2a               0x181D
#define gxl2b               0x181E
#define gxl2c               0x181F
#define gxl3a               0x1820
#define gxl3b               0x1821
#define gxl3c               0x1822
#define gxl4a               0x1823
#define gxl4b               0x1824
#define gxl4c               0x1825
#define gxhgain2            0x1826
#define gxlgain2            0x1827
#define gxzoom              0x1828
#define gxx2x4b             0x1829
#define gxlens              0x182A
#define gx45x               0x182B
#define gx45y               0x182C
#define gxlevmid            0x182D
#define gxlevhgh            0x182E
#define gxrevofst           0x182F
#define gxta                0x1830
#define gxtb                0x1831
#define gxtc                0x1832
#define gxtd                0x1833
#define gxte                0x1834
#define gxistp              0x1835
#define st1mean             0x1836
#define st2mean             0x1837
#define pxmean              0x1838
#define pxmaa               0x1839
#define pxmab               0x183A
#define pxmac               0x183B
#define pxmba               0x183C
#define pxmbb               0x183D
#define pxmbc               0x183E
#define SttxHis             0x183F
#define gxi1a_2             0x1840
#define gxi1b_2             0x1841
#define gxi1c_2             0x1842
#define gxi1a_1             0x1843
#define gxi1b_1             0x1844
#define gxi1c_1             0x1845
#define gxi1a_a             0x1846
#define gxi1b_a             0x1847
#define gxi1c_a             0x1848
#define gxi1a_b             0x1849
#define gxi1b_b             0x184A
#define gxi1c_b             0x184B
#define gxi1a_c             0x184C
#define gxi1b_c             0x184D
#define gxi1c_c             0x184E
#define Sttx12aM            0x184F
#define gxi2a_2             0x1850
#define gxi2b_2             0x1851
#define gxi2c_2             0x1852
#define gxi2a_1             0x1853
#define gxi2b_1             0x1854
#define gxi2c_1             0x1855
#define gxi2a_a             0x1856
#define gxi2b_a             0x1857
#define gxi2c_a             0x1858
#define gxi2a_b             0x1859
#define gxi2b_b             0x185A
#define gxi2c_b             0x185B
#define gxi2a_c             0x185C
#define gxi2b_c             0x185D
#define gxi2c_c             0x185E
#define Sttx12aH            0x185F
#define gxl2a_2             0x1860
#define gxl2b_2             0x1861
#define gxl2c_2             0x1862
#define gxl2a_1             0x1863
#define gxl2b_1             0x1864
#define gxl2c_1             0x1865
#define gxl2a_a             0x1866
#define gxl2b_a             0x1867
#define gxl2c_a             0x1868
#define gxl2a_b             0x1869
#define gxl2b_b             0x186A
#define gxl2c_b             0x186B
#define gxl2a_c             0x186C
#define gxl2b_c             0x186D
#define gxl2c_c             0x186E
#define Sttx12bM            0x186F
#define gxl3a_2             0x1870
#define gxl3b_2             0x1871
#define gxl3c_2             0x1872
#define gxl3a_1             0x1873
#define gxl3b_1             0x1874
#define gxl3c_1             0x1875
#define gxl3a_a             0x1876
#define gxl3b_a             0x1877
#define gxl3c_a             0x1878
#define gxl3a_b             0x1879
#define gxl3b_b             0x187A
#define gxl3c_b             0x187B
#define gxl3a_c             0x187C
#define gxl3b_c             0x187D
#define gxl3c_c             0x187E
#define Sttx12bH            0x187F
#define gxl4a_2             0x1880
#define gxl4b_2             0x1881
#define gxl4c_2             0x1882
#define gxl4a_1             0x1883
#define gxl4b_1             0x1884
#define gxl4c_1             0x1885
#define gxl4a_a             0x1886
#define gxl4b_a             0x1887
#define gxl4c_a             0x1888
#define gxl4a_b             0x1889
#define gxl4b_b             0x188A
#define gxl4c_b             0x188B
#define gxl4a_c             0x188C
#define gxl4b_c             0x188D
#define gxl4c_c             0x188E
#define Sttx34aM            0x188F
#define gxgyro_2            0x1890
#define gxgain_2            0x1891
#define gxistp_2            0x1892
#define gxgyro_1            0x1893
#define gxgain_1            0x1894
#define gxistp_1            0x1895
#define gxgyro_a            0x1896
#define gxgain_a            0x1897
#define gxistp_a            0x1898
#define gxgyro_b            0x1899
#define gxgain_b            0x189A
#define gxistp_b            0x189B
#define gxgyro_c            0x189C
#define gxgain_c            0x189D
#define gxistp_c            0x189E
#define Sttx34aH            0x189F
#define gxh1a_2             0x18A0
#define gxh1b_2             0x18A1
#define gxh1c_2             0x18A2
#define gxh2a_2             0x18A3
#define gxh2b_2             0x18A4
#define gxh2c_2             0x18A5
#define gxl1a_2             0x18A6
#define gxl1b_2             0x18A7
#define gxl1c_2             0x18A8
#define gxgma_2             0x18A9
#define gxzoom_2            0x18AA
#define gxlens_2            0x18AB
#define gdm1g               0x18AC
#define gdm3g               0x18AD
#define SttxaL              0x18AE
#define Sttx34bM            0x18AF
#define gxlmt1L             0x18B0
#define gxlmt1H             0x18B1
#define gxlmt2L             0x18B2
#define gxlmt2H             0x18B3
#define gxlmt3H0            0x18B4
#define gxlmt3H1            0x18B5
#define gxlmt3g             0x18B6
#define gxleva              0x18B7
#define gxlevb              0x18B8
#define gxlebc              0x18B9
#define gxadjmin            0x18BA
#define gxadjmax            0x18BB
#define gxadjdn             0x18BC
#define gxadjup             0x18BD
#define SttxbL              0x18BE
#define Sttx34bH            0x18BF
#define GYADOFFZ            0x18C0
#define GYLMT1Z             0x18C1
#define GYINZ               0x18C2
#define GYGMZ2              0x18C3
#define GYI1Z1              0x18C4
#define GYI1Z2              0x18C5
#define GYI1Z               0x18C6
#define GYDM1GZ             0x18C7
#define GYDM2GZ             0x18C8
#define GYDM3GZ             0x18C9
#define GYDM4GZ             0x18CA
#define GYI2Z1              0x18CB
#define GYI2Z2              0x18CC
#define SttxLtmp            0x18CD
#define GYI3Z               0x18CE
#define GYXFZ               0x18CF
#define GYADJZ              0x18D0
#define GYGAINZ             0x18D1
#define GYLMT2Z             0x18D2
#define GYH1Z1              0x18D3
#define GYH1Z2              0x18D4
#define GYCPUZ1             0x18D5
#define GYH2Z1              0x18D6
#define GYH2Z2              0x18D7
#define gxtmp               0x18D8
#define GYL1Z1              0x18D9
#define GYL1Z2              0x18DA
#define GYLEV1Z             0x18DB
#define GYLEV2Z             0x18DC
#define SttxMtmp            0x18DD
#define GYL2Z1              0x18DE
#define GYL2Z2              0x18DF
#define GYOFFZ              0x18E0
#define GYL3Z1              0x18E1
#define GYL3Z2              0x18E2
#define gxlmt3Hx            0x18E3
#define GYL4Z1              0x18E4
#define GYL4Z2              0x18E5
#define GYL4Z5              0x18E6
#define GYS2Z               0x18E7
#define GYZOOMZ             0x18E8
#define GYXBZ               0x18E9
#define GYLENSZ             0x18EA
#define TMPY1Z              0x18EB
#define GY45Z               0x18EC
#define SttxHtmp            0x18ED
#define GYLMT3Z             0x18EE
#define GYREFZ              0x18F0
#define GYTZ1               0x18F1
#define GYTZ2               0x18F2
#define GYTZ3               0x18F3
#define GYTZ4               0x18F4
#define GYADZ               0x18F5
#define GYL4Z6              0x18F6
#define GY2SXZ              0x18F7
#define GYZOOMZ2            0x18F8
#define PYAMZ               0x18F9
#define PYMAZ1              0x18FA
#define PYMAZ2              0x18FB
#define PYBMZ               0x18FC
#define PYMBZ1              0x18FD
#define PYMBZ2              0x18FE
#define gygyro              0x1900
#define gygma               0x1901
#define gygmc               0x1902
#define gyi1a               0x1903
#define gyi1b               0x1904
#define gyi1c               0x1905
#define gygmb               0x1906
#define gyigain1            0x1907
#define gylmt4H0            0x1908
#define gylmt4H1            0x1909
#define gyi2a               0x190A
#define gyi2b               0x190B
#define gyi2c               0x190C
#define gyggain3            0x190D
#define gyigain3            0x190E
#define gyx2x4f             0x190F
#define gyadj               0x1910
#define gygain              0x1911
#define gyh1a               0x1912
#define gyh1b               0x1913
#define gyh1c               0x1914
#define gyh2a               0x1915
#define gyh2b               0x1916
#define gyh2c               0x1917
#define gyl1a               0x1918
#define gyl1b               0x1919
#define gyl1c               0x191A
#define gyhgain1            0x191B
#define gylgain1            0x191C
#define gyl2a               0x191D
#define gyl2b               0x191E
#define gyl2c               0x191F
#define gyl3a               0x1920
#define gyl3b               0x1921
#define gyl3c               0x1922
#define gyl4a               0x1923
#define gyl4b               0x1924
#define gyl4c               0x1925
#define gyhgain2            0x1926
#define gylgain2            0x1927
#define gyzoom              0x1928
#define gyx2x4b             0x1929
#define gylens              0x192A
#define gy45x               0x192B
#define gy45y               0x192C
#define gylevmid            0x192D
#define gylevhgh            0x192E
#define gyrevofst           0x192F
#define gyta                0x1930
#define gytb                0x1931
#define gytc                0x1932
#define gytd                0x1933
#define gyte                0x1934
#define gyistp              0x1935
#define st3mean             0x1936
#define st4mean             0x1937
#define pymean              0x1938
#define pymaa               0x1939
#define pymab               0x193A
#define pymac               0x193B
#define pymba               0x193C
#define pymbb               0x193D
#define pymbc               0x193E
#define SttyHis             0x193F
#define gyi1a_2             0x1940
#define gyi1b_2             0x1941
#define gyi1c_2             0x1942
#define gyi1a_1             0x1943
#define gyi1b_1             0x1944
#define gyi1c_1             0x1945
#define gyi1a_a             0x1946
#define gyi1b_a             0x1947
#define gyi1c_a             0x1948
#define gyi1a_b             0x1949
#define gyi1b_b             0x194A
#define gyi1c_b             0x194B
#define gyi1a_c             0x194C
#define gyi1b_c             0x194D
#define gyi1c_c             0x194E
#define Stty12aM            0x194F
#define gyi2a_2             0x1950
#define gyi2b_2             0x1951
#define gyi2c_2             0x1952
#define gyi2a_1             0x1953
#define gyi2b_1             0x1954
#define gyi2c_1             0x1955
#define gyi2a_a             0x1956
#define gyi2b_a             0x1957
#define gyi2c_a             0x1958
#define gyi2a_b             0x1959
#define gyi2b_b             0x195A
#define gyi2c_b             0x195B
#define gyi2a_c             0x195C
#define gyi2b_c             0x195D
#define gyi2c_c             0x195E
#define Stty12aH            0x195F
#define gyl2a_2             0x1960
#define gyl2b_2             0x1961
#define gyl2c_2             0x1962
#define gyl2a_1             0x1963
#define gyl2b_1             0x1964
#define gyl2c_1             0x1965
#define gyl2a_a             0x1966
#define gyl2b_a             0x1967
#define gyl2c_a             0x1968
#define gyl2a_b             0x1969
#define gyl2b_b             0x196A
#define gyl2c_b             0x196B
#define gyl2a_c             0x196C
#define gyl2b_c             0x196D
#define gyl2c_c             0x196E
#define Stty12bM            0x196F
#define gyl3a_2             0x1970
#define gyl3b_2             0x1971
#define gyl3c_2             0x1972
#define gyl3a_1             0x1973
#define gyl3b_1             0x1974
#define gyl3c_1             0x1975
#define gyl3a_a             0x1976
#define gyl3b_a             0x1977
#define gyl3c_a             0x1978
#define gyl3a_b             0x1979
#define gyl3b_b             0x197A
#define gyl3c_b             0x197B
#define gyl3a_c             0x197C
#define gyl3b_c             0x197D
#define gyl3c_c             0x197E
#define Stty12bH            0x197F
#define gyl4a_2             0x1980
#define gyl4b_2             0x1981
#define gyl4c_2             0x1982
#define gyl4a_1             0x1983
#define gyl4b_1             0x1984
#define gyl4c_1             0x1985
#define gyl4a_a             0x1986
#define gyl4b_a             0x1987
#define gyl4c_a             0x1988
#define gyl4a_b             0x1989
#define gyl4b_b             0x198A
#define gyl4c_b             0x198B
#define gyl4a_c             0x198C
#define gyl4b_c             0x198D
#define gyl4c_c             0x198E
#define Stty34aM            0x198F
#define gygyro_2            0x1990
#define gygain_2            0x1991
#define gyistp_2            0x1992
#define gygyro_1            0x1993
#define gygain_1            0x1994
#define gyistp_1            0x1995
#define gygyro_a            0x1996
#define gygain_a            0x1997
#define gyistp_a            0x1998
#define gygyro_b            0x1999
#define gygain_b            0x199A
#define gyistp_b            0x199B
#define gygyro_c            0x199C
#define gygain_c            0x199D
#define gyistp_c            0x199E
#define Stty34aH            0x199F
#define gyh1a_2             0x19A0
#define gyh1b_2             0x19A1
#define gyh1c_2             0x19A2
#define gyh2a_2             0x19A3
#define gyh2b_2             0x19A4
#define gyh2c_2             0x19A5
#define gyl1a_2             0x19A6
#define gyl1b_2             0x19A7
#define gyl1c_2             0x19A8
#define gygma_2             0x19A9
#define gyzoom_2            0x19AA
#define gylens_2            0x19AB
#define gdm2g               0x19AC
#define gdm4g               0x19AD
#define SttyaL              0x19AE
#define Stty34bM            0x19AF
#define gylmt1L             0x19B0
#define gylmt1H             0x19B1
#define gylmt2L             0x19B2
#define gylmt2H             0x19B3
#define gylmt3H0            0x19B4
#define gylmt3H1            0x19B5
#define gylmt3g             0x19B6
#define gyleva              0x19B7
#define gylevb              0x19B8
#define gylebc              0x19B9
#define gyadjmin            0x19BA
#define gyadjmax            0x19BB
#define gyadjdn             0x19BC
#define gyadjup             0x19BD
#define SttybL              0x19BE
#define Stty34bH            0x19BF
#define GXADOFFZ            0x19C0
#define GXLMT1Z             0x19C1
#define GXINZ               0x19C2
#define GXGMZ2              0x19C3
#define GXI1Z1              0x19C4
#define GXI1Z2              0x19C5
#define GXI1Z               0x19C6
#define GXDM1GZ             0x19C7
#define GXDM2GZ             0x19C8
#define GXDM3GZ             0x19C9
#define GXDM4GZ             0x19CA
#define GXI2Z1              0x19CB
#define GXI2Z2              0x19CC
#define SttyLtmp            0x19CD
#define GXI3Z               0x19CE
#define GXXFZ               0x19CF
#define GXADJZ              0x19D0
#define GXGAINZ             0x19D1
#define GXLMT2Z             0x19D2
#define GXH1Z1              0x19D3
#define GXH1Z2              0x19D4
#define GXCPUZ1             0x19D5
#define GXH2Z1              0x19D6
#define GXH2Z2              0x19D7
#define gytmp               0x19D8
#define GXL1Z1              0x19D9
#define GXL1Z2              0x19DA
#define GXLEV1Z             0x19DB
#define GXLEV2Z             0x19DC
#define SttyMtmp            0x19DD
#define GXL2Z1              0x19DE
#define GXL2Z2              0x19DF
#define GXOFFZ              0x19E0
#define GXL3Z1              0x19E1
#define GXL3Z2              0x19E2
#define gylmt3Hx            0x19E3
#define GXL4Z1              0x19E4
#define GXL4Z2              0x19E5
#define GXL4Z5              0x19E6
#define GXS2Z               0x19E7
#define GXZOOMZ             0x19E8
#define GXXBZ               0x19E9
#define GXLENSZ             0x19EA
#define TMPX1Z              0x19EB
#define GX45Z               0x19EC
#define SttyHtmp            0x19ED
#define GXLMT3Z             0x19EE
#define GXREFZ              0x19F0
#define GXTZ1               0x19F1
#define GXTZ2               0x19F2
#define GXTZ3               0x19F3
#define GXTZ4               0x19F4
#define GXADZ               0x19F5
#define GXL4Z6              0x19F6
#define GX2SXZ              0x19F7
#define GXZOOMZ2            0x19F8
#define PXAMZ               0x19F9
#define PXMAZ1              0x19FA
#define PXMAZ2              0x19FB
#define PXBMZ               0x19FC
#define PXMBZ1              0x19FD
#define PXMBZ2              0x19FE


#define OIS_FW_POLLING_PASS      0
#define OIS_FW_POLLING_FAIL      -ETIMEDOUT
#define CLRGYR_POLLING_LIMIT_A   6
#define ACCWIT_POLLING_LIMIT_A   6
#define INIDGY_POLLING_LIMIT_A   12
#define INIDGY_POLLING_LIMIT_B   12
#define BSYWIT_POLLING_LIMIT_A   6

#define HALREGTAB    32
#define HALFILTAB    138
#define GYRFILTAB    125

static stCalDat StCalDat;         /* Execute Command Parameter */

static unsigned char UcVerHig;    /* System Version */
static unsigned char UcVerLow;    /* Filter Version */

static unsigned short UsCntXof;   /* OPTICAL Center Xvalue */
static unsigned short UsCntYof;   /* OPTICAL Center Yvalue */

/* Filter Calculator Version 4.02
 * the time and date: 2013/3/15 16:46:01
 * the time and date: 2013/3/28 22:25:01
 * fs,23438Hz
 * LSI No.,LC898111_AS
 * Comment,
 */

/* 8bit */
static const struct STHALREG CsHalReg[][HALREGTAB] = {
	{
		/* VER 00: FC filename: Mitsumi_130315_Y */
		{ 0x000E, 0x00 }, /* 00,000E */
		{ 0x000F, 0x00 }, /* 00,000F,0dB */
		{ 0x0086, 0x00 }, /* 00,0086,0dB */
		{ 0x0087, 0x00 }, /* 00,0087,0dB */
		{ 0x0088, 0x25 }, /* 25,0088,30dB */
		{ 0x0089, 0x00 }, /* 00,0089 */
		{ 0x008A, 0x40 }, /* 40,008A,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x008B, 0x44 }, /* 44,008B,LPF,900Hz,0dB,fs/1,invert=0 */
		{ 0x008C, 0x00 }, /* 00,008C,LBF,10Hz,15Hz,0dB,fs/1,invert=0 */
		{ 0x0090, 0x00 }, /* 00,0090,0dB */
		{ 0x0091, 0x00 }, /* 00,0091,0dB */
		{ 0x0092, 0x25 }, /* 25,0092,30dB */
		{ 0x0093, 0x00 }, /* 00,0093 */
		{ 0x0094, 0x40 }, /* 40,0094,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x0095, 0x44 }, /* 44,0095,LPF,900Hz,0dB,fs/1,invert=0 */
		{ 0x0096, 0x00 }, /* 00,0096,LBF,10Hz,15Hz,0dB,fs/1,invert=0 */
		{ 0x00A0, 0x00 }, /* 00,00A0,0dB */
		{ 0x00A1, 0x00 }, /* 00,00A1 */
		{ 0x00B4, 0x00 }, /* 00,00B4 */
		{ 0x00B5, 0x00 }, /* 00,00B5,0dB */
		{ 0x00B6, 0x00 }, /* 00,00B6,Through,0dB,fs/1,invert=0 */
		{ 0x00BB, 0x00 }, /* 00,00BB */
		{ 0x00BC, 0x00 }, /* 00,00BC,0dB */
		{ 0x00BD, 0x00 }, /* 00,00BD,Through,0dB,fs/1,invert=0 */
		{ 0x00C1, 0x00 }, /* 00,00C1,Through,0dB,fs/1,invert=0 */
		{ 0x00C5, 0x00 }, /* 00,00C5,Through,0dB,fs/1,invert=0 */
		{ 0x00C8, 0x00 }, /* 00,00C8 */
		{ 0x0110, 0x01 }, /* 01,0110 */
		{ 0x0111, 0x00 }, /* 00,0111 */
		{ 0x0112, 0x01 }, /* 01,0112 */
		{ 0x017D, 0x00 }, /* 00,017D */
		{ 0xFFFF, 0xFF }
	},
	{
		/* VER 01: FC filename: Mitsumi_130326_4 */
		{ 0x000E, 0x00 }, /* 00,000E */
		{ 0x000F, 0x00 }, /* 00,000F,0dB */
		{ 0x0086, 0x00 }, /* 00,0086,0dB */
		{ 0x0087, 0x00 }, /* 00,0087,0dB */
		{ 0x0088, 0x25 }, /* 25,0088,30dB */
		{ 0x0089, 0x00 }, /* 00,0089 */
		{ 0x008A, 0x40 }, /* 40,008A,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x008B, 0x44 }, /* 44,008B,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x008C, 0x00 }, /* 00,008C,LBF,10Hz,15Hz,0dB,fs/1,invert=0 */
		{ 0x0090, 0x00 }, /* 00,0090,0dB */
		{ 0x0091, 0x00 }, /* 00,0091,0dB */
		{ 0x0092, 0x25 }, /* 25,0092,30dB */
		{ 0x0093, 0x00 }, /* 00,0093 */
		{ 0x0094, 0x40 }, /* 40,0094,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x0095, 0x44 }, /* 44,0095,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x0096, 0x00 }, /* 00,0096,LBF,10Hz,15Hz,0dB,fs/1,invert=0 */
		{ 0x00A0, 0x00 }, /* 00,00A0,0dB */
		{ 0x00A1, 0x00 }, /* 00,00A1 */
		{ 0x00B4, 0x00 }, /* 00,00B4 */
		{ 0x00B5, 0x00 }, /* 00,00B5,0dB */
		{ 0x00B6, 0x00 }, /* 00,00B6,Through,0dB,fs/1,invert=0 */
		{ 0x00BB, 0x00 }, /* 00,00BB */
		{ 0x00BC, 0x00 }, /* 00,00BC,0dB */
		{ 0x00BD, 0x00 }, /* 00,00BD,Through,0dB,fs/1,invert=0 */
		{ 0x00C1, 0x00 }, /* 00,00C1,Through,0dB,fs/1,invert=0 */
		{ 0x00C5, 0x00 }, /* 00,00C5,Through,0dB,fs/1,invert=0 */
		{ 0x00C8, 0x00 }, /* 00,00C8 */
		{ 0x0110, 0x01 }, /* 01,0110 */
		{ 0x0111, 0x00 }, /* 00,0111 */
		{ 0x0112, 0x01 }, /* 01,0112 */
		{ 0x017D, 0x00 }, /* 00,017D */
		{ 0xFFFF, 0xFF }
	},
	{
		/* VER 02: FC filename: Mitsumi_130326_4_X_RVS */
		{ 0x000E, 0x00 }, /* 00,000E */
		{ 0x000F, 0x00 }, /* 00,000F,0dB */
		{ 0x0086, 0x00 }, /* 00,0086,0dB */
		{ 0x0087, 0x00 }, /* 00,0087,0dB */
		{ 0x0088, 0x25 }, /* 25,0088,30dB */
		{ 0x0089, 0x00 }, /* 00,0089 */
		{ 0x008A, 0x40 }, /* 40,008A,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x008B, 0x44 }, /* 44,008B,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x008C, 0x00 }, /* 00,008C,LBF,10Hz,15Hz,0dB,fs/1,invert=0 */
		{ 0x0090, 0x00 }, /* 00,0090,0dB */
		{ 0x0091, 0x00 }, /* 00,0091,0dB */
		{ 0x0092, 0x25 }, /* 25,0092,30dB */
		{ 0x0093, 0x00 }, /* 00,0093 */
		{ 0x0094, 0x40 }, /* 40,0094,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x0095, 0x44 }, /* 44,0095,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x0096, 0x00 }, /* 00,0096,LBF,10Hz,15Hz,0dB,fs/1,invert=0 */
		{ 0x00A0, 0x00 }, /* 00,00A0,0dB */
		{ 0x00A1, 0x00 }, /* 00,00A1 */
		{ 0x00B4, 0x00 }, /* 00,00B4 */
		{ 0x00B5, 0x00 }, /* 00,00B5,0dB */
		{ 0x00B6, 0x00 }, /* 00,00B6,Through,0dB,fs/1,invert=0 */
		{ 0x00BB, 0x00 }, /* 00,00BB */
		{ 0x00BC, 0x00 }, /* 00,00BC,0dB */
		{ 0x00BD, 0x00 }, /* 00,00BD,Through,0dB,fs/1,invert=0 */
		{ 0x00C1, 0x00 }, /* 00,00C1,Through,0dB,fs/1,invert=0 */
		{ 0x00C5, 0x00 }, /* 00,00C5,Through,0dB,fs/1,invert=0 */
		{ 0x00C8, 0x00 }, /* 00,00C8 */
		{ 0x0110, 0x01 }, /* 01,0110 */
		{ 0x0111, 0x00 }, /* 00,0111 */
		{ 0x0112, 0x01 }, /* 01,0112 */
		{ 0x017D, 0x00 }, /* 00,017D */
		{ 0xFFFF, 0xFF }
	},
	{
		/* VER 03: FC filename: Mitsumi_130501 */
		{ 0x000E, 0x00 }, /* 00,000E */
		{ 0x000F, 0x00 }, /* 00,000F,0dB */
		{ 0x0086, 0x00 }, /* 00,0086,0dB */
		{ 0x0087, 0x00 }, /* 00,0087,0dB */
		{ 0x0088, 0x15 }, /* 15,0088,30dB */
		{ 0x0089, 0x00 }, /* 00,0089 */
		{ 0x008A, 0x40 }, /* 40,008A,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x008B, 0x44 }, /* 44,008B,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x008C, 0x00 }, /* 00,008C,LBF,10Hz,15Hz,0dB,fs/1,invert=0 */
		{ 0x0090, 0x00 }, /* 00,0090,0dB */
		{ 0x0091, 0x00 }, /* 00,0091,0dB */
		{ 0x0092, 0x15 }, /* 15,0092,30dB */
		{ 0x0093, 0x00 }, /* 00,0093 */
		{ 0x0094, 0x40 }, /* 40,0094,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x0095, 0x44 }, /* 44,0095,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x0096, 0x00 }, /* 00,0096,LBF,10Hz,15Hz,0dB,fs/1,invert=0 */
		{ 0x00A0, 0x00 }, /* 00,00A0,0dB */
		{ 0x00A1, 0x00 }, /* 00,00A1 */
		{ 0x00B4, 0x00 }, /* 00,00B4 */
		{ 0x00B5, 0x00 }, /* 00,00B5,0dB */
		{ 0x00B6, 0x00 }, /* 00,00B6,Through,0dB,fs/1,invert=0 */
		{ 0x00BB, 0x00 }, /* 00,00BB */
		{ 0x00BC, 0x00 }, /* 00,00BC,0dB */
		{ 0x00BD, 0x00 }, /* 00,00BD,Through,0dB,fs/1,invert=0 */
		{ 0x00C1, 0x00 }, /* 00,00C1,Through,0dB,fs/1,invert=0 */
		{ 0x00C5, 0x00 }, /* 00,00C5,Through,0dB,fs/1,invert=0 */
		{ 0x00C8, 0x00 }, /* 00,00C8 */
		{ 0x0110, 0x01 }, /* 01,0110 */
		{ 0x0111, 0x00 }, /* 00,0111 */
		{ 0x0112, 0x01 }, /* 01,0112 */
		{ 0x017D, 0x00 }, /* 00,017D */
		{ 0xFFFF, 0xFF }
	},
	{
		/* VER 04: FC filename: Mitsumi_130501 */
		{ 0x000E, 0x00 }, /* 00,000E */
		{ 0x000F, 0x00 }, /* 00,000F,0dB */
		{ 0x0086, 0x00 }, /* 00,0086,0dB */
		{ 0x0087, 0x00 }, /* 00,0087,0dB */
		{ 0x0088, 0x15 }, /* 15,0088,30dB */
		{ 0x0089, 0x00 }, /* 00,0089 */
		{ 0x008A, 0x40 }, /* 40,008A,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x008B, 0x54 }, /* 54,008B,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x008C, 0x00 }, /* 00,008C,LBF,10Hz,15Hz,0dB,fs/1,invert=0 */
		{ 0x0090, 0x00 }, /* 00,0090,0dB */
		{ 0x0091, 0x00 }, /* 00,0091,0dB */
		{ 0x0092, 0x15 }, /* 15,0092,30dB */
		{ 0x0093, 0x00 }, /* 00,0093 */
		{ 0x0094, 0x40 }, /* 40,0094,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x0095, 0x54 }, /* 54,0095,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x0096, 0x00 }, /* 00,0096,LBF,10Hz,15Hz,0dB,fs/1,invert=0 */
		{ 0x00A0, 0x00 }, /* 00,00A0,0dB */
		{ 0x00A1, 0x00 }, /* 00,00A1 */
		{ 0x00B4, 0x00 }, /* 00,00B4 */
		{ 0x00B5, 0x00 }, /* 00,00B5,0dB */
		{ 0x00B6, 0x00 }, /* 00,00B6,Through,0dB,fs/1,invert=0 */
		{ 0x00BB, 0x00 }, /* 00,00BB */
		{ 0x00BC, 0x00 }, /* 00,00BC,0dB */
		{ 0x00BD, 0x00 }, /* 00,00BD,Through,0dB,fs/1,invert=0 */
		{ 0x00C1, 0x00 }, /* 00,00C1,Through,0dB,fs/1,invert=0 */
		{ 0x00C5, 0x00 }, /* 00,00C5,Through,0dB,fs/1,invert=0 */
		{ 0x00C8, 0x00 }, /* 00,00C8 */
		{ 0x0110, 0x01 }, /* 01,0110 */
		{ 0x0111, 0x00 }, /* 00,0111 */
		{ 0x0112, 0x00 }, /* 00,0112 */
		{ 0x017D, 0x01 }, /* 01,017D */
		{ 0xFFFF, 0xFF }
	}
};

/* 16bit */
static const struct STHALFIL CsHalFil[][HALFILTAB] = {
	{
		/* VER 00: FC filename: Mitsumi_130315_Y */
		{ 0x1128, 0x0000 }, /* 0000,1128,Cutoff,invert=0 */
		{ 0x1168, 0x0000 }, /* 0000,1168,Cutoff,invert=0 */
		{ 0x11E0, 0x7FFF }, /* 7FFF,11E0,0dB,invert=0 */
		{ 0x11E1, 0x7FFF }, /* 7FFF,11E1,0dB,invert=0 */
		{ 0x11E2, 0x7FFF }, /* 7FFF,11E2,0dB,invert=0 */
		{ 0x11E3, 0x7FFF }, /* 7FFF,11E3,0dB,invert=0 */
		{ 0x11E4, 0x7FFF }, /* 7FFF,11E4,0dB,invert=0 */
		{ 0x11E5, 0x7FFF }, /* 7FFF,11E5,0dB,invert=0 */
		{ 0x12E0, 0x7FFF }, /* 7FFF,12E0,Through,0dB,fs/1,invert=0 */
		{ 0x12E1, 0x0000 }, /* 0000,12E1,Through,0dB,fs/1,invert=0 */
		{ 0x12E2, 0x0000 }, /* 0000,12E2,Through,0dB,fs/1,invert=0 */
		{ 0x12E3, 0x7FFF }, /* 7FFF,12E3,Through,0dB,fs/1,invert=0 */
		{ 0x12E4, 0x0000 }, /* 0000,12E4,Through,0dB,fs/1,invert=0 */
		{ 0x12E5, 0x0000 }, /* 0000,12E5,Through,0dB,fs/1,invert=0 */
		{ 0x12E6, 0x7FFF }, /* 7FFF,12E6,0dB,invert=0 */
		{ 0x1301, 0x7FFF }, /* 7FFF,1301,0dB,invert=0 */
		{ 0x1302, 0x7FFF }, /* 7FFF,1302,0dB,invert=0 */
		{ 0x1305, 0x7FFF }, /* 7FFF,1305,Through,0dB,fs/1,invert=0 */
		{ 0x1306, 0x0000 }, /* 0000,1306,Through,0dB,fs/1,invert=0 */
		{ 0x1307, 0x0000 }, /* 0000,1307,Through,0dB,fs/1,invert=0 */
		{ 0x1308, 0x0000 }, /* 0000,1308,Cutoff,invert=0 */
		{ 0x1309, 0x5A9D }, /* 5A9D,1309,-3dB,invert=0 */
		{ 0x130A, 0x0000 }, /* 0000,130A,Cutoff,invert=0 */
		{ 0x130B, 0x0000 }, /* 0000,130B,Cutoff,invert=0 */
		{ 0x130C, 0x7FFF }, /* 7FFF,130C,0dB,invert=0 */
		{ 0x130D, 0x43B7 }, /* 43B7,130D,HBF,70Hz,1500Hz,2dB,fs/1,invert=0 */
		{ 0x130E, 0xBD8B }, /* BD8B,130E,HBF,70Hz,1500Hz,2dB,fs/1,invert=0 */
		{ 0x130F, 0x2A93 }, /* 2A93,130F,HBF,70Hz,1500Hz,2dB,fs/1,invert=0 */
		{ 0x1310, 0x0000 }, /* 0000,1310,HBF,70Hz,1500Hz,2dB,fs/1,invert=0 */
		{ 0x1311, 0x0000 }, /* 0000,1311,HBF,70Hz,1500Hz,2dB,fs/1,invert=0 */
		{ 0x1312, 0x7FFF }, /* 7FFF,1312,Through,0dB,fs/1,invert=0 */
		{ 0x1313, 0x0000 }, /* 0000,1313,Through,0dB,fs/1,invert=0 */
		{ 0x1314, 0x0000 }, /* 0000,1314,Through,0dB,fs/1,invert=0 */
		{ 0x1315, 0x0000 }, /* 0000,1315,Through,0dB,fs/1,invert=0 */
		{ 0x1316, 0x0000 }, /* 0000,1316,Through,0dB,fs/1,invert=0 */
		{ 0x1317, 0x7FFF }, /* 7FFF,1317,0dB,invert=0 */
		{ 0x1318, 0x0000 }, /* 0000,1318,Cutoff,invert=0 */
		{ 0x1319, 0x0000 }, /* 0000,1319,Cutoff,invert=0 */
		{ 0x131A, 0x0035 }, /* 0035,131A,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x131B, 0x006A }, /* 006A,131B,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x131C, 0x716F }, /* 716F,131C,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x131D, 0x0035 }, /* 0035,131D,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x131E, 0xCDBC }, /* CDBC,131E,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x131F, 0x013B }, /* 013B,131F,LPF,0.9Hz,26dB,fs/4,invert=0 */
		{ 0x1320, 0x013B }, /* 013B,1320,LPF,0.9Hz,26dB,fs/4,invert=0 */
		{ 0x1321, 0x7FE1 }, /* 7FE1,1321,LPF,0.9Hz,26dB,fs/4,invert=0 */
		{ 0x1322, 0x0000 }, /* 0000,1322,LPF,0.9Hz,26dB,fs/4,invert=0 */
		{ 0x1323, 0x0000 }, /* 0000,1323,LPF,0.9Hz,26dB,fs/4,invert=0 */
		{ 0x1324, 0x5391 }, /* 5391,1324,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1325, 0xACF2 }, /* ACF2,1325,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1326, 0x7F7D }, /* 7F7D,1326,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1327, 0x0000 }, /* 0000,1327,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1328, 0x0000 }, /* 0000,1328,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1329, 0x7FFF }, /* 7FFF,1329,0dB,invert=0 */
		{ 0x132A, 0x7FFF }, /* 7FFF,132A,0dB,invert=0 */
		{ 0x132B, 0x0000 }, /* 0000,132B,Cutoff,invert=0 */
		{ 0x132C, 0x0000 }, /* 0000,132C,Cutoff,invert=0 */
		{ 0x132D, 0x0000 }, /* 0000,132D,Cutoff,invert=0 */
		{ 0x132E, 0x0000 }, /* 0000,132E,Cutoff,invert=0 */
		{ 0x132F, 0x7FFF }, /* 7FFF,132F,Through,0dB,fs/1,invert=0 */
		{ 0x1330, 0x0000 }, /* 0000,1330,Through,0dB,fs/1,invert=0 */
		{ 0x1331, 0x0000 }, /* 0000,1331,Through,0dB,fs/1,invert=0 */
		{ 0x1332, 0x378D }, /* 378D,1332,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1333, 0x9DB1 }, /* 9DB1,1333,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1334, 0x624F }, /* 624F,1334,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1335, 0x30EB }, /* 30EB,1335,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1336, 0xD788 }, /* D788,1336,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1337, 0x0DC7 }, /* 0DC7,1337,LPF,900Hz,0dB,fs/1,invert=0 */
		{ 0x1338, 0x0DC7 }, /* 0DC7,1338,LPF,900Hz,0dB,fs/1,invert=0 */
		{ 0x1339, 0x6471 }, /* 6471,1339,LPF,900Hz,0dB,fs/1,invert=0 */
		{ 0x133A, 0x0000 }, /* 0000,133A,LPF,900Hz,0dB,fs/1,invert=0 */
		{ 0x133B, 0x0000 }, /* 0000,133B,LPF,900Hz,0dB,fs/1,invert=0 */
		{ 0x133C, 0x7FFF }, /* 7FFF,133C,0dB,invert=0 */
		{ 0x133D, 0x0000 }, /* 0000,133D,Cutoff,invert=0 */
		{ 0x133E, 0x0000 }, /* 0000,133E,Cutoff,invert=0 */
		{ 0x133F, 0x8001 }, /* 8001,133F,0dB,invert=1 */
		{ 0x1341, 0x7FFF }, /* 7FFF,1341,0dB,invert=0 */
		{ 0x1342, 0x7FFF }, /* 7FFF,1342,0dB,invert=0 */
		{ 0x1345, 0x7FFF }, /* 7FFF,1345,Through,0dB,fs/1,invert=0 */
		{ 0x1346, 0x0000 }, /* 0000,1346,Through,0dB,fs/1,invert=0 */
		{ 0x1347, 0x0000 }, /* 0000,1347,Through,0dB,fs/1,invert=0 */
		{ 0x1348, 0x0000 }, /* 0000,1348,Cutoff,invert=0 */
		{ 0x1349, 0x5A9D }, /* 5A9D,1349,-3dB,invert=0 */
		{ 0x134A, 0x0000 }, /* 0000,134A,Cutoff,invert=0 */
		{ 0x134B, 0x0000 }, /* 0000,134B,Cutoff,invert=0 */
		{ 0x134C, 0x7FFF }, /* 7FFF,134C,0dB,invert=0 */
		{ 0x134D, 0x43B7 }, /* 43B7,134D,HBF,70Hz,1500Hz,2dB,fs/1,invert=0 */
		{ 0x134E, 0xBD8B }, /* BD8B,134E,HBF,70Hz,1500Hz,2dB,fs/1,invert=0 */
		{ 0x134F, 0x2A93 }, /* 2A93,134F,HBF,70Hz,1500Hz,2dB,fs/1,invert=0 */
		{ 0x1350, 0x0000 }, /* 0000,1350,HBF,70Hz,1500Hz,2dB,fs/1,invert=0 */
		{ 0x1351, 0x0000 }, /* 0000,1351,HBF,70Hz,1500Hz,2dB,fs/1,invert=0 */
		{ 0x1352, 0x7FFF }, /* 7FFF,1352,Through,0dB,fs/1,invert=0 */
		{ 0x1353, 0x0000 }, /* 0000,1353,Through,0dB,fs/1,invert=0 */
		{ 0x1354, 0x0000 }, /* 0000,1354,Through,0dB,fs/1,invert=0 */
		{ 0x1355, 0x0000 }, /* 0000,1355,Through,0dB,fs/1,invert=0 */
		{ 0x1356, 0x0000 }, /* 0000,1356,Through,0dB,fs/1,invert=0 */
		{ 0x1357, 0x7FFF }, /* 7FFF,1357,0dB,invert=0 */
		{ 0x1358, 0x0000 }, /* 0000,1358,Cutoff,invert=0 */
		{ 0x1359, 0x0000 }, /* 0000,1359,Cutoff,invert=0 */
		{ 0x135A, 0x0035 }, /* 0035,135A,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x135B, 0x006A }, /* 006A,135B,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x135C, 0x716F }, /* 716F,135C,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x135D, 0x0035 }, /* 0035,135D,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x135E, 0xCDBC }, /* CDBC,135E,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x135F, 0x013B }, /* 013B,135F,LPF,0.9Hz,26dB,fs/4,invert=0 */
		{ 0x1360, 0x013B }, /* 013B,1360,LPF,0.9Hz,26dB,fs/4,invert=0 */
		{ 0x1361, 0x7FE1 }, /* 7FE1,1361,LPF,0.9Hz,26dB,fs/4,invert=0 */
		{ 0x1362, 0x0000 }, /* 0000,1362,LPF,0.9Hz,26dB,fs/4,invert=0 */
		{ 0x1363, 0x0000 }, /* 0000,1363,LPF,0.9Hz,26dB,fs/4,invert=0 */
		{ 0x1364, 0x5391 }, /* 5391,1364,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1365, 0xACF2 }, /* ACF2,1365,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1366, 0x7F7D }, /* 7F7D,1366,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1367, 0x0000 }, /* 0000,1367,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1368, 0x0000 }, /* 0000,1368,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1369, 0x7FFF }, /* 7FFF,1369,0dB,invert=0 */
		{ 0x136A, 0x7FFF }, /* 7FFF,136A,0dB,invert=0 */
		{ 0x136B, 0x0000 }, /* 0000,136B,Cutoff,invert=0 */
		{ 0x136C, 0x0000 }, /* 0000,136C,Cutoff,invert=0 */
		{ 0x136D, 0x0000 }, /* 0000,136D,Cutoff,invert=0 */
		{ 0x136E, 0x0000 }, /* 0000,136E,Cutoff,invert=0 */
		{ 0x136F, 0x7FFF }, /* 7FFF,136F,Through,0dB,fs/1,invert=0 */
		{ 0x1370, 0x0000 }, /* 0000,1370,Through,0dB,fs/1,invert=0 */
		{ 0x1371, 0x0000 }, /* 0000,1371,Through,0dB,fs/1,invert=0 */
		{ 0x1372, 0x378D }, /* 378D,1372,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1373, 0x9DB1 }, /* 9DB1,1373,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1374, 0x624F }, /* 624F,1374,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1375, 0x30EB }, /* 30EB,1375,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1376, 0xD788 }, /* D788,1376,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1377, 0x0DC7 }, /* 0DC7,1377,LPF,900Hz,0dB,fs/1,invert=0 */
		{ 0x1378, 0x0DC7 }, /* 0DC7,1378,LPF,900Hz,0dB,fs/1,invert=0 */
		{ 0x1379, 0x6471 }, /* 6471,1379,LPF,900Hz,0dB,fs/1,invert=0 */
		{ 0x137A, 0x0000 }, /* 0000,137A,LPF,900Hz,0dB,fs/1,invert=0 */
		{ 0x137B, 0x0000 }, /* 0000,137B,LPF,900Hz,0dB,fs/1,invert=0 */
		{ 0x137C, 0x7FFF }, /* 7FFF,137C,0dB,invert=0 */
		{ 0x137D, 0x0000 }, /* 0000,137D,Cutoff,invert=0 */
		{ 0x137E, 0x0000 }, /* 0000,137E,Cutoff,invert=0 */
		{ 0x137F, 0x7FFF }, /* 7FFF,137F,0dB,invert=0 */
		{ 0xFFFF, 0xFFFF }
	},
	{
		/* VER 01: FC filename: Mitsumi_130326_4 */
		{ 0x1128, 0x0000 }, /* 0000,1128,Cutoff,invert=0 */
		{ 0x1168, 0x0000 }, /* 0000,1168,Cutoff,invert=0 */
		{ 0x11E0, 0x7FFF }, /* 7FFF,11E0,0dB,invert=0 */
		{ 0x11E1, 0x7FFF }, /* 7FFF,11E1,0dB,invert=0 */
		{ 0x11E2, 0x7FFF }, /* 7FFF,11E2,0dB,invert=0 */
		{ 0x11E3, 0x7FFF }, /* 7FFF,11E3,0dB,invert=0 */
		{ 0x11E4, 0x7FFF }, /* 7FFF,11E4,0dB,invert=0 */
		{ 0x11E5, 0x7FFF }, /* 7FFF,11E5,0dB,invert=0 */
		{ 0x12E0, 0x7FFF }, /* 7FFF,12E0,Through,0dB,fs/1,invert=0 */
		{ 0x12E1, 0x0000 }, /* 0000,12E1,Through,0dB,fs/1,invert=0 */
		{ 0x12E2, 0x0000 }, /* 0000,12E2,Through,0dB,fs/1,invert=0 */
		{ 0x12E3, 0x7FFF }, /* 7FFF,12E3,Through,0dB,fs/1,invert=0 */
		{ 0x12E4, 0x0000 }, /* 0000,12E4,Through,0dB,fs/1,invert=0 */
		{ 0x12E5, 0x0000 }, /* 0000,12E5,Through,0dB,fs/1,invert=0 */
		{ 0x12E6, 0x7FFF }, /* 7FFF,12E6,0dB,invert=0 */
		{ 0x1301, 0x7FFF }, /* 7FFF,1301,0dB,invert=0 */
		{ 0x1302, 0x7FFF }, /* 7FFF,1302,0dB,invert=0 */
		{ 0x1305, 0x7FFF }, /* 7FFF,1305,Through,0dB,fs/1,invert=0 */
		{ 0x1306, 0x0000 }, /* 0000,1306,Through,0dB,fs/1,invert=0 */
		{ 0x1307, 0x0000 }, /* 0000,1307,Through,0dB,fs/1,invert=0 */
		{ 0x1308, 0x0000 }, /* 0000,1308,Cutoff,invert=0 */
		{ 0x1309, 0x5A9D }, /* 5A9D,1309,-3dB,invert=0 */
		{ 0x130A, 0x0000 }, /* 0000,130A,Cutoff,invert=0 */
		{ 0x130B, 0x0000 }, /* 0000,130B,Cutoff,invert=0 */
		{ 0x130C, 0x7FFF }, /* 7FFF,130C,0dB,invert=0 */
		{ 0x130D, 0x47AD }, /* 47AD,130D,HBF,65Hz,1500Hz,2.5dB,fs/1,invert=0 */
		{ 0x130E, 0xB98F }, /* B98F,130E,HBF,65Hz,1500Hz,2.5dB,fs/1,invert=0 */
		{ 0x130F, 0x2A93 }, /* 2A93,130F,HBF,65Hz,1500Hz,2.5dB,fs/1,invert=0 */
		{ 0x1310, 0x0000 }, /* 0000,1310,HBF,65Hz,1500Hz,2.5dB,fs/1,invert=0 */
		{ 0x1311, 0x0000 }, /* 0000,1311,HBF,65Hz,1500Hz,2.5dB,fs/1,invert=0 */
		{ 0x1312, 0x7E5F }, /* 7E5F,1312,HBF,300Hz,400Hz,0dB,fs/1,invert=0 */
		{ 0x1313, 0x8B66 }, /* 8B66,1313,HBF,300Hz,400Hz,0dB,fs/1,invert=0 */
		{ 0x1314, 0x72F9 }, /* 72F9,1314,HBF,300Hz,400Hz,0dB,fs/1,invert=0 */
		{ 0x1315, 0x0000 }, /* 0000,1315,HBF,300Hz,400Hz,0dB,fs/1,invert=0 */
		{ 0x1316, 0x0000 }, /* 0000,1316,HBF,300Hz,400Hz,0dB,fs/1,invert=0 */
		{ 0x1317, 0x7FFF }, /* 7FFF,1317,0dB,invert=0 */
		{ 0x1318, 0x0000 }, /* 0000,1318,Cutoff,invert=0 */
		{ 0x1319, 0x0000 }, /* 0000,1319,Cutoff,invert=0 */
		{ 0x131A, 0x0035 }, /* 0035,131A,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x131B, 0x006A }, /* 006A,131B,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x131C, 0x716F }, /* 716F,131C,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x131D, 0x0035 }, /* 0035,131D,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x131E, 0xCDBC }, /* CDBC,131E,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x131F, 0x0169 }, /* 0169,131F,LPF,0.65Hz,30dB,fs/4,invert=0 */
		{ 0x1320, 0x0169 }, /* 0169,1320,LPF,0.65Hz,30dB,fs/4,invert=0 */
		{ 0x1321, 0x7FE9 }, /* 7FE9,1321,LPF,0.65Hz,30dB,fs/4,invert=0 */
		{ 0x1322, 0x0000 }, /* 0000,1322,LPF,0.65Hz,30dB,fs/4,invert=0 */
		{ 0x1323, 0x0000 }, /* 0000,1323,LPF,0.65Hz,30dB,fs/4,invert=0 */
		{ 0x1324, 0x5391 }, /* 5391,1324,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1325, 0xACF2 }, /* ACF2,1325,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1326, 0x7F7D }, /* 7F7D,1326,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1327, 0x0000 }, /* 0000,1327,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1328, 0x0000 }, /* 0000,1328,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1329, 0x7FFF }, /* 7FFF,1329,0dB,invert=0 */
		{ 0x132A, 0x7FFF }, /* 7FFF,132A,0dB,invert=0 */
		{ 0x132B, 0x0000 }, /* 0000,132B,Cutoff,invert=0 */
		{ 0x132C, 0x0000 }, /* 0000,132C,Cutoff,invert=0 */
		{ 0x132D, 0x0000 }, /* 0000,132D,Cutoff,invert=0 */
		{ 0x132E, 0x0000 }, /* 0000,132E,Cutoff,invert=0 */
		{ 0x132F, 0x7FFF }, /* 7FFF,132F,Through,0dB,fs/1,invert=0 */
		{ 0x1330, 0x0000 }, /* 0000,1330,Through,0dB,fs/1,invert=0 */
		{ 0x1331, 0x0000 }, /* 0000,1331,Through,0dB,fs/1,invert=0 */
		{ 0x1332, 0x378D }, /* 378D,1332,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1333, 0x9DB1 }, /* 9DB1,1333,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1334, 0x624F }, /* 624F,1334,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1335, 0x30EB }, /* 30EB,1335,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1336, 0xD788 }, /* D788,1336,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1337, 0x0D17 }, /* 0D17,1337,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x1338, 0x0D17 }, /* 0D17,1338,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x1339, 0x65D1 }, /* 65D1,1339,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x133A, 0x0000 }, /* 0000,133A,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x133B, 0x0000 }, /* 0000,133B,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x133C, 0x7FFF }, /* 7FFF,133C,0dB,invert=0 */
		{ 0x133D, 0x0000 }, /* 0000,133D,Cutoff,invert=0 */
		{ 0x133E, 0x0000 }, /* 0000,133E,Cutoff,invert=0 */
		{ 0x133F, 0x8001 }, /* 8001,133F,0dB,invert=1 */
		{ 0x1341, 0x7FFF }, /* 7FFF,1341,0dB,invert=0 */
		{ 0x1342, 0x7FFF }, /* 7FFF,1342,0dB,invert=0 */
		{ 0x1345, 0x7FFF }, /* 7FFF,1345,Through,0dB,fs/1,invert=0 */
		{ 0x1346, 0x0000 }, /* 0000,1346,Through,0dB,fs/1,invert=0 */
		{ 0x1347, 0x0000 }, /* 0000,1347,Through,0dB,fs/1,invert=0 */
		{ 0x1348, 0x0000 }, /* 0000,1348,Cutoff,invert=0 */
		{ 0x1349, 0x5A9D }, /* 5A9D,1349,-3dB,invert=0 */
		{ 0x134A, 0x0000 }, /* 0000,134A,Cutoff,invert=0 */
		{ 0x134B, 0x0000 }, /* 0000,134B,Cutoff,invert=0 */
		{ 0x134C, 0x7FFF }, /* 7FFF,134C,0dB,invert=0 */
		{ 0x134D, 0x47AD }, /* 47AD,134D,HBF,65Hz,1500Hz,2.5dB,fs/1,invert=0 */
		{ 0x134E, 0xB98F }, /* B98F,134E,HBF,65Hz,1500Hz,2.5dB,fs/1,invert=0 */
		{ 0x134F, 0x2A93 }, /* 2A93,134F,HBF,65Hz,1500Hz,2.5dB,fs/1,invert=0 */
		{ 0x1350, 0x0000 }, /* 0000,1350,HBF,65Hz,1500Hz,2.5dB,fs/1,invert=0 */
		{ 0x1351, 0x0000 }, /* 0000,1351,HBF,65Hz,1500Hz,2.5dB,fs/1,invert=0 */
		{ 0x1352, 0x7E5F }, /* 7E5F,1352,HBF,300Hz,400Hz,0dB,fs/1,invert=0 */
		{ 0x1353, 0x8B66 }, /* 8B66,1353,HBF,300Hz,400Hz,0dB,fs/1,invert=0 */
		{ 0x1354, 0x72F9 }, /* 72F9,1354,HBF,300Hz,400Hz,0dB,fs/1,invert=0 */
		{ 0x1355, 0x0000 }, /* 0000,1355,HBF,300Hz,400Hz,0dB,fs/1,invert=0 */
		{ 0x1356, 0x0000 }, /* 0000,1356,HBF,300Hz,400Hz,0dB,fs/1,invert=0 */
		{ 0x1357, 0x7FFF }, /* 7FFF,1357,0dB,invert=0 */
		{ 0x1358, 0x0000 }, /* 0000,1358,Cutoff,invert=0 */
		{ 0x1359, 0x0000 }, /* 0000,1359,Cutoff,invert=0 */
		{ 0x135A, 0x0035 }, /* 0035,135A,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x135B, 0x006A }, /* 006A,135B,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x135C, 0x716F }, /* 716F,135C,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x135D, 0x0035 }, /* 0035,135D,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x135E, 0xCDBC }, /* CDBC,135E,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x135F, 0x0169 }, /* 0169,135F,LPF,0.65Hz,30dB,fs/4,invert=0 */
		{ 0x1360, 0x0169 }, /* 0169,1360,LPF,0.65Hz,30dB,fs/4,invert=0 */
		{ 0x1361, 0x7FE9 }, /* 7FE9,1361,LPF,0.65Hz,30dB,fs/4,invert=0 */
		{ 0x1362, 0x0000 }, /* 0000,1362,LPF,0.65Hz,30dB,fs/4,invert=0 */
		{ 0x1363, 0x0000 }, /* 0000,1363,LPF,0.65Hz,30dB,fs/4,invert=0 */
		{ 0x1364, 0x5391 }, /* 5391,1364,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1365, 0xACF2 }, /* ACF2,1365,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1366, 0x7F7D }, /* 7F7D,1366,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1367, 0x0000 }, /* 0000,1367,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1368, 0x0000 }, /* 0000,1368,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1369, 0x7FFF }, /* 7FFF,1369,0dB,invert=0 */
		{ 0x136A, 0x7FFF }, /* 7FFF,136A,0dB,invert=0 */
		{ 0x136B, 0x0000 }, /* 0000,136B,Cutoff,invert=0 */
		{ 0x136C, 0x0000 }, /* 0000,136C,Cutoff,invert=0 */
		{ 0x136D, 0x0000 }, /* 0000,136D,Cutoff,invert=0 */
		{ 0x136E, 0x0000 }, /* 0000,136E,Cutoff,invert=0 */
		{ 0x136F, 0x7FFF }, /* 7FFF,136F,Through,0dB,fs/1,invert=0 */
		{ 0x1370, 0x0000 }, /* 0000,1370,Through,0dB,fs/1,invert=0 */
		{ 0x1371, 0x0000 }, /* 0000,1371,Through,0dB,fs/1,invert=0 */
		{ 0x1372, 0x378D }, /* 378D,1372,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1373, 0x9DB1 }, /* 9DB1,1373,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1374, 0x624F }, /* 624F,1374,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1375, 0x30EB }, /* 30EB,1375,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1376, 0xD788 }, /* D788,1376,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1377, 0x0D17 }, /* 0D17,1377,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x1378, 0x0D17 }, /* 0D17,1378,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x1379, 0x65D1 }, /* 65D1,1379,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x137A, 0x0000 }, /* 0000,137A,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x137B, 0x0000 }, /* 0000,137B,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x137C, 0x7FFF }, /* 7FFF,137C,0dB,invert=0 */
		{ 0x137D, 0x0000 }, /* 0000,137D,Cutoff,invert=0 */
		{ 0x137E, 0x0000 }, /* 0000,137E,Cutoff,invert=0 */
		{ 0x137F, 0x7FFF }, /* 7FFF,137F,0dB,invert=0 */
		{ 0xFFFF, 0xFFFF }
	},
	{
		/* VER 02: FC filename: Mitsumi_130326_4_X_RVS */
		{ 0x1128, 0x0000 }, /* 0000,1128,Cutoff,invert=0 */
		{ 0x1168, 0x0000 }, /* 0000,1168,Cutoff,invert=0 */
		{ 0x11E0, 0x7FFF }, /* 7FFF,11E0,0dB,invert=0 */
		{ 0x11E1, 0x7FFF }, /* 7FFF,11E1,0dB,invert=0 */
		{ 0x11E2, 0x7FFF }, /* 7FFF,11E2,0dB,invert=0 */
		{ 0x11E3, 0x7FFF }, /* 7FFF,11E3,0dB,invert=0 */
		{ 0x11E4, 0x7FFF }, /* 7FFF,11E4,0dB,invert=0 */
		{ 0x11E5, 0x7FFF }, /* 7FFF,11E5,0dB,invert=0 */
		{ 0x12E0, 0x7FFF }, /* 7FFF,12E0,Through,0dB,fs/1,invert=0 */
		{ 0x12E1, 0x0000 }, /* 0000,12E1,Through,0dB,fs/1,invert=0 */
		{ 0x12E2, 0x0000 }, /* 0000,12E2,Through,0dB,fs/1,invert=0 */
		{ 0x12E3, 0x7FFF }, /* 7FFF,12E3,Through,0dB,fs/1,invert=0 */
		{ 0x12E4, 0x0000 }, /* 0000,12E4,Through,0dB,fs/1,invert=0 */
		{ 0x12E5, 0x0000 }, /* 0000,12E5,Through,0dB,fs/1,invert=0 */
		{ 0x12E6, 0x7FFF }, /* 7FFF,12E6,0dB,invert=0 */
		{ 0x1301, 0x7FFF }, /* 7FFF,1301,0dB,invert=0 */
		{ 0x1302, 0x7FFF }, /* 7FFF,1302,0dB,invert=0 */
		{ 0x1305, 0x7FFF }, /* 7FFF,1305,Through,0dB,fs/1,invert=0 */
		{ 0x1306, 0x0000 }, /* 0000,1306,Through,0dB,fs/1,invert=0 */
		{ 0x1307, 0x0000 }, /* 0000,1307,Through,0dB,fs/1,invert=0 */
		{ 0x1308, 0x0000 }, /* 0000,1308,Cutoff,invert=0 */
		{ 0x1309, 0x5A9D }, /* 5A9D,1309,-3dB,invert=0 */
		{ 0x130A, 0x0000 }, /* 0000,130A,Cutoff,invert=0 */
		{ 0x130B, 0x0000 }, /* 0000,130B,Cutoff,invert=0 */
		{ 0x130C, 0x7FFF }, /* 7FFF,130C,0dB,invert=0 */
		{ 0x130D, 0x47AD }, /* 47AD,130D,HBF,65Hz,1500Hz,2.5dB,fs/1,invert=0 */
		{ 0x130E, 0xB98F }, /* B98F,130E,HBF,65Hz,1500Hz,2.5dB,fs/1,invert=0 */
		{ 0x130F, 0x2A93 }, /* 2A93,130F,HBF,65Hz,1500Hz,2.5dB,fs/1,invert=0 */
		{ 0x1310, 0x0000 }, /* 0000,1310,HBF,65Hz,1500Hz,2.5dB,fs/1,invert=0 */
		{ 0x1311, 0x0000 }, /* 0000,1311,HBF,65Hz,1500Hz,2.5dB,fs/1,invert=0 */
		{ 0x1312, 0x7E5F }, /* 7E5F,1312,HBF,300Hz,400Hz,0dB,fs/1,invert=0 */
		{ 0x1313, 0x8B66 }, /* 8B66,1313,HBF,300Hz,400Hz,0dB,fs/1,invert=0 */
		{ 0x1314, 0x72F9 }, /* 72F9,1314,HBF,300Hz,400Hz,0dB,fs/1,invert=0 */
		{ 0x1315, 0x0000 }, /* 0000,1315,HBF,300Hz,400Hz,0dB,fs/1,invert=0 */
		{ 0x1316, 0x0000 }, /* 0000,1316,HBF,300Hz,400Hz,0dB,fs/1,invert=0 */
		{ 0x1317, 0x7FFF }, /* 7FFF,1317,0dB,invert=0 */
		{ 0x1318, 0x0000 }, /* 0000,1318,Cutoff,invert=0 */
		{ 0x1319, 0x0000 }, /* 0000,1319,Cutoff,invert=0 */
		{ 0x131A, 0x0035 }, /* 0035,131A,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x131B, 0x006A }, /* 006A,131B,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x131C, 0x716F }, /* 716F,131C,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x131D, 0x0035 }, /* 0035,131D,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x131E, 0xCDBC }, /* CDBC,131E,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x131F, 0x0169 }, /* 0169,131F,LPF,0.65Hz,30dB,fs/4,invert=0 */
		{ 0x1320, 0x0169 }, /* 0169,1320,LPF,0.65Hz,30dB,fs/4,invert=0 */
		{ 0x1321, 0x7FE9 }, /* 7FE9,1321,LPF,0.65Hz,30dB,fs/4,invert=0 */
		{ 0x1322, 0x0000 }, /* 0000,1322,LPF,0.65Hz,30dB,fs/4,invert=0 */
		{ 0x1323, 0x0000 }, /* 0000,1323,LPF,0.65Hz,30dB,fs/4,invert=0 */
		{ 0x1324, 0x5391 }, /* 5391,1324,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1325, 0xACF2 }, /* ACF2,1325,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1326, 0x7F7D }, /* 7F7D,1326,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1327, 0x0000 }, /* 0000,1327,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1328, 0x0000 }, /* 0000,1328,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1329, 0x7FFF }, /* 7FFF,1329,0dB,invert=0 */
		{ 0x132A, 0x7FFF }, /* 7FFF,132A,0dB,invert=0 */
		{ 0x132B, 0x0000 }, /* 0000,132B,Cutoff,invert=0 */
		{ 0x132C, 0x0000 }, /* 0000,132C,Cutoff,invert=0 */
		{ 0x132D, 0x0000 }, /* 0000,132D,Cutoff,invert=0 */
		{ 0x132E, 0x0000 }, /* 0000,132E,Cutoff,invert=0 */
		{ 0x132F, 0x7FFF }, /* 7FFF,132F,Through,0dB,fs/1,invert=0 */
		{ 0x1330, 0x0000 }, /* 0000,1330,Through,0dB,fs/1,invert=0 */
		{ 0x1331, 0x0000 }, /* 0000,1331,Through,0dB,fs/1,invert=0 */
		{ 0x1332, 0x378D }, /* 378D,1332,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1333, 0x9DB1 }, /* 9DB1,1333,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1334, 0x624F }, /* 624F,1334,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1335, 0x30EB }, /* 30EB,1335,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1336, 0xD788 }, /* D788,1336,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1337, 0x0D17 }, /* 0D17,1337,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x1338, 0x0D17 }, /* 0D17,1338,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x1339, 0x65D1 }, /* 65D1,1339,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x133A, 0x0000 }, /* 0000,133A,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x133B, 0x0000 }, /* 0000,133B,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x133C, 0x7FFF }, /* 7FFF,133C,0dB,invert=0 */
		{ 0x133D, 0x0000 }, /* 0000,133D,Cutoff,invert=0 */
		{ 0x133E, 0x0000 }, /* 0000,133E,Cutoff,invert=0 */
		{ 0x133F, 0x7FFF }, /* 7FFF,133F,0dB,invert=1 */
		{ 0x1341, 0x7FFF }, /* 7FFF,1341,0dB,invert=0 */
		{ 0x1342, 0x7FFF }, /* 7FFF,1342,0dB,invert=0 */
		{ 0x1345, 0x7FFF }, /* 7FFF,1345,Through,0dB,fs/1,invert=0 */
		{ 0x1346, 0x0000 }, /* 0000,1346,Through,0dB,fs/1,invert=0 */
		{ 0x1347, 0x0000 }, /* 0000,1347,Through,0dB,fs/1,invert=0 */
		{ 0x1348, 0x0000 }, /* 0000,1348,Cutoff,invert=0 */
		{ 0x1349, 0x5A9D }, /* 5A9D,1349,-3dB,invert=0 */
		{ 0x134A, 0x0000 }, /* 0000,134A,Cutoff,invert=0 */
		{ 0x134B, 0x0000 }, /* 0000,134B,Cutoff,invert=0 */
		{ 0x134C, 0x7FFF }, /* 7FFF,134C,0dB,invert=0 */
		{ 0x134D, 0x47AD }, /* 47AD,134D,HBF,65Hz,1500Hz,2.5dB,fs/1,invert=0 */
		{ 0x134E, 0xB98F }, /* B98F,134E,HBF,65Hz,1500Hz,2.5dB,fs/1,invert=0 */
		{ 0x134F, 0x2A93 }, /* 2A93,134F,HBF,65Hz,1500Hz,2.5dB,fs/1,invert=0 */
		{ 0x1350, 0x0000 }, /* 0000,1350,HBF,65Hz,1500Hz,2.5dB,fs/1,invert=0 */
		{ 0x1351, 0x0000 }, /* 0000,1351,HBF,65Hz,1500Hz,2.5dB,fs/1,invert=0 */
		{ 0x1352, 0x7E5F }, /* 7E5F,1352,HBF,300Hz,400Hz,0dB,fs/1,invert=0 */
		{ 0x1353, 0x8B66 }, /* 8B66,1353,HBF,300Hz,400Hz,0dB,fs/1,invert=0 */
		{ 0x1354, 0x72F9 }, /* 72F9,1354,HBF,300Hz,400Hz,0dB,fs/1,invert=0 */
		{ 0x1355, 0x0000 }, /* 0000,1355,HBF,300Hz,400Hz,0dB,fs/1,invert=0 */
		{ 0x1356, 0x0000 }, /* 0000,1356,HBF,300Hz,400Hz,0dB,fs/1,invert=0 */
		{ 0x1357, 0x7FFF }, /* 7FFF,1357,0dB,invert=0 */
		{ 0x1358, 0x0000 }, /* 0000,1358,Cutoff,invert=0 */
		{ 0x1359, 0x0000 }, /* 0000,1359,Cutoff,invert=0 */
		{ 0x135A, 0x0035 }, /* 0035,135A,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x135B, 0x006A }, /* 006A,135B,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x135C, 0x716F }, /* 716F,135C,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x135D, 0x0035 }, /* 0035,135D,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x135E, 0xCDBC }, /* CDBC,135E,LPF,450Hz,0dB,0,fs/1,invert=0 */
		{ 0x135F, 0x0169 }, /* 0169,135F,LPF,0.65Hz,30dB,fs/4,invert=0 */
		{ 0x1360, 0x0169 }, /* 0169,1360,LPF,0.65Hz,30dB,fs/4,invert=0 */
		{ 0x1361, 0x7FE9 }, /* 7FE9,1361,LPF,0.65Hz,30dB,fs/4,invert=0 */
		{ 0x1362, 0x0000 }, /* 0000,1362,LPF,0.65Hz,30dB,fs/4,invert=0 */
		{ 0x1363, 0x0000 }, /* 0000,1363,LPF,0.65Hz,30dB,fs/4,invert=0 */
		{ 0x1364, 0x5391 }, /* 5391,1364,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1365, 0xACF2 }, /* ACF2,1365,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1366, 0x7F7D }, /* 7F7D,1366,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1367, 0x0000 }, /* 0000,1367,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1368, 0x0000 }, /* 0000,1368,LBF,15Hz,23Hz,0dB,fs/1,invert=0 */
		{ 0x1369, 0x7FFF }, /* 7FFF,1369,0dB,invert=0 */
		{ 0x136A, 0x7FFF }, /* 7FFF,136A,0dB,invert=0 */
		{ 0x136B, 0x0000 }, /* 0000,136B,Cutoff,invert=0 */
		{ 0x136C, 0x0000 }, /* 0000,136C,Cutoff,invert=0 */
		{ 0x136D, 0x0000 }, /* 0000,136D,Cutoff,invert=0 */
		{ 0x136E, 0x0000 }, /* 0000,136E,Cutoff,invert=0 */
		{ 0x136F, 0x7FFF }, /* 7FFF,136F,Through,0dB,fs/1,invert=0 */
		{ 0x1370, 0x0000 }, /* 0000,1370,Through,0dB,fs/1,invert=0 */
		{ 0x1371, 0x0000 }, /* 0000,1371,Through,0dB,fs/1,invert=0 */
		{ 0x1372, 0x378D }, /* 378D,1372,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1373, 0x9DB1 }, /* 9DB1,1373,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1374, 0x624F }, /* 624F,1374,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1375, 0x30EB }, /* 30EB,1375,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1376, 0xD788 }, /* D788,1376,PKF,1300Hz,-11dB,3,fs/1,invert=0 */
		{ 0x1377, 0x0D17 }, /* 0D17,1377,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x1378, 0x0D17 }, /* 0D17,1378,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x1379, 0x65D1 }, /* 65D1,1379,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x137A, 0x0000 }, /* 0000,137A,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x137B, 0x0000 }, /* 0000,137B,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x137C, 0x7FFF }, /* 7FFF,137C,0dB,invert=0 */
		{ 0x137D, 0x0000 }, /* 0000,137D,Cutoff,invert=0 */
		{ 0x137E, 0x0000 }, /* 0000,137E,Cutoff,invert=0 */
		{ 0x137F, 0x7FFF }, /* 7FFF,137F,0dB,invert=0 */
		{ 0xFFFF, 0xFFFF }
	},
	{
		/* VER 03: FC filename: Mitsumi_130501 */
		{ 0x1128, 0x0000 }, /* 0000,1128,Cutoff,invert=0 */
		{ 0x1168, 0x0000 }, /* 0000,1168,Cutoff,invert=0 */
		{ 0x11E0, 0x7FFF }, /* 7FFF,11E0,0dB,invert=0 */
		{ 0x11E1, 0x7FFF }, /* 7FFF,11E1,0dB,invert=0 */
		{ 0x11E2, 0x7FFF }, /* 7FFF,11E2,0dB,invert=0 */
		{ 0x11E3, 0x7FFF }, /* 7FFF,11E3,0dB,invert=0 */
		{ 0x11E4, 0x7FFF }, /* 7FFF,11E4,0dB,invert=0 */
		{ 0x11E5, 0x7FFF }, /* 7FFF,11E5,0dB,invert=0 */
		{ 0x12E0, 0x7FFF }, /* 7FFF,12E0,Through,0dB,fs/1,invert=0 */
		{ 0x12E1, 0x0000 }, /* 0000,12E1,Through,0dB,fs/1,invert=0 */
		{ 0x12E2, 0x0000 }, /* 0000,12E2,Through,0dB,fs/1,invert=0 */
		{ 0x12E3, 0x7FFF }, /* 7FFF,12E3,Through,0dB,fs/1,invert=0 */
		{ 0x12E4, 0x0000 }, /* 0000,12E4,Through,0dB,fs/1,invert=0 */
		{ 0x12E5, 0x0000 }, /* 0000,12E5,Through,0dB,fs/1,invert=0 */
		{ 0x12E6, 0x7FFF }, /* 7FFF,12E6,0dB,invert=0 */
		{ 0x1301, 0x7FFF }, /* 7FFF,1301,0dB,invert=0 */
		{ 0x1302, 0x7FFF }, /* 7FFF,1302,0dB,invert=0 */
		{ 0x1305, 0x7FFF }, /* 7FFF,1305,Through,0dB,fs/1,invert=0 */
		{ 0x1306, 0x0000 }, /* 0000,1306,Through,0dB,fs/1,invert=0 */
		{ 0x1307, 0x0000 }, /* 0000,1307,Through,0dB,fs/1,invert=0 */
		{ 0x1308, 0x0000 }, /* 0000,1308,Cutoff,invert=0 */
		{ 0x1309, 0x5A9D }, /* 5A9D,1309,-3dB,invert=0 */
		{ 0x130A, 0x0000 }, /* 0000,130A,Cutoff,invert=0 */
		{ 0x130B, 0x0000 }, /* 0000,130B,Cutoff,invert=0 */
		{ 0x130C, 0x7FFF }, /* 7FFF,130C,0dB,invert=0 */
		{ 0x130D, 0x4A41 }, /* 4A41,130D,HBF,60Hz,700Hz,2dB,fs/1,invert=0 */
		{ 0x130E, 0xB6EF }, /* B6EF,130E,HBF,60Hz,700Hz,2dB,fs/1,invert=0 */
		{ 0x130F, 0x3505 }, /* 3505,130F,HBF,60Hz,700Hz,2dB,fs/1,invert=0 */
		{ 0x1310, 0x0000 }, /* 0000,1310,HBF,60Hz,700Hz,2dB,fs/1,invert=0 */
		{ 0x1311, 0x0000 }, /* 0000,1311,HBF,60Hz,700Hz,2dB,fs/1,invert=0 */
		{ 0x1312, 0x7FFF }, /* 7FFF,1312,Through,0dB,fs/1,invert=0 */
		{ 0x1313, 0x0000 }, /* 0000,1313,Through,0dB,fs/1,invert=0 */
		{ 0x1314, 0x0000 }, /* 0000,1314,Through,0dB,fs/1,invert=0 */
		{ 0x1315, 0x0000 }, /* 0000,1315,Through,0dB,fs/1,invert=0 */
		{ 0x1316, 0x0000 }, /* 0000,1316,Through,0dB,fs/1,invert=0 */
		{ 0x1317, 0x7FFF }, /* 7FFF,1317,0dB,invert=0 */
		{ 0x1318, 0x0000 }, /* 0000,1318,Cutoff,invert=0 */
		{ 0x1319, 0x0000 }, /* 0000,1319,Cutoff,invert=0 */
		{ 0x131A, 0x002B }, /* 002B,131A,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x131B, 0x0055 }, /* 0055,131B,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x131C, 0x72F9 }, /* 72F9,131C,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x131D, 0x002B }, /* 002B,131D,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x131E, 0xCC5D }, /* CC5D,131E,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x131F, 0x020D }, /* 020D,131F,LPF,1.5Hz,26dB,fs/4,invert=0 */
		{ 0x1320, 0x020D }, /* 020D,1320,LPF,1.5Hz,26dB,fs/4,invert=0 */
		{ 0x1321, 0x7FCB }, /* 7FCB,1321,LPF,1.5Hz,26dB,fs/4,invert=0 */
		{ 0x1322, 0x0000 }, /* 0000,1322,LPF,1.5Hz,26dB,fs/4,invert=0 */
		{ 0x1323, 0x0000 }, /* 0000,1323,LPF,1.5Hz,26dB,fs/4,invert=0 */
		{ 0x1324, 0x334D }, /* 334D,1324,LBF,10Hz,25Hz,0dB,fs/1,invert=0 */
		{ 0x1325, 0xCD0A }, /* CD0A,1325,LBF,10Hz,25Hz,0dB,fs/1,invert=0 */
		{ 0x1326, 0x7FA9 }, /* 7FA9,1326,LBF,10Hz,25Hz,0dB,fs/1,invert=0 */
		{ 0x1327, 0x0000 }, /* 0000,1327,LBF,10Hz,25Hz,0dB,fs/1,invert=0 */
		{ 0x1328, 0x0000 }, /* 0000,1328,LBF,10Hz,25Hz,0dB,fs/1,invert=0 */
		{ 0x1329, 0x7FFF }, /* 7FFF,1329,0dB,invert=0 */
		{ 0x132A, 0x7FFF }, /* 7FFF,132A,0dB,invert=0 */
		{ 0x132B, 0x0000 }, /* 0000,132B,Cutoff,invert=0 */
		{ 0x132C, 0x0000 }, /* 0000,132C,Cutoff,invert=0 */
		{ 0x132D, 0x0000 }, /* 0000,132D,Cutoff,invert=0 */
		{ 0x132E, 0x0000 }, /* 0000,132E,Cutoff,invert=0 */
		{ 0x132F, 0x7FFF }, /* 7FFF,132F,Through,0dB,fs/1,invert=0 */
		{ 0x1330, 0x0000 }, /* 0000,1330,Through,0dB,fs/1,invert=0 */
		{ 0x1331, 0x0000 }, /* 0000,1331,Through,0dB,fs/1,invert=0 */
		{ 0x1332, 0x3853 }, /* 3853,1332,PKF,1300Hz,-10dB,3,fs/1,invert=0 */
		{ 0x1333, 0x9CAB }, /* 9CAB,1333,PKF,1300Hz,-10dB,3,fs/1,invert=0 */
		{ 0x1334, 0x6355 }, /* 6355,1334,PKF,1300Hz,-10dB,3,fs/1,invert=0 */
		{ 0x1335, 0x313B }, /* 313B,1335,PKF,1300Hz,-10dB,3,fs/1,invert=0 */
		{ 0x1336, 0xD672 }, /* D672,1336,PKF,1300Hz,-10dB,3,fs/1,invert=0 */
		{ 0x1337, 0x0D17 }, /* 0D17,1337,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x1338, 0x0D17 }, /* 0D17,1338,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x1339, 0x65D1 }, /* 65D1,1339,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x133A, 0x0000 }, /* 0000,133A,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x133B, 0x0000 }, /* 0000,133B,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x133C, 0x7FFF }, /* 7FFF,133C,0dB,invert=0 */
		{ 0x133D, 0x0000 }, /* 0000,133D,Cutoff,invert=0 */
		{ 0x133E, 0x0000 }, /* 0000,133E,Cutoff,invert=0 */
		{ 0x133F, 0x7FFF }, /* 7FFF,133F,0dB,invert=0 */
		{ 0x1341, 0x7FFF }, /* 7FFF,1341,0dB,invert=0 */
		{ 0x1342, 0x7FFF }, /* 7FFF,1342,0dB,invert=0 */
		{ 0x1345, 0x7FFF }, /* 7FFF,1345,Through,0dB,fs/1,invert=0 */
		{ 0x1346, 0x0000 }, /* 0000,1346,Through,0dB,fs/1,invert=0 */
		{ 0x1347, 0x0000 }, /* 0000,1347,Through,0dB,fs/1,invert=0 */
		{ 0x1348, 0x0000 }, /* 0000,1348,Cutoff,invert=0 */
		{ 0x1349, 0x5A9D }, /* 5A9D,1349,-3dB,invert=0 */
		{ 0x134A, 0x0000 }, /* 0000,134A,Cutoff,invert=0 */
		{ 0x134B, 0x0000 }, /* 0000,134B,Cutoff,invert=0 */
		{ 0x134C, 0x7FFF }, /* 7FFF,134C,0dB,invert=0 */
		{ 0x134D, 0x4A41 }, /* 4A41,134D,HBF,60Hz,700Hz,2dB,fs/1,invert=0 */
		{ 0x134E, 0xB6EF }, /* B6EF,134E,HBF,60Hz,700Hz,2dB,fs/1,invert=0 */
		{ 0x134F, 0x3505 }, /* 3505,134F,HBF,60Hz,700Hz,2dB,fs/1,invert=0 */
		{ 0x1350, 0x0000 }, /* 0000,1350,HBF,60Hz,700Hz,2dB,fs/1,invert=0 */
		{ 0x1351, 0x0000 }, /* 0000,1351,HBF,60Hz,700Hz,2dB,fs/1,invert=0 */
		{ 0x1352, 0x7FFF }, /* 7FFF,1352,Through,0dB,fs/1,invert=0 */
		{ 0x1353, 0x0000 }, /* 0000,1353,Through,0dB,fs/1,invert=0 */
		{ 0x1354, 0x0000 }, /* 0000,1354,Through,0dB,fs/1,invert=0 */
		{ 0x1355, 0x0000 }, /* 0000,1355,Through,0dB,fs/1,invert=0 */
		{ 0x1356, 0x0000 }, /* 0000,1356,Through,0dB,fs/1,invert=0 */
		{ 0x1357, 0x7FFF }, /* 7FFF,1357,0dB,invert=0 */
		{ 0x1358, 0x0000 }, /* 0000,1358,Cutoff,invert=0 */
		{ 0x1359, 0x0000 }, /* 0000,1359,Cutoff,invert=0 */
		{ 0x135A, 0x002B }, /* 002B,135A,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x135B, 0x0055 }, /* 0055,135B,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x135C, 0x72F9 }, /* 72F9,135C,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x135D, 0x002B }, /* 002B,135D,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x135E, 0xCC5D }, /* CC5D,135E,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x135F, 0x020D }, /* 020D,135F,LPF,1.5Hz,26dB,fs/4,invert=0 */
		{ 0x1360, 0x020D }, /* 020D,1360,LPF,1.5Hz,26dB,fs/4,invert=0 */
		{ 0x1361, 0x7FCB }, /* 7FCB,1361,LPF,1.5Hz,26dB,fs/4,invert=0 */
		{ 0x1362, 0x0000 }, /* 0000,1362,LPF,1.5Hz,26dB,fs/4,invert=0 */
		{ 0x1363, 0x0000 }, /* 0000,1363,LPF,1.5Hz,26dB,fs/4,invert=0 */
		{ 0x1364, 0x334D }, /* 334D,1364,LBF,10Hz,25Hz,0dB,fs/1,invert=0 */
		{ 0x1365, 0xCD0A }, /* CD0A,1365,LBF,10Hz,25Hz,0dB,fs/1,invert=0 */
		{ 0x1366, 0x7FA9 }, /* 7FA9,1366,LBF,10Hz,25Hz,0dB,fs/1,invert=0 */
		{ 0x1367, 0x0000 }, /* 0000,1367,LBF,10Hz,25Hz,0dB,fs/1,invert=0 */
		{ 0x1368, 0x0000 }, /* 0000,1368,LBF,10Hz,25Hz,0dB,fs/1,invert=0 */
		{ 0x1369, 0x7FFF }, /* 7FFF,1369,0dB,invert=0 */
		{ 0x136A, 0x7FFF }, /* 7FFF,136A,0dB,invert=0 */
		{ 0x136B, 0x0000 }, /* 0000,136B,Cutoff,invert=0 */
		{ 0x136C, 0x0000 }, /* 0000,136C,Cutoff,invert=0 */
		{ 0x136D, 0x0000 }, /* 0000,136D,Cutoff,invert=0 */
		{ 0x136E, 0x0000 }, /* 0000,136E,Cutoff,invert=0 */
		{ 0x136F, 0x7FFF }, /* 7FFF,136F,Through,0dB,fs/1,invert=0 */
		{ 0x1370, 0x0000 }, /* 0000,1370,Through,0dB,fs/1,invert=0 */
		{ 0x1371, 0x0000 }, /* 0000,1371,Through,0dB,fs/1,invert=0 */
		{ 0x1372, 0x3853 }, /* 3853,1372,PKF,1300Hz,-10dB,3,fs/1,invert=0 */
		{ 0x1373, 0x9CAB }, /* 9CAB,1373,PKF,1300Hz,-10dB,3,fs/1,invert=0 */
		{ 0x1374, 0x6355 }, /* 6355,1374,PKF,1300Hz,-10dB,3,fs/1,invert=0 */
		{ 0x1375, 0x313B }, /* 313B,1375,PKF,1300Hz,-10dB,3,fs/1,invert=0 */
		{ 0x1376, 0xD672 }, /* D672,1376,PKF,1300Hz,-10dB,3,fs/1,invert=0 */
		{ 0x1377, 0x0D17 }, /* 0D17,1377,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x1378, 0x0D17 }, /* 0D17,1378,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x1379, 0x65D1 }, /* 65D1,1379,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x137A, 0x0000 }, /* 0000,137A,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x137B, 0x0000 }, /* 0000,137B,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x137C, 0x7FFF }, /* 7FFF,137C,0dB,invert=0 */
		{ 0x137D, 0x0000 }, /* 0000,137D,Cutoff,invert=0 */
		{ 0x137E, 0x0000 }, /* 0000,137E,Cutoff,invert=0 */
		{ 0x137F, 0x7FFF }, /* 7FFF,137F,0dB,invert=0 */
		{ 0xFFFF, 0xFFFF }
	},
	{
		/* VER 04: FC filename: Mitsumi_130501 */
		{ 0x1128, 0x0000 }, /* 0000,1128,Cutoff,invert=0 */
		{ 0x1168, 0x0000 }, /* 0000,1168,Cutoff,invert=0 */
		{ 0x11E0, 0x7FFF }, /* 7FFF,11E0,0dB,invert=0 */
		{ 0x11E1, 0x7FFF }, /* 7FFF,11E1,0dB,invert=0 */
		{ 0x11E2, 0x7FFF }, /* 7FFF,11E2,0dB,invert=0 */
		{ 0x11E3, 0x7FFF }, /* 7FFF,11E3,0dB,invert=0 */
		{ 0x11E4, 0x7FFF }, /* 7FFF,11E4,0dB,invert=0 */
		{ 0x11E5, 0x7FFF }, /* 7FFF,11E5,0dB,invert=0 */
		{ 0x12E0, 0x7FFF }, /* 7FFF,12E0,Through,0dB,fs/1,invert=0 */
		{ 0x12E1, 0x0000 }, /* 0000,12E1,Through,0dB,fs/1,invert=0 */
		{ 0x12E2, 0x0000 }, /* 0000,12E2,Through,0dB,fs/1,invert=0 */
		{ 0x12E3, 0x7FFF }, /* 7FFF,12E3,Through,0dB,fs/1,invert=0 */
		{ 0x12E4, 0x0000 }, /* 0000,12E4,Through,0dB,fs/1,invert=0 */
		{ 0x12E5, 0x0000 }, /* 0000,12E5,Through,0dB,fs/1,invert=0 */
		{ 0x12E6, 0x7FFF }, /* 7FFF,12E6,0dB,invert=0 */
		{ 0x1301, 0x7FFF }, /* 7FFF,1301,0dB,invert=0 */
		{ 0x1302, 0x7FFF }, /* 7FFF,1302,0dB,invert=0 */
		{ 0x1305, 0x7FFF }, /* 7FFF,1305,Through,0dB,fs/1,invert=0 */
		{ 0x1306, 0x0000 }, /* 0000,1306,Through,0dB,fs/1,invert=0 */
		{ 0x1307, 0x0000 }, /* 0000,1307,Through,0dB,fs/1,invert=0 */
		{ 0x1308, 0x0000 }, /* 0000,1308,Cutoff,invert=0 */
		{ 0x1309, 0x5A9D }, /* 5A9D,1309,-3dB,invert=0 */
		{ 0x130A, 0x0000 }, /* 0000,130A,Cutoff,invert=0 */
		{ 0x130B, 0x0000 }, /* 0000,130B,Cutoff,invert=0 */
		{ 0x130C, 0x7FFF }, /* 7FFF,130C,0dB,invert=0 */
		{ 0x130D, 0x46EB }, /* 46EB,130D,HBF,55Hz,600Hz,1.5dB,fs/1,invert=0 */
		{ 0x130E, 0xBA1D }, /* BA1D,130E,HBF,55Hz,600Hz,1.5dB,fs/1,invert=0 */
		{ 0x130F, 0x3679 }, /* 3679,130F,HBF,55Hz,600Hz,1.5dB,fs/1,invert=0 */
		{ 0x1310, 0x0000 }, /* 0000,1310,HBF,55Hz,600Hz,1.5dB,fs/1,invert=0 */
		{ 0x1311, 0x0000 }, /* 0000,1311,HBF,55Hz,600Hz,1.5dB,fs/1,invert=0 */
		{ 0x1312, 0x43B3 }, /* 43B3,1312,HBF,30Hz,40Hz,0.5dB,fs/1,invert=0 */
		{ 0x1313, 0xBCD7 }, /* BCD7,1313,HBF,30Hz,40Hz,0.5dB,fs/1,invert=0 */
		{ 0x1314, 0x3F51 }, /* 3F51,1314,HBF,30Hz,40Hz,0.5dB,fs/1,invert=0 */
		{ 0x1315, 0x0000 }, /* 0000,1315,HBF,30Hz,40Hz,0.5dB,fs/1,invert=0 */
		{ 0x1316, 0x0000 }, /* 0000,1316,HBF,30Hz,40Hz,0.5dB,fs/1,invert=0 */
		{ 0x1317, 0x7FFF }, /* 7FFF,1317,0dB,invert=0 */
		{ 0x1318, 0x0000 }, /* 0000,1318,Cutoff,invert=0 */
		{ 0x1319, 0x0000 }, /* 0000,1319,Cutoff,invert=0 */
		{ 0x131A, 0x002B }, /* 002B,131A,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x131B, 0x0055 }, /* 0055,131B,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x131C, 0x72F9 }, /* 72F9,131C,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x131D, 0x002B }, /* 002B,131D,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x131E, 0xCC5D }, /* CC5D,131E,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x131F, 0x020D }, /* 020D,131F,LPF,1.5Hz,26dB,fs/4,invert=0 */
		{ 0x1320, 0x020D }, /* 020D,1320,LPF,1.5Hz,26dB,fs/4,invert=0 */
		{ 0x1321, 0x7FCB }, /* 7FCB,1321,LPF,1.5Hz,26dB,fs/4,invert=0 */
		{ 0x1322, 0x0000 }, /* 0000,1322,LPF,1.5Hz,26dB,fs/4,invert=0 */
		{ 0x1323, 0x0000 }, /* 0000,1323,LPF,1.5Hz,26dB,fs/4,invert=0 */
		{ 0x1324, 0x334D }, /* 334D,1324,LBF,10Hz,25Hz,0dB,fs/1,invert=0 */
		{ 0x1325, 0xCD0A }, /* CD0A,1325,LBF,10Hz,25Hz,0dB,fs/1,invert=0 */
		{ 0x1326, 0x7FA9 }, /* 7FA9,1326,LBF,10Hz,25Hz,0dB,fs/1,invert=0 */
		{ 0x1327, 0x0000 }, /* 0000,1327,LBF,10Hz,25Hz,0dB,fs/1,invert=0 */
		{ 0x1328, 0x0000 }, /* 0000,1328,LBF,10Hz,25Hz,0dB,fs/1,invert=0 */
		{ 0x1329, 0x7FFF }, /* 7FFF,1329,0dB,invert=0 */
		{ 0x132A, 0x7FFF }, /* 7FFF,132A,0dB,invert=0 */
		{ 0x132B, 0x0000 }, /* 0000,132B,Cutoff,invert=0 */
		{ 0x132C, 0x0000 }, /* 0000,132C,Cutoff,invert=0 */
		{ 0x132D, 0x0000 }, /* 0000,132D,Cutoff,invert=0 */
		{ 0x132E, 0x0000 }, /* 0000,132E,Cutoff,invert=0 */
		{ 0x132F, 0x7485 }, /* 7485,132F,LBF,100Hz,110Hz,0dB,fs/1,invert=0 */
		{ 0x1330, 0x8EDF }, /* 8EDF,1330,LBF,100Hz,110Hz,0dB,fs/1,invert=0 */
		{ 0x1331, 0x7C9D }, /* 7C9D,1331,LBF,100Hz,110Hz,0dB,fs/1,invert=0 */
		{ 0x1332, 0x3853 }, /* 3853,1332,PKF,1300Hz,-10dB,3,fs/1,invert=0 */
		{ 0x1333, 0x9CAB }, /* 9CAB,1333,PKF,1300Hz,-10dB,3,fs/1,invert=0 */
		{ 0x1334, 0x6355 }, /* 6355,1334,PKF,1300Hz,-10dB,3,fs/1,invert=0 */
		{ 0x1335, 0x313B }, /* 313B,1335,PKF,1300Hz,-10dB,3,fs/1,invert=0 */
		{ 0x1336, 0xD672 }, /* D672,1336,PKF,1300Hz,-10dB,3,fs/1,invert=0 */
		{ 0x1337, 0x0D17 }, /* 0D17,1337,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x1338, 0x0D17 }, /* 0D17,1338,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x1339, 0x65D1 }, /* 65D1,1339,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x133A, 0x0000 }, /* 0000,133A,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x133B, 0x0000 }, /* 0000,133B,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x133C, 0x7FFF }, /* 7FFF,133C,0dB,invert=0 */
		{ 0x133D, 0x0000 }, /* 0000,133D,Cutoff,invert=0 */
		{ 0x133E, 0x0000 }, /* 0000,133E,Cutoff,invert=0 */
		{ 0x133F, 0x7FFF }, /* 7FFF,133F,0dB,invert=0 */
		{ 0x1341, 0x7FFF }, /* 7FFF,1341,0dB,invert=0 */
		{ 0x1342, 0x7FFF }, /* 7FFF,1342,0dB,invert=0 */
		{ 0x1345, 0x7FFF }, /* 7FFF,1345,Through,0dB,fs/1,invert=0 */
		{ 0x1346, 0x0000 }, /* 0000,1346,Through,0dB,fs/1,invert=0 */
		{ 0x1347, 0x0000 }, /* 0000,1347,Through,0dB,fs/1,invert=0 */
		{ 0x1348, 0x0000 }, /* 0000,1348,Cutoff,invert=0 */
		{ 0x1349, 0x5A9D }, /* 5A9D,1349,-3dB,invert=0 */
		{ 0x134A, 0x0000 }, /* 0000,134A,Cutoff,invert=0 */
		{ 0x134B, 0x0000 }, /* 0000,134B,Cutoff,invert=0 */
		{ 0x134C, 0x7FFF }, /* 7FFF,134C,0dB,invert=0 */
		{ 0x134D, 0x46EB }, /* 46EB,134D,HBF,55Hz,600Hz,1.5dB,fs/1,invert=0 */
		{ 0x134E, 0xBA1D }, /* BA1D,134E,HBF,55Hz,600Hz,1.5dB,fs/1,invert=0 */
		{ 0x134F, 0x3679 }, /* 3679,134F,HBF,55Hz,600Hz,1.5dB,fs/1,invert=0 */
		{ 0x1350, 0x0000 }, /* 0000,1350,HBF,55Hz,600Hz,1.5dB,fs/1,invert=0 */
		{ 0x1351, 0x0000 }, /* 0000,1351,HBF,55Hz,600Hz,1.5dB,fs/1,invert=0 */
		{ 0x1352, 0x43B3 }, /* 43B3,1352,HBF,30Hz,40Hz,0.5dB,fs/1,invert=0 */
		{ 0x1353, 0xBCD7 }, /* BCD7,1353,HBF,30Hz,40Hz,0.5dB,fs/1,invert=0 */
		{ 0x1354, 0x3F51 }, /* 3F51,1354,HBF,30Hz,40Hz,0.5dB,fs/1,invert=0 */
		{ 0x1355, 0x0000 }, /* 0000,1355,HBF,30Hz,40Hz,0.5dB,fs/1,invert=0 */
		{ 0x1356, 0x0000 }, /* 0000,1356,HBF,30Hz,40Hz,0.5dB,fs/1,invert=0 */
		{ 0x1357, 0x7FFF }, /* 7FFF,1357,0dB,invert=0 */
		{ 0x1358, 0x0000 }, /* 0000,1358,Cutoff,invert=0 */
		{ 0x1359, 0x0000 }, /* 0000,1359,Cutoff,invert=0 */
		{ 0x135A, 0x002B }, /* 002B,135A,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x135B, 0x0055 }, /* 0055,135B,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x135C, 0x72F9 }, /* 72F9,135C,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x135D, 0x002B }, /* 002B,135D,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x135E, 0xCC5D }, /* CC5D,135E,LPF,400Hz,0dB,0,fs/1,invert=0 */
		{ 0x135F, 0x020D }, /* 020D,135F,LPF,1.5Hz,26dB,fs/4,invert=0 */
		{ 0x1360, 0x020D }, /* 020D,1360,LPF,1.5Hz,26dB,fs/4,invert=0 */
		{ 0x1361, 0x7FCB }, /* 7FCB,1361,LPF,1.5Hz,26dB,fs/4,invert=0 */
		{ 0x1362, 0x0000 }, /* 0000,1362,LPF,1.5Hz,26dB,fs/4,invert=0 */
		{ 0x1363, 0x0000 }, /* 0000,1363,LPF,1.5Hz,26dB,fs/4,invert=0 */
		{ 0x1364, 0x334D }, /* 334D,1364,LBF,10Hz,25Hz,0dB,fs/1,invert=0 */
		{ 0x1365, 0xCD0A }, /* CD0A,1365,LBF,10Hz,25Hz,0dB,fs/1,invert=0 */
		{ 0x1366, 0x7FA9 }, /* 7FA9,1366,LBF,10Hz,25Hz,0dB,fs/1,invert=0 */
		{ 0x1367, 0x0000 }, /* 0000,1367,LBF,10Hz,25Hz,0dB,fs/1,invert=0 */
		{ 0x1368, 0x0000 }, /* 0000,1368,LBF,10Hz,25Hz,0dB,fs/1,invert=0 */
		{ 0x1369, 0x7FFF }, /* 7FFF,1369,0dB,invert=0 */
		{ 0x136A, 0x7FFF }, /* 7FFF,136A,0dB,invert=0 */
		{ 0x136B, 0x0000 }, /* 0000,136B,Cutoff,invert=0 */
		{ 0x136C, 0x0000 }, /* 0000,136C,Cutoff,invert=0 */
		{ 0x136D, 0x0000 }, /* 0000,136D,Cutoff,invert=0 */
		{ 0x136E, 0x0000 }, /* 0000,136E,Cutoff,invert=0 */
		{ 0x136F, 0x7485 }, /* 7485,136F,LBF,100Hz,110Hz,0dB,fs/1,invert=0 */
		{ 0x1370, 0x8EDF }, /* 8EDF,1370,LBF,100Hz,110Hz,0dB,fs/1,invert=0 */
		{ 0x1371, 0x7C9D }, /* 7C9D,1371,LBF,100Hz,110Hz,0dB,fs/1,invert=0 */
		{ 0x1372, 0x3853 }, /* 3853,1372,PKF,1300Hz,-10dB,3,fs/1,invert=0 */
		{ 0x1373, 0x9CAB }, /* 9CAB,1373,PKF,1300Hz,-10dB,3,fs/1,invert=0 */
		{ 0x1374, 0x6355 }, /* 6355,1374,PKF,1300Hz,-10dB,3,fs/1,invert=0 */
		{ 0x1375, 0x313B }, /* 313B,1375,PKF,1300Hz,-10dB,3,fs/1,invert=0 */
		{ 0x1376, 0xD672 }, /* D672,1376,PKF,1300Hz,-10dB,3,fs/1,invert=0 */
		{ 0x1377, 0x0D17 }, /* 0D17,1377,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x1378, 0x0D17 }, /* 0D17,1378,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x1379, 0x65D1 }, /* 65D1,1379,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x137A, 0x0000 }, /* 0000,137A,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x137B, 0x0000 }, /* 0000,137B,LPF,850Hz,0dB,fs/1,invert=0 */
		{ 0x137C, 0x7FFF }, /* 7FFF,137C,0dB,invert=0 */
		{ 0x137D, 0x0000 }, /* 0000,137D,Cutoff,invert=0 */
		{ 0x137E, 0x0000 }, /* 0000,137E,Cutoff,invert=0 */
		{ 0x137F, 0x7FFF }, /* 7FFF,137F,0dB,invert=0 */
		{ 0xFFFF, 0xFFFF }
	}
};

/* 32bit */
static const struct STGYRFIL CsGyrFil[][GYRFILTAB] = {
	{
		/* VER 00: FC filename: Mitsumi_130315_Y */
		{ 0x1800, 0x3F800000 }, /* 3F800000,1800,0dB,invert=0 */
		{ 0x1801, 0x3F800000 }, /* 3F800000,1801,Through,0dB,fs/1,invert=0 */
		{ 0x1802, 0x00000000 }, /* 00000000,1802,Through,0dB,fs/1,invert=0 */
		{ 0x1803, 0x39A89AEA }, /* 39A89AEA,1803,LPF,1.2Hz,0dB,fs/2,invert=0 */
		{ 0x1804, 0x39A89AEA }, /* 39A89AEA,1804,LPF,1.2Hz,0dB,fs/2,invert=0 */
		{ 0x1805, 0x3F7FD5D9 }, /* 3F7FD5D9,1805,LPF,1.2Hz,0dB,fs/2,invert=0 */
		{ 0x1806, 0x00000000 }, /* 00000000,1806,Through,0dB,fs/1,invert=0 */
		{ 0x1807, 0x00000000 }, /* 00000000,1807,Cutoff,invert=0 */
		{ 0x180A, 0x39A89AEA }, /* 39A89AEA,180A,LPF,1.2Hz,0dB,fs/2,invert=0 */
		{ 0x180B, 0x39A89AEA }, /* 39A89AEA,180B,LPF,1.2Hz,0dB,fs/2,invert=0 */
		{ 0x180C, 0x3F7FD5D9 }, /* 3F7FD5D9,180C,LPF,1.2Hz,0dB,fs/2,invert=0 */
		{ 0x180D, 0x3F800000 }, /* 3F800000,180D,0dB,invert=0 */
		{ 0x180E, 0xBF800000 }, /* BF800000,180E,0dB,invert=1 */
		{ 0x180F, 0x3FFF64C1 }, /* 3FFF64C1,180F,6dB,invert=0 */
		{ 0x1810, 0x3F800000 }, /* 3F800000,1810,0dB,invert=0 */
		{ 0x1811, 0x3F800000 }, /* 3F800000,1811,0dB,invert=0 */
		{ 0x1812, 0x3B02C2F2 }, /* 3B02C2F2,1812,Free,fs/2,invert=0 */
		{ 0x1813, 0x00000000 }, /* 00000000,1813,Free,fs/2,invert=0 */
		{ 0x1814, 0x3F7FF700 }, /* 3F7FF700,1814,Free,fs/2,invert=0 */
		{ 0x1815, 0x419E43FE }, /* 419E43FE,1815,HBF,67Hz,2000Hz,29.5dB,fs/2,invert=0 */
		{ 0x1816, 0xC198AE3F }, /* C198AE3F,1816,HBF,67Hz,2000Hz,29.5dB,fs/2,invert=0 */
		{ 0x1817, 0x3E9A9997 }, /* 3E9A9997,1817,HBF,67Hz,2000Hz,29.5dB,fs/2,invert=0 */
		{ 0x1818, 0x3F80BF0F }, /* 3F80BF0F,1818,LBF,0.05Hz,0.34Hz,16.7dB,fs/2,invert=0 */
		{ 0x1819, 0xBF80B90D }, /* BF80B90D,1819,LBF,0.05Hz,0.34Hz,16.7dB,fs/2,invert=0 */
		{ 0x181A, 0x3F7FFE3E }, /* 3F7FFE3E,181A,LBF,0.05Hz,0.34Hz,16.7dB,fs/2,invert=0 */
		{ 0x181B, 0x00000000 }, /* 00000000,181B,Cutoff,invert=0 */
		{ 0x181C, 0x3F800000 }, /* 3F800000,181C,0dB,invert=0 */
		{ 0x181D, 0x3F800000 }, /* 3F800000,181D,Through,0dB,fs/2,invert=0 */
		{ 0x181E, 0x00000000 }, /* 00000000,181E,Through,0dB,fs/2,invert=0 */
		{ 0x181F, 0x00000000 }, /* 00000000,181F,Through,0dB,fs/2,invert=0 */
		{ 0x1820, 0x390C87D8 }, /* 390C87D8,1820,LPF,0.5Hz,0dB,fs/2,invert=0 */
		{ 0x1821, 0x390C87D8 }, /* 390C87D8,1821,LPF,0.5Hz,0dB,fs/2,invert=0 */
		{ 0x1822, 0x3F7FEE6F }, /* 3F7FEE6F,1822,LPF,0.5Hz,0dB,fs/2,invert=0 */
		{ 0x1823, 0x390C87D8 }, /* 390C87D8,1823,LPF,0.5Hz,0dB,fs/2,invert=0 */
		{ 0x1824, 0x390C87D8 }, /* 390C87D8,1824,LPF,0.5Hz,0dB,fs/2,invert=0 */
		{ 0x1825, 0x3F7FEE6F }, /* 3F7FEE6F,1825,LPF,0.5Hz,0dB,fs/2,invert=0 */
		{ 0x1826, 0x3F800000 }, /* 3F800000,1826,0dB,invert=0 */
		{ 0x1827, 0xBF800000 }, /* BF800000,1827,0dB,invert=1 */
		{ 0x1828, 0x3F800000 }, /* 3F800000,1828,0dB,invert=0 */
		{ 0x1829, 0x40A06142 }, /* 40A06142,1829,14dB,invert=0 */
		{ 0x182A, 0x3F800000 }, /* 3F800000,182A,0dB,invert=0 */
		{ 0x182B, 0x3F800000 }, /* 3F800000,182B,0dB,invert=0 */
		{ 0x182C, 0x00000000 }, /* 00000000,182C,Cutoff,invert=0 */
		{ 0x1830, 0x3F800000 }, /* 3F800000,1830,Through,0dB,fs/2,invert=0 */
		{ 0x1831, 0x00000000 }, /* 00000000,1831,Through,0dB,fs/2,invert=0 */
		{ 0x1832, 0x00000000 }, /* 00000000,1832,Through,0dB,fs/2,invert=0 */
		{ 0x1833, 0x00000000 }, /* 00000000,1833,Through,0dB,fs/2,invert=0 */
		{ 0x1834, 0x00000000 }, /* 00000000,1834,Through,0dB,fs/2,invert=0 */
		{ 0x1835, 0x00000000 }, /* 00000000,1835,Cutoff,invert=0 */
		{ 0x1838, 0x3F800000 }, /* 3F800000,1838,0dB,invert=0 */
		{ 0x1839, 0x3C58B55D }, /* 3C58B55D,1839,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183A, 0x3C58B55D }, /* 3C58B55D,183A,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183B, 0x3F793A55 }, /* 3F793A55,183B,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183C, 0x3C58B55D }, /* 3C58B55D,183C,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183D, 0x3C58B55D }, /* 3C58B55D,183D,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183E, 0x3F793A55 }, /* 3F793A55,183E,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x1900, 0x3F800000 }, /* 3F800000,1900,0dB,invert=0 */
		{ 0x1901, 0x3F800000 }, /* 3F800000,1901,Through,0dB,fs/1,invert=0 */
		{ 0x1902, 0x00000000 }, /* 00000000,1902,Through,0dB,fs/1,invert=0 */
		{ 0x1903, 0x39A89AEA }, /* 39A89AEA,1903,LPF,1.2Hz,0dB,fs/2,invert=0 */
		{ 0x1904, 0x39A89AEA }, /* 39A89AEA,1904,LPF,1.2Hz,0dB,fs/2,invert=0 */
		{ 0x1905, 0x3F7FD5D9 }, /* 3F7FD5D9,1905,LPF,1.2Hz,0dB,fs/2,invert=0 */
		{ 0x1906, 0x00000000 }, /* 00000000,1906,Through,0dB,fs/1,invert=0 */
		{ 0x1907, 0x00000000 }, /* 00000000,1907,Cutoff,invert=0 */
		{ 0x190A, 0x39A89AEA }, /* 39A89AEA,190A,LPF,1.2Hz,0dB,fs/2,invert=0 */
		{ 0x190B, 0x39A89AEA }, /* 39A89AEA,190B,LPF,1.2Hz,0dB,fs/2,invert=0 */
		{ 0x190C, 0x3F7FD5D9 }, /* 3F7FD5D9,190C,LPF,1.2Hz,0dB,fs/2,invert=0 */
		{ 0x190D, 0x3F800000 }, /* 3F800000,190D,0dB,invert=0 */
		{ 0x190E, 0xBF800000 }, /* BF800000,190E,0dB,invert=1 */
		{ 0x190F, 0x3FFF64C1 }, /* 3FFF64C1,190F,6dB,invert=0 */
		{ 0x1910, 0x3F800000 }, /* 3F800000,1910,0dB,invert=0 */
		{ 0x1911, 0x3F800000 }, /* 3F800000,1911,0dB,invert=0 */
		{ 0x1912, 0x3B02C2F2 }, /* 3B02C2F2,1912,Free,fs/2,invert=0 */
		{ 0x1913, 0x00000000 }, /* 00000000,1913,Free,fs/2,invert=0 */
		{ 0x1914, 0x3F7FF700 }, /* 3F7FF700,1914,Free,fs/2,invert=0 */
		{ 0x1915, 0x419E43FE }, /* 419E43FE,1915,HBF,67Hz,2000Hz,29.5dB,fs/2,invert=0 */
		{ 0x1916, 0xC198AE3F }, /* C198AE3F,1916,HBF,67Hz,2000Hz,29.5dB,fs/2,invert=0 */
		{ 0x1917, 0x3E9A9997 }, /* 3E9A9997,1917,HBF,67Hz,2000Hz,29.5dB,fs/2,invert=0 */
		{ 0x1918, 0x3F80BF0F }, /* 3F80BF0F,1918,LBF,0.05Hz,0.34Hz,16.7dB,fs/2,invert=0 */
		{ 0x1919, 0xBF80B90D }, /* BF80B90D,1919,LBF,0.05Hz,0.34Hz,16.7dB,fs/2,invert=0 */
		{ 0x191A, 0x3F7FFE3E }, /* 3F7FFE3E,191A,LBF,0.05Hz,0.34Hz,16.7dB,fs/2,invert=0 */
		{ 0x191B, 0x00000000 }, /* 00000000,191B,Cutoff,invert=0 */
		{ 0x191C, 0x3F800000 }, /* 3F800000,191C,0dB,invert=0 */
		{ 0x191D, 0x3F800000 }, /* 3F800000,191D,Through,0dB,fs/2,invert=0 */
		{ 0x191E, 0x00000000 }, /* 00000000,191E,Through,0dB,fs/2,invert=0 */
		{ 0x191F, 0x00000000 }, /* 00000000,191F,Through,0dB,fs/2,invert=0 */
		{ 0x1920, 0x390C87D8 }, /* 390C87D8,1920,LPF,0.5Hz,0dB,fs/2,invert=0 */
		{ 0x1921, 0x390C87D8 }, /* 390C87D8,1921,LPF,0.5Hz,0dB,fs/2,invert=0 */
		{ 0x1922, 0x3F7FEE6F }, /* 3F7FEE6F,1922,LPF,0.5Hz,0dB,fs/2,invert=0 */
		{ 0x1923, 0x390C87D8 }, /* 390C87D8,1923,LPF,0.5Hz,0dB,fs/2,invert=0 */
		{ 0x1924, 0x390C87D8 }, /* 390C87D8,1924,LPF,0.5Hz,0dB,fs/2,invert=0 */
		{ 0x1925, 0x3F7FEE6F }, /* 3F7FEE6F,1925,LPF,0.5Hz,0dB,fs/2,invert=0 */
		{ 0x1926, 0x3F800000 }, /* 3F800000,1926,0dB,invert=0 */
		{ 0x1927, 0xBF800000 }, /* BF800000,1927,0dB,invert=1 */
		{ 0x1928, 0x3F800000 }, /* 3F800000,1928,0dB,invert=0 */
		{ 0x1929, 0x40A06142 }, /* 40A06142,1929,14dB,invert=0 */
		{ 0x192A, 0x3F800000 }, /* 3F800000,192A,0dB,invert=0 */
		{ 0x192B, 0x3F800000 }, /* 3F800000,192B,0dB,invert=0 */
		{ 0x192C, 0x00000000 }, /* 00000000,192C,Cutoff,invert=0 */
		{ 0x1930, 0x3F800000 }, /* 3F800000,1930,Through,0dB,fs/2,invert=0 */
		{ 0x1931, 0x00000000 }, /* 00000000,1931,Through,0dB,fs/2,invert=0 */
		{ 0x1932, 0x00000000 }, /* 00000000,1932,Through,0dB,fs/2,invert=0 */
		{ 0x1933, 0x00000000 }, /* 00000000,1933,Through,0dB,fs/2,invert=0 */
		{ 0x1934, 0x00000000 }, /* 00000000,1934,Through,0dB,fs/2,invert=0 */
		{ 0x1935, 0x00000000 }, /* 00000000,1935,Cutoff,invert=0 */
		{ 0x1938, 0x3F800000 }, /* 3F800000,1938,0dB,invert=0 */
		{ 0x1939, 0x3C58B55D }, /* 3C58B55D,1939,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193A, 0x3C58B55D }, /* 3C58B55D,193A,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193B, 0x3F793A55 }, /* 3F793A55,193B,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193C, 0x3C58B55D }, /* 3C58B55D,193C,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193D, 0x3C58B55D }, /* 3C58B55D,193D,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193E, 0x3F793A55 }, /* 3F793A55,193E,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0xFFFF, 0xFFFFFFFF }
	},
	{
		/* VER 01: 0.3Hz */
		{ 0x1800, 0x3F800000 }, /* 3F800000,1800,0dB,invert=0 */
		{ 0x1801, 0x3F800000 }, /* 3F800000,1801,Through,0dB,fs/1,invert=0 */
		{ 0x1802, 0x00000000 }, /* 00000000,1802,Through,0dB,fs/1,invert=0 */
		{ 0x1803, 0x38A8A554 }, /* 38A8A554,1803,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1804, 0x38A8A554 }, /* 38A8A554,1804,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1805, 0x3F7FF576 }, /* 3F7FF576,1805,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1806, 0x00000000 }, /* 00000000,1806,Through,0dB,fs/1,invert=0 */
		{ 0x1807, 0x00000000 }, /* 00000000,1807,Cutoff,invert=0 */
		{ 0x180A, 0x38A8A554 }, /* 38A8A554,180A,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x180B, 0x38A8A554 }, /* 38A8A554,180B,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x180C, 0x3F7FF576 }, /* 3F7FF576,180C,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x180D, 0x3F800000 }, /* 3F800000,180D,0dB,invert=0 */
		{ 0x180E, 0xBF800000 }, /* BF800000,180E,0dB,invert=1 */
		{ 0x180F, 0x3FFF64C1 }, /* 3FFF64C1,180F,6dB,invert=0 */
		{ 0x1810, 0x3F800000 }, /* 3F800000,1810,0dB,invert=0 */
		{ 0x1811, 0x3F800000 }, /* 3F800000,1811,0dB,invert=0 */
		{ 0x1812, 0x3B02C2F2 }, /* 3B02C2F2,1812,Free,fs/2,invert=0 */
		{ 0x1813, 0x00000000 }, /* 00000000,1813,Free,fs/2,invert=0 */
		{ 0x1814, 0x3F7FF700 }, /* 3F7FF700,1814,Free,fs/2,invert=0 */
		{ 0x1815, 0x4074E401 }, /* 4074E401,1815,HBF,90Hz,369.9Hz,12.27dB,fs/2,invert=0 */
		{ 0x1816, 0xC0695A25 }, /* C0695A25,1816,HBF,90Hz,369.9Hz,12.27dB,fs/2,invert=0 */
		{ 0x1817, 0x3F51CF40 }, /* 3F51CF40,1817,HBF,90Hz,369.9Hz,12.27dB,fs/2,invert=0 */
		{ 0x1818, 0x3F800000 }, /* 3F800000,1818,Through,0dB,fs/2,invert=0 */
		{ 0x1819, 0x00000000 }, /* 00000000,1819,Through,0dB,fs/2,invert=0 */
		{ 0x181A, 0x00000000 }, /* 00000000,181A,Through,0dB,fs/2,invert=0 */
		{ 0x181B, 0x00000000 }, /* 00000000,181B,Cutoff,invert=0 */
		{ 0x181C, 0x3F800000 }, /* 3F800000,181C,0dB,invert=0 */
		{ 0x181D, 0x3F800000 }, /* 3F800000,181D,Through,0dB,fs/2,invert=0 */
		{ 0x181E, 0x00000000 }, /* 00000000,181E,Through,0dB,fs/2,invert=0 */
		{ 0x181F, 0x00000000 }, /* 00000000,181F,Through,0dB,fs/2,invert=0 */
		{ 0x1820, 0x37E0DF86 }, /* 37E0DF86,1820,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1821, 0x37E0DF86 }, /* 37E0DF86,1821,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1822, 0x3F7FFC7D }, /* 3F7FFC7D,1822,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1823, 0x37E0DF86 }, /* 37E0DF86,1823,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1824, 0x37E0DF86 }, /* 37E0DF86,1824,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1825, 0x3F7FFC7D }, /* 3F7FFC7D,1825,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1826, 0x3F800000 }, /* 3F800000,1826,0dB,invert=0 */
		{ 0x1827, 0xBF800000 }, /* BF800000,1827,0dB,invert=1 */
		{ 0x1828, 0x3F800000 }, /* 3F800000,1828,0dB,invert=0 */
		{ 0x1829, 0x41220A06 }, /* 41220A06,1829,20.11dB,invert=0 */
		{ 0x182A, 0x3F800000 }, /* 3F800000,182A,0dB,invert=0 */
		{ 0x182B, 0x3F800000 }, /* 3F800000,182B,0dB,invert=0 */
		{ 0x182C, 0x00000000 }, /* 00000000,182C,Cutoff,invert=0 */
		{ 0x1830, 0x3F800000 }, /* 3F800000,1830,Through,0dB,fs/2,invert=0 */
		{ 0x1831, 0x00000000 }, /* 00000000,1831,Through,0dB,fs/2,invert=0 */
		{ 0x1832, 0x00000000 }, /* 00000000,1832,Through,0dB,fs/2,invert=0 */
		{ 0x1833, 0x00000000 }, /* 00000000,1833,Through,0dB,fs/2,invert=0 */
		{ 0x1834, 0x00000000 }, /* 00000000,1834,Through,0dB,fs/2,invert=0 */
		{ 0x1835, 0x00000000 }, /* 00000000,1835,Cutoff,invert=0 */
		{ 0x1838, 0x3F800000 }, /* 3F800000,1838,0dB,invert=0 */
		{ 0x1839, 0x3C58B55D }, /* 3C58B55D,1839,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183A, 0x3C58B55D }, /* 3C58B55D,183A,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183B, 0x3F793A55 }, /* 3F793A55,183B,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183C, 0x3C58B55D }, /* 3C58B55D,183C,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183D, 0x3C58B55D }, /* 3C58B55D,183D,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183E, 0x3F793A55 }, /* 3F793A55,183E,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x1900, 0x3F800000 }, /* 3F800000,1900,0dB,invert=0 */
		{ 0x1901, 0x3F800000 }, /* 3F800000,1901,Through,0dB,fs/1,invert=0 */
		{ 0x1902, 0x00000000 }, /* 00000000,1902,Through,0dB,fs/1,invert=0 */
		{ 0x1903, 0x38A8A554 }, /* 38A8A554,1903,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1904, 0x38A8A554 }, /* 38A8A554,1904,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1905, 0x3F7FF576 }, /* 3F7FF576,1905,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1906, 0x00000000 }, /* 00000000,1906,Through,0dB,fs/1,invert=0 */
		{ 0x1907, 0x00000000 }, /* 00000000,1907,Cutoff,invert=0 */
		{ 0x190A, 0x38A8A554 }, /* 38A8A554,190A,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x190B, 0x38A8A554 }, /* 38A8A554,190B,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x190C, 0x3F7FF576 }, /* 3F7FF576,190C,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x190D, 0x3F800000 }, /* 3F800000,190D,0dB,invert=0 */
		{ 0x190E, 0xBF800000 }, /* BF800000,190E,0dB,invert=1 */
		{ 0x190F, 0x3FFF64C1 }, /* 3FFF64C1,190F,6dB,invert=0 */
		{ 0x1910, 0x3F800000 }, /* 3F800000,1910,0dB,invert=0 */
		{ 0x1911, 0x3F800000 }, /* 3F800000,1911,0dB,invert=0 */
		{ 0x1912, 0x3B02C2F2 }, /* 3B02C2F2,1912,Free,fs/2,invert=0 */
		{ 0x1913, 0x00000000 }, /* 00000000,1913,Free,fs/2,invert=0 */
		{ 0x1914, 0x3F7FF700 }, /* 3F7FF700,1914,Free,fs/2,invert=0 */
		{ 0x1915, 0x4074E401 }, /* 4074E401,1915,HBF,90Hz,369.9Hz,12.27dB,fs/2,invert=0 */
		{ 0x1916, 0xC0695A25 }, /* C0695A25,1916,HBF,90Hz,369.9Hz,12.27dB,fs/2,invert=0 */
		{ 0x1917, 0x3F51CF40 }, /* 3F51CF40,1917,HBF,90Hz,369.9Hz,12.27dB,fs/2,invert=0 */
		{ 0x1918, 0x3F800000 }, /* 3F800000,1918,Through,0dB,fs/2,invert=0 */
		{ 0x1919, 0x00000000 }, /* 00000000,1919,Through,0dB,fs/2,invert=0 */
		{ 0x191A, 0x00000000 }, /* 00000000,191A,Through,0dB,fs/2,invert=0 */
		{ 0x191B, 0x00000000 }, /* 00000000,191B,Cutoff,invert=0 */
		{ 0x191C, 0x3F800000 }, /* 3F800000,191C,0dB,invert=0 */
		{ 0x191D, 0x3F800000 }, /* 3F800000,191D,Through,0dB,fs/2,invert=0 */
		{ 0x191E, 0x00000000 }, /* 00000000,191E,Through,0dB,fs/2,invert=0 */
		{ 0x191F, 0x00000000 }, /* 00000000,191F,Through,0dB,fs/2,invert=0 */
		{ 0x1920, 0x37E0DF86 }, /* 37E0DF86,1920,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1921, 0x37E0DF86 }, /* 37E0DF86,1921,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1922, 0x3F7FFC7D }, /* 3F7FFC7D,1922,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1923, 0x37E0DF86 }, /* 37E0DF86,1923,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1924, 0x37E0DF86 }, /* 37E0DF86,1924,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1925, 0x3F7FFC7D }, /* 3F7FFC7D,1925,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1926, 0x3F800000 }, /* 3F800000,1926,0dB,invert=0 */
		{ 0x1927, 0xBF800000 }, /* BF800000,1927,0dB,invert=1 */
		{ 0x1928, 0x3F800000 }, /* 3F800000,1928,0dB,invert=0 */
		{ 0x1929, 0x41220A06 }, /* 41220A06,1929,20.11dB,invert=0 */
		{ 0x192A, 0x3F800000 }, /* 3F800000,192A,0dB,invert=0 */
		{ 0x192B, 0x3F800000 }, /* 3F800000,192B,0dB,invert=0 */
		{ 0x192C, 0x00000000 }, /* 00000000,192C,Cutoff,invert=0 */
		{ 0x1930, 0x3F800000 }, /* 3F800000,1930,Through,0dB,fs/2,invert=0 */
		{ 0x1931, 0x00000000 }, /* 00000000,1931,Through,0dB,fs/2,invert=0 */
		{ 0x1932, 0x00000000 }, /* 00000000,1932,Through,0dB,fs/2,invert=0 */
		{ 0x1933, 0x00000000 }, /* 00000000,1933,Through,0dB,fs/2,invert=0 */
		{ 0x1934, 0x00000000 }, /* 00000000,1934,Through,0dB,fs/2,invert=0 */
		{ 0x1935, 0x00000000 }, /* 00000000,1935,Cutoff,invert=0 */
		{ 0x1938, 0x3F800000 }, /* 3F800000,1938,0dB,invert=0 */
		{ 0x1939, 0x3C58B55D }, /* 3C58B55D,1939,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193A, 0x3C58B55D }, /* 3C58B55D,193A,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193B, 0x3F793A55 }, /* 3F793A55,193B,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193C, 0x3C58B55D }, /* 3C58B55D,193C,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193D, 0x3C58B55D }, /* 3C58B55D,193D,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193E, 0x3F793A55 }, /* 3F793A55,193E,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0xFFFF, 0xFFFFFFFF }
	},
	{
		/* VER 02: 0.3Hz */
		{ 0x1800, 0x3F800000 }, /* 3F800000,1800,0dB,invert=0 */
		{ 0x1801, 0x3F800000 }, /* 3F800000,1801,Through,0dB,fs/1,invert=0 */
		{ 0x1802, 0x00000000 }, /* 00000000,1802,Through,0dB,fs/1,invert=0 */
		{ 0x1803, 0x38A8A554 }, /* 38A8A554,1803,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1804, 0x38A8A554 }, /* 38A8A554,1804,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1805, 0x3F7FF576 }, /* 3F7FF576,1805,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1806, 0x00000000 }, /* 00000000,1806,Through,0dB,fs/1,invert=0 */
		{ 0x1807, 0x00000000 }, /* 00000000,1807,Cutoff,invert=0 */
		{ 0x180A, 0x38A8A554 }, /* 38A8A554,180A,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x180B, 0x38A8A554 }, /* 38A8A554,180B,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x180C, 0x3F7FF576 }, /* 3F7FF576,180C,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x180D, 0x3F800000 }, /* 3F800000,180D,0dB,invert=0 */
		{ 0x180E, 0xBF800000 }, /* BF800000,180E,0dB,invert=1 */
		{ 0x180F, 0x3FFF64C1 }, /* 3FFF64C1,180F,6dB,invert=0 */
		{ 0x1810, 0x3F800000 }, /* 3F800000,1810,0dB,invert=0 */
		{ 0x1811, 0x3F800000 }, /* 3F800000,1811,0dB,invert=0 */
		{ 0x1812, 0x3B02C2F2 }, /* 3B02C2F2,1812,Free,fs/2,invert=0 */
		{ 0x1813, 0x00000000 }, /* 00000000,1813,Free,fs/2,invert=0 */
		{ 0x1814, 0x3F7FF700 }, /* 3F7FF700,1814,Free,fs/2,invert=0 */
		{ 0x1815, 0x4074E401 }, /* 4074E401,1815,HBF,90Hz,369.9Hz,12.27dB,fs/2,invert=0 */
		{ 0x1816, 0xC0695A25 }, /* C0695A25,1816,HBF,90Hz,369.9Hz,12.27dB,fs/2,invert=0 */
		{ 0x1817, 0x3F51CF40 }, /* 3F51CF40,1817,HBF,90Hz,369.9Hz,12.27dB,fs/2,invert=0 */
		{ 0x1818, 0x3F800000 }, /* 3F800000,1818,Through,0dB,fs/2,invert=0 */
		{ 0x1819, 0x00000000 }, /* 00000000,1819,Through,0dB,fs/2,invert=0 */
		{ 0x181A, 0x00000000 }, /* 00000000,181A,Through,0dB,fs/2,invert=0 */
		{ 0x181B, 0x00000000 }, /* 00000000,181B,Cutoff,invert=0 */
		{ 0x181C, 0x3F800000 }, /* 3F800000,181C,0dB,invert=0 */
		{ 0x181D, 0x3F800000 }, /* 3F800000,181D,Through,0dB,fs/2,invert=0 */
		{ 0x181E, 0x00000000 }, /* 00000000,181E,Through,0dB,fs/2,invert=0 */
		{ 0x181F, 0x00000000 }, /* 00000000,181F,Through,0dB,fs/2,invert=0 */
		{ 0x1820, 0x37E0DF86 }, /* 37E0DF86,1820,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1821, 0x37E0DF86 }, /* 37E0DF86,1821,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1822, 0x3F7FFC7D }, /* 3F7FFC7D,1822,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1823, 0x37E0DF86 }, /* 37E0DF86,1823,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1824, 0x37E0DF86 }, /* 37E0DF86,1824,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1825, 0x3F7FFC7D }, /* 3F7FFC7D,1825,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1826, 0x3F800000 }, /* 3F800000,1826,0dB,invert=0 */
		{ 0x1827, 0xBF800000 }, /* BF800000,1827,0dB,invert=1 */
		{ 0x1828, 0x3F800000 }, /* 3F800000,1828,0dB,invert=0 */
		{ 0x1829, 0x41220A06 }, /* 41220A06,1829,20.11dB,invert=0 */
		{ 0x182A, 0x3F800000 }, /* 3F800000,182A,0dB,invert=0 */
		{ 0x182B, 0x3F800000 }, /* 3F800000,182B,0dB,invert=0 */
		{ 0x182C, 0x00000000 }, /* 00000000,182C,Cutoff,invert=0 */
		{ 0x1830, 0x3F800000 }, /* 3F800000,1830,Through,0dB,fs/2,invert=0 */
		{ 0x1831, 0x00000000 }, /* 00000000,1831,Through,0dB,fs/2,invert=0 */
		{ 0x1832, 0x00000000 }, /* 00000000,1832,Through,0dB,fs/2,invert=0 */
		{ 0x1833, 0x00000000 }, /* 00000000,1833,Through,0dB,fs/2,invert=0 */
		{ 0x1834, 0x00000000 }, /* 00000000,1834,Through,0dB,fs/2,invert=0 */
		{ 0x1835, 0x00000000 }, /* 00000000,1835,Cutoff,invert=0 */
		{ 0x1838, 0x3F800000 }, /* 3F800000,1838,0dB,invert=0 */
		{ 0x1839, 0x3C58B55D }, /* 3C58B55D,1839,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183A, 0x3C58B55D }, /* 3C58B55D,183A,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183B, 0x3F793A55 }, /* 3F793A55,183B,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183C, 0x3C58B55D }, /* 3C58B55D,183C,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183D, 0x3C58B55D }, /* 3C58B55D,183D,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183E, 0x3F793A55 }, /* 3F793A55,183E,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x1900, 0x3F800000 }, /* 3F800000,1900,0dB,invert=0 */
		{ 0x1901, 0x3F800000 }, /* 3F800000,1901,Through,0dB,fs/1,invert=0 */
		{ 0x1902, 0x00000000 }, /* 00000000,1902,Through,0dB,fs/1,invert=0 */
		{ 0x1903, 0x38A8A554 }, /* 38A8A554,1903,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1904, 0x38A8A554 }, /* 38A8A554,1904,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1905, 0x3F7FF576 }, /* 3F7FF576,1905,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1906, 0x00000000 }, /* 00000000,1906,Through,0dB,fs/1,invert=0 */
		{ 0x1907, 0x00000000 }, /* 00000000,1907,Cutoff,invert=0 */
		{ 0x190A, 0x38A8A554 }, /* 38A8A554,190A,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x190B, 0x38A8A554 }, /* 38A8A554,190B,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x190C, 0x3F7FF576 }, /* 3F7FF576,190C,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x190D, 0x3F800000 }, /* 3F800000,190D,0dB,invert=0 */
		{ 0x190E, 0xBF800000 }, /* BF800000,190E,0dB,invert=1 */
		{ 0x190F, 0x3FFF64C1 }, /* 3FFF64C1,190F,6dB,invert=0 */
		{ 0x1910, 0x3F800000 }, /* 3F800000,1910,0dB,invert=0 */
		{ 0x1911, 0x3F800000 }, /* 3F800000,1911,0dB,invert=0 */
		{ 0x1912, 0x3B02C2F2 }, /* 3B02C2F2,1912,Free,fs/2,invert=0 */
		{ 0x1913, 0x00000000 }, /* 00000000,1913,Free,fs/2,invert=0 */
		{ 0x1914, 0x3F7FF700 }, /* 3F7FF700,1914,Free,fs/2,invert=0 */
		{ 0x1915, 0x4074E401 }, /* 4074E401,1915,HBF,90Hz,369.9Hz,12.27dB,fs/2,invert=0 */
		{ 0x1916, 0xC0695A25 }, /* C0695A25,1916,HBF,90Hz,369.9Hz,12.27dB,fs/2,invert=0 */
		{ 0x1917, 0x3F51CF40 }, /* 3F51CF40,1917,HBF,90Hz,369.9Hz,12.27dB,fs/2,invert=0 */
		{ 0x1918, 0x3F800000 }, /* 3F800000,1918,Through,0dB,fs/2,invert=0 */
		{ 0x1919, 0x00000000 }, /* 00000000,1919,Through,0dB,fs/2,invert=0 */
		{ 0x191A, 0x00000000 }, /* 00000000,191A,Through,0dB,fs/2,invert=0 */
		{ 0x191B, 0x00000000 }, /* 00000000,191B,Cutoff,invert=0 */
		{ 0x191C, 0x3F800000 }, /* 3F800000,191C,0dB,invert=0 */
		{ 0x191D, 0x3F800000 }, /* 3F800000,191D,Through,0dB,fs/2,invert=0 */
		{ 0x191E, 0x00000000 }, /* 00000000,191E,Through,0dB,fs/2,invert=0 */
		{ 0x191F, 0x00000000 }, /* 00000000,191F,Through,0dB,fs/2,invert=0 */
		{ 0x1920, 0x37E0DF86 }, /* 37E0DF86,1920,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1921, 0x37E0DF86 }, /* 37E0DF86,1921,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1922, 0x3F7FFC7D }, /* 3F7FFC7D,1922,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1923, 0x37E0DF86 }, /* 37E0DF86,1923,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1924, 0x37E0DF86 }, /* 37E0DF86,1924,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1925, 0x3F7FFC7D }, /* 3F7FFC7D,1925,LPF,0.1Hz,0dB,fs/2,invert=0 */
		{ 0x1926, 0x3F800000 }, /* 3F800000,1926,0dB,invert=0 */
		{ 0x1927, 0xBF800000 }, /* BF800000,1927,0dB,invert=1 */
		{ 0x1928, 0x3F800000 }, /* 3F800000,1928,0dB,invert=0 */
		{ 0x1929, 0x41220A06 }, /* 41220A06,1929,20.11dB,invert=0 */
		{ 0x192A, 0x3F800000 }, /* 3F800000,192A,0dB,invert=0 */
		{ 0x192B, 0x3F800000 }, /* 3F800000,192B,0dB,invert=0 */
		{ 0x192C, 0x00000000 }, /* 00000000,192C,Cutoff,invert=0 */
		{ 0x1930, 0x3F800000 }, /* 3F800000,1930,Through,0dB,fs/2,invert=0 */
		{ 0x1931, 0x00000000 }, /* 00000000,1931,Through,0dB,fs/2,invert=0 */
		{ 0x1932, 0x00000000 }, /* 00000000,1932,Through,0dB,fs/2,invert=0 */
		{ 0x1933, 0x00000000 }, /* 00000000,1933,Through,0dB,fs/2,invert=0 */
		{ 0x1934, 0x00000000 }, /* 00000000,1934,Through,0dB,fs/2,invert=0 */
		{ 0x1935, 0x00000000 }, /* 00000000,1935,Cutoff,invert=0 */
		{ 0x1938, 0x3F800000 }, /* 3F800000,1938,0dB,invert=0 */
		{ 0x1939, 0x3C58B55D }, /* 3C58B55D,1939,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193A, 0x3C58B55D }, /* 3C58B55D,193A,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193B, 0x3F793A55 }, /* 3F793A55,193B,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193C, 0x3C58B55D }, /* 3C58B55D,193C,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193D, 0x3C58B55D }, /* 3C58B55D,193D,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193E, 0x3F793A55 }, /* 3F793A55,193E,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0xFFFF, 0xFFFFFFFF }
	},
	{
		/* VER 03: Invensense_130501A */
		{ 0x1800, 0x3F800000 }, /* 3F800000,1800,0dB,invert=0 */
		{ 0x1801, 0x3F800000 }, /* 3F800000,1801,Through,0dB,fs/1,invert=0 */
		{ 0x1802, 0x00000000 }, /* 00000000,1802,Through,0dB,fs/1,invert=0 */
		{ 0x1803, 0x38C4C035 }, /* 38C4C035,1803,LPF,0.35Hz,0dB,fs/2,invert=0 */
		{ 0x1804, 0x38C4C035 }, /* 38C4C035,1804,LPF,0.35Hz,0dB,fs/2,invert=0 */
		{ 0x1805, 0x3F7FF3B4 }, /* 3F7FF3B4,1805,LPF,0.35Hz,0dB,fs/2,invert=0 */
		{ 0x1806, 0x00000000 }, /* 00000000,1806,Through,0dB,fs/1,invert=0 */
		{ 0x1807, 0x00000000 }, /* 00000000,1807,Cutoff,invert=0 */
		{ 0x180A, 0x38C4C035 }, /* 38C4C035,180A,LPF,0.35Hz,0dB,fs/2,invert=0 */
		{ 0x180B, 0x38C4C035 }, /* 38C4C035,180B,LPF,0.35Hz,0dB,fs/2,invert=0 */
		{ 0x180C, 0x3F7FF3B4 }, /* 3F7FF3B4,180C,LPF,0.35Hz,0dB,fs/2,invert=0 */
		{ 0x180D, 0x3F800000 }, /* 3F800000,180D,0dB,invert=0 */
		{ 0x180E, 0xBF800000 }, /* BF800000,180E,0dB,invert=1 */
		{ 0x180F, 0x3FFF64C1 }, /* 3FFF64C1,180F,6dB,invert=0 */
		{ 0x1810, 0x3F800000 }, /* 3F800000,1810,0dB,invert=0 */
		{ 0x1811, 0x3F800000 }, /* 3F800000,1811,0dB,invert=0 */
		{ 0x1812, 0x3B02C2F2 }, /* 3B02C2F2,1812,Free,fs/2,invert=0 */
		{ 0x1813, 0x00000000 }, /* 00000000,1813,Free,fs/2,invert=0 */
		{ 0x1814, 0x3F7FF700 }, /* 3F7FF700,1814,Free,fs/2,invert=0 */
		{ 0x1815, 0x40EDD564 }, /* 40EDD564,1815,HBF,100Hz,900Hz,19.07dB,fs/2,invert=0 */
		{ 0x1816, 0xC0E16A39 }, /* C0E16A39,1816,HBF,100Hz,900Hz,19.07dB,fs/2,invert=0 */
		{ 0x1817, 0x3F1C7B26 }, /* 3F1C7B26,1817,HBF,100Hz,900Hz,19.07dB,fs/2,invert=0 */
		{ 0x1818, 0x3F800000 }, /* 3F800000,1818,Through,0dB,fs/2,invert=0 */
		{ 0x1819, 0x00000000 }, /* 00000000,1819,Through,0dB,fs/2,invert=0 */
		{ 0x181A, 0x00000000 }, /* 00000000,181A,Through,0dB,fs/2,invert=0 */
		{ 0x181B, 0x00000000 }, /* 00000000,181B,Cutoff,invert=0 */
		{ 0x181C, 0x3F800000 }, /* 3F800000,181C,0dB,invert=0 */
		{ 0x181D, 0x3F800000 }, /* 3F800000,181D,Through,0dB,fs/2,invert=0 */
		{ 0x181E, 0x00000000 }, /* 00000000,181E,Through,0dB,fs/2,invert=0 */
		{ 0x181F, 0x00000000 }, /* 00000000,181F,Through,0dB,fs/2,invert=0 */
		{ 0x1820, 0x38E0DAE5 }, /* 38E0DAE5,1820,LPF,0.4Hz,0dB,fs/2,invert=0 */
		{ 0x1821, 0x38E0DAE5 }, /* 38E0DAE5,1821,LPF,0.4Hz,0dB,fs/2,invert=0 */
		{ 0x1822, 0x3F7FF1F2 }, /* 3F7FF1F2,1822,LPF,0.4Hz,0dB,fs/2,invert=0 */
		{ 0x1823, 0x38E0DAE5 }, /* 38E0DAE5,1823,LPF,0.4Hz,0dB,fs/2,invert=0 */
		{ 0x1824, 0x38E0DAE5 }, /* 38E0DAE5,1824,LPF,0.4Hz,0dB,fs/2,invert=0 */
		{ 0x1825, 0x3F7FF1F2 }, /* 3F7FF1F2,1825,LPF,0.4Hz,0dB,fs/2,invert=0 */
		{ 0x1826, 0x3F800000 }, /* 3F800000,1826,0dB,invert=0 */
		{ 0x1827, 0xBF800000 }, /* BF800000,1827,0dB,invert=1 */
		{ 0x1828, 0x3F800000 }, /* 3F800000,1828,0dB,invert=0 */
		{ 0x1829, 0x41220A06 }, /* 41220A06,1829,20.11dB,invert=0 */
		{ 0x182A, 0x3F800000 }, /* 3F800000,182A,0dB,invert=0 */
		{ 0x182B, 0x3F800000 }, /* 3F800000,182B,0dB,invert=0 */
		{ 0x182C, 0x00000000 }, /* 00000000,182C,Cutoff,invert=0 */
		{ 0x1830, 0x3F800000 }, /* 3F800000,1830,Through,0dB,fs/2,invert=0 */
		{ 0x1831, 0x00000000 }, /* 00000000,1831,Through,0dB,fs/2,invert=0 */
		{ 0x1832, 0x00000000 }, /* 00000000,1832,Through,0dB,fs/2,invert=0 */
		{ 0x1833, 0x00000000 }, /* 00000000,1833,Through,0dB,fs/2,invert=0 */
		{ 0x1834, 0x00000000 }, /* 00000000,1834,Through,0dB,fs/2,invert=0 */
		{ 0x1835, 0x00000000 }, /* 00000000,1835,Cutoff,invert=0 */
		{ 0x1838, 0x3F800000 }, /* 3F800000,1838,0dB,invert=0 */
		{ 0x1839, 0x3C58B55D }, /* 3C58B55D,1839,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183A, 0x3C58B55D }, /* 3C58B55D,183A,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183B, 0x3F793A55 }, /* 3F793A55,183B,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183C, 0x3C58B55D }, /* 3C58B55D,183C,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183D, 0x3C58B55D }, /* 3C58B55D,183D,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183E, 0x3F793A55 }, /* 3F793A55,183E,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x1840, 0x3AAF73A1 }, /* 3A52A7A1,1840,LPF,3Hz,0dB,fs/2,invert=0 */
		{ 0x1841, 0x3AAF73A1 }, /* 3A52A7A1,1841,LPF,3Hz,0dB,fs/2,invert=0 */
		{ 0x1842, 0x3F7F508C }, /* 3F7F96AC,1842,LPF,3Hz,0dB,fs/2,invert=0 */
		{ 0x1850, 0x3AAF73A1 }, /* 3A52A7A1,1850,LPF,3Hz,0dB,fs/2,invert=0 */
		{ 0x1851, 0x3AAF73A1 }, /* 3A52A7A1,1851,LPF,3Hz,0dB,fs/2,invert=0 */
		{ 0x1852, 0x3F7F508C }, /* 3F7F96AC,1852,LPF,3Hz,0dB,fs/2,invert=0 */
		{ 0x1900, 0x3F800000 }, /* 3F800000,1900,0dB,invert=0 */
		{ 0x1901, 0x3F800000 }, /* 3F800000,1901,Through,0dB,fs/1,invert=0 */
		{ 0x1902, 0x00000000 }, /* 00000000,1902,Through,0dB,fs/1,invert=0 */
		{ 0x1903, 0x38C4C035 }, /* 38C4C035,1903,LPF,0.35Hz,0dB,fs/2,invert=0 */
		{ 0x1904, 0x38C4C035 }, /* 38C4C035,1904,LPF,0.35Hz,0dB,fs/2,invert=0 */
		{ 0x1905, 0x3F7FF3B4 }, /* 3F7FF3B4,1905,LPF,0.35Hz,0dB,fs/2,invert=0 */
		{ 0x1906, 0x00000000 }, /* 00000000,1906,Through,0dB,fs/1,invert=0 */
		{ 0x1907, 0x00000000 }, /* 00000000,1907,Cutoff,invert=0 */
		{ 0x190A, 0x38C4C035 }, /* 38C4C035,190A,LPF,0.35Hz,0dB,fs/2,invert=0 */
		{ 0x190B, 0x38C4C035 }, /* 38C4C035,190B,LPF,0.35Hz,0dB,fs/2,invert=0 */
		{ 0x190C, 0x3F7FF3B4 }, /* 3F7FF3B4,190C,LPF,0.35Hz,0dB,fs/2,invert=0 */
		{ 0x190D, 0x3F800000 }, /* 3F800000,190D,0dB,invert=0 */
		{ 0x190E, 0xBF800000 }, /* BF800000,190E,0dB,invert=1 */
		{ 0x190F, 0x3FFF64C1 }, /* 3FFF64C1,190F,6dB,invert=0 */
		{ 0x1910, 0x3F800000 }, /* 3F800000,1910,0dB,invert=0 */
		{ 0x1911, 0x3F800000 }, /* 3F800000,1911,0dB,invert=0 */
		{ 0x1912, 0x3B02C2F2 }, /* 3B02C2F2,1912,Free,fs/2,invert=0 */
		{ 0x1913, 0x00000000 }, /* 00000000,1913,Free,fs/2,invert=0 */
		{ 0x1914, 0x3F7FF700 }, /* 3F7FF700,1914,Free,fs/2,invert=0 */
		{ 0x1915, 0x40EDD564 }, /* 40EDD564,1915,HBF,100Hz,900Hz,19.07dB,fs/2,invert=0 */
		{ 0x1916, 0xC0E16A39 }, /* C0E16A39,1916,HBF,100Hz,900Hz,19.07dB,fs/2,invert=0 */
		{ 0x1917, 0x3F1C7B26 }, /* 3F1C7B26,1917,HBF,100Hz,900Hz,19.07dB,fs/2,invert=0 */
		{ 0x1918, 0x3F800000 }, /* 3F800000,1918,Through,0dB,fs/2,invert=0 */
		{ 0x1919, 0x00000000 }, /* 00000000,1919,Through,0dB,fs/2,invert=0 */
		{ 0x191A, 0x00000000 }, /* 00000000,191A,Through,0dB,fs/2,invert=0 */
		{ 0x191B, 0x00000000 }, /* 00000000,191B,Cutoff,invert=0 */
		{ 0x191C, 0x3F800000 }, /* 3F800000,191C,0dB,invert=0 */
		{ 0x191D, 0x3F800000 }, /* 3F800000,191D,Through,0dB,fs/2,invert=0 */
		{ 0x191E, 0x00000000 }, /* 00000000,191E,Through,0dB,fs/2,invert=0 */
		{ 0x191F, 0x00000000 }, /* 00000000,191F,Through,0dB,fs/2,invert=0 */
		{ 0x1920, 0x38E0DAE5 }, /* 38E0DAE5,1920,LPF,0.4Hz,0dB,fs/2,invert=0 */
		{ 0x1921, 0x38E0DAE5 }, /* 38E0DAE5,1921,LPF,0.4Hz,0dB,fs/2,invert=0 */
		{ 0x1922, 0x3F7FF1F2 }, /* 3F7FF1F2,1922,LPF,0.4Hz,0dB,fs/2,invert=0 */
		{ 0x1923, 0x38E0DAE5 }, /* 38E0DAE5,1923,LPF,0.4Hz,0dB,fs/2,invert=0 */
		{ 0x1924, 0x38E0DAE5 }, /* 38E0DAE5,1924,LPF,0.4Hz,0dB,fs/2,invert=0 */
		{ 0x1925, 0x3F7FF1F2 }, /* 3F7FF1F2,1925,LPF,0.4Hz,0dB,fs/2,invert=0 */
		{ 0x1926, 0x3F800000 }, /* 3F800000,1926,0dB,invert=0 */
		{ 0x1927, 0xBF800000 }, /* BF800000,1927,0dB,invert=1 */
		{ 0x1928, 0x3F800000 }, /* 3F800000,1928,0dB,invert=0 */
		{ 0x1929, 0x41220A06 }, /* 41220A06,1929,20.11dB,invert=0 */
		{ 0x192A, 0x3F800000 }, /* 3F800000,192A,0dB,invert=0 */
		{ 0x192B, 0x3F800000 }, /* 3F800000,192B,0dB,invert=0 */
		{ 0x192C, 0x00000000 }, /* 00000000,192C,Cutoff,invert=0 */
		{ 0x1930, 0x3F800000 }, /* 3F800000,1930,Through,0dB,fs/2,invert=0 */
		{ 0x1931, 0x00000000 }, /* 00000000,1931,Through,0dB,fs/2,invert=0 */
		{ 0x1932, 0x00000000 }, /* 00000000,1932,Through,0dB,fs/2,invert=0 */
		{ 0x1933, 0x00000000 }, /* 00000000,1933,Through,0dB,fs/2,invert=0 */
		{ 0x1934, 0x00000000 }, /* 00000000,1934,Through,0dB,fs/2,invert=0 */
		{ 0x1935, 0x00000000 }, /* 00000000,1935,Cutoff,invert=0 */
		{ 0x1938, 0x3F800000 }, /* 3F800000,1938,0dB,invert=0 */
		{ 0x1939, 0x3C58B55D }, /* 3C58B55D,1939,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193A, 0x3C58B55D }, /* 3C58B55D,193A,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193B, 0x3F793A55 }, /* 3F793A55,193B,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193C, 0x3C58B55D }, /* 3C58B55D,193C,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193D, 0x3C58B55D }, /* 3C58B55D,193D,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193E, 0x3F793A55 }, /* 3F793A55,193E,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x1940, 0x3AAF73A1 }, /* 3A52A7A1,1940,LPF,3Hz,0dB,fs/2,invert=0 */
		{ 0x1941, 0x3AAF73A1 }, /* 3A52A7A1,1941,LPF,3Hz,0dB,fs/2,invert=0 */
		{ 0x1942, 0x3F7F508C }, /* 3F7F96AC,1942,LPF,3Hz,0dB,fs/2,invert=0 */
		{ 0x1950, 0x3AAF73A1 }, /* 3A52A7A1,1950,LPF,3Hz,0dB,fs/2,invert=0 */
		{ 0x1951, 0x3AAF73A1 }, /* 3A52A7A1,1951,LPF,3Hz,0dB,fs/2,invert=0 */
		{ 0x1952, 0x3F7F508C }, /* 3F7F96AC,1952,LPF,3Hz,0dB,fs/2,invert=0 */
		{ 0xFFFF, 0xFFFFFFFF }
	},
	{
		/* VER 04 */
		{ 0x1800, 0x3F800000 }, /* 3F800000,1800,0dB,invert=0 */
		{ 0x1801, 0x3C3F00A9 }, /* 3C3F00A9,1801,LPF,44Hz,0dB,fs/2,invert=0 */
		{ 0x1802, 0x3F7A07FB }, /* 3F7A07FB,1802,LPF,44Hz,0dB,fs/2,invert=0 */
		{ 0x1803, 0x38A8A554 }, /* 38A8A554,1803,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1804, 0x38A8A554 }, /* 38A8A554,1804,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1805, 0x3F7FF576 }, /* 3F7FF576,1805,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1806, 0x3C3F00A9 }, /* 3C3F00A9,1806,LPF,44Hz,0dB,fs/2,invert=0 */
		{ 0x1807, 0x00000000 }, /* 00000000,1807,Cutoff,invert=0 */
		{ 0x180A, 0x38A8A554 }, /* 38A8A554,180A,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x180B, 0x38A8A554 }, /* 38A8A554,180B,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x180C, 0x3F7FF576 }, /* 3F7FF576,180C,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x180D, 0x3F800000 }, /* 3F800000,180D,0dB,invert=0 */
		{ 0x180E, 0xBF800000 }, /* BF800000,180E,0dB,invert=1 */
		{ 0x180F, 0x3FFF64C1 }, /* 3FFF64C1,180F,6dB,invert=0 */
		{ 0x1810, 0x3F800000 }, /* 3F800000,1810,0dB,invert=0 */
		{ 0x1811, 0x3F800000 }, /* 3F800000,1811,0dB,invert=0 */
		{ 0x1812, 0x3B02C2F2 }, /* 3B02C2F2,1812,Free,fs/2,invert=0 */
		{ 0x1813, 0x00000000 }, /* 00000000,1813,Free,fs/2,invert=0 */
		{ 0x1814, 0x3F7FFD80 }, /* 3F7FFD80,1814,Free,fs/2,invert=0 */
		{ 0x1815, 0x428C7352 }, /* 428C7352,1815,HBF,24Hz,3000Hz,42dB,fs/2,invert=0 */
		{ 0x1816, 0xC28AA79E }, /* C28AA79E,1816,HBF,24Hz,3000Hz,42dB,fs/2,invert=0 */
		{ 0x1817, 0x3DDE3847 }, /* 3DDE3847,1817,HBF,24Hz,3000Hz,42dB,fs/2,invert=0 */
		{ 0x1818, 0x3F231C22 }, /* 3F231C22,1818,LBF,40Hz,50Hz,-2dB,fs/2,invert=0 */
		{ 0x1819, 0xBF1ECB8E }, /* BF1ECB8E,1819,LBF,40Hz,50Hz,-2dB,fs/2,invert=0 */
		{ 0x181A, 0x3F7A916B }, /* 3F7A916B,181A,LBF,40Hz,50Hz,-2dB,fs/2,invert=0 */
		{ 0x181B, 0x00000000 }, /* 00000000,181B,Cutoff,invert=0 */
		{ 0x181C, 0x3F800000 }, /* 3F800000,181C,0dB,invert=0 */
		{ 0x181D, 0x3F800000 }, /* 3F800000,181D,Through,0dB,fs/2,invert=0 */
		{ 0x181E, 0x00000000 }, /* 00000000,181E,Through,0dB,fs/2,invert=0 */
		{ 0x181F, 0x00000000 }, /* 00000000,181F,Through,0dB,fs/2,invert=0 */
		{ 0x1820, 0x3F75C43F }, /* 3F75C43F,1820,LBF,2.4Hz,2.5Hz,0dB,fs/2,invert=0 */
		{ 0x1821, 0xBF756FF8 }, /* BF756FF8,1821,LBF,2.4Hz,2.5Hz,0dB,fs/2,invert=0 */
		{ 0x1822, 0x3F7FABB9 }, /* 3F7FABB9,1822,LBF,2.4Hz,2.5Hz,0dB,fs/2,invert=0 */
		{ 0x1823, 0x3F800000 }, /* 3F800000,1823,Through,0dB,fs/2,invert=0 */
		{ 0x1824, 0x00000000 }, /* 00000000,1824,Through,0dB,fs/2,invert=0 */
		{ 0x1825, 0x00000000 }, /* 00000000,1825,Through,0dB,fs/2,invert=0 */
		{ 0x1826, 0x00000000 }, /* 00000000,1826,Cutoff,invert=0 */
		{ 0x1827, 0x3F800000 }, /* 3F800000,1827,0dB,invert=0 */
		{ 0x1828, 0x3F800000 }, /* 3F800000,1828,0dB,invert=0 */
		{ 0x1829, 0x41400000 }, /* 41400000,1829,21.5836dB,invert=0 */
		{ 0x182A, 0x3F800000 }, /* 3F800000,182A,0dB,invert=0 */
		{ 0x182B, 0x3F800000 }, /* 3F800000,182B,0dB,invert=0 */
		{ 0x182C, 0x00000000 }, /* 00000000,182C,Cutoff,invert=0 */
		{ 0x1830, 0x3D1E56E0 }, /* 3D1E56E0,1830,LPF,300Hz,0dB,fs/1,invert=0 */
		{ 0x1831, 0x3D1E56E0 }, /* 3D1E56E0,1831,LPF,300Hz,0dB,fs/1,invert=0 */
		{ 0x1832, 0x3F6C3524 }, /* 3F6C3524,1832,LPF,300Hz,0dB,fs/1,invert=0 */
		{ 0x1833, 0x00000000 }, /* 00000000,1833,LPF,300Hz,0dB,fs/1,invert=0 */
		{ 0x1834, 0x00000000 }, /* 00000000,1834,LPF,300Hz,0dB,fs/1,invert=0 */
		{ 0x1835, 0x00000000 }, /* 00000000,1835,Cutoff,invert=0 */
		{ 0x1838, 0x3F800000 }, /* 3F800000,1838,0dB,invert=0 */
		{ 0x1839, 0x3C58B55D }, /* 3C58B55D,1839,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183A, 0x3C58B55D }, /* 3C58B55D,183A,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183B, 0x3F793A55 }, /* 3F793A55,183B,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183C, 0x3C58B55D }, /* 3C58B55D,183C,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183D, 0x3C58B55D }, /* 3C58B55D,183D,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x183E, 0x3F793A55 }, /* 3F793A55,183E,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x1840, 0x38A8A554 }, /* 38A8A554,1840,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1841, 0x38A8A554 }, /* 38A8A554,1841,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1842, 0x3F7FF576 }, /* 3F7FF576,1842,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1850, 0x38A8A554 }, /* 38A8A554,1850,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1851, 0x38A8A554 }, /* 38A8A554,1851,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1852, 0x3F7FF576 }, /* 3F7FF576,1852,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1900, 0x3F800000 }, /* 3F800000,1900,0dB,invert=0 */
		{ 0x1901, 0x3C3F00A9 }, /* 3C3F00A9,1901,LPF,44Hz,0dB,fs/2,invert=0 */
		{ 0x1902, 0x3F7A07FB }, /* 3F7A07FB,1902,LPF,44Hz,0dB,fs/2,invert=0 */
		{ 0x1903, 0x38A8A554 }, /* 38A8A554,1903,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1904, 0x38A8A554 }, /* 38A8A554,1904,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1905, 0x3F7FF576 }, /* 3F7FF576,1905,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1906, 0x3C3F00A9 }, /* 3C3F00A9,1906,LPF,44Hz,0dB,fs/2,invert=0 */
		{ 0x1907, 0x00000000 }, /* 00000000,1907,Cutoff,invert=0 */
		{ 0x190A, 0x38A8A554 }, /* 38A8A554,190A,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x190B, 0x38A8A554 }, /* 38A8A554,190B,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x190C, 0x3F7FF576 }, /* 3F7FF576,190C,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x190D, 0x3F800000 }, /* 3F800000,190D,0dB,invert=0 */
		{ 0x190E, 0xBF800000 }, /* BF800000,190E,0dB,invert=1 */
		{ 0x190F, 0x3FFF64C1 }, /* 3FFF64C1,190F,6dB,invert=0 */
		{ 0x1910, 0x3F800000 }, /* 3F800000,1910,0dB,invert=0 */
		{ 0x1911, 0x3F800000 }, /* 3F800000,1911,0dB,invert=0 */
		{ 0x1912, 0x3B02C2F2 }, /* 3B02C2F2,1912,Free,fs/2,invert=0 */
		{ 0x1913, 0x00000000 }, /* 00000000,1913,Free,fs/2,invert=0 */
		{ 0x1914, 0x3F7FFD80 }, /* 3F7FFD80,1914,Free,fs/2,invert=0 */
		{ 0x1915, 0x428C7352 }, /* 428C7352,1915,HBF,24Hz,3000Hz,42dB,fs/2,invert=0 */
		{ 0x1916, 0xC28AA79E }, /* C28AA79E,1916,HBF,24Hz,3000Hz,42dB,fs/2,invert=0 */
		{ 0x1917, 0x3DDE3847 }, /* 3DDE3847,1917,HBF,24Hz,3000Hz,42dB,fs/2,invert=0 */
		{ 0x1918, 0x3F231C22 }, /* 3F231C22,1918,LBF,40Hz,50Hz,-2dB,fs/2,invert=0 */
		{ 0x1919, 0xBF1ECB8E }, /* BF1ECB8E,1919,LBF,40Hz,50Hz,-2dB,fs/2,invert=0 */
		{ 0x191A, 0x3F7A916B }, /* 3F7A916B,191A,LBF,40Hz,50Hz,-2dB,fs/2,invert=0 */
		{ 0x191B, 0x00000000 }, /* 00000000,191B,Cutoff,invert=0 */
		{ 0x191C, 0x3F800000 }, /* 3F800000,191C,0dB,invert=0 */
		{ 0x191D, 0x3F800000 }, /* 3F800000,191D,Through,0dB,fs/2,invert=0 */
		{ 0x191E, 0x00000000 }, /* 00000000,191E,Through,0dB,fs/2,invert=0 */
		{ 0x191F, 0x00000000 }, /* 00000000,191F,Through,0dB,fs/2,invert=0 */
		{ 0x1920, 0x3F75C43F }, /* 3F75C43F,1920,LBF,2.4Hz,2.5Hz,0dB,fs/2,invert=0 */
		{ 0x1921, 0xBF756FF8 }, /* BF756FF8,1921,LBF,2.4Hz,2.5Hz,0dB,fs/2,invert=0 */
		{ 0x1922, 0x3F7FABB9 }, /* 3F7FABB9,1922,LBF,2.4Hz,2.5Hz,0dB,fs/2,invert=0 */
		{ 0x1923, 0x3F800000 }, /* 3F800000,1923,Through,0dB,fs/2,invert=0 */
		{ 0x1924, 0x00000000 }, /* 00000000,1924,Through,0dB,fs/2,invert=0 */
		{ 0x1925, 0x00000000 }, /* 00000000,1925,Through,0dB,fs/2,invert=0 */
		{ 0x1926, 0x00000000 }, /* 00000000,1926,Cutoff,invert=0 */
		{ 0x1927, 0x3F800000 }, /* 3F800000,1927,0dB,invert=0 */
		{ 0x1928, 0x3F800000 }, /* 3F800000,1928,0dB,invert=0 */
		{ 0x1929, 0x41400000 }, /* 41400000,1929,21.5836dB,invert=0 */
		{ 0x192A, 0x3F800000 }, /* 3F800000,192A,0dB,invert=0 */
		{ 0x192B, 0x3F800000 }, /* 3F800000,192B,0dB,invert=0 */
		{ 0x192C, 0x00000000 }, /* 00000000,192C,Cutoff,invert=0 */
		{ 0x1930, 0x3D1E56E0 }, /* 3D1E56E0,1930,LPF,300Hz,0dB,fs/1,invert=0 */
		{ 0x1931, 0x3D1E56E0 }, /* 3D1E56E0,1931,LPF,300Hz,0dB,fs/1,invert=0 */
		{ 0x1932, 0x3F6C3524 }, /* 3F6C3524,1932,LPF,300Hz,0dB,fs/1,invert=0 */
		{ 0x1933, 0x00000000 }, /* 00000000,1933,LPF,300Hz,0dB,fs/1,invert=0 */
		{ 0x1934, 0x00000000 }, /* 00000000,1934,LPF,300Hz,0dB,fs/1,invert=0 */
		{ 0x1935, 0x00000000 }, /* 00000000,1935,Cutoff,invert=0 */
		{ 0x1938, 0x3F800000 }, /* 3F800000,1938,0dB,invert=0 */
		{ 0x1939, 0x3C58B55D }, /* 3C58B55D,1939,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193A, 0x3C58B55D }, /* 3C58B55D,193A,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193B, 0x3F793A55 }, /* 3F793A55,193B,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193C, 0x3C58B55D }, /* 3C58B55D,193C,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193D, 0x3C58B55D }, /* 3C58B55D,193D,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x193E, 0x3F793A55 }, /* 3F793A55,193E,LPF,100Hz,0dB,fs/1,invert=0 */
		{ 0x1940, 0x38A8A554 }, /* 38A8A554,1940,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1941, 0x38A8A554 }, /* 38A8A554,1941,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1942, 0x3F7FF576 }, /* 3F7FF576,1942,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1950, 0x38A8A554 }, /* 38A8A554,1950,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1951, 0x38A8A554 }, /* 38A8A554,1951,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0x1952, 0x3F7FF576 }, /* 3F7FF576,1952,LPF,0.3Hz,0dB,fs/2,invert=0 */
		{ 0xFFFF, 0xFFFFFFFF }
	}
};


static void version_info(void)
{
	UcVerHig = (unsigned char)(StCalDat.UsVerDat >> 8); /* System Version */
	UcVerLow = (unsigned char)(StCalDat.UsVerDat);      /* Filter Version */

	if (UcVerHig == 0xFF)  /* If System Version Info not exist */
		UcVerHig = 0x00;

	if (UcVerLow == 0xFF)  /* If System Version Info not exist */
		UcVerLow = 0x00;
}

static void init_clk(void)
{
	reg_write_addr(CLKON,0x13); /* 0x020B [-|-|CmCalClkOn|CMGifClkOn|CmPezClkOn|CmEepClkOn|CmSrvClkOn|CmPwmClkOn] */
}

static void init_io_port(void)
{
	/*select IOP signal*/
	reg_write_addr(IOP0SEL, 0x00); /* 0x0230 [1:0] 00: DGMOSI, 01: HPS_CTL0, 1x: IOP0 */
	reg_write_addr(IOP3SEL, 0x01); /* 0x0233 [5:4] 00: MONA, 01: MONB, 10: MONC, 11: MOND */
	/* [1:0] 00: DGINT, 01: MON, 1x: IOP3 */
	reg_write_addr(IOP4SEL, 0x00); /* 0x0234 [5:4] 00: MONA, 01: MONB, 10: MONC, 11: MOND */
	/* [1:0] 00: BUSY1/EPSIIF, 01: MON, 1x: IOP4 */
	reg_write_addr(IOP5SEL, 0x21); /* 0x0235 [5:4] 00: MONA, 01: MONB, 10: MONC, 11: MOND */
	/* [1:0] 00: BUSY2, 01: MON, 1x: IOP5 */
	reg_write_addr(IOP6SEL, 0x11); /* 0x0236 [5:4] 00: MONA, 01: MONB, 10: MONC, 11: MOND */
	/* [1:0] 00: EPSIIF, 01: MON, 1x: IOP6 */
	reg_write_addr(SRMODE, 0x02); /* 0x0251 [1] 0: SRAM DL ON, 1: OFF */
	/* [0] 0: USE SRAM OFF, 1: ON */
}

static int acc_wait(unsigned char UcTrgDat)
{
	unsigned char UcFlgVal = 1;
	unsigned char UcCntPla = 0;

	do {
		reg_read_addr(GRACC, &UcFlgVal);
		UcFlgVal &= UcTrgDat;
		UcCntPla++;
	} while (UcFlgVal && (UcCntPla < ACCWIT_POLLING_LIMIT_A));

	if (UcCntPla == ACCWIT_POLLING_LIMIT_A)
		return OIS_FW_POLLING_FAIL;

	return OIS_FW_POLLING_PASS;
}

static int init_digital_gyro(void)
{
	unsigned char UcRegBak;
	unsigned char UcRamIni0, UcRamIni1, UcCntPla, UcCntPlb;

	UcCntPla = 0;
	UcCntPlb = 0;

	/*Gyro Filter Setting*/
	reg_write_addr(GGADON, 0x01);   /* 0x011C [- | - | - | CmSht2PanOff][- | - | CmGadOn(1:0)] */
	reg_write_addr(GGADSMPT, 0x0E); /* 0x011F */
	/*Set to Command Mode*/
	reg_write_addr(GRSEL, 0x01);    /* 0x0380 [- | - | - | -][- | SRDMOE | OISMODE | COMMODE] */

	/*Digital Gyro Read settings*/
	reg_write_addr(GRINI, 0x80);    /* 0x0381 [PARA_REG | AXIS7EN | AXIS4EN | -][LSBF | SLOWMODE | I2CMODE | -] */

	/* IDG-2021 Register Write Max1MHz */
	reg_read_addr(GIFDIV, &UcRegBak);
	reg_write_addr(GIFDIV, 0x04);   /* 48MHz / 4 = 12MHz */
	reg_write_addr(GRINI, 0x84);    /* SPI Clock = Slow Mode 12MHz / 4 / 4 = 750KHz */

	/* Gyro Clock Setting */
	reg_write_addr(GRADR0, 0x6B);  /* 0x0383 Set USER CONTROL */
	reg_write_addr(GSETDT, 0x01);  /* 0x038A Set Write Data */
	reg_write_addr(GRACC, 0x10);   /* 0x0382 [ADRPLUS(1:0) | - | WR1B][- | RD4B | RD2B | RD1B] */

	if (acc_wait(0x10) == OIS_FW_POLLING_FAIL)
		return OIS_FW_POLLING_FAIL; /* Digital Gyro busy wait */

	UcRamIni0 = 0x02;
	do {
		reg_write_addr(GRACC, 0x01);         /* 0x0382 Set 1Byte Read Trigger ON */
		if (acc_wait(0x01) == OIS_FW_POLLING_FAIL)
			return OIS_FW_POLLING_FAIL; /* Digital Gyro busy wait */
		reg_read_addr(GRADT0H, &UcRamIni0);  /* 0x0390 */
		UcCntPla++;
	} while ((UcRamIni0 & 0x02) && (UcCntPla < INIDGY_POLLING_LIMIT_A));

	if (UcCntPla == INIDGY_POLLING_LIMIT_A)
		return OIS_FW_POLLING_FAIL;

	with_time(2);

	reg_write_addr(GRADR0, 0x1B);           /* 0x0383 Set GYRO_CONFIG */
	reg_write_addr(GSETDT, (FS_SEL << 3));  /* 0x038A Set Write Data:FS_SEL 2; 0x10: */
	reg_write_addr(GRACC, 0x10);            /* 0x0382 Set Trigger ON */

	if (acc_wait(0x10) == OIS_FW_POLLING_FAIL)
		return OIS_FW_POLLING_FAIL;    /* Digital Gyro busy wait */

	reg_write_addr(GRADR0, 0x6A);  /* 0x0383 Set USER CONTROL */
	reg_write_addr(GSETDT, 0x11);  /* 0x038A Set Write Data */
	reg_write_addr(GRACC, 0x10);   /* 0x0382 [ADRPLUS(1:0) | - | WR1B][- | RD4B | RD2B | RD1B] */

	if (acc_wait(0x10) == OIS_FW_POLLING_FAIL)
		return OIS_FW_POLLING_FAIL;     /* Digital Gyro busy wait */

	UcRamIni1 = 0x01;
	do {
		reg_write_addr(GRACC, 0x01);         /* 0x0382 Set 1Byte Read Trigger ON */
		if (acc_wait(0x01) == OIS_FW_POLLING_FAIL)
			return OIS_FW_POLLING_FAIL; /* Digital Gyro busy wait */
		reg_read_addr(GRADT0H, &UcRamIni1);  /* 0x0390 */
		UcCntPlb++;
	} while ((UcRamIni1 & 0x01) && (UcCntPlb < INIDGY_POLLING_LIMIT_B));

	if (UcCntPlb == INIDGY_POLLING_LIMIT_B)
		return OIS_FW_POLLING_FAIL;

	reg_write_addr(GIFDIV, UcRegBak); /* 48MHz / 3 = 16MHz */
	reg_write_addr(GRINI, 0x80);      /* SPI Clock = 16MHz / 4 = 4MHz */

	/* Gyro Signal Output Select */
	reg_write_addr(GRADR0, 0x43);     /* 0x0383 Set Gyro XOUT H~L */
	reg_write_addr(GRADR1, 0x45);     /* 0x0384 Set Gyro YOUT H~L */

	/* Start OIS Reading */
	reg_write_addr(GRSEL, 0x02);      /* 0x0380 [- | - | - | -][- | SRDMOE | OISMODE | COMMODE] */

	return OIS_FW_POLLING_PASS;
}

static void init_mon(void)
{
	reg_write_addr(PWMMONFC, 0x00);   /* 0x00F4 */
	reg_write_addr(DAMONFC, 0x81);    /* 0x00F5 */

	reg_write_addr(MONSELA, 0x57);    /* 0x0270 */
	reg_write_addr(MONSELB, 0x58);    /* 0x0271 */
	reg_write_addr(MONSELC, 0x56);    /* 0x0272 */
	reg_write_addr(MONSELD, 0x63);    /* 0x0273 */
}

static void drv_sw(unsigned char Ucdrv_sw)
{
	if (Ucdrv_sw == ON)
		reg_write_addr(DRVFC, 0xE3); /* 0x0070 MODE=2,Drvier Block Ena=1,FullMode=1 */
	else
		reg_write_addr(DRVFC, 0x00); /* 0x0070 Drvier Block Ena=0 */
}

static void init_srv(void)
{
	reg_write_addr(LXEQEN, 0x00);      /* 0x0084 */
	reg_write_addr(LYEQEN, 0x00);      /* 0x008E */

	ram_write_addr(ADHXOFF, 0x0000);   /* 0x1102 */
	ram_write_addr(ADSAD4OFF, 0x0000); /* 0x110E */
	ram_write_addr(HXINOD, 0x0000);    /* 0x1127 */
	ram_write_addr(HXDCIN, 0x0000);    /* 0x1126 */
	ram_write_addr(HXSEPT1, 0x0000);   /* 0x1123 */
	ram_write_addr(HXSEPT2, 0x0000);   /* 0x1124 */
	ram_write_addr(HXSEPT3, 0x0000);   /* 0x1125 */
	ram_write_addr(LXDOBZ, 0x0000);    /* 0x114A */
	ram_write_addr(LXFZF, 0x0000);     /* 0x114B */
	ram_write_addr(LXFZB, 0x0000);     /* 0x1156 */
	ram_write_addr(LXDX, 0x0000);      /* 0x1148 */
	ram_write_addr(LXLMT, 0x7FFF);     /* 0x1157 */
	ram_write_addr(LXLMT2, 0x7FFF);    /* 0x1158 */
	ram_write_addr(LXLMTSD, 0x0000);   /* 0x1159 */
	ram_write_addr(PLXOFF, 0x0000);    /* 0x115B */
	ram_write_addr(LXDODAT, 0x0000);   /* 0x115A */

	ram_write_addr(ADHYOFF, 0x0000);   /* 0x1105 */
	ram_write_addr(HYINOD, 0x0000);    /* 0x1167 */
	ram_write_addr(HYDCIN, 0x0000);    /* 0x1166 */
	ram_write_addr(HYSEPT1, 0x0000);   /* 0x1163 */
	ram_write_addr(HYSEPT2, 0x0000);   /* 0x1164 */
	ram_write_addr(HYSEPT3, 0x0000);   /* 0x1165 */
	ram_write_addr(LYDOBZ, 0x0000);    /* 0x118A */
	ram_write_addr(LYFZF, 0x0000);     /* 0x118B */
	ram_write_addr(LYFZB, 0x0000);     /* 0x1196 */
	ram_write_addr(LYDX, 0x0000);      /* 0x1188 */
	ram_write_addr(LYLMT, 0x7FFF);     /* 0x1197 */
	ram_write_addr(LYLMT2, 0x7FFF);    /* 0x1198 */
	ram_write_addr(LYLMTSD, 0x0000);   /* 0x1199 */
	ram_write_addr(PLYOFF, 0x0000);    /* 0x119B */
	ram_write_addr(LYDODAT, 0x0000);   /* 0x119A */

	ram_write_addr(LXOLMT, 0x2C00);    /* 0x121A: 165mA Limiter for CVL Mode */
	ram_write_addr(LYOLMT, 0x2C00);    /* 0x121B: 165mA Limiter for CVL Mode */
	reg_write_addr(LXEQFC2, 0x09);     /* 0x0083 Linear Mode ON */
	reg_write_addr(LYEQFC2, 0x09);     /* 0x008D */

	/* Calculation flow X: Y1->X1 Y: X2->Y2 */
	reg_write_addr(LCXFC, (unsigned char)0x00);         /* 0x0001 High-order function X function setting */
	reg_write_addr(LCYFC, (unsigned char)0x00);         /* 0x0006 High-order function Y function setting */

	reg_write_addr(LCY1INADD, (unsigned char)LXDOIN);   /* 0x0007 High-order function Y1 input selection */
	reg_write_addr(LCY1OUTADD, (unsigned char)DLY00);   /* 0x0008 High-order function Y1 output selection */
	reg_write_addr(LCX1INADD, (unsigned char)DLY00);    /* 0x0002 High-order function X1 input selection */
	reg_write_addr(LCX1OUTADD, (unsigned char)LXADOIN); /* 0x0003 High-order function X1 output selection */

	reg_write_addr(LCX2INADD, (unsigned char)LYDOIN);   /* 0x0004 High-order function X2 input selection */
	reg_write_addr(LCX2OUTADD, (unsigned char)DLY01);   /* 0x0005 High-order function X2 output selection */
	reg_write_addr(LCY2INADD, (unsigned char)DLY01);    /* 0x0009 High-order function Y2 input selection */
	reg_write_addr(LCY2OUTADD, (unsigned char)LYADOIN); /* 0x000A High-order function Y2 output selection */

	/* (0.5468917X^3+0.3750114X)*(0.5468917X^3+0.3750114X) 6.5ohm */
	ram_write_addr(LCY1A0, 0x0000);    /* 0x12F2 0 */
	ram_write_addr(LCY1A1, 0x4600);    /* 0x12F3 1 */
	ram_write_addr(LCY1A2, 0x0000);    /* 0x12F4 2 */
	ram_write_addr(LCY1A3, 0x3000);    /* 0x12F5 3 */
	ram_write_addr(LCY1A4, 0x0000);    /* 0x12F6 4 */
	ram_write_addr(LCY1A5, 0x0000);    /* 0x12F7 5 */
	ram_write_addr(LCY1A6, 0x0000);    /* 0x12F8 6 */

	ram_write_addr(LCX1A0, 0x0000);    /* 0x12D2 0 */
	ram_write_addr(LCX1A1, 0x4600);    /* 0x12D3 1 */
	ram_write_addr(LCX1A2, 0x0000);    /* 0x12D4 2 */
	ram_write_addr(LCX1A3, 0x3000);    /* 0x12D5 3 */
	ram_write_addr(LCX1A4, 0x0000);    /* 0x12D6 4 */
	ram_write_addr(LCX1A5, 0x0000);    /* 0x12D7 5 */
	ram_write_addr(LCX1A6, 0x0000);    /* 0x12D8 6 */

	ram_write_addr(LCX2A0, 0x0000);    /* 0x12D9 0 */
	ram_write_addr(LCX2A1, 0x4600);    /* 0x12DA 1 */
	ram_write_addr(LCX2A2, 0x0000);    /* 0x12DB 2 */
	ram_write_addr(LCX2A3, 0x3000);    /* 0x12DC 3 */
	ram_write_addr(LCX2A4, 0x0000);    /* 0x12DD 4 */
	ram_write_addr(LCX2A5, 0x0000);    /* 0x12DE 5 */
	ram_write_addr(LCX2A6, 0x0000);    /* 0x12DF 6 */

	ram_write_addr(LCY2A0, 0x0000);    /* 0x12F9 0 */
	ram_write_addr(LCY2A1, 0x4600);    /* 0x12FA 1 */
	ram_write_addr(LCY2A2, 0x0000);    /* 0x12FB 2 */
	ram_write_addr(LCY2A3, 0x3000);    /* 0x12FC 3 */
	ram_write_addr(LCY2A4, 0x0000);    /* 0x12FD 4 */
	ram_write_addr(LCY2A5, 0x0000);    /* 0x12FE 5 */
	ram_write_addr(LCY2A6, 0x0000);    /* 0x12FF 6 */

	reg_write_addr(GDPX1INADD, 0x00);  /* 0x00A5 Default Setting */
	reg_write_addr(GDPX1OUTADD, 0x00); /* 0x00A6 General Data Pass Output Cut Off */
	reg_write_addr(GDPX2INADD, 0x00);  /* 0x00A7 Default Setting */
	reg_write_addr(GDPX2OUTADD, 0x00); /* 0x00A8 General Data Pass Output Cut Off */

    /* Gyro Filter Interface */
	reg_write_addr(GYINFC, 0x00);      /* 0x00DA LXGZB,LYGZB Input Cut Off, 0 Sampling Delay, Down Sampling 1/1 */

    /* Sin Wave Generater */
	reg_write_addr(SWEN, 0x08);        /* 0x00DB Sin Wave Generate OFF, Sin Wave Setting */
	reg_write_addr(SWFC2, 0x08);       /* 0x00DE SWC = 0 */

	/* Delay RAM Monitor */
	reg_write_addr(MDLY1ADD, 0x10);    /* 0x00E5 Delay Monitor1 */
	reg_write_addr(MDLY2ADD, 0x11);    /* 0x00E6 Delay Monitor2 */

   /* Delay RAM Clear */
	reg_write_addr(DLYCLR, 0xFF);      /* 0x00EE Delay RAM All Clear */
	with_time(1);
	reg_write_addr(DLYCLR2, 0xEC);     /* 0x00EF Delay RAM All Clear */
	with_time(1);
	reg_write_addr(DLYCLR, 0x00);      /* 0x00EE CLR disable */

	/* Hall Amp... */
	reg_write_addr(RTXADD, 0x00);      /* 0x00CE Cal OFF */
	reg_write_addr(RTYADD, 0x00);      /* 0x00E8 Cal OFF */

	/* PWM Signal Generate */
	drv_sw(OFF);                   /* 0x0070 Driver Block Ena=0 */
	reg_write_addr(DRVFC2, 0x40);      /* 0x0068 PriDriver:Slope, Driver:DeadTime 12.5ns */

	reg_write_addr(PWMFC, 0x5C);       /* 0x0075 VREF, PWMCLK/64, MODE1, 12Bit Accuracy */
	reg_write_addr(PWMPERIODX, 0x00);  /* 0x0062 */
	reg_write_addr(PWMPERIODY, 0x00);  /* 0x0063 */

	reg_write_addr(PWMA, 0x00);        /* 0x0074 PWM X/Y standby */
	reg_write_addr(PWMDLY1, 0x03);     /* 0x0076 X Phase Delay Setting */
	reg_write_addr(PWMDLY2, 0x03);     /* 0x0077 Y Phase Delay Setting */

	reg_write_addr(LNA, 0xC0);         /* 0x0078 Low Noise mode enable */
	reg_write_addr(LNFC, 0x02);        /* 0x0079 */
	reg_write_addr(LNSMTHX, 0x80);     /* 0x007A */
	reg_write_addr(LNSMTHY, 0x80);     /* 0x007B */

	/* Flag Monitor */
	reg_write_addr(FLGM, 0xCC);        /* 0x00F8 BUSY2 Output ON */
	reg_write_addr(FLGIST, 0xCC);      /* 0x00F9 Interrupt Clear */
	reg_write_addr(FLGIM2, 0xF8);      /* 0x00FA BUSY2 Output ON */
	reg_write_addr(FLGIST2, 0xF8);     /* 0x00FB Interrupt Clear */

	/* Function Setting */
	reg_write_addr(FCSW, 0x00);        /* 0x00F6 2Axis Input, PWM Mode, X,Y Axis Reverse OFF */
	reg_write_addr(FCSW2, 0x00);       /* 0x00F7 X,Y Axis Invert OFF, PWM Synchronous, A/D Over Sampling ON */

	/* Srv Smooth start */
	ram_write_addr(HXSMSTP, 0x0400);   /* 0x1120 */
	ram_write_addr(HYSMSTP, 0x0400);   /* 0x1160 */

	reg_write_addr(SSSFC1, 0x43);      /* 0x0098 0.68ms * 8times = 5.46ms */
	reg_write_addr(SSSFC2, 0x03);      /* 0x0099 1.36ms * 3 = 4.08ms */
	reg_write_addr(SSSFC3, 0x50);      /* 0x009A 1.36ms */

	reg_write_addr(STBB, 0x00);        /* 0x0260 All standby */
}

static int clear_gyro(unsigned char UcClrFil, unsigned char UcClrMod)
{
	unsigned char UcRamClr;
	unsigned char UcCntPla = 0;

	/* Select Filter to clear*/
	reg_write_addr(GRAMDLYMOD, UcClrFil); /* 0x011B [- | - | - | P][T | L | H | I] */

	/* Enable Clear*/
	reg_write_addr(GRAMINITON, UcClrMod); /* 0x0103 [- | - | - | -][- | - | Clr | Clr] */

	/* Check RAM Clear complete*/
	do {
		reg_read_addr(GRAMINITON, &UcRamClr);
		UcRamClr &= 0x03;
		UcCntPla++;
	} while ((UcRamClr != 0x00) && (UcCntPla < CLRGYR_POLLING_LIMIT_A));

	if (UcCntPla == CLRGYR_POLLING_LIMIT_A)
		return OIS_FW_POLLING_FAIL;

	return OIS_FW_POLLING_PASS;
}

static void set_pan_tilt_mode(unsigned char UcPnTmod)
{
	switch (UcPnTmod) {
	case OFF:
		reg_write_addr(GPANON, 0x00); /* 0x0109 X,Y Pan/Tilt Function OFF */
		break;
	case ON:
		reg_write_addr(GPANON, 0x11); /* 0x0109 X,Y Pan/Tilt Function ON */
		break;
	}
}

static void init_gyro(void)
{
	reg_write_addr(GEQON, 0x00);       /* 0x0100 [- | - | - | -][- | - | - | CmEqOn] */

	/*Initialize Gyro RAM*/
	clear_gyro(0x00, 0x03);

	/*Gyro Filter Setting*/
	reg_write_addr(GGADON, 0x01);     /* 0x011C [- | - | - | CmSht2PanOff][- | - | CmGadOn(1:0)] */
	reg_write_addr(GGADSMPT, 0x0E);   /* 0x011F */

	/* Limiter */
	ram_write_32addr(gxlmt1L, 0x00000000); /* 0x18B0 */
	ram_write_32addr(gxlmt1H, 0x3F800000); /* 0x18B1 */
	ram_write_32addr(gxlmt2L, 0x3B16BB99); /* 0x18B2 0.0023 */
	ram_write_32addr(gxlmt2H, 0x3F800000); /* 0x18B3 */

	ram_write_32addr(gylmt1L, 0x00000000); /* 0x19B0 */
	ram_write_32addr(gylmt1H, 0x3F800000); /* 0x19B1 */
	ram_write_32addr(gylmt2L, 0x3B16BB99); /* 0x19B2 0.0023 */
	ram_write_32addr(gylmt2H, 0x3F800000); /* 0x19B3 */

	/* Limiter3 */
	ram_write_32addr(gxlmt3H0, 0x3E800000); /* 0x18B4 */
	ram_write_32addr(gylmt3H0, 0x3E800000); /* 0x19B4 Limiter = 0.25, 0.7deg */
	ram_write_32addr(gxlmt3H1, 0x3E800000); /* 0x18B5 */
	ram_write_32addr(gylmt3H1, 0x3E800000); /* 0x19B5 */

	ram_write_32addr(gxlmt4H0, GYRLMT_S1);  /* 0x1808 X Axis Limiter4 High Threshold 0 */
	ram_write_32addr(gylmt4H0, GYRLMT_S1);  /* 0x1908 Y Axis Limiter4 High Threshold 0 */

	ram_write_32addr(gxlmt4H1, GYRLMT_S2);  /* 0x1809 X Axis Limiter4 High Threshold 1 */
	ram_write_32addr(gylmt4H1, GYRLMT_S2);  /* 0x1909 Y Axis Limiter4 High Threshold 1 */

	/* Monitor Circuit */
	reg_write_addr(GDLYMON10, 0xF5);        /* 0x0184 */
	reg_write_addr(GDLYMON11, 0x01);        /* 0x0185 */
	reg_write_addr(GDLYMON20, 0xF5);        /* 0x0186 */
	reg_write_addr(GDLYMON21, 0x00);        /* 0x0187 */
	ram_write_32addr(gdm1g, 0x3F800000);    /* 0x18AC */
	ram_write_32addr(gdm2g, 0x3F800000);    /* 0x19AC */

	/* Pan/Tilt parameter */
	reg_write_addr(GPANADDA, 0x14);         /* 0x0130 GXH1Z2/GYH1Z2 */
	reg_write_addr(GPANADDB, 0x0E);         /* 0x0131 GXI3Z/GYI3Z */

	/* Threshold */
	ram_write_32addr(SttxHis, 0x00000000);      /* 0x183F */
	ram_write_32addr(SttyHis, 0x00000000);      /* 0x193F */
	ram_write_32addr(SttxaL, 0x00000000);       /* 0x18AE */
	ram_write_32addr(SttxbL, 0x00000000);       /* 0x18BE */
	ram_write_32addr(Sttx12aM, GYRA12_MID_DEG); /* 0x184F */
	ram_write_32addr(Sttx12aH, GYRA12_HGH_DEG); /* 0x185F */
	ram_write_32addr(Sttx12bM, GYRB12_MID);     /* 0x186F */
	ram_write_32addr(Sttx12bH, GYRB12_HGH);     /* 0x187F */
	ram_write_32addr(Sttx34aM, GYRA34_MID_DEG); /* 0x188F */
	ram_write_32addr(Sttx34aH, GYRA34_HGH_DEG); /* 0x189F */
	ram_write_32addr(Sttx34bM, GYRB34_MID);     /* 0x18AF */
	ram_write_32addr(Sttx34bH, GYRB34_HGH);     /* 0x18BF */
	ram_write_32addr(SttyaL, 0x00000000);       /* 0x19AE */
	ram_write_32addr(SttybL, 0x00000000);       /* 0x19BE */
	ram_write_32addr(Stty12aM, GYRA12_MID_DEG); /* 0x194F */
	ram_write_32addr(Stty12aH, GYRA12_HGH_DEG); /* 0x195F */
	ram_write_32addr(Stty12bM, GYRB12_MID);     /* 0x196F */
	ram_write_32addr(Stty12bH, GYRB12_HGH);     /* 0x197F */
	ram_write_32addr(Stty34aM, GYRA34_MID_DEG); /* 0x198F */
	ram_write_32addr(Stty34aH, GYRA34_HGH_DEG); /* 0x199F */
	ram_write_32addr(Stty34bM, GYRB34_MID);     /* 0x19AF */
	ram_write_32addr(Stty34bH, GYRB34_HGH);     /* 0x19BF */

	/* Phase Transition Setting */
	reg_write_addr(GPANSTT31JUG0, 0x01);        /* 0x0142 */
	reg_write_addr(GPANSTT31JUG1, 0x00);        /* 0x0143 */
	reg_write_addr(GPANSTT13JUG0, 0x00);        /* 0x0148 */
	reg_write_addr(GPANSTT13JUG1, 0x07);        /* 0x0149 */

	/* State Timer */

	reg_write_addr(GPANSTT1LEVTMR, 0x00);       /* 0x0160 */

	/* Control filter */
	reg_write_addr(GPANTRSON0, 0x01);           /* 0x0132: gxgain/gygain, gxistp/gyistp */
	reg_write_addr(GPANTRSON1, 0x1C);           /* 0x0133: I Filter Control */

	/* State Setting */
	reg_write_addr(GPANSTTSETGAIN, 0x10);       /* 0x0155 */
	reg_write_addr(GPANSTTSETISTP, 0x10);       /* 0x0156 */
	reg_write_addr(GPANSTTSETI1FTR, 0x10);      /* 0x0157 */
	reg_write_addr(GPANSTTSETI2FTR, 0x10);      /* 0x0158 */

	/* State2,4 Step Time Setting */
	reg_write_addr(GPANSTT2TMR0, 0xEA);         /* 0x013C */
	reg_write_addr(GPANSTT2TMR1, 0x00);         /* 0x013D */
	reg_write_addr(GPANSTT4TMR0, 0x92);         /* 0x013E */
	reg_write_addr(GPANSTT4TMR1, 0x04);         /* 0x013F */

	reg_write_addr(GPANSTTXXXTH, 0x0F);         /* 0x015D */

	reg_write_addr(GPANSTTSETILHLD, 0x00);      /* 0x0168 */

	ram_write_32addr(gxlevmid, TRI_LEVEL);      /* 0x182D Low Th */
	ram_write_32addr(gxlevhgh, TRI_HIGH);       /* 0x182E Hgh Th */
	ram_write_32addr(gylevmid, TRI_LEVEL);      /* 0x192D Low Th */
	ram_write_32addr(gylevhgh, TRI_HIGH);       /* 0x192E Hgh Th */
	ram_write_32addr(gxadjmin, XMINGAIN);       /* 0x18BA Low gain */
	ram_write_32addr(gxadjmax, XMAXGAIN);       /* 0x18BB Hgh gain */
	ram_write_32addr(gxadjdn, XSTEPDN);         /* 0x18BC -step */
	ram_write_32addr(gxadjup, XSTEPUP);         /* 0x18BD +step */
	ram_write_32addr(gyadjmin, YMINGAIN);       /* 0x19BA Low gain */
	ram_write_32addr(gyadjmax, YMAXGAIN);       /* 0x19BB Hgh gain */
	ram_write_32addr(gyadjdn, YSTEPDN);         /* 0x19BC -step */
	ram_write_32addr(gyadjup, YSTEPUP);         /* 0x19BD +step */

	reg_write_addr(GLEVGXADD, (unsigned char)XMONADR); /* 0x0120 Input signal */
	reg_write_addr(GLEVGYADD, (unsigned char)YMONADR); /* 0x0124 Input signal */
	reg_write_addr(GLEVTMR, TIMEBSE);          /* 0x0128 Base Time */
	reg_write_addr(GLEVTMRLOWGX, TIMELOW);     /* 0x0121 X Low Time */
	reg_write_addr(GLEVTMRMIDGX, TIMEMID);     /* 0x0122 X Mid Time */
	reg_write_addr(GLEVTMRHGHGX, TIMEHGH);     /* 0x0123 X Hgh Time */
	reg_write_addr(GLEVTMRLOWGY, TIMELOW);     /* 0x0125 Y Low Time */
	reg_write_addr(GLEVTMRMIDGY, TIMEMID);     /* 0x0126 Y Mid Time */
	reg_write_addr(GLEVTMRHGHGY, TIMEHGH);     /* 0x0127 Y Hgh Time */
	reg_write_addr(GADJGANADD, (unsigned char)GANADR); /* 0x012A control address */
	reg_write_addr(GADJGANGO, 0x00);           /* 0x0108 manual off */

	set_pan_tilt_mode(OFF);                  /* Pan/Tilt OFF */
}

static int init_hll_filter(void)
{
	unsigned short UsAryIda, UsAryIdb;

	/* Hall&Gyro Register Parameter Setting */
	UsAryIda = 0;
	while (CsHalReg[UcVerLow][UsAryIda].UsRegAdd != 0xFFFF) {
		reg_write_addr(CsHalReg[UcVerLow][UsAryIda].UsRegAdd,
			CsHalReg[UcVerLow][UsAryIda].UcRegDat);
		UsAryIda++;
		if (UsAryIda > HALREGTAB)
			return OIS_FW_POLLING_FAIL;
	}

	/* Hall Filter Parameter Setting */
	UsAryIdb = 0;
	while (CsHalFil[UcVerLow][UsAryIdb].UsRamAdd != 0xFFFF) {
		if (CsHalFil[UcVerLow][UsAryIdb].UsRamAdd < gag)
			ram_write_addr(CsHalFil[UcVerLow][UsAryIdb].UsRamAdd,
				CsHalFil[UcVerLow][UsAryIdb].UsRamDat);
		UsAryIdb++;
		if (UsAryIdb > HALFILTAB)
			return OIS_FW_POLLING_FAIL;
	}

	if ((unsigned char)(StCalDat.UsVerDat) <= (unsigned char)0x01) /* X Reverse */
		ram_write_addr(plxg, 0x8001);

	return OIS_FW_POLLING_PASS;
}

static int init_gyro_filter(void)
{
	unsigned short UsAryIda;

	/* Gyro Filter Parameter Setting */
	UsAryIda = 0;

	while (CsGyrFil[UcVerLow][UsAryIda].UsRamAdd != 0xFFFF) {
		if ((CsGyrFil[UcVerLow][UsAryIda].UsRamAdd & 0xFEFF) < gxi2a_a)
			ram_write_32addr(CsGyrFil[UcVerLow][UsAryIda].UsRamAdd,
				CsGyrFil[UcVerLow][UsAryIda].UlRamDat);
		UsAryIda++;
		if (UsAryIda > GYRFILTAB)
			return OIS_FW_POLLING_FAIL;
	}
	return OIS_FW_POLLING_PASS;
}

static void auto_gain_ctrl_sw(unsigned char UcModeSw)
{
	if (UcModeSw == OFF) {
		reg_write_addr(GADJGANGXMOD, 0x00); /* 0x0108 Gain Down */
		reg_write_addr(GADJGANGYMOD, 0x00); /* 0x0108 Gain Down */
		reg_write_addr(GADJGANGO, 0x11);    /* 0x0108 Gain Down */
	} else {
		reg_write_addr(GADJGANGO, 0x00);    /* 0x0108 Gain Up */
		reg_write_addr(GADJGANGXMOD, 0xA7); /* 0x0108 Gain Down */
		reg_write_addr(GADJGANGYMOD, 0xA7); /* 0x0108 Gain Down */
	}
}

static void init_adjust(void)
{
	reg_write_addr(CMSDAC, BIAS_CUR); /* 0x0261 Hall Dac Current */
	reg_write_addr(OPGSEL, AMP_GAIN); /* 0x0262 Hall Amp Gain */

	/* Hall Xaxis Bias,Offset */
	if ((StCalDat.UsAdjCompF == 0x0000) ||
		(StCalDat.UsAdjCompF & (EXE_HXADJ - EXE_END))) {
		ram_write_addr(DAHLXO, DAHLXO_INI); /* 0x1114 */
		ram_write_addr(DAHLXB, DAHLXB_INI); /* 0x1115 */
		ram_write_addr(ADHXOFF, 0x0000);    /* 0x1102 */
	} else {
		ram_write_addr(DAHLXO, StCalDat.StHalAdj.UsHlxOff);  /* 0x1114 */
		ram_write_addr(DAHLXB, StCalDat.StHalAdj.UsHlxGan);  /* 0x1115 */
		ram_write_addr(ADHXOFF, StCalDat.StHalAdj.UsAdxOff); /* 0x1102 */
	}

	/* Hall Yaxis Bias,Offset */
	if ((StCalDat.UsAdjCompF == 0x0000) ||
		(StCalDat.UsAdjCompF & (EXE_HYADJ - EXE_END))) {
		ram_write_addr(DAHLYO, DAHLYO_INI); /* 0x1116 */
		ram_write_addr(DAHLYB, DAHLYB_INI); /* 0x1117 */
		ram_write_addr(ADHYOFF, 0x0000);    /* 0x1105 */
	} else {
		ram_write_addr(DAHLYO, StCalDat.StHalAdj.UsHlyOff);  /* 0x1116 */
		ram_write_addr(DAHLYB, StCalDat.StHalAdj.UsHlyGan);  /* 0x1117 */
		ram_write_addr(ADHYOFF, StCalDat.StHalAdj.UsAdyOff); /* 0x1105 */
	}

	/* Hall Xaxis Loop Gain */
	if ((StCalDat.UsAdjCompF == 0x0000) ||
		(StCalDat.UsAdjCompF & (EXE_LXADJ - EXE_END)))
		ram_write_addr(lxgain, LXGAIN_INI); /* 0x132A */
	else
		ram_write_addr(lxgain, StCalDat.StLopGan.UsLxgVal); /* 0x132A */

	/* Hall Yaxis Loop Gain */
	if ((StCalDat.UsAdjCompF == 0x0000) ||
		(StCalDat.UsAdjCompF & (EXE_LYADJ - EXE_END)))
		ram_write_addr(lygain, LYGAIN_INI); /* 0x136A */
	else
		ram_write_addr(lygain, StCalDat.StLopGan.UsLygVal); /* 0x136A */

	/* Lens Center */
	/* X axis Lens Center Offset Read & Setting */
	if ((StCalDat.StLenCen.UsLsxVal != 0x0000) &&
		(StCalDat.StLenCen.UsLsxVal != 0xffff))
		UsCntXof = StCalDat.StLenCen.UsLsxVal; /* Set Lens center X value */
	else
		UsCntXof = MECCEN_X; /* Clear Lens center X value */
	ram_write_addr(HXINOD, UsCntXof); /* 0x1127 */

	/* Y axis Lens Center Offset Read & Setting */
	if ((StCalDat.StLenCen.UsLsyVal != 0x0000) &&
		(StCalDat.StLenCen.UsLsyVal != 0xffff))
		UsCntYof = StCalDat.StLenCen.UsLsyVal; /* Set Lens center Y value */
	else
		UsCntYof = MECCEN_Y; /* Clear Lens center Y value */
	ram_write_addr(HYINOD, UsCntYof); /* 0x1167 */

	/* Gyro Xaxis Offset */
	if ((StCalDat.StGvcOff.UsGxoVal == 0x0000) ||
		(StCalDat.StGvcOff.UsGxoVal == 0xffff)) {
		ram_write_addr(ADGXOFF, 0x0000); /* 0x1108 */
		reg_write_addr(IZAH, DGYRO_OFST_XH); /* 0x03A0 Set Offset High byte */
		reg_write_addr(IZAL, DGYRO_OFST_XL); /* 0x03A1 Set Offset Low byte */
	} else {
		ram_write_addr(ADGXOFF, 0x0000);     /* 0x1108 */
		reg_write_addr(IZAH, (unsigned char)(StCalDat.StGvcOff.UsGxoVal >> 8)); /* 0x03A0 Set Offset High byte */
		reg_write_addr(IZAL, (unsigned char)(StCalDat.StGvcOff.UsGxoVal));      /* 0x03A1 Set Offset Low byte */
	}

	/* Gyro Yaxis Offset */
	if ((StCalDat.StGvcOff.UsGyoVal == 0x0000) ||
		(StCalDat.StGvcOff.UsGyoVal == 0xffff)) {
		ram_write_addr(ADGYOFF, 0x0000); /* 0x110B */
		reg_write_addr(IZBH, DGYRO_OFST_YH); /* 0x03A2 Set Offset High byte */
		reg_write_addr(IZBL, DGYRO_OFST_YL); /* 0x03A3 Set Offset Low byte */
	} else {
		ram_write_addr(ADGYOFF, 0x0000); /* 0x110B */
		reg_write_addr(IZBH, (unsigned char)(StCalDat.StGvcOff.UsGyoVal >> 8)); /* 0x03A2 Set Offset High byte */
		reg_write_addr(IZBL, (unsigned char)(StCalDat.StGvcOff.UsGyoVal));      /* 0x03A3 Set Offset Low byte */
	}

	/* Gyro Xaxis Gain */
	if ((StCalDat.UlGxgVal != 0x00000000) &&
		(StCalDat.UlGxgVal != 0xffffffff))
		ram_write_32addr(gxzoom, StCalDat.UlGxgVal); /* 0x1828 Gyro X axis Gain adjusted value */
	else
		ram_write_32addr(gxzoom, GXGAIN_INI); /* 0x1828 Gyro X axis Gain adjusted initial value */

	/* Gyro Yaxis Gain */
	if ((StCalDat.UlGygVal != 0x00000000) &&
		(StCalDat.UlGygVal != 0xffffffff))
		ram_write_32addr(gyzoom, StCalDat.UlGygVal); /* 0x1928 Gyro Y axis Gain adjusted value */
	else
		ram_write_32addr(gyzoom, GXGAIN_INI); /* 0x1928 Gyro Y axis Gain adjusted initial value */

	/* OSC Clock value */
	if (((unsigned char)StCalDat.UsOscVal != 0x00) &&
		((unsigned char)StCalDat.UsOscVal != 0xff))
		reg_write_addr(OSCSET, (unsigned char)((unsigned char)StCalDat.UsOscVal | 0x01)); /* 0x0264 */
	else
		reg_write_addr(OSCSET, OSC_INI); /* 0x0264 */

	ram_write_addr(hxinog, 0x8001); /* 0x1128 back up initial value */
	ram_write_addr(hyinog, 0x8001); /* 0x1168 back up initial value */

	reg_write_addr(STBB, 0x0F);     /* 0x0260 [- | - | - | -][STBOPAY | STBOPAX | STBDAC | STBADC] */

	reg_write_addr(LXEQEN, 0x45);   /* 0x0084 */
	reg_write_addr(LYEQEN, 0x45);   /* 0x008E */

	ram_write_32addr(gxistp_1, 0x00000000);
	ram_write_32addr(gyistp_1, 0x00000000);

	/* I Filter X: 1s */
	ram_write_32addr(gxi1a_1, 0x38A8A554); /* 0.3Hz */
	ram_write_32addr(gxi1b_1, 0xB3E6A3C6); /* Down */
	ram_write_32addr(gxi1c_1, 0x33E6A3C6); /* Up */

	ram_write_32addr(gxi1a_a, 0x38A8A554); /* 0.3Hz */
	ram_write_32addr(gxi1b_a, 0xB3E6A3C6); /* Down */
	ram_write_32addr(gxi1c_a, 0x33E6A3C6); /* Up */

	ram_write_32addr(gxi1a_b, 0x3AAF73A1); /* 5Hz */
	ram_write_32addr(gxi1b_b, 0xB3E6A3C6); /* Down */
	ram_write_32addr(gxi1c_b, 0x3F800000); /* Up */

	ram_write_32addr(gxi1a_c, 0x38A8A554); /* 0.3Hz */
	ram_write_32addr(gxi1b_c, 0xB3E6A3C6); /* Down */
	ram_write_32addr(gxi1c_c, 0x33E6A3C6); /* Up */

	/* I Filter Y */
	ram_write_32addr(gyi1a_1, 0x38A8A554); /* 0.3Hz */
	ram_write_32addr(gyi1b_1, 0xB3E6A3C6); /* Down */
	ram_write_32addr(gyi1c_1, 0x33E6A3C6); /* Up */

	ram_write_32addr(gyi1a_a, 0x38A8A554); /* 0.3Hz */
	ram_write_32addr(gyi1b_a, 0xB3E6A3C6); /* Down */
	ram_write_32addr(gyi1c_a, 0x33E6A3C6); /* Up */

	ram_write_32addr(gyi1a_b, 0x3AAF73A1); /* 5Hz */
	ram_write_32addr(gyi1b_b, 0xB3E6A3C6); /* Down */
	ram_write_32addr(gyi1c_b, 0x3F800000); /* Up */

	ram_write_32addr(gyi1a_c, 0x38A8A554); /* 0.3Hz */
	ram_write_32addr(gyi1b_c, 0xB3E6A3C6); /* Down */
	ram_write_32addr(gyi1c_c, 0x33E6A3C6); /* Up */

	/* gxgain: 0.4s */
	ram_write_32addr(gxl4a_1, 0x3F800000); /* 1 */
	ram_write_32addr(gxl4b_1, 0xB9DFB23C); /* Down */
	ram_write_32addr(gxl4c_1, 0x39DFB23C); /* Up */
	ram_write_32addr(gxl4a_a, 0x3F800000); /* 1 */
	ram_write_32addr(gxl4b_a, 0xB9DFB23C); /* Down */
	ram_write_32addr(gxl4c_a, 0x39DFB23C); /* Up */
	ram_write_32addr(gxl4a_b, 0x00000000); /* Cut Off */
	ram_write_32addr(gxl4b_b, 0xBF800000); /* Down */
	ram_write_32addr(gxl4c_b, 0x39DFB23C); /* Up */
	ram_write_32addr(gxl4a_c, 0x3F800000); /* 1 */
	ram_write_32addr(gxl4b_c, 0xB9DFB23C); /* Down */
	ram_write_32addr(gxl4c_c, 0x39DFB23C); /* Up */

	/* gygain */
	ram_write_32addr(gyl4a_1, 0x3F800000); /* 1 */
	ram_write_32addr(gyl4b_1, 0xB9DFB23C); /* Down */
	ram_write_32addr(gyl4c_1, 0x39DFB23C); /* Up */
	ram_write_32addr(gyl4a_a, 0x3F800000); /* 1 */
	ram_write_32addr(gyl4b_a, 0xB9DFB23C); /* Down */
	ram_write_32addr(gyl4c_a, 0x39DFB23C); /* Up */
	ram_write_32addr(gyl4a_b, 0x00000000); /* Cut Off */
	ram_write_32addr(gyl4b_b, 0xBF800000); /* Down */
	ram_write_32addr(gyl4c_b, 0x39DFB23C); /* Up */
	ram_write_32addr(gyl4a_c, 0x3F800000); /* 1 */
	ram_write_32addr(gyl4b_c, 0xB9DFB23C); /* Down */
	ram_write_32addr(gyl4c_c, 0x39DFB23C); /* Up */

	/* gxistp: 0.2s */
	ram_write_32addr(gxgyro_1, 0x00000000); /* Cut Off */
	ram_write_32addr(gxgain_1, 0xBF800000); /* Down */
	ram_write_32addr(gxistp_1, 0x3F800000); /* Up */
	ram_write_32addr(gxgyro_a, 0x00000000); /* Cut Off */
	ram_write_32addr(gxgain_a, 0xBF800000); /* Down */
	ram_write_32addr(gxistp_a, 0x3F800000); /* Up */
	ram_write_32addr(gxgyro_b, 0x37EC6C50); /* -91dB */
	ram_write_32addr(gxgain_b, 0xBF800000); /* Down */
	ram_write_32addr(gxistp_b, 0x3F800000); /* Up */
	ram_write_32addr(gxgyro_c, 0x00000000); /* Cut Off */
	ram_write_32addr(gxgain_c, 0xBF800000); /* Down */
	ram_write_32addr(gxistp_c, 0x3F800000); /* Up */

	/* gyistp */
	ram_write_32addr(gygyro_1, 0x00000000); /* Cut Off */
	ram_write_32addr(gygain_1, 0xBF800000); /* Down */
	ram_write_32addr(gyistp_1, 0x3F800000); /* Up */
	ram_write_32addr(gygyro_a, 0x00000000); /* Cut Off */
	ram_write_32addr(gygain_a, 0xBF800000); /* Down */
	ram_write_32addr(gyistp_a, 0x3F800000); /* Up */
	ram_write_32addr(gygyro_b, 0x37EC6C50); /* -91dB */
	ram_write_32addr(gygain_b, 0xBF800000); /* Down */
	ram_write_32addr(gyistp_b, 0x3F800000); /* Up */
	ram_write_32addr(gygyro_c, 0x00000000); /* Cut Off */
	ram_write_32addr(gygain_c, 0xBF800000); /* Down */
	ram_write_32addr(gyistp_c, 0x3F800000); /* Up */

	/* exe function */
	auto_gain_ctrl_sw(OFF); /* Auto Gain Control Mode OFF */

	drv_sw(ON); /* 0x0070 Driver Mode setting */

	reg_write_addr(GEQON, 0x01);       /* 0x0100 [- | - | - | -][- | - | - | CmEqOn] */
	reg_write_addr(GPANFILMOD, 0x01);  /* 0x0167 */
	set_pan_tilt_mode(ON);           /* Pan/Tilt ON */
	reg_write_addr(GPANSTTFRCE, 0x44); /* 0x010A */
	reg_write_addr(GLSEL, 0x04);       /* 0x017A */

	reg_write_addr(GHCHR, 0x11);       /* 0x017B */

	ram_write_32addr(gxl2a_2, 0x00000000); /* 0x1860 0 */
	ram_write_32addr(gxl2b_2, 0x3D829952); /* 0x1861 0.063769 */
	ram_write_32addr(gyl2a_2, 0x00000000); /* 0x1960 0 */
	ram_write_32addr(gyl2b_2, 0x3D829952); /* 0x1961 0.063769 */

	ram_write_32addr(gxl2c_2, 0xBA9CD414); /* 0x1862 -0.001196506 3F7FF800 */
	ram_write_32addr(gyl2c_2, 0xBA9CD414); /* 0x1962 -0.001196506 3F7FF800 */

	ram_write_32addr(gxh1c_2, 0x3F7FFD80); /* 0x18A2 */
	ram_write_32addr(gyh1c_2, 0x3F7FFD80); /* 0x19A2 */

	reg_write_addr(GPANSTTFRCE, 0x11);  /* 0x010A */
}

static void srv_con(unsigned char UcDirSel, unsigned char UcSwcCon)
{
	if (UcSwcCon) {
		if (!UcDirSel)   /* X Direction */
			reg_write_addr(LXEQEN, 0xC5);    /* 0x0084 LXSW = ON */
		else             /* Y Direction */
			reg_write_addr(LYEQEN, 0xC5);    /* 0x008E LYSW = ON */
	} else {
		if (!UcDirSel) { /* X Direction */
			reg_write_addr(LXEQEN, 0x45);    /* 0x0084 LXSW = OFF */
			ram_write_addr(LXDODAT, 0x0000); /* 0x115A */
		} else {         /* Y Direction */
			reg_write_addr(LYEQEN, 0x45);    /* 0x008E LYSW = OFF */
			ram_write_addr(LYDODAT, 0x0000); /* 0x119A */
		}
	}
}

static void stanby_on(void)
{
	unsigned char UcRegValx, UcRegValy; /* Registor value */

	reg_read_addr(LXEQEN, &UcRegValx); /* 0x0084 */
	reg_read_addr(LYEQEN, &UcRegValy); /* 0x008E */
	if (((UcRegValx & 0x80) != 0x80) && ((UcRegValy & 0x80) != 0x80)) {
		reg_write_addr(SSSEN, 0x88); /* 0x0097 Smooth Start enable */

		srv_con(X_DIR, ON);
		srv_con(Y_DIR, ON);
	} else {
		srv_con(X_DIR, ON);
		srv_con(Y_DIR, ON);
	}
}

static unsigned char return_center(unsigned char UcCmdPar)
{
	unsigned char UcCmdSts;

	UcCmdSts = EXE_END;

	if (!UcCmdPar) {               /* X,Y Centering */
		stanby_on();
	} else if (UcCmdPar == 0x01) { /* X Centering Only */
		srv_con(X_DIR, ON);         /* X only Servo ON */
		srv_con(Y_DIR, OFF);
	} else if (UcCmdPar == 0x02) { /* Y Centering Only */
		srv_con(X_DIR, OFF);        /* Y only Servo ON */
		srv_con(Y_DIR, ON);
	}

	return (UcCmdSts);
}

static void s2_process(unsigned char uc_mode)
{
	ram_write_32addr(gxh1c, 0x3F7FFD00);  /* 0x1814 */
	ram_write_32addr(gyh1c, 0x3F7FFD00);  /* 0x1914 */

	if (uc_mode == 1) {  /* Capture Mode */
		/* HPF Through Setting */
		reg_write_addr(G2NDCEFON0, 0x03);  /* 0x0106 I Filter Control */
	} else {   /*Video Mode*/
		/* HPF Setting */
		reg_write_addr(G2NDCEFON0, 0x00);  /* 0x0106 */
	}
}

static void gyro_control(unsigned char Ucgyro_control)
{
	/* Return HPF Setting */
	reg_write_addr(GSHTON, 0x00);  /* 0x0104 */

	if (Ucgyro_control) {  /* Gyro ON */
		ram_write_addr(lxggf, 0x7fff);         /* 0x1308 */
		ram_write_addr(lyggf, 0x7fff);         /* 0x1348 */
		ram_write_32addr(gxi1b_1, 0xBF800000); /* Down */
		ram_write_32addr(gyi1b_1, 0xBF800000); /* Down */

		ram_write_32addr(gxi1b_1, 0xB3E6A3C6); /* Down */
		ram_write_32addr(gyi1b_1, 0xB3E6A3C6); /* Down */
		reg_write_addr(GPANSTTFRCE, 0x00);     /* 0x010A */
		auto_gain_ctrl_sw(ON);            /* Auto Gain Control Mode ON */
	} else {        /* Gyro OFF */
		/* Gain3 Register */
		auto_gain_ctrl_sw(OFF);           /* Auto Gain Control Mode OFF */
	}

	s2_process(OFF); /*Go to Video Mode*/
}

static void ois_enable(void)
{
	gyro_control(ON); /* Servo ON */
}

static void ois_diable(void)
{
	gyro_control(OFF);
	ram_write_addr(lxggf, 0x0000); /* 0x1308 */
	ram_write_addr(lyggf, 0x0000); /* 0x1348 */
}

static void vs_mode_convert(unsigned char UcVstmod)
{
	if (UcVstmod) { /* Cam Mode Convert */
		ram_write_32addr(gxl2a_2, 0x00000000); /* 0x1860 0 */
		ram_write_32addr(gxl2b_2, 0x3E06FD65); /* 0x1861 0.131826 */
		ram_write_32addr(gyl2a_2, 0x00000000); /* 0x1960 0 */
		ram_write_32addr(gyl2b_2, 0x3E06FD65); /* 0x1961 0.131826 */
		ram_write_32addr(gxl2c_2, 0xBB894028); /* 0x1862 -0.004188556 3F7FEC00 */
		ram_write_32addr(gyl2c_2, 0xBB894028); /* 0x1962 -0.004188556 3F7FEC00 */
		reg_write_addr(GPANSTTFRCE, 0x11);     /* 0x010A */
	} else {  /* Still Mode Convert */
		ram_write_32addr(gxl2a_2, 0x00000000); /* 0x1860 0 */
		ram_write_32addr(gxl2b_2, 0x3D829952); /* 0x1861 0.063769 */
		ram_write_32addr(gyl2a_2, 0x00000000); /* 0x1960 0 */
		ram_write_32addr(gyl2b_2, 0x3D829952); /* 0x1961 0.063769 */
		ram_write_32addr(gxl2c_2, 0xBA9CD414); /* 0x1862 -0.001196506 3F7FF800 */
		ram_write_32addr(gyl2c_2, 0xBA9CD414); /* 0x1962 -0.001196506 3F7FF800 */
		reg_write_addr(GPANSTTFRCE, 0x00);     /* 0x010A */
	}
}

