//
// Created by zliqiang on 25-10-5.
//

#ifndef PID_H
#define PID_H


/*---------------C Scope----------------*/
#ifdef __cplusplus
 extern "C" {
#endif

#include "common_inc.h"
#include "mt6816_base.h"

typedef struct
{
    volatile float speed_now;
    volatile float target_speed;
    volatile float target_position;
    volatile float position_now;

    volatile int last_angle;
    volatile int32_t Increment; //10个100us内的增量
    volatile int total_increment;
    // 速度环的PID参数
    volatile float Speed_kp;
    volatile float Speed_ki;
    volatile float Speed_kd;
    volatile int Speed_Out;
    // 位置环的PID参数
    volatile float Position_Kp;
    volatile float Position_Ki;
    volatile float Position_Kd;
    volatile int  bias_position;


    // 超前角的PID参数
    volatile float Leadangle_Kp;
    volatile float Leadangle_Ki;
    volatile float Leadangle_Kd;
    volatile int Lead_angle_Out;
} PID_parameter;

class PID{
public:
    PID(MT6816Base* _mt6816);//构造函数

    void Init();
    void Speed_PID(void);

    void Position_PID(void);

    void PID_Exe(void);

    PID_parameter pid_para;

    MT6816Base* mt6816;

};


#ifdef __cplusplus
}

/*------------------------------C++ Scope--------------*/




#endif

#endif //PID_H
