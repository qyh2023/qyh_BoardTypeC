//
// Created by user on 2025/10/25.
//
#include "remote_ctrl.h"
#include <stm32f4xx_hal.h>
#include "usart.h"
#include "main.h"

RC_CtrlData rc_ctrl1_data;
RemoteCtrl remote_ctrl;

void RemoteCtrl::rc_init(void) {
    //MX_USART3_UART_Init();
    // 启动DMA
    //HAL_UARTEx_ReceiveToIdle_DMA(&huart3, rx_buff_, RC_FRAME_LENGTH);  // uart3 直接写入 rx_buff

    // 确保空闲中断使能
    last_received_tick_ = HAL_GetTick();
}


// 检查连接是否正常 R
bool RemoteCtrl::RC_IsConnected() {
    // 判断是否已连接，检查上次接收的时间差
    if (HAL_GetTick() - last_received_tick_ < 500) {  // 0.5秒内有数据，认为连接正常(RC_IsConnected 定期调用)
        last_received_tick_ = HAL_GetTick();
        return true;
    }
    return false;
}

// 传入 class RemoteCtrl 中的 rx_data （由 rx_buff 搬运过来）
void RemoteCtrl::rc_data_process(uint8_t *pData){
    if(pData == NULL)
    {
        return;
    }

    rc_ctrl1_data.rc.ch0 = ((int16_t)pData[0] | ((int16_t)pData[1] << 8)) & 0x07FF;
    rc_ctrl1_data.rc.ch1 = (((int16_t)pData[1] >> 3) | ((int16_t)pData[2] << 5)) & 0x07FF;
    rc_ctrl1_data.rc.ch2 = (((int16_t)pData[2] >> 6) | ((int16_t)pData[3] << 2) | ((int16_t)pData[4] << 10)) & 0x07FF;
    rc_ctrl1_data.rc.ch3 = (((int16_t)pData[4] >> 1) | ((int16_t)pData[5] << 7)) & 0x07FF;

    rc_ctrl1_data.rc.s1 = ((pData[5] >> 4) & 0x000C) >> 2;
    rc_ctrl1_data.rc.s2 = ((pData[5] >> 4) & 0x0003);

    // rc_ctrl1_data.mouse.x = ((int16_t)pData[6]) | ((int16_t)pData[7] << 8);
    // rc_ctrl1_data.mouse.y = ((int16_t)pData[8]) | ((int16_t)pData[9] << 8);
    // rc_ctrl1_data.mouse.z = ((int16_t)pData[10]) | ((int16_t)pData[11] << 8);
    //
    // rc_ctrl1_data.mouse.press_l = pData[12];
    // rc_ctrl1_data.mouse.press_r = pData[13];
    //
    // rc_ctrl1_data.key.v = ((int16_t)pData[14]);// | ((int16_t)pData[15] << 8);

    //your control code ...
}

// 在 handle 里面写 解包、摇杆与开关的映射
void RemoteCtrl::handle() {
    // 将 uint8_t 变成 int
    rc_data_process(rx_data_);

    // 摇杆
    ch0_value_ = linear_map(rc_ctrl1_data.rc.ch0, RC_CH_VALUE_MIN, RC_CH_VALUE_MAX, -1, 1);
    ch1_value_ = linear_map(rc_ctrl1_data.rc.ch1, RC_CH_VALUE_MIN, RC_CH_VALUE_MAX, -1, 1);
    ch2_value_ = linear_map(rc_ctrl1_data.rc.ch2, RC_CH_VALUE_MIN, RC_CH_VALUE_MAX, -1, 1);
    ch3_value_ = linear_map(rc_ctrl1_data.rc.ch3, RC_CH_VALUE_MIN, RC_CH_VALUE_MAX, -1, 1);

    // 开关
    uint8_t s1 = rc_ctrl1_data.rc.s1;
    uint8_t s2 = rc_ctrl1_data.rc.s2;
    switch(s1)
    {
        case 1: switch1_ = UP;
            break;
        case 2: switch1_ = DOWN;
            break;
        case 3: switch1_ = MID;
            break;
        default:
            break;
    }
    switch(s2)
    {
        case 1: switch2_ = UP;
            break;
        case 2: switch2_ = MID;
            break;
        case 3: switch2_ = DOWN;
            break;
        default:
            break;
    }

}

// 在 main.c 中定义过了
// float linear_map(float x, float in_min, float in_max, float out_min, float out_max)
// {
//     return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
// }