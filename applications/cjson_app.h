/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-06-16     17895       the first version
 */
#ifndef APPLICATIONS_CJSON_APP_H_
#define APPLICATIONS_CJSON_APP_H_

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <rtthread.h>
#include "cJSON.h"
//上传数据
typedef struct msg_upload{
    char temperature[5];
    char huminity[5];
    char light[5];
    char pressure[6];
    char x[5];
    char y[5];
    char z[5];


}msg_upload_def,*pmsg_upload_def;
//接收数据
typedef struct msg_recv{
    double tem_range;
    int light_range;

}msg_recv_def,*pmsg_recv_def;

char *msg_upload_pack(pmsg_upload_def msg);
void msg_recv_parse(pmsg_recv_def msg_recv,char* json_string);

#endif /* APPLICATIONS_CJSON_APP_H_ */
