# ESP32-S3 LVGL PSRAM GIF 播放器

基于 ESP32-S3 + LVGL 9.3.0 的 GIF 动画播放示例，利用 PSRAM 扩展内存来存储和渲染 GIF 图像数据。

## 硬件配置

| 组件 | 型号/参数 |
|------|-----------|
| 主控 | ESP32-S3-DevKitC-1 |
| Flash | 16MB |
| PSRAM | QIO OPI 模式 |
| 显示屏 | ST7789 (240x320, SPI) |
| 触摸屏 | FT6336 (I2C) |

## 引脚定义

### 显示屏 (SPI)

| 信号 | GPIO |
|------|------|
| MOSI | 17 |
| SCLK | 16 |
| CS | 5 |
| DC | 7 |
| RST | 6 |
| BL | 8 |

### 触摸屏 (I2C)

| 信号 | GPIO |
|------|------|
| SDA | 10 |
| SCL | 13 |
| INT | 12 |
| RST | 9 |

## 开发环境

- **框架**: Arduino
- **构建工具**: PlatformIO
- **主要依赖**:
  - LVGL 9.3.0
  - TFT_eSPI 2.5.43
  - FT6336 触摸驱动 (位于 `lib/` 目录)

## PSRAM 配置说明

本项目的核心配置在于将 LVGL 的内存分配指向 PSRAM：

```c
// lv_conf.h
#define LV_MEM_POOL_INCLUDE <esp32-hal-psram.h>
#define LV_MEM_POOL_ALLOC ps_malloc
```

同时在 `platformio.ini` 中启用 PSRAM：

```ini
board_build.arduino.memory_type = qio_opi
build_flags =
    -D BOARD_HAS_PSRAM
    -mfix-esp32-psram-cache-issue
```

## 项目结构

```
├── include/
│   └── lv_conf.h          # LVGL 配置文件
├── lib/
│   └── FT6336-arduino/    # FT6336 触摸驱动
├── src/
│   ├── main.cpp           # 主程序
│   └── gif_data.c         # GIF 原始数据（C 数组）
├── platformio.ini         # PlatformIO 项目配置
└── README.md
```

## 编译与烧录

```bash
# 编译
pio run

# 烧录
pio run --target upload

# 串口监控
pio device monitor
```

## 效果展示

项目运行后会在 ST7789 屏幕上居中播放 GIF 动画，支持触摸交互。
