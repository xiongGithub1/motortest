# Motor CAN Debug 模块使用说明

## 概述

本模块用于通过CAN总线实时发送FOC电机控制的关键调试变量，便于上位机监控和分析。

## DBC文件说明

`MotorCanDebug.dbc` 文件包含7个CAN消息，每个消息8字节：

| 消息ID | 名称 | 内容 | 发送周期 |
|--------|------|------|----------|
| 0x100 | FOC_Current_Info | idqRef, idqMeas (DQ轴电流) | 10ms |
| 0x101 | FOC_Voltage_Current_AB | vdqRef, iab (电压/电流AlphaBeta) | 10ms |
| 0x102 | FOC_Voltage_AB_Bemf | vabRef, vabBemf (电压/反电动势) | 10ms |
| 0x103 | FW_Control_Voltage1 | Vdc, Vmax, Vs_ref, Vs_fbk | 10ms |
| 0x104 | FW_Control_Current | Vs_err, Id_ref, Iq_ref, Id_ref_fw | 10ms |
| 0x105 | FW_Control_Speed | Id_max, BaseSpeedRPM, SpeedRPM, CornerSpeedRPM | 10ms |
| 0x106 | FW_Control_Status | mode, fwActive, fwDepth | 10ms |

## 信号缩放比例

| 信号类型 | 缩放因子 | 分辨率 | 范围 |
|----------|----------|--------|------|
| 电流 (A) | 100 | 0.01 A/bit | ±327.67 A |
| 电压 (V) | 100 | 0.01 V/bit | ±327.67 V / 0-655.35 V |
| 速度 (RPM) | 1 | 1 RPM/bit | ±32767 RPM |
| 深度 | 1000 | 0.001 /bit | 0-65.535 |

## 快速开始

### 1. 添加文件到工程

将以下文件添加到工程编译：
- `MotorCanDebug.c`
- `MotorCanDebug.h`

### 2. 初始化

在 `Main_Init.c` 的 `MainInit()` 中添加：
```c
#include "MotorCanDebug.h"

void MainInit(void)
{
    // ... 其他初始化 ...
    MotorCanDebug_Init();
}
```

### 3. 主循环调用

在 `Main_Program.c` 的 `MainProgram()` 中添加：
```c
#include "MotorCanDebug.h"

void MainProgram(void)
{
    // ... 其他代码 ...
    
    // 每1ms调用一次，实际发送周期为70ms（轮询发送）
    MotorCanDebug_SendAll(&g_motorControl);
}
```

### 4. 中断方式（推荐）

在慢速中断中调用，例如在 `Interrupts.c` 的 GPT12_T6 中断中：
```c
#if (ISR_PRIORITY_GPT12_T6 > 0)
IFX_INTERRUPT(ISR_gpt12_t6_hander, 0, ISR_PRIORITY_GPT12_T6)
{
    IfxCpu_enableInterrupts();
    
    // 速度环控制
    if(g_motorControl.pmsmFoc.speedControl.enabled == 1){
        PmsmFoc_SpdControl(&g_motorControl);
    }
    
    // 发送CAN调试数据
    MotorCanDebug_SendAll(&g_motorControl);
}
#endif
```

## 上位机配置

使用 Vector CANoe、PCAN-View 或自定义工具加载 DBC 文件：

1. 导入 `MotorCanDebug.dbc`
2. 设置波特率（通常500kbps或1Mbps）
3. 开始接收并解析数据

## 注意事项

1. **总线负载**: 7条消息 @ 10ms = 700帧/秒，约占用500kbps总线的15%
2. **轮询发送**: `SendAll()` 使用轮询方式，每调用一次发送一条消息，降低瞬时负载
3. **立即发送**: `SendAllImmediate()` 一次性发送所有消息，适合瞬态捕获
4. **数据饱和**: 超过范围的值会被饱和到最大值/最小值

## 故障排查

- **无数据发送**: 检查CAN初始化是否正确，以及 `PackAndSendCanMessage` 函数是否适配了你的CAN驱动
- **数据错误**: 检查字节序（本代码使用小端格式，与Intel格式一致）
- **数值溢出**: 检查实际值是否超出信号定义范围（如电流超过±327A）

## 自定义修改

如需修改发送周期或信号范围，编辑：
- `MotorCanDebug.h` 中的宏定义
- `MotorCanDebug.dbc` 中的信号定义
- `MotorCanDebug.c` 中的缩放因子
