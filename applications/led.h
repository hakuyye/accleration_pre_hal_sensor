/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-06-16     17895       the first version
 */
#ifndef APPLICATIONS_LED_H_
#define APPLICATIONS_LED_H_

#include <rtthread.h>
#include <rtdevice.h>
void init_LED();
void write_led(unsigned char cmd);

#endif /* APPLICATIONS_LED_H_ */
