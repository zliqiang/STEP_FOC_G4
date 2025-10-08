//
// Created by zliqiang on 25-10-3.
//
#include "button.h"

Button::Button(uint8_t _id, uint32_t _Interval) {
    time = 0;
    interval = _Interval;
    id = _id;
    last_pin_state = false;
}


void Button::Tick() {
    time += interval;

    bool pin_state = ReadButtonPin();

    if (last_pin_state != pin_state) {
        if (pin_state) {
            //松开
            // printf("button %d release\r\n",id);
            button_state = UP;
            if (time - press_time > LONG_PRESS_TIME) {
                //长按
                // printf("button %d long press\r\n",id);
                button_state = LONG_PRESS;

            }
        }else {
            //按下
            press_time = time;
            // printf("button %d press\r\n",id);
            button_state = DOWN;
        }
        last_pin_state = pin_state;
    }


}


bool Button::ReadButtonPin() {
    switch (id) {
        case 1:
            return HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_4) == GPIO_PIN_SET;
        case 2:
            return HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_5) == GPIO_PIN_SET;
        default:
            return false;
    }
}
