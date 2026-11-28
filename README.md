# STM32 家庭安防监测与报警系统

本项目使用 STM32F103C8 系列单片机监测烟雾、火焰和人体活动。OLED 显示当前读数和报警状态，任意一路触发都会启动声光报警。连接 JDY-24M 蓝牙模块后，还可以在串口终端接收实时数据和报警记录。

## 接线与报警条件

| 模块 | STM32 信号引脚 | 固件行为 |
| --- | --- | --- |
| MQ-2 烟雾传感器 | AO → PB1，DO → PB10 | 模拟读数大于 1200 时报警 |
| 火焰传感器 | AO → PB0，DO → PB12 | 模拟读数小于 2000 时报警 |
| HC-SR501 人体红外 | OUT → PB11 | 预热结束后，检测到人体活动时报警 |
| OLED | SCL → PB6，SDA → PB7 | 显示实时数据或历史记录 |
| JDY-24M 蓝牙 | 模块 RX → PA2，模块 TX → PA3 | USART2，9600 波特率，8N1 |
| 蜂鸣器 | PA6 | 与报警 LED 联动 |

表中的烟雾和火焰阈值均为 ADC 原始读数。阈值分别定义在 [MQ2.h](Hardware/MQ2.h) 和 [Flame.h](Hardware/Flame.h)。核对板上接口时可打开[嘉立创 EDA 核心板工程](Hardware/PCB/LCEDA/家庭安防监测与报警控制.eprj)。

## 编译与烧录

准备 CMake 3.22 或更高版本、Ninja 和 Arm GNU 工具链，确认终端可调用 `arm-none-eabi-gcc`。在仓库根目录运行：

```shell
cmake --preset Debug
cmake --build --preset Debug
```

生成的固件为 `build/Debug/sys.elf`。通过 ST-Link 连接目标板的 SWD 接口，在 STM32CubeProgrammer 中载入该文件，下载、校验后复位。需要查看 MCU 配置时，用 STM32CubeMX 打开 [sys.ioc](sys.ioc)。

## 查看实时数据和历史记录

1. 上电后，用 **KEY1（PA11）** 在烟雾、火焰、人体感应三个实时页面之间切换。人体感应页面显示预热状态时，固件暂缓该路报警。
2. 按 **KEY2（PA12）** 进入历史页面，蓝牙串口也会输出历史列表。用 **KEY3（PA15）** 查看较新记录，用 **KEY4（PB3）** 查看较旧记录，再按 KEY2 返回实时页面。
3. 每路传感器从正常转为报警时，系统记录一次事件。最近 20 条保存在 RAM 中，时间按开机后的秒数计算，复位或断电后记录清空。

采样、报警判断、按键交互和蓝牙消息格式均可在[主程序](Core/Src/main.c)中查看；各模块驱动位于 [Hardware](Hardware/)。
