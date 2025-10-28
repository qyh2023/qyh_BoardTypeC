//
// Created by user on 2025/10/25.
//
#ifndef QYH1012_REMOTE_CTRL_H
#define QYH1012_REMOTE_CTRL_H
#include <stdint.h>

// channel
#define RC_CH_VALUE_MIN 364
#define RC_CH_VALUE_OFFSET 1024
#define RC_CH_VALUE_MAX 1684

// 开关
#define RC_SW_UP 1
#define RC_SW_MID 3
#define RC_SW_DOWN 2

// 数据长度
#define RC_FRAME_LENGTH 18


// 先不用
typedef struct {
    struct {
        uint16_t ch0, ch1, ch2, ch3;
        uint8_t s1, s2;
    } rc;
    struct {
        int16_t x, y, z;
        uint8_t press_l, press_r;
    } mouse;
    struct {
        uint16_t v;
    } key;
} RC_CtrlData;


class RemoteCtrl{

private:
    uint32_t last_received_tick_ = 0;  // 上一次接收到数据的tick
    void rc_init(void);
    const char *switch_names_[3] = {"UP", "MID", "DOWN"};

public:
    RemoteCtrl() {  // 构造函数
        rc_init();  // 在创建对象时自动调用 rc_init()
    }
    bool RC_IS_CONNECTED = false;  // 连接标志
    // uint8_t rx_buff_[RC_FRAME_LENGTH] = {0};
    uint8_t rx_data_[RC_FRAME_LENGTH] = {0};  //rx_buff_ 搬过来的 rx_data_
    float ch0_value_ = 0;
    float ch1_value_ = 0;
    float ch2_value_ = 0;
    float ch3_value_ = 0;
    enum {UP, MID, DOWN} switch1_, switch2_;



    bool RC_IsConnected(void);
    void rc_data_process(uint8_t *pData);
    void handle();



};


#endif //QYH1012_REMOTE_CTRL_H