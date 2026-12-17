#ifndef __BSP_VERSION_H
#define __BSP_VERSION_H
#include "ys32t031.h"

#include "main.h"




/* 固件版本号定义 (主版本.次版本.修订号) */
#define FW_VER_MAJOR    1
#define FW_VER_MINOR    0
#define FW_VER_PATCH    2

/* 设备名称或项目代号 */
#define DEVICE_NAME     "CTRL_BOARD"


#define FW_BUILD_YEAR   26   // 年（后两位，如 2026年 填 26）
#define FW_BUILD_MONTH  12   // 月（1~12）
#define FW_BUILD_DAY    7    // 日（1~31）


/* 版本信息结构体 */
typedef struct {
    const char *device_name;
    uint8_t major;
    uint8_t minor;
    uint8_t patch;
    const char *build_date;
    const char *build_time;
} fw_version_t;



/* 声明接口 */
void App_PrintVersion(void);
//void App_ParseUartCommand(const char *rx_buf);






#endif 


