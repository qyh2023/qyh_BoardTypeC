#include "imu.h"

#include "stm32f4xx_hal.h"
#include "main.h"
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




// // ---- 触发标志（ISR里置位，主循环里消费）----
// static volatile bool s_bmi088_tick = false;

// ---- TIM 中断回调（HAL弱符号重载）----
// extern "C" void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
// {
//     if (htim->Instance == TIM6) {
//         s_bmi088_tick = true;  // 只做轻活：置位
//     }
// }

// ---- 在主循环里调用的“服务函数”----
// void BMI088_ServiceTick()
// {
//     if (!s_bmi088_tick) return;
//     s_bmi088_tick = false;
//
//
//     bmi088_accel_read_reg(0x12, rx_data_acc, sizeof(rx_data_acc));
//     bmi088_gyro_read_reg (0x02,  rx_data_gyro,  sizeof(rx_data_gyro));
//
//     // TODO: 在这里做数据解析、零偏/尺度因子校准、单位换算与发布
//     imu.acc_calculate();
//     imu.gyro_calculate();
// }
