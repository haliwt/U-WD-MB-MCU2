#include "bsp.h"

/**
 * @brief  触发一次 PA0 (ADC_IN2) 转换并读取 12 位原始值
 * @retval 0~4095: 正常 ADC 转换值; 0xFFFF: 转换超时失败
 */
uint16_t ADC_Read_IN2_Raw(void)
{
    uint32_t timeout = 800000;

    /* 1. 清除上一次转换完成标志 (EOC) */
    LL_ADC_ClearFlag_EOC();

    /* 2. 软件触发规则组开始转换 */
    LL_ADC_REG_StartConversionSWStart();

    /* 3. 等待转换完成标志置位（带超时保护，防止硬件异常卡死 ThreadX 线程） */
    while (!LL_ADC_IsActiveFlag_EOC())
    {
        if (--timeout == 0)
        {
            return 0xFFFF;
        }
    }

    /* 4. 读取 12 位右对齐转换结果（范围 0 ~ 4095） */
    return LL_ADC_REG_ReadConversionData12();
}

/**
 * @brief  读取 PA0 (ADC_IN2) 电压值（单位：mV，假设参考电压 VDDA = 3300mV）
 * @retval 电压值 (mV)，失败返回 0xFFFF
 */

uint16_t ADC_Read_IN2_Voltage_mV(void)
{
    uint16_t raw = ADC_Read_IN2_Raw();
    if (raw == 0xFFFF)
    {
        return 0xFFFF;
    }

    /* 12位 ADC 满量程 4095，先乘 3300 再除 4095 保证整数精度 */
    return (uint16_t)(((uint32_t)raw * 3300U) / 4095U);
}


