# MotorCanDebug 模块集成指南

## 已创建的文件

1. **MotorCanDebug.dbc** - CAN数据库文件，用于上位机解析
2. **MotorCanDebug.h** - 头文件，包含结构体和函数声明
3. **MotorCanDebug.c** - 实现文件，包含打包和发送逻辑
4. **MotorCanDebug_Example.c** - 使用示例
5. **MotorCanDebug_Readme.md** - 详细文档

## 快速集成步骤

### 步骤1: 复制文件
将以下文件复制到工程对应目录：
```
MotorCanDebug.dbc -> 工程根目录（或DBC文件夹）
MotorCanDebug.h   -> AppSw/System_Application/Communication/
MotorCanDebug.c   -> AppSw/System_Application/Communication/
```

### 步骤2: 添加到编译
在Eclipse/AURIX Development Studio中：
1. 右键点击 `MotorCanDebug.c`
2. 选择 **Properties** → **C/C++ Build** → 勾选 **Include resource in build**

### 步骤3: 初始化
在 `Main_Init.c` 中添加：
```c
#include "MotorCanDebug.h"

void MainInit(void)
{
    // ... 现有初始化代码 ...
    
    MotorCanDebug_Init();  // 添加CAN调试初始化
}
```

### 步骤4: 添加发送调用
推荐在中断中发送（避免影响主循环实时性）：

**方式A: 在 GPT12_T6 中断中发送（推荐）**
编辑 `AppSw/Tricore/Interrupts/Interrupts.c`：

```c
#if (ISR_PRIORITY_GPT12_T6 > 0)
IFX_INTERRUPT(ISR_gpt12_t6_hander, 0, ISR_PRIORITY_GPT12_T6)
{
    IfxCpu_enableInterrupts();
    
    // 原有速度环代码
    if(g_motorControl.pmsmFoc.speedControl.enabled == 1){
        PmsmFoc_SpdControl(&g_motorControl);
    }
    
    // 添加CAN调试发送（每1ms发送一条消息，7ms一个周期）
    MotorCanDebug_SendAll(&g_motorControl);
}
#endif
```

**方式B: 在主循环中发送**
编辑 `AppSw/Main_Application/Main_Program.c`：
```c
#include "MotorCanDebug.h"

void MainProgram(void)
{
    // ... 其他代码 ...
    
    // 发送CAN调试数据
    MotorCanDebug_SendAll(&g_motorControl);
}
```

### 步骤5: 配置CAN ID（可选）
如需修改CAN ID，编辑 `MotorCanDebug.h`：
```c
#define CAN_ID_FOC_CURRENT_INFO         0x100   /* 修改为需要的ID */
#define CAN_ID_FOC_VOLTAGE_CURRENT_AB   0x101
/* ... 等等 ... */
```

## 上位机使用

### 使用 Vector CANoe/CANalyzer
1. 导入 `MotorCanDebug.dbc` 文件
2. 配置硬件通道波特率（通常500kbps或1Mbps）
3. 打开 Trace 窗口查看实时数据
4. 使用 Graphics 窗口绘制曲线

### 使用 PCAN-View
1. 加载 DBC 文件（需要PCAN-Explorer或手动解析）
2. 接收并记录报文
3. 导出为 CSV 进行分析

### 使用 Python + cantools
```python
import cantools
import can

# 加载DBC
db = cantools.database.load('MotorCanDebug.dbc')

# 连接到CAN接口
bus = can.interface.Bus(channel='PCAN_USBBUS1', bustype='pcan')

# 接收并解码
for msg in bus:
    try:
        message = db.get_message_by_frame_id(msg.arbitration_id)
        data = message.decode(msg.data)
        print(f"{message.name}: {data}")
    except:
        pass
```

## 发送的数据内容

| 消息ID | 信号名称 | 物理意义 | 单位 |
|--------|----------|----------|------|
| 0x100 | idqRef_real/imag | DQ轴电流参考值 | A |
| 0x100 | idqMeas_real/imag | DQ轴电流测量值 | A |
| 0x101 | vdqRef_real/imag | DQ轴电压参考值 | V |
| 0x101 | iab_real/imag | Alpha/Beta轴电流 | A |
| 0x102 | vabRef_real/imag | Alpha/Beta轴电压 | V |
| 0x102 | vabBemf_real/imag | Alpha/Beta轴反电动势 | V |
| 0x103 | Vdc | 直流母线电压 | V |
| 0x103 | Vmax | 最大输出电压 | V |
| 0x103 | Vs_ref/fbk | 电压矢量参考/反馈 | V |
| 0x104 | Vs_err | 电压误差 | V |
| 0x104 | Id/Iq_ref | D/Q轴电流参考 | A |
| 0x104 | Id_ref_fw | 弱磁Id参考 | A |
| 0x105 | Id_max | 最大D轴电流 | A |
| 0x105 | Base/CornerSpeedRPM | 基速/拐点转速 | RPM |
| 0x106 | mode | 弱磁模式 | - |
| 0x106 | fwActive | 弱磁激活标志 | - |
| 0x106 | fwDepth | 弱磁深度 | 0-1 |

## 故障排查

### 无法发送数据
1. 确认CAN初始化成功（`initMcmcan()` 已调用）
2. 确认 `g_CanBasic.drivers.canNode[0]` 已正确配置
3. 检查CAN物理连接和终端电阻

### 数据解析错误
1. 确认上位机DBC文件版本与代码一致
2. 检查字节序设置（本代码使用小端/Little Endian）

### 数值溢出
如果实际值超出范围（如电流>327A），修改缩放因子：
```c
// MotorCanDebug.h
#define SCALE_FACTOR_CURRENT    50.0f   /* 改为0.02A/bit，范围±655A */
```

## 注意事项

1. **总线负载**: 7条消息/10ms = 700fps，约占用500kbps总线的15%
2. **实时性**: 发送函数在中断中执行，确保执行时间<100us
3. **线程安全**: 如在中断和主循环同时调用，需添加互斥保护
