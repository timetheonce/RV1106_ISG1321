# Luckfox Pico Zero + ISG1321 摄像头 120fps 项目总结

## 项目概述

本项目将 Luckfox Pico Zero 开发板配合 ISG1321 摄像头配置为 720p @ 120fps 录制模式。

---

## 修改的文件清单

### 1. 摄像头驱动
- **文件路径:** `sysdrv/source/kernel/drivers/media/i2c/mia1321.c`

### 2. rkipc 配置文件
- **文件路径:** `project/app/rkipc/rkipc/src/rv1106_ipc/rkipc-mia1321-100w.ini`

### 3. 启动脚本
- **文件路径:** `project/cfg/BoardConfig_IPC/overlay/overlay-luckfox-buildroot-init/etc/init.d/S99rkipc`

---

## 详细修改内容

### 文件1: sysdrv/source/kernel/drivers/media/i2c/mia1321.c

#### 修改1: 新增 720p @ 120fps 寄存器配置 (第371-465行)

**原文件内容:** 无此寄存器配置

**修改后:** 新增以下代码

```c
static const struct regval mia1321_linear_120_1280x720_regs[] = {
	//input:26M
	//size:1280*720
	//fps:120
	//mipi 2lane

	{0x011d, 0x00},

	{0x011f, 0x00},

	{0x012e, 0x02},
	{0x012b, 0x01},

	{0x00bd, 0x00},
	{0x00bc, 0x01},

	{0x00bf, 0x00},
	{0x00c0, 0x00},

	{0x00cd, 0x01},
	{0x00ce, 0x01},
	{0x00cf, 0x00},
	{0x00e1, 0x00},
	{0x011c, 0x00},
	{0x0120, 0x00},
	{0x0125, 0x00},
	{0x003c, 0x01},
	{0x003d, 0x03},
	{0x1201, 0xf0},
	{0x1051, 0x1e},
	{0x1202, 0x70},
	{0x1203, 0x10},
	{0x1070, 0x02},
	{0x1205, 0x00},
	{0x1208, 0x01},
	{0x1000, 0x16},
	{0x1024, 0x00},
	{0x1025, 0x05},
	{0x1026, 0x38},
	{0x1027, 0x04},
	{0x1020, 0x2a},
	{0x1042, 0x03},
	{0x0010, 0x05},
	{0x0012, 0x01},
	{0x0043, 0x03},
	{0x003f, 0x3f},
	{0x0041, 0xff},
	{0x00ca, 0x01},
	{0x00e1, 0x00},
	{0x00e2, 0x00},
	{0x0030, 0xc0},
	{0x012c, 0x01},

	//120fps
	{0x004a, 0x01},
	{0x004b, 0xe0},
	{0x004c, 0x02},
	{0x004e, 0x01},
	{0x0051, 0x02},
	{0x0053, 0x02},

	{0x00d0, 0x9a},
	{0x00d1, 0x02},
	{0x00df, 0x42},
	{0x01c9, 0x9a},
	{0x01ca, 0x02},
	{0x0043, 0x01},
	{0x02fd, 0x58},
	{0x02fe, 0x42},
	{0x031f, 0xb0},
	{0x0320, 0x04},
	{0x0305, 0x08},
	{0x0306, 0x87},
	{0x0307, 0xfc},
	{0x0308, 0x08},
	{0x0317, 0x80},
	{0x0318, 0x0c},
	{0x030f, 0xfa},
	{0x0310, 0x0f},
	{0x02ff, 0xfa},
	{0x0300, 0x8f},
	{0x0309, 0xfa},
	{0x030a, 0x8f},
	{0x00ce, 0x03},
	{0x1000, 0x06},
	{0x1018, 0x01},
	{0x1018, 0x00},
	{0x012a, 0x01},
	{0x012a, 0x00},
	{0x00ce, 0x00},
	{0x00cd, 0x01},
	{0x012a, 0x01},
	{0x012a, 0x00},
	{REG_NULL, 0x00},
};
```

---

#### 修改2: 在 supported_modes 数组中添加 720p @ 120fps 模式 (第499-513行)

