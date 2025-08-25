/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-06-16     17895       the first version
 */
#include "led.h"
rt_base_t LED1_PIN_NUM;
rt_base_t LED2_PIN_NUM;
rt_base_t LED3_PIN_NUM;
rt_base_t LED4_PIN_NUM;
rt_base_t BEEP_PIN;
void init_LED(){
    LED1_PIN_NUM = rt_pin_get("PE.0");//获取PE0的引脚
     LED2_PIN_NUM = rt_pin_get("PE.1");
     LED3_PIN_NUM = rt_pin_get("PE.2");
     LED4_PIN_NUM = rt_pin_get("PE.3");
     rt_pin_mode(LED1_PIN_NUM, PIN_MODE_OUTPUT);
     rt_pin_mode(LED2_PIN_NUM, PIN_MODE_OUTPUT);
     rt_pin_mode(LED3_PIN_NUM, PIN_MODE_OUTPUT);
     rt_pin_mode(LED4_PIN_NUM, PIN_MODE_OUTPUT);
     rt_pin_write(LED1_PIN_NUM, PIN_HIGH);
     rt_pin_write(LED2_PIN_NUM, PIN_HIGH);
     rt_pin_write(LED3_PIN_NUM, PIN_HIGH);
     rt_pin_write(LED4_PIN_NUM, PIN_HIGH);
     BEEP_PIN = rt_pin_get("PD.6");
     rt_pin_mode(BEEP_PIN, PIN_MODE_OUTPUT);
     rt_pin_write(BEEP_PIN, PIN_LOW);//初始化

}
void write_led(unsigned char cmd){
    if(cmd&0x01){
        rt_pin_write(LED1_PIN_NUM, PIN_LOW);
    }else{
        rt_pin_write(LED1_PIN_NUM, PIN_HIGH);
    }
    if(cmd&(0x01<<1)){
        rt_pin_write(LED2_PIN_NUM, PIN_LOW);
    }else{
        rt_pin_write(LED2_PIN_NUM, PIN_HIGH);
    }
    if(cmd&(0x01<<2)){
        rt_pin_write(LED3_PIN_NUM, PIN_LOW);
    }else{
        rt_pin_write(LED3_PIN_NUM, PIN_HIGH);
    }
    if(cmd&(0x01<<3)){
        rt_pin_write(LED4_PIN_NUM, PIN_LOW);
    }else{
        rt_pin_write(LED4_PIN_NUM, PIN_HIGH);
    }
}


