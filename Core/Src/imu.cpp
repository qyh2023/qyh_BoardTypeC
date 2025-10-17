//
// Created by user on 2025/10/14.
//

#include "../Inc/imu.h"
#include <cmath>

#define GRAVITY_ACCELERATION 9.80665f

extern "C" {
#include "stm32f4xx_hal.h"
#include "main.h"
#include "bmi088.h"
    extern TIM_HandleTypeDef htim6;
    extern uint8_t rx_data_acc[6];
    extern uint8_t rx_data_gyro[6];
    extern IMU imu;
    // 这些是你已有的 C 函数声明（片选与读写）

}

uint8_t acc_raw_range;
uint8_t gyro_raw_range;
int16_t Accel_X_int16;
int16_t Accel_Y_int16;
int16_t Accel_Z_int16;

IMU imu;

void IMU::acc_calculate() {
    // 1. 设置/读取 acc 0x41 寄存器中的量程range参数，并换算为量程系数 acc_range
    bmi088_accel_read_reg(0x41, &acc_raw_range, 1);  //raw_range 是 "0x00" 形式
    // code here
    switch (acc_raw_range) {
        case 0x00: {
            this -> acc_range = 6 * GRAVITY_ACCELERATION;
        }
            break;
        case 0x01:
            this -> acc_range = 12 * GRAVITY_ACCELERATION;
            break;
        case 0x02:
            this -> acc_range = 24 * GRAVITY_ACCELERATION;
            break;
        case 0x03:
            this -> acc_range = 48 * GRAVITY_ACCELERATION;
            break;
        default:

            break;
    }

    // 2. 读取acc0x12寄存器中的6位acc数据
    //bmi088_accel_read_reg(0x12, rx_data_acc, 6);
    uint8_t ACC_X_LSB = rx_data_acc[0];
    uint8_t ACC_X_MSB = rx_data_acc[1];
    uint8_t ACC_Y_LSB = rx_data_acc[2];
    uint8_t ACC_Y_MSB = rx_data_acc[3];
    uint8_t ACC_Z_LSB = rx_data_acc[4];
    uint8_t ACC_Z_MSB = rx_data_acc[5];

    Accel_X_int16 = ACC_X_MSB * 256 + ACC_X_LSB;
    Accel_Y_int16 = ACC_Y_MSB * 256 + ACC_Y_LSB;
    Accel_Z_int16 = ACC_Z_MSB * 256 + ACC_Z_LSB;

    // 3. 用量程系数将原始数据转换为常用单位  // 不用量程系数，直接原始数据 --> 常用单位
    // code here
    this -> Accel_X_in_g = static_cast<float>(Accel_X_int16 / 32768.0  * pow(2, acc_raw_range + 1.0) * 1.5);
    this -> Accel_Y_in_g = static_cast<float>(Accel_Y_int16 / 32768.0  * pow(2, acc_raw_range + 1.0) * 1.5);
    this -> Accel_Z_in_g = static_cast<float>(Accel_Z_int16 / 32768.0  * pow(2, acc_raw_range + 1.0) * 1.5);

    this -> Accel_X = Accel_X_in_g * GRAVITY_ACCELERATION;
    this -> Accel_Y = Accel_Y_in_g * GRAVITY_ACCELERATION;
    this -> Accel_Z = Accel_Z_in_g * GRAVITY_ACCELERATION;

}

void IMU::gyro_calculate(){
    // 1. 设置/读取gyro0x0F寄存器中的量程range参数，并换算为量程系数
    bmi088_accel_read_reg(0x41, &gyro_raw_range, 1);  //raw_range 是 "0x00" 格式
    // code here
    switch (gyro_raw_range) {
        case 0x00: {
            this -> gyro_range = 4000.0;
        }
            break;
        case 0x01:
            this -> gyro_range = 2000.0;
            break;
        case 0x02:
            this -> gyro_range = 1000.0;
            break;
        case 0x03:
            this -> gyro_range = 500.0;
            break;
        case 0x04:
            this -> gyro_range = 250.0;
            break;
        default:

            break;
    }
    // 2. 读取gyro0x02寄存器中的6位gyro数据
    // bmi088_accel_read_reg(0x02, rx_data_gyro, 6);
    uint8_t GYRO_X_LSB = rx_data_gyro[0];
    uint8_t GYRO_X_MSB = rx_data_gyro[1];
    uint8_t GYRO_Y_LSB = rx_data_gyro[2];
    uint8_t GYRO_Y_MSB = rx_data_gyro[3];
    uint8_t GYRO_Z_LSB = rx_data_gyro[4];
    uint8_t GYRO_Z_MSB = rx_data_gyro[5];

    // 高低8位拼起来
    int16_t GYRO_X_int16 = GYRO_X_MSB * 256 + GYRO_X_LSB;
    int16_t GYRO_Y_int16 = GYRO_Y_MSB * 256 + GYRO_Y_LSB;
    int16_t GYRO_Z_int16 = GYRO_Z_MSB * 256 + GYRO_Z_LSB;

    // 3. 用量程系数将原始数据转换为常用单位
    this -> Gyro_X_rate = linear_map(GYRO_X_int16, -32767, 32767, -(this -> gyro_range)/2, (this -> gyro_range)/2);
    this -> Gyro_Y_rate = linear_map(GYRO_Y_int16, -32767, 32767, -(this -> gyro_range)/2, (this -> gyro_range)/2);
    this -> Gyro_Z_rate = linear_map(GYRO_Z_int16, -32767, 32767, -(this -> gyro_range)/2, (this -> gyro_range)/2);

}