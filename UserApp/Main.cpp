#include "mt6816_base.h"
#include "pwm_controller.h"
#include "TB67H450_Driver.h"
#include "stm32g4xx_hal.h"
#include "common_inc.h"
#include "button.h"
#include "Flash_WR.h"
#include "FOC.h"
#include "PID.h"


MT6816Base mt6816;
TB67H450 tb67h450;
Button btn1(1,10);
Button btn2(2,10);
FOC foc(&mt6816,&tb67h450);
PID pid(&mt6816);

uint16_t FlashDateWrite[201];//200个校准数据和一个零点数据
uint16_t FlashDateRead[201];
uint8_t flag1 = 0;

uint32_t time1=0, time2=0;
uint32_t start, end, elapsed;
void Main() {
    // 初始化MT6816
    FlashStatus status;
    status = flash_read_data(DATA_SECTOR_ADDR, FlashDateRead, 201);

    mt6816.MT6816_Init();
    tb67h450.InitGpio();
    tb67h450.InitPwm();

    foc.FOC_Init();
    pid.Init();

    int data_num = 0;


    uint8_t First_step = 1;
    uint16_t angle;


    // for(int m = 0; m < 200; m++) {
    //     printf("Flash Read Data[%d]: %d\r\n", m, FlashDateRead[m]);
    // }

    // for(int m = 0; m < 200; m++) {
    //     FlashDateWrite[m] = m+1;
    // }
    //
    // status = simple_flash_write(DATA_SECTOR_ADDR, FlashDateWrite, 200);
    int step = 0;
    HAL_TIM_Base_Start_IT(&htim1); // 启动TIM1并启用中断
    HAL_TIM_Base_Start_IT(&htim2); // 启动TIM2并启用中断

    // printf("start\r\n");
    // tb67h450.Sleep();
    for (int i=0;i<500;i++) {
        printf("%d\r\n",0);
    }
    // HAL_Delay(100);

    // 使能DWT跟踪单元
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    // 清零并启用周期计数器
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
    while(true) {



        if(btn2.button_state==Button::LONG_PRESS){
            btn2.button_state = Button::UP;
            tb67h450.SetIN_PWMA(100);
            tb67h450.SetIN_PWMB(100);
            angle = mt6816.UpdateAngle();
            // printf("Angle: %f\r\n", angle*360.0/16384.0);
            while (data_num<201)
            {
                tb67h450.FullStepCtrl(data_num % 4);
                HAL_Delay(100);
                angle = mt6816.UpdateAngle();

                FlashDateWrite[data_num] = angle;
                // printf("FlashDateWrite: %d\r\n", FlashDateWrite[data_num]);
                data_num++;
            }
            data_num=0;
            tb67h450.Sleep();
            status = simple_flash_write(DATA_SECTOR_ADDR, FlashDateWrite, 201);
            printf("Encoder_Cali Suceess!\r\n");

        }


        // pid.pid_para.target_speed = 20;
        // pid.pid_para.target_position = 0;

        // mt6816.UpdateAngle();
        // uint16_t elec_angle = foc.Secter_traking();
        //
        // pid.PID_Exe();
        // // foc.FOC_Ctrl(pid.pid_para.Speed_Out,0);
        // foc.FOC_Ctrl(10,0);

        if (flag1 == 1) {
            float time_us = (float)elapsed / SystemCoreClock * 1000000; // 转换为微秒
            // printf("%f\r\n",time_us);
            // printf("%.2f\r\n",pid.pid_para.speed_now);
            // printf("%d\r\n",foc.elec_angle);
            // if (pid.pid_para.speed_now>10 || pid.pid_para.speed_now<-10)
            printf("%.2f\r\n",pid.pid_para.speed_now);
            // printf("%d\r\n",time2);
            flag1 = 0;
        }

        // mt6816.UpdateAngle();
        // uint16_t elec_angle = foc.Secter_traking();
        // foc.FOC_Ctrl(pid.pid_para.Speed_Out,0);
        
    }
}

/* 在main.c中添加回调函数 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM1) {
        // TIM1 20kHz中断处理
        // 例如：控制PWM或高频任务



        start = DWT->CYCCNT; // 读取开始计数值
        // ... 这里放置你需要测量的代码


        mt6816.UpdateAngle();
        uint16_t elec_angle = foc.Secter_traking();

        pid.PID_Exe();
        // foc.FOC_Ctrl(pid.pid_para.Speed_Out,0);
        foc.FOC_Ctrl(10,0);


        end = DWT->CYCCNT;   // 读取结束计数值

        elapsed = end - start; // 得到消耗的CPU周期数
        flag1 = 1;
        // time1++;
        // if (time1 >= 20000) {
        //     flag1 = 1;
        //     time2++;
        //     time1 = 0;
        // }


    }
    else if (htim->Instance == TIM2) {
        // printf("time2 intrrupt\r\n");
        btn1.Tick();
        btn2.Tick();
        // TIM2 100Hz中断处理
        // 例如：更新显示、读取传感器等
    }
}

