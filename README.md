# STM32F407 MQTT Bafa Cloud Monitor

这是一个基于 **STM32F407ZET6** 的物联网环境监测项目。项目使用 **CLion** 开发，通过 **DHT11** 采集温湿度数据，利用 **ESP-01S** (ESP8266) 模块连接 Wi-Fi，并通过 **MQTT** 协议将数据上传至 **巴法云 (Bemfa Cloud)** 平台，实现远程数据监控。

## 📋 项目简介

* **主控芯片**: STM32F407ZET6
* **开发环境**: CLion + CMake + GCC-ARM-None-Eabi
* **固件库**: STM32F4 Standard Peripheral Library (标准库)
* **通信协议**: MQTT (由于资源受限或为了简化，通常通过 AT 指令或轻量级 MQTT 库实现)
* **云平台**: 巴法云 (Bemfa Cloud)

## 🛠️ 硬件清单

| 硬件名称 | 型号/描述 | 备注 |
| :--- | :--- | :--- |
| **MCU** | STM32F407ZET6 | 核心控制器 |
| **温湿度传感器** | DHT11 | 单总线通信 |
| **Wi-Fi 模块** | ESP-01S (ESP8266) | 负责联网与 TCP/MQTT 透传 |
| **显示屏** (可选) | I2C OLED | 项目代码包含 `iicoled.c` 驱动 |
| **其他** | HC-SR04, LED, 按键 | 项目包含相关驱动文件 |
| **调试器** | ST-Link / J-Link | 用于下载程序 |

## ✨ 主要功能

1.  **环境数据采集**: 实时读取 DHT11 传感器的温度和湿度值。
2.  **无线网络连接**: 控制 ESP-01S 连接指定的 Wi-Fi 热点。
3.  **云端数据上报**: 通过 MQTT 协议发布主题，将传感器数据上传至巴法云。
4.  **本地显示与交互**: 支持 OLED 显示及 LED/蜂鸣器状态指示（基于代码结构）。

## 📂 目录结构说明

项目采用标准的 CMake 结构，核心代码位于 `User` 目录下：

```text
.
├── CMakeLists.txt          # CMake 构建脚本
├── Libraries               # STM32F4 标准外设库文件
├── User
│   ├── Inc                 # 头文件 (.h)
│   │   ├── dht11.h         # DHT11 驱动定义
│   │   ├── ESP01S.h        # ESP8266 Wi-Fi 驱动定义
│   │   ├── main.h          # 全局宏定义
│   │   └── ...
│   └── Src                 # 源文件 (.c)
│       ├── main.c          # 主程序逻辑
│       ├── dht11.c         # DHT11 数据读取实现
│       ├── ESP01S.c        # Wi-Fi 连接与 MQTT 发送实现
│       ├── iicoled.c       # OLED 显示驱动
│       └── ...
└── ...
```

## 🚀 快速开始

### 1\. 环境配置

确保你的电脑已安装以下工具：

* CLion
* arm-none-eabi-gcc 工具链
* OpenOCD (或使用 JLink/STLink 驱动)

### 2\. 修改配置 (重要)

在编译之前，请务必根据你的实际情况修改 `User/Inc/` 或 `User/Src/` 下的相关宏定义（通常在 `main.h` 或 `ESP01S.h` 中）：

* **Wi-Fi 信息**: 修改 SSID 和 密码。
* **巴法云信息**:
    * `MQTT_BROKER`: `bemfa.com`
    * `MQTT_PORT`: `9501`
    * `MQTT_TOPIC`: 你的主题名称
    * `CLIENT_ID`: 你的巴法云私钥 (UID)

### 3\. 接线说明 (参考代码定义)

请查看 `User/Inc/` 下的头文件确认引脚定义（Pin Mapping），常见配置如下（**请以实际代码为准**）：

* **DHT11**: Data 引脚 -\> GPIO (查看 `dht11.h`)
* **ESP-01S**: TX/RX -\> STM32 串口引脚 (查看 `ESP01S.h` 或 `usart.h`)
* **OLED**: SCL/SDA -\> I2C 引脚

### 4\. 编译与烧录

1.  在 CLion 中重新加载 CMake 项目。
2.  点击 Build 按钮编译项目。
3.  连接 ST-Link/J-Link，点击 Run/Debug 进行烧录。

## 📝 注意事项

* **ESP01S 波特率**: 请确保 STM32 串口初始化波特率与 ESP-01S 模块的默认波特率一致（通常为 115200）。
* **电源供电**: ESP-01S 峰值电流较大，建议使用稳定的 3.3V 电源，避免直接使用 ST-Link 的 3.3V 输出供电导致不稳定。
* **传感器时序**: DHT11 对时序要求严格，如读取失败请检查延时函数 `delay.c` 的精度。

-----

*Created for STM32 Embedded Learning Path.*