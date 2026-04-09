# ISG1321 Camera Configuration Changes

## Date: 2026-04-08

## Overview
Changes made to configure ISG1321 (MIA1321) camera for 8-bit output and 720p@120fps operation on Luckfox Pico Zero (RV1106).

---

## 1. Driver: mia1321.c

**Path:** `sysdrv/source/kernel/drivers/media/i2c/mia1321.c`

### 1.1 Bit Depth Changes (10-bit → 8-bit)
| Mode | Register | Old Value | New Value |
|------|----------|-----------|-----------|
| 1080p@60fps | 0x011d | 0x00 (10BIT) | **0x01** (8BIT) |
| 1080p@117fps | 0x011d | 0x00 (10BIT) | **0x01** (8BIT) |
| 720p@120fps | 0x011d | 0x00 (10BIT) | **0x01** (8BIT) |

### 1.2 Mode 0: 1080p@60fps
```c
// Line 479 - Changed from 10-bit to 8-bit
.bus_fmt = MEDIA_BUS_FMT_SGRBG8_1X8,  // was SGRBG10_1X10
```

### 1.3 Mode 1: 1080p@117fps
```c
// Line 494 - Changed from 10-bit to 8-bit
.bus_fmt = MEDIA_BUS_FMT_SGRBG8_1X8,  // was SGRBG10_1X10
```

### 1.4 Mode 2: 720p@120fps (New Mode)
```c
// Lines 499-513 - Completely modified
{
    .width = 1280,
    .height = 720,
    .max_fps = {
        .numerator = 10000,
        .denominator = 1200000,  // 120fps
    },
    .exp_def = 0x0052,
    .hts_def = 0x0a68,
    .vts_def = 0x04b0,
    .bus_fmt = MEDIA_BUS_FMT_SGRBG8_1X8,
    .reg_list = mia1321_linear_120_1280x720_regs,
    .hdr_mode = NO_HDR,
    .vc[PAD0] = V4L2_MBUS_CSI2_CHANNEL_0,
},
```

### 1.5 New Register Config: mia1321_linear_120_1280x720_regs
- **Location:** Lines 371-464
- **Purpose:** 720p@120fps register sequence
- **Key registers:**
  - 0x011d = 0x01 (8-bit)
  - 0x00bf = 0x00 (was 0x05)
  - 0x004a-0x0053 = Frame timing for 120fps

---

## 2. rkipc Config: rkipc-mia1321-100w.ini

**Path:** `project/app/rkipc/rkipc/src/rv1106_ipc/rkipc-mia1321-100w.ini`

### Changes:
| Setting | Old Value | New Value |
|---------|-----------|-----------|
| max_height | 1080 | 720 |
| height | 1080 | 720 |
| src_frame_rate_num | 60 | **120** |
| dst_frame_rate_num | 60 | **120** |
| target_rate | 0 | **4096** |
| fps | 60 | **120** |
| storage.0 enable | 0 | 1 |
| file_duration | 60 | 30 |

---

## 3. BoardConfig: BoardConfig-EMMC-Buildroot-RV1106_Luckfox_Pico_Zero-IPC.mk

**Path:** `project/cfg/BoardConfig_IPC/BoardConfig-EMMC-Buildroot-RV1106_Luckfox_Pico_Zero-IPC.mk`

### Change:
```diff
- export RK_POST_OVERLAY="overlay-luckfox-config overlay-luckfox-buildroot-init overlay-luckfox-buildroot-shadow"
+ export RK_POST_OVERLAY="overlay-luckfox-config overlay-luckfox-buildroot-init overlay-luckfox-buildroot-shadow overlay-wifi-config"
```

---

## 4. Not Persisted (After git pull)

The following change was made but was lost after git pull:
- `S99rkipc` - Should add `export LD_LIBRARY_PATH=/oem/usr/lib` for library loading

---

## Summary

| Category | Changes |
|----------|---------|
| Driver (mia1321.c) | 3 modes changed to 8-bit, new 720p@120fps mode added |
| rkipc config | Resolution 720p, FPS 120, target bitrate 4Mbps |
| BoardConfig | Added overlay-wifi-config |
| Not persisted | S99rkipc LD_LIBRARY_PATH fix |

---

## Verification Commands

```bash
# Check sensor format (should show SGRBG8)
media-ctl -d /dev/media0 -p | grep mia1321

# Check video formats (should show 8-bit)
v4l2-ctl -d /dev/video0 --list-formats-ext

# Check encoder FPS
dmesg | grep MPP_ENC_SET_RC_CFG

# Check RTSP stream
rtsp://192.168.1.104:554/live/mainstream
```