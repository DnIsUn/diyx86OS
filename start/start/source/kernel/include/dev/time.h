//该文件存放定时器相关的配置
#ifndef TIME_H
#define TIME_H

//定时器时钟源的频率,1s产生的脉冲数
#define PIT_OSC_FREQ            1193182
//8253芯片命令和模式端口
#define PIT_COMMAND_MODE_PORT   0x43
//8253芯片数据端口
#define PIT_CHANNEL0_DATA_PORT  0x40

//8253芯片命令和模式端口各个位的定义
#define PIT_CHANNEL             (0 << 6) 
#define PIT_LOAD_LOHI           (3 << 4)
#define PIT_MODE3               (3 << 1)

//定时器初始化
void time_init(void);
//定时器中断函数 汇编
void exception_handler_time(void);


#endif
