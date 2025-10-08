//
// Created by zliqiang on 25-10-3.
//
#ifndef BUTTON_H
#define BUTTON_H

/*---------------C Scope----------------*/
#ifdef __cplusplus
extern "C" {
#endif




#ifdef __cplusplus
}

/*------------------------------C++ Scope--------------*/
#include <cstdint>

#include "gpio.h"
#include "common_inc.h"

#define LONG_PRESS_TIME  1000

class Button {
public:
    Button(uint8_t _id, uint32_t _Interval);//Port PIN 时间间隔

    enum ButtonType {
        UP,
        DOWN,
        LONG_PRESS,
        CLICK
    };

    GPIO_TypeDef *button_gpio;
    uint16_t button_Pin;

    void Tick();
    bool ReadButtonPin();

    uint32_t time;
    uint32_t press_time;
    uint32_t interval;
    uint8_t id;
    bool last_pin_state;
    ButtonType button_state;


};

#endif









#endif // !COMMON_INC


