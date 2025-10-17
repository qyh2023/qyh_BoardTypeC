//
// Created by user on 2025/10/12.
//
# include "bmi088.h"
# include "main.h"
# include "spi.h"
# include "bmi088.h"
// 参考
/*
HAL_SPI_Transmit(SPI_HandleTypeDef *hspi, const uint8_t *pData, uint16_t Size, uint32_t Timeout);
HAL_SPI_Receive(SPI_HandleTypeDef *hspi, uint8_t *pData, uint16_t Size, uint32_t Timeout);
while (HAL_SPI_GetState(&hspi1) == HAL_SPI_STATE_BUSY_TX);
while (HAL_SPI_GetState(&hspi1) == HAL_SPI_STATE_BUSY_RX);
*/
// 片选
void BMI088_ACCEL_NS_L(void) {
    HAL_GPIO_WritePin(CS1_ACCEL_GPIO_Port, CS1_ACCEL_Pin, GPIO_PIN_RESET);
}
void BMI088_ACCEL_NS_H(void) {
    HAL_GPIO_WritePin(CS1_ACCEL_GPIO_Port, CS1_ACCEL_Pin, GPIO_PIN_SET);
}
void BMI088_GYRO_NS_L(void) {
    HAL_GPIO_WritePin(CS1_GYRO_GPIO_Port, CS1_GYRO_Pin, GPIO_PIN_RESET);
}
void BMI088_GYRO_NS_H(void) {
    HAL_GPIO_WritePin(CS1_GYRO_GPIO_Port, CS1_GYRO_Pin, GPIO_PIN_SET);
}


// 读写 ///////////////////////////////////////////////////////
void bmi088_write_byte(const uint8_t tx_data) {  //一个字节
    HAL_SPI_Transmit(&hspi1, &tx_data, 1, 1000);  // 1个byte
    while (HAL_SPI_GetState(&hspi1) == HAL_SPI_STATE_BUSY_TX);
}


void bmi088_read_byte(uint8_t *rx_data, const uint8_t length) {
    HAL_SPI_Receive(&hspi1, rx_data, length, 1000);
    while (HAL_SPI_GetState(&hspi1) == HAL_SPI_STATE_BUSY_RX);
}

void bmi088_write_reg(const uint8_t reg, const uint8_t data) {
    uint8_t tx_buffer[2];

    // 构造发送缓冲区：
    // 0x00 表示写操作，接着是寄存器地址（reg），最后是数据（data）
    tx_buffer[0] = (reg & 0x7F);  // 地址部分（位1-7），掩码确保寄存器地址只保留7位
    tx_buffer[1] = data;          // 数据部分（位8-15）

    // 通过 SPI 发送数据
    HAL_SPI_Transmit(&hspi1, tx_buffer, 2, 1000);  // 发送 2 个字节，包含寄存器地址和数据
    while (HAL_SPI_GetState(&hspi1) == HAL_SPI_STATE_BUSY_TX);  // 等待传输完成
}


/////////////////////////////////////////////////////////////
// 参考: acc写入，相当于加上片选的 bmi088_write_reg 函数
void bmi088_accel_write_single_reg(const uint8_t reg, const uint8_t data) {
    BMI088_GYRO_NS_H();
    BMI088_ACCEL_NS_L();

    bmi088_write_byte(reg & 0x7F);
    bmi088_write_byte(data);

    BMI088_ACCEL_NS_H();
}
// gyro写入
void bmi088_gyro_write_single_reg(const uint8_t reg, const uint8_t tx_data){ // gyro写入
    BMI088_ACCEL_NS_H();
    BMI088_GYRO_NS_L();  // 使能

    bmi088_write_byte(reg & 0x7F);    //写 : 第一位为0
    bmi088_write_byte(tx_data);

    BMI088_GYRO_NS_H();
}
// 读acc(有dummy)
void bmi088_accel_read_reg(const uint8_t reg, uint8_t *rx_data, const uint8_t length){ // 加速度计读取，注意需要忽略第一位数据dummy byte
    uint8_t dummy_byte;;
    BMI088_GYRO_NS_H();
    BMI088_ACCEL_NS_L();   // 使能

    bmi088_write_byte(reg | 0x80);    //读 : 第一位为1
    bmi088_read_byte(&dummy_byte, 1);  // 传 uint8_t
    bmi088_read_byte(rx_data, length);// 传数组

    BMI088_ACCEL_NS_H();
}

//读 gyro
void bmi088_gyro_read_reg(const uint8_t reg, uint8_t *rx_data, const uint8_t length){ // 陀螺仪读取
    BMI088_ACCEL_NS_H();
    BMI088_GYRO_NS_L();  // 使能

    bmi088_write_byte(reg | 0x80);    //读 : 第一位为1
    bmi088_read_byte(rx_data, length);// 传数组

    BMI088_GYRO_NS_H();
}







