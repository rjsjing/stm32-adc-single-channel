# CLAUDE.md — STM32F103C8T6 ADC单通道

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
│   ├── AD.c/h       ← ADC1 CH0 (PA0) 单通道
│   └── OLED.c/h     ← OLED 显示驱动
├── User/            main.c, stm32f10x_conf.h, stm32f10x_it.c/h
└── build/Objects/Listings/
```

## 硬件引脚映射

| 引脚 | 功能 | 连接目标 |
|------|------|----------|
| PA0 | ADC1_CH0 AIN | 模拟信号输入 |
| PB5 | GPIO Out OD | OLED SCL |
| PB6 | GPIO Out OD | OLED SDA |

## ADC 驱动 (Hardwera/AD.c/h)

### 配置
- ADC1 独立模式, 单通道 (CH0, PA0)
- 时钟: PCLK2 / 6 = 12MHz
- 单次转换, 软件触发
- 右对齐, 采样时间 71.5 周期

### API
- `AD_Init()` — 初始化 ADC1 + 校准
- `AD_GetValue()` — 软件触发转换, 等待 EOC, 返回 12-bit 值 (0~4095)

## 功能说明

PA0 模拟输入 → ADC1 单次转换 → 12-bit 数字量 (0~4095)。OLED 显示原始 AD 值和转换后的电压值 (ADValue / 4095 * 3.3V)。每 100ms 采样一次。

## 编码规范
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
```

## 注意事项
- `USE_STDPERIPH_DRIVER` + `STM32F10X_MD` 必须定义
- 启动文件 `startup_stm32f10x_md.s`
- ADC 时钟不超过 14MHz, 使用 6 分频 → 12MHz
- 转换时间 = 采样 + 12.5 ADC 周期 = 71.5 + 12.5 = 84 周期 ≈ 7μs
