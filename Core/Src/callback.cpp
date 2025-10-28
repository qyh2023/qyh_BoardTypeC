#include "imu.h"

#include "stm32f4xx_hal.h"
#include "core_cm4.h"  // 对于 Cortex-M4
#include "stm32f4xx_hal_uart.h"
#include "main.h"
#include "usart.h"
#include "remote_ctrl.h"
#include <string.h>
//
// Created by user on 2025/10/15.
//
// callback.cpp
// 若你的工程是 C++，HAL 的回调函数必须放在 extern "C" 里，避免 C++ 名字修饰

#ifdef __cplusplus
extern "C"{
#endif

    void BMI088_ACCEL_NS_L(void);
    void BMI088_ACCEL_NS_H(void);
    void BMI088_GYRO_NS_L(void);
    void BMI088_GYRO_NS_H(void);
    void bmi088_write_byte(uint8_t tx_data);
    void bmi088_read_byte(uint8_t *rx_data, uint8_t length);

    // 你提供的两个读寄存器函数（如果已在别处实现，可删掉下面声明）
    void bmi088_accel_read_reg(uint8_t reg, uint8_t *rx_data, uint8_t length);
    void bmi088_gyro_read_reg(uint8_t reg, uint8_t *rx_data, uint8_t length);


#ifdef __cplusplus
 }
#endif



extern TIM_HandleTypeDef htim6;
extern uint8_t rx_data_acc[6];
extern uint8_t rx_data_gyro[6];
extern IMU imu;
extern RC_CtrlData rc_ctrl1_data;
extern RemoteCtrl remote_ctrl;
extern uint8_t rx_buff[RC_FRAME_LENGTH];

// extern void RemoteCtrl::rc_data_process(uint8_t *pData);

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM6) {
        // bmi088_gyro_read_reg (0x00,  rx_data_gyro,  1);

        bmi088_accel_read_reg(0x12, rx_data_acc, sizeof(rx_data_acc));
        bmi088_gyro_read_reg (0x02,  rx_data_gyro,  sizeof(rx_data_gyro));
        // 尽量不要在这里做复杂运算与打印??
        // TODO: 在这里做数据解析、零偏 /尺度因子校准、单位换算与发布
        imu.acc_calculate();
        imu.gyro_calculate();
    }
}

//
// // uart
// //判断数据长度，是否为有效数据 刷新RC class里的连接状态  把rx_buf的数据memcpy到rx_data中
// void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t size) {
//
// }


// 空闲中断回调函数
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t size)
{
    // if(huart->Instance == USART3)
    // {
    //     // 更新连接状态
    //     remote_ctrl.RC_IS_CONNECTED = remote_ctrl.RC_IsConnected();
    //
    //     // rx_buff copy 到 rx_data 中
    //     memcpy(rx_buff, remote_ctrl.rx_data_, RC_FRAME_LENGTH);
    //
    //     // 重新启动接收
    //     HAL_UARTEx_ReceiveToIdle_DMA(&huart3, rx_buff, RC_FRAME_LENGTH);
    //
    // }
    // 更新连接状态
    remote_ctrl.RC_IS_CONNECTED = remote_ctrl.RC_IsConnected();

    // rx_buff copy 到 rx_data 中
    //memcpy(rx_buff, remote_ctrl.rx_data_, RC_FRAME_LENGTH);
    memcpy(remote_ctrl.rx_data_, rx_buff, RC_FRAME_LENGTH);

    // 重新启动接收
    HAL_UARTEx_ReceiveToIdle_DMA(&huart3, rx_buff, RC_FRAME_LENGTH);
    remote_ctrl.handle();
}

// RC_IS_CONNECTED

