**原文件内容 (第499-505行，原为1280x720 @ 30fps模式):**
```c
	{
		.width = 1280,
		.height = 1080,
		.max_fps = {
			.numerator = 10000,
			.denominator = 300000,
		},
		.exp_def = 0x0052,
		.hts_def = 0x0a68,
		.vts_def = 0x04b0,
		.bus_fmt = MEDIA_BUS_FMT_SGRBG12_1X12,
		.reg_list = mia1321_linear_10_1280x720_regs,
		.hdr_mode = NO_HDR,
		.vc[PAD0] = V4L2_MBUS_CSI2_CHANNEL_0,
	}
```

**修改后:**
```c
	{
		.width = 1280,
		.height = 720,
		.max_fps = {
			.numerator = 10000,
			.denominator = 1200000,
		},
		.exp_def = 0x0052,
		.hts_def = 0x0a68,
		.vts_def = 0x04b0,
		.bus_fmt = MEDIA_BUS_FMT_SGRBG10_1X10,
		.reg_list = mia1321_linear_120_1280x720_regs,
		.hdr_mode = NO_HDR,
		.vc[PAD0] = V4L2_MBUS_CSI2_CHANNEL_0,
	},
```

---

#### 修改3: 设置默认启动模式为 60fps 1080p (第1674行)

**原文件内容:**
```c
	mia1321->cur_mode = &supported_modes[1];  // 原为117fps 1080p
```

**修改后:**
```c
	mia1321->cur_mode = &supported_modes[0];  // 60fps 1080p，用于快速启动
```

**说明:** 改为使用 60fps 1080p 作为默认启动模式，避免启动时因带宽不足导致MIPI ECC错误，使系统能够快速启动。然后通过 rkipc 在运行时设置 120fps。

---

### 文件2: project/app/rkipc/rkipc/src/rv1106_ipc/rkipc-mia1321-100w.ini

#### 修改: 视频流配置 (第35-60行)

**原文件内容:**
```ini
enable_refer_buffer_share = 1
stream_type = mainStream
video_type = compositeStream
max_width = 1280
max_height = 1080
width = 1280
height = 1080
rc_mode = CBR
rc_quality = high
src_frame_rate_den = 1
src_frame_rate_num = 120
dst_frame_rate_den = 1
dst_frame_rate_num = 120
target_rate = 0
mid_rate = 2048
max_rate = 4096
min_rate = 0
```

**修改后:**
```ini
enable_refer_buffer_share = 1
stream_type = mainStream
video_type = compositeStream
max_width = 1280
max_height = 720
width = 1280
height = 720
rc_mode = CBR
rc_quality = high
src_frame_rate_den = 1
src_frame_rate_num = 120
dst_frame_rate_den = 1
dst_frame_rate_num = 120
target_rate = 4096
mid_rate = 2048
max_rate = 4096
min_rate = 0
```

**关键修改:**
| 配置项 | 原值 | 新值 | 说明 |
|--------|------|------|------|
| max_height | 1080 | 720 | 最大高度限制 |
| height | 1080 | 720 | 实际录制高度 |
| target_rate | 0 | 4096 | 码率(4Mbps)，0会导致录制失败 |

---

### 文件3: project/cfg/BoardConfig_IPC/overlay/overlay-luckfox-buildroot-init/etc/init.d/S99rkipc

**原文件内容:** 无此文件

**修改后:** 新增以下内容

```bash
#!/bin/sh
### BEGIN INIT INFO
# Description: Start rkipc service at boot
### END INIT INFO

case "$1" in
  start)
    echo "Starting rkipc service..."
    /oem/usr/bin/rkipc > /tmp/rkipc.log 2>&1 &
    ;;
  stop)
    echo "Stopping rkipc service..."
    killall rkipc
    ;;
  restart)
    $0 stop
    sleep 1
    $0 start
    ;;
  *)
    echo "Usage: $0 {start|stop|restart}"
    exit 1
    ;;
esac

exit 0
```

**文件权限:** `chmod +x` (可执行)

**功能说明:** 系统启动时自动运行 rkipc 服务，提供 RTSP 流和本地录制功能。

---

## 技术说明

### 1. 带宽限制分析

MIA1321 摄像头在不同分辨率和帧率下的带宽需求：

