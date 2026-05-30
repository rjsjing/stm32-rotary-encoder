# CLAUDE.md — STM32F103C8T6 旋转编码器

## 技术栈

- **MCU**: STM32F103C8T6（Cortex-M3, 64KB Flash, 20KB SRAM, 72MHz）
- **库**: ST 标准外设库 v3.5.0
- **构建工具**: Keil MDK uVision5 + EIDE (VSCode 插件 `cl.eide`)
- **调试器**: ST-Link (SWD)

## 目录结构

```
├── Start/           CMSIS 启动 + system_stm32f10x
├── Library/         ST 标准外设库 v3.5.0
├── System/          Delay.c/h — SysTick 延时
├── Hardwera/        自定义硬件驱动
│   ├── ENCODER.c/h  ← 旋转编码器驱动 (PA2/PA3, EXTI 双边沿)
│   ├── OLED.c/h     ← SSD1306 I2C OLED 驱动
│   └── OLED_Font.h  ← 8x16 ASCII 字库
├── User/            main.c, stm32f10x_conf.h, stm32f10x_it.c/h
├── build/           EIDE 构建输出
├── Objects/         Keil 编译产物
└── Listings/        编译清单 (.map)
```

## 硬件引脚映射

| 引脚 | 功能 | 连接目标 |
|------|------|----------|
| PA2 | GPIO In IPU | 编码器 A 相 (EXTI2, 双边沿触发) |
| PA3 | GPIO In IPU | 编码器 B 相 (EXTI3, 双边沿触发) |
| PB5 | GPIO Out OD | OLED SCL |
| PB6 | GPIO Out OD | OLED SDA |

## 驱动模块

### ENCODER (Hardwera/ENCODER.c/h)
- `Encoder_Init()` — 初始化 PA2/PA3 上拉输入 + EXTI2/EXTI3 双边沿中断
- `Encoder_Get()` — 返回增量值并清零（正转+1, 反转-1）
- ISR: `EXTI2_IRQHandler` / `EXTI3_IRQHandler` — 通过判断另一相电平确定方向

## 功能说明

旋转编码器 (PA2/PA3) 检测旋转方向和角度：A/B 相双边沿触发，通过比较两相电平判断方向，OLED 实时显示累计位置值。

## 编码规范

- 函数命名: `模块名_操作()`
- 禁止魔法数字: GPIO 引脚、外设地址用 `#define` 宏
- 编码: UTF-8，注释用中文

## Git 规范

```
main              ← 稳定分支
提交: feat:/fix:/docs: 格式
```

## 构建命令

```
Keil:  打开 Project.uvprojx → F7 编译 → F8 烧录
EIDE:  Ctrl+Shift+P → "EIDE: Build"
清理:  keilkill.bat
```

## 注意事项

- `USE_STDPERIPH_DRIVER` 和 `STM32F10X_MD` 编译选项必须定义
- 启动文件 `startup_stm32f10x_md.s`
- Encoder_Get() 返回增量后清零，主循环需累加到 Num 变量
