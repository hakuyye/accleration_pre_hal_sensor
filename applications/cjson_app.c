#include <cjson_app.h>
#include <stdio.h>
/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-06-16     17895       the first version
 */
/*
{
    "temperature":23.6,
    "huminity":53.2,
    "light":1245,
    "pressure":-234.1,
     "acc":{
         "acc[x]":2.3,
         "acc[y]":2.7,
         "acc[z]":7.2
     }
}

{
    "tem_range":40,
    "light_range":2000,
    "fan":false
    "led":false
}
i2cDrv {"tem_range":40,"light_range":2000}
 */

char *msg_upload_pack(pmsg_upload_def msg){
    char* json_string=NULL;//返回json字符串
    cJSON* monitor=NULL;
    cJSON* temperature=NULL;
    cJSON* huminity=NULL;
    cJSON* light=NULL;
    cJSON* pressure=NULL;
    cJSON* acc=NULL;
    cJSON* x=NULL;
    cJSON* y=NULL;
    cJSON* z=NULL;

//    rt_kprintf("%s ",msg->temperature);
//    rt_kprintf("%s ",msg->huminity);
//    rt_kprintf("%s ",msg->light);
//    rt_kprintf("%s ",msg->x);
//    rt_kprintf("%s ",msg->y);
//    rt_kprintf("%s\n",msg->z);

    monitor = cJSON_CreateObject();
    if(monitor==NULL){
        rt_kprintf("monitor null");
        goto end;
    }

    temperature=cJSON_CreateString(msg->temperature);
    if(temperature==NULL){
        rt_kprintf("tem null");
        goto end;
    }
    cJSON_AddItemToObject(monitor,"tem",temperature);


    huminity=cJSON_CreateString(msg->huminity);
        if(huminity==NULL){
            rt_kprintf("huminity null");
            goto end;
        }
        cJSON_AddItemToObject(monitor,"hum",huminity);

    light=cJSON_CreateString(msg->light);
        if(light==NULL){
            rt_kprintf("light null");
            goto end;
        }
        cJSON_AddItemToObject(monitor,"light",light);

    pressure=cJSON_CreateString(msg->pressure);
       if(pressure==NULL){
           rt_kprintf("pressure null");
           goto end;
       }
       cJSON_AddItemToObject(monitor,"pressure",pressure);

     acc=cJSON_CreateObject();
     cJSON_AddItemToObject(monitor,"acc",acc);
         if(acc==NULL){
             rt_kprintf("acc null");
             goto end;
         }

     x=cJSON_CreateString(msg->x);
        if(x==NULL){
            rt_kprintf("x null");
            goto end;
        }
        cJSON_AddItemToObject(acc,"acc[x]",x);

    y=cJSON_CreateString(msg->y);
        if(y==NULL){
            rt_kprintf("y null");
            goto end;
        }
        cJSON_AddItemToObject(acc,"acc[y]",y);

    z=cJSON_CreateString(msg->z);
        if(z==NULL){
            rt_kprintf("z null");
            goto end;
        }
        cJSON_AddItemToObject(acc,"acc[z]",z);

    json_string=cJSON_PrintUnformatted(monitor);


       end:
//          rt_kprintf("end===============\n");
           cJSON_Delete(monitor);
           return json_string;
}

void msg_recv_parse(pmsg_recv_def msg_recv,char* json_string){
    cJSON* msg_json=NULL;
    msg_json=cJSON_Parse(json_string);
    msg_recv->tem_range=(double)(cJSON_GetObjectItem(msg_json,"tem_range")->valuedouble);
    msg_recv->light_range=(int)(cJSON_GetObjectItem(msg_json,"light_range")->valueint);

//    rt_kprintf("-------------\n");
//    rt_kprintf("%.1f %d",msg_recv->tem_range,msg_recv->light_range);
//    rt_kprintf("-------------\n");

}
