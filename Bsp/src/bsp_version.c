#include "bsp.h"



/* 外部串口发送函数声明（请替换为你实际的串口发送接口） */
extern void UART_SendString(const char *str);

/* 将版本信息固化在 Flash 中 */
static const fw_version_t g_fw_info = {
    .device_name = DEVICE_NAME,
    .major       = FW_VER_MAJOR,
    .minor       = FW_VER_MINOR,
    .patch       = FW_VER_PATCH,
    .build_date  = __DATE__,  /* 编译器自动生成，如 "Dec  7 2026" */
    .build_time  = __TIME__   /* 编译器自动生成，如 "08:57:00" */
};

/**
 * @brief  从编译器内置 __DATE__ ("Mmm dd yyyy") 解析出 年(后两位)、月、日
 */
static void Get_CompileDate(uint8_t *year, uint8_t *month, uint8_t *day)
{
    const char *date_str = __DATE__;
    const char *months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                            "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

    /* 1. 解析月份 (1~12) */
    *month = 1;
    for (uint8_t i = 0; i < 12; i++)
    {
        if (date_str[0] == months[i][0] && 
            date_str[1] == months[i][1] && 
            date_str[2] == months[i][2])
        {
            *month = i + 1;
            break;
        }
    }

    /* 2. 解析日期 (1~31，注意个位数日期前为空格，如 "Dec  7 2026") */
    *day = (date_str[4] == ' ') ? (date_str[5] - '0') 
                                : ((date_str[4] - '0') * 10 + (date_str[5] - '0'));

    /* 3. 解析年份后两位 (如 "2026" -> 26) */
    *year = (date_str[9] - '0') * 10 + (date_str[10] - '0');
}


/**
 * @brief  格式化并输出版本信息到串口
 */
void App_PrintVersion(void)
{

   uint8_t outputBuf[10];
 

   #if 0
	char tx_buf[128];
    
   snprintf(tx_buf, sizeof(tx_buf), 
			"[INFO] Device: %s | FW: V%d.%d.%d | Build: %s %s\r\n",
			g_fw_info.device_name ,
			g_fw_info.major,
			g_fw_info.minor,
			g_fw_info.patch,
			g_fw_info.build_date,
			g_fw_info.build_time);

             
   // UART_SendString(tx_buf);
   send_usart1_data(tx_buf,6);
   #else 
    outputBuf[0] = 0x5A;          // 主板帧头
    outputBuf[1] = 0x10;          // 设备号 (与你原代码保持一致)--
    outputBuf[2] = 0xF1;          // 命令码: 读取版本号 (若 0x1F 已占用请修改)
    outputBuf[3] = 0x0F;          // 数据标识: 0x0F 表示返回数据
    outputBuf[4] = 0x06;          // 数据长度: 6 字节 (Major, Minor, Patch)
    
    outputBuf[5] = FW_VER_MAJOR;  // 主版本号 (如 0x01)
    outputBuf[6] = FW_VER_MINOR;  // 次版本号 (如 0x00)
    outputBuf[7] = FW_VER_PATCH;  // 修订版本号 (如 0x02)

	outputBuf[8]  = FW_BUILD_YEAR;          // 年 (如 2026 -> 26 -> 0x1A)
    outputBuf[9]  = FW_BUILD_MONTH;         // 月 (如 12月 -> 12 -> 0x0C)
    outputBuf[10] = FW_BUILD_DAY;           // 日 (如 7日  -> 7  -> 0x07)

    outputBuf[11] = 0xFE;          // 帧尾
    outputBuf[12] = bcc_check(outputBuf, 12); // 计算前9字节(下标0~11)的BCC校验

 
    send_usart1_data(outputBuf, 13);


   #endif 
}

/**
 * @brief  解析 PC 串口发来的文本命令
 * @param  rx_buf: 接收到的字符串（需以 '\0' 结尾）
 */



