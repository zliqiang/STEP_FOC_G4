//
// Created by zliqiang on 25-10-5.
//
#include "PID.h"
extern uint16_t FlashDateRead[201];

PID::PID(MT6816Base* _mt6816) {

    mt6816 = _mt6816;


}

void PID::Init() {
    pid_para.bias_position = 0;
    pid_para.Increment = 0;
    pid_para.last_angle=mt6816->angleData.rawAngle;
    pid_para.Lead_angle_Out=0;
    pid_para.speed_now=0;
    pid_para.target_position=FlashDateRead[200];
    // printf("zero_point = %d\r\n",FlashDateRead[200]);
    //PID部分
    pid_para.Leadangle_Kp = 2.43;
    pid_para.Leadangle_Kd     = 0;
    pid_para.Leadangle_Ki     = 0;

    pid_para.target_speed = 80;
    pid_para.Speed_kp     = 0.25;
    pid_para.Speed_ki     = 0.1;
    pid_para.Speed_kd     = 0.02;

    pid_para.Position_Kp = 0.03;
    pid_para.Position_Ki = 0;
    pid_para.Position_Kd = 0;
}

void PID::Speed_PID() {
    static float last_bias,integral_bias ,bias;
    bias = pid_para.target_speed - pid_para.speed_now;
    // if (bias * last_bias <0 || pid_para.Speed_Out > 800 || pid_para.Speed_Out < -800) {
    //     integral_bias = 0;
    // }else {
    //     if (integral_bias * pid_para.Speed_ki > -500 && integral_bias * pid_para.Speed_ki < 500) {
    //         integral_bias += bias;
    //     }
    // }
    integral_bias += bias;
    pid_para.Speed_Out = (pid_para.Speed_kp * bias + pid_para.Speed_ki * integral_bias + pid_para.Speed_kd * (bias - last_bias));
    if (pid_para.Speed_Out > 800) {pid_para.Speed_Out = 800;}
    if (pid_para.Speed_Out < -800) {pid_para.Speed_Out = -800;}
    last_bias = bias;
}

void PID::Position_PID() {
    static float last_bias,integral_bias ,bias;
    bias = pid_para.target_position - mt6816->angleData.rawAngle;
    if (bias >= 14000) {
        bias -= 16384;
    }
    if (bias <= -14000) {
        bias += 16384;
    }

    pid_para.target_speed = (pid_para.Position_Kp * bias + pid_para.Position_Ki * integral_bias + pid_para.Position_Kd * (bias - last_bias));
    if (pid_para.target_speed > 50) {pid_para.target_speed = 50;}
    if (pid_para.target_speed < -50) {pid_para.target_speed = -50;}
    last_bias = bias;

}
#define PI 3.14159265358979323846

uint32_t start1, end1, elapsed1;




// mt6816.UpdateAngle();
// uint16_t elec_angle = foc.Secter_traking();
//
// pid.PID_Exe();
// // foc.FOC_Ctrl(pid.pid_para.Speed_Out,0);
// foc.FOC_Ctrl(100,0);







void PID::PID_Exe() {
    static uint8_t count = 0;
    static int temp = 0;
    temp = (int) (mt6816->angleData.rawAngle - pid_para.last_angle);

    if (temp >= 14000) {
        temp -= 16384;
    }
    if (temp <= -14000) {
        temp += 16384;
    }
    pid_para.last_angle = (int)mt6816->angleData.rawAngle;
    pid_para.Increment += temp;
    pid_para.bias_position += temp;
    pid_para.total_increment += temp;
    // printf("temp = %d\r\n",temp);
    // pid_para.speed_now = (float)(temp/16384.0)*20000.0*60;//rpm
    // Speed_PID();
    // pid_para.Increment = 0;

    count++;
    if (count >= 10) {//20kHz进一次中断，10次为0.5ms

        // end1 = DWT->CYCCNT;   // 读取结束计数值
        // elapsed1 = end1 - start1; // 得到消耗的CPU周期数
        // float time_us1 = (float)elapsed1 / SystemCoreClock * 1000000; // 转换为微秒
        //
        // pid_para.speed_now = pid_para.Increment*2*PI*1000000/16384.0/time_us1;//deg/s
        // start1 = DWT->CYCCNT; // 读取开始计数值

        pid_para.speed_now = pid_para.Increment*2*PI*2000/16384.0;//deg/s
        // Position_PID();
        Speed_PID();
        pid_para.Increment = 0;
        count = 0;
    }

}