| 分辨率 | 帧率 | 带宽需求 | 2-lane CSI 理论带宽 | 结果 |
|--------|------|----------|---------------------|------|
| 1280x1080 | 60fps | ~1.6Gbps | 1152Mbps (per lane) | ✅ 可用 |
| 1280x1080 | 117fps | ~3.2Gbps | 1152Mbps (per lane) | ❌ 降级到60fps |
| 1280x720 | 120fps | ~2.2Gbps | 1152Mbps (per lane) | ⚠️ 可用但有丢帧 |

**MIPI CSI-2 带宽计算:**
```
带宽 = 分辨率宽 × 分辨率高 × 帧率 × 像素位宽 × lane数
     = 1280 × 720 × 120 × 10bit × 2lane
     ≈ 2.2Gbps (超过2-lane限制)
```

### 2. 启动优化说明

**问题:** 最初将驱动默认模式设为 720p @ 120fps 导致：
- 启动时摄像头初始化失败
- MIPI ECC 错误频繁: `mipi-csi2-hw ERR1:0x10000000 (ecc2)`
- 系统启动时间大幅延长 (约90秒)

**解决方案:** 
1. 驱动默认使用 60fps 1080p 模式快速启动
2. rkipc 运行时通过 V4L2 设置 120fps
3. 如果带宽不足会自动降级

---

## 编译步骤

```bash
# 1. 清理并编译内核
./build.sh clean
./build.sh kernel

# 2. 编译固件
./build.sh firmware

# 3. 烧录镜像到开发板 (通过 USB 或 TF 卡)
```

---

## 验证方法

### 1. 查看视频文件信息
```bash
ffprobe -v error -show_entries stream=width,height,r_frame_rate -of csv=p=0 /userdata/video0/xxx.mp4

# 输出示例: 1280,720,120/1
```

### 2. RTSP 流验证
```
URL: rtsp://192.168.1.104:554/live/0
播放时在 VLC 中查看: 工具 → Codec Information
```

### 3. 实时 capture 测试
```bash
# 停止 rkipc
/oem/usr/bin/RkLunch-stop.sh

# 测试实际帧率
v4l2-ctl -d /dev/video0 --stream-mmap --stream-count=120

# 输出示例: 121.46 fps, dropped buffers: 68
```

### 4. 检查 ISP 输出
```bash
v4l2-ctl -d /dev/video11 --get-fmt-video
# 输出: Width/Height: 1280/720, Pixel Format: NV12
```

---

## 已知问题

1. **丢帧问题:** 由于 2-lane CSI 带宽限制，120fps 模式下会有丢帧 (dropped buffers: 68-99)
2. **启动时间:** 摄像头初始化需要等待约2-3秒
3. **IQ文件警告:** `UpdateLscCalibPara: CamCalibDbGetLscProfileByName failed` - 不影响功能

---

## 后续优化建议

1. **如需更稳定的 120fps:**
   - 换用 4-lane CSI 接口的摄像头
   - 或降低分辨率到 640x480 @ 120fps

2. **减少丢帧:**
   - 降低码率或编码质量
   - 减少 GOP 长度

3. **如不需要 120fps:**
   - 建议使用 1080p @ 60fps 以获得更稳定的画面

---

## 文件修改位置汇总表

| 序号 | 文件路径 | 修改类型 | 行号范围 | 说明 |
|------|----------|----------|----------|------|
| 1 | sysdrv/source/kernel/drivers/media/i2c/mia1321.c | 新增 | 371-465 | 新增720p@120fps寄存器配置 |
| 2 | sysdrv/source/kernel/drivers/media/i2c/mia1321.c | 修改 | 499-513 | 添加720p@120fps模式到数组 |
| 3 | sysdrv/source/kernel/drivers/media/i2c/mia1321.c | 修改 | 1674 | 默认启动模式改为60fps 1080p |
| 4 | project/.../rkipc-mia1321-100w.ini | 修改 | 35-60 | 配置720p@120fps和码率 |
| 5 | project/.../S99rkipc | 新增 | 1-26 | 启动脚本 |

---

*生成日期: 2026-04-07*
*项目: Luckfox Pico Zero + ISG1321 120fps*
*SDK路径: /home/rv1106/rv1106_luckfox/luckfox-pico/*