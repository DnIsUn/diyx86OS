//该文件放日志相关函数
#ifndef LOG_H
#define LOG_H

//日志初始化
void log_init(void);
//日志输出接口函数
void log_printf(const char * fmt, ...);


#endif
