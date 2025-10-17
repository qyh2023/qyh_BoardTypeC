//
// Created by user on 2025/10/14.
//

#ifndef QYH1012_IMU_H
#define QYH1012_IMU_H


class IMU{

private:
    float yaw_angle = 0;
    float pitch_angle = 0;
    float acc_range = 0;  // 转化后的量程
    float gyro_range = 0;

    // Accel_X_in_g * g = 实际加速度
    float Accel_X_in_g = 0;
    float Accel_Y_in_g = 0;
    float Accel_Z_in_g = 0;
    //实际加速度
    float Accel_X = 0;
    float Accel_Y = 0;
    float Accel_Z = 0;

    float Gyro_X_rate = 0;
    float Gyro_Y_rate = 0;
    float Gyro_Z_rate = 0;
	
public:
    // [[nodiscard]] float yaw() const {return yaw_angle; } // 查看imu解算得到的yaw角弧度
    // static float pitch() {return pitch_angle; } // 查看imu解算得到的pitch角弧度
    void acc_calculate();

    void gyro_calculate();


};




#endif //QYH1012_IMU_H