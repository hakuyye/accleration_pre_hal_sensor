/*
 * Copyright (c) 2006-2025, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-06-17     RT-Thread    first version
 */

#include <rtthread.h>

#define DBG_TAG "main"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>
#include <rtdevice.h>

#include "lis3dh_drv.h"
#include "htu21d_drv.h"
#include "fbm320_drv.h"
#include <stdio.h>
#include <stdint.h>
#include <board.h>
#include "mqttclient.h"
#include "cjson_app.h"
#include "led.h"

#ifndef KAWAII_MQTT_HOST
#define KAWAII_MQTT_HOST               "44.232.241.40"//broker.emqx.io
#endif
#ifndef KAWAII_MQTT_PORT
#define KAWAII_MQTT_PORT               "1883"
#endif
#ifndef KAWAII_MQTT_CLIENTID
#define KAWAII_MQTT_CLIENTID           "mqttx_d9aec245"
#endif
#ifndef KAWAII_MQTT_USERNAME
#define KAWAII_MQTT_USERNAME           "mqtt_user"
#endif
#ifndef KAWAII_MQTT_PASSWORD
#define KAWAII_MQTT_PASSWORD           "12345678"
#endif
#ifndef KAWAII_MQTT_SUBTOPIC
#define KAWAII_MQTT_SUBTOPIC           "topic_stm32_sub_xwy"
#endif
#ifndef KAWAII_MQTT_PUBTOPIC
#define KAWAII_MQTT_PUBTOPIC           "topic_stm32_pub_xwy"
#endif
rt_thread_t th_sensor,tid_mqtt;
rt_mailbox_t dmb;
rt_base_t BEEP_PIN;
typedef struct{
    int light;
    float tem;
    float hum;
    float press;
    float acc_x;
    float acc_y;
    float acc_z;
    float idle;
}data_sensor,*pdata_sensor;
//data_sensor sensor;


static void sub_topic_handle1(void* client, message_data_t* msg)
{
    (void) client;

        KAWAII_MQTT_LOG_I("-----------------------------------------------------------------------------------\n");
        KAWAII_MQTT_LOG_I("%s:%d %s()...\ntopic: %s\nmessage:%s", __FILE__, __LINE__, __FUNCTION__, msg->topic_name, (char*)msg->message->payload);
        KAWAII_MQTT_LOG_I("-----------------------------------------------------------------------------------\n");
    cJSON *cjson_data, *led,*beep;

    cjson_data = cJSON_Parse((char*)msg->message->payload);//将json字符串转化成CJSON结构体类型的数据

    if(!cjson_data)
     {
         //转换错误则退出解析
         rt_kprintf("json phase error%s\r\n",cjson_data);
         cJSON_Delete(cjson_data);
         return;
     }

     /*将"CMD"成员 放入ccmd*/
//     ccmd = cJSON_GetObjectItem(cjson_data,"CMD");

     led = cJSON_GetObjectItem(cjson_data, "led");
     if (led != NULL)
     {
//         rt_kprintf("%d",led);
         write_led(led->valueint);
         KAWAII_MQTT_LOG_I("led: %d\n", led->valueint);
     }
     beep = cJSON_GetObjectItem(cjson_data, "beep");
          if (beep != NULL)
          {

              KAWAII_MQTT_LOG_I("%s",beep->valuestring);
              if (strcmp(beep->valuestring, "true") == 0) {
                  rt_pin_write(BEEP_PIN, PIN_HIGH);
              }
              else if(strcmp(beep->valuestring, "false") == 0){
                  rt_pin_write(BEEP_PIN, PIN_LOW);
              }
//              write_led(beep->valueint);
//              rt_kprintf("led: %d\n", beep->valueint);
          }


         /* 删除json对象，释放内存 */

     cJSON_Delete(cjson_data);
//    (void) client;
//    KAWAII_MQTT_LOG_I("-----------------------------------------------------------------------------------\n");
//    KAWAII_MQTT_LOG_I("%s:%d %s()...\ntopic: %s\nmessage:%s", __FILE__, __LINE__, __FUNCTION__, msg->topic_name, (char*)msg->message->payload);
//    KAWAII_MQTT_LOG_I("-----------------------------------------------------------------------------------\n");
}

//static int count=0;
static int mqtt_publish_handle1(mqtt_client_t *client,const char *message)
{
//    data_sensor s;
//    data_sensor s;
//    float data_sensor[7];
//    int light;
//    if (rt_mb_recv(dmb, (rt_ubase_t*)&s, RT_WAITING_FOREVER) == RT_EOK) {
//        rt_kprintf("current light :%5d\n", sensor.light);
//        rt_kprintf("acc[x] = %.1f, acc[y] = %.1f, acc[z] = %.1f\n",sensor.acc_x,sensor.acc_y, sensor.acc_z);//姿态加速度
//        rt_kprintf("tem = %.1f℃\nhum = %.1f%%\n",sensor.tem, sensor.hum);
//        rt_kprintf("pressure = %.1fhPa\n",sensor.press/100.f);
//    }

//    snprintf(message, sizeof(message), "Value: %d", received_data);
//    msg_upload.temperature=(double)sensor.tem;
//    msg_upload.huminity=(double)sensor.hum;
//    msg_upload.light=sensor.light;
//    msg_upload.pressure=(double)sensor.press;
//    msg_upload.x=(double)sensor.acc_x;
//    msg_upload.y=(double)sensor.acc_y;
//    msg_upload.z=(double)sensor.acc_z;
//            rt_kprintf("%.1f %.1f %d %.1f %.1f %.1f %.1f \n",sensor.tem,sensor.hum,sensor.light,sensor.press,sensor.acc_x,sensor.acc_y,sensor.acc_z);
//            rt_kprintf("%.1f %.1f %d %.1f %.1f %.1f %.1f \n",msg_upload.temperature,msg_upload.huminity,msg_upload.light,msg_upload.pressure,msg_upload.x,msg_upload.y,msg_upload.z);

    mqtt_message_t msg;
    memset(&msg, 0, sizeof(msg));

    msg.qos = QOS0;

    msg.payload = (void *)message;

    return mqtt_publish(client, KAWAII_MQTT_PUBTOPIC, &msg);
}

static void kawaii_mqtt_demo(void *parameter)
{
    pdata_sensor recv_sensor;
    char payload[200];  // 确保缓冲区足够大
    mqtt_client_t *client = NULL;

    rt_thread_delay(6000);

    mqtt_log_init();

    client = mqtt_lease();

    mqtt_set_host(client, KAWAII_MQTT_HOST);
    mqtt_set_port(client, KAWAII_MQTT_PORT);
    mqtt_set_user_name(client, KAWAII_MQTT_USERNAME);
    mqtt_set_password(client, KAWAII_MQTT_PASSWORD);
    mqtt_set_client_id(client, KAWAII_MQTT_CLIENTID);
    mqtt_set_clean_session(client, 1);

    KAWAII_MQTT_LOG_I("The ID of the Kawaii client is: %s ", KAWAII_MQTT_CLIENTID);

    mqtt_connect(client);

    mqtt_subscribe(client, KAWAII_MQTT_SUBTOPIC, QOS0, sub_topic_handle1);

    while (1) {
        if (rt_mb_recv(dmb, (rt_ubase_t*)&recv_sensor, RT_WAITING_FOREVER) == RT_EOK){
            msg_upload_def msg_upload;
            char* out=NULL;
//                   rt_kprintf("current light :%5d\n", recv_sensor->light);
//                   rt_kprintf("acc[x] = %.1f, acc[y] = %.1f, acc[z] = %.1f\n",recv_sensor->acc_x,recv_sensor->acc_y, recv_sensor->acc_z);//姿态加速度
//                   rt_kprintf("tem = %.1f℃\nhum = %.1f%%\n",recv_sensor->tem, recv_sensor->hum);
//                   rt_kprintf("pressure = %.1fhPa\n",recv_sensor->press/100.f);

            snprintf(msg_upload.temperature, sizeof(msg_upload.temperature), "%.1f", recv_sensor->tem);
            snprintf(msg_upload.huminity, sizeof(msg_upload.huminity), "%.1f", recv_sensor->hum);
            snprintf(msg_upload.light, sizeof(msg_upload.light), "%d", recv_sensor->light);
            snprintf(msg_upload.pressure, sizeof(msg_upload.pressure), "%.1f", recv_sensor->press);
            snprintf(msg_upload.x, sizeof(msg_upload.x), "%.1f", recv_sensor->acc_x);
            snprintf(msg_upload.y, sizeof(msg_upload.y), "%.1f", recv_sensor->acc_y);
            snprintf(msg_upload.z, sizeof(msg_upload.z), "%.1f", recv_sensor->acc_z);

//            rt_kprintf(":%s\n---",msg_upload.light);
//           rt_kprintf("%s,  %s---,  %s---\n",msg_upload.x,msg_upload.y, msg_upload.z);//姿态加速度
//           rt_kprintf("%s--\n %s--\n",msg_upload.huminity, msg_upload.huminity);
//           rt_kprintf("%s--\n",msg_upload.pressure);
            out=msg_upload_pack(&msg_upload);
            snprintf(payload, sizeof(payload),out);
            if(out==NULL){
                snprintf(payload,200,"{\"tem\": %s,\"hum\": %s,\"light\": %s,\"pressure\": %s,\"acc\": {\"acc[x]\": %s,\"acc[y]\": %s, \"acc[z]\": %s}}",msg_upload.temperature,msg_upload.huminity,msg_upload.light,msg_upload.pressure,msg_upload.x,msg_upload.y,msg_upload.z);

            }
//            rt_kprintf("%s", out);

            mqtt_publish_handle1(client,payload);
        }


        mqtt_sleep_ms(200);
    }
}
void th_sensor_entry(void *parameter){
    static data_sensor sensor;
//    static float data_sensor[]={0};
//    static int light;
    rt_err_t uwRet = RT_EOK;
    rt_device_t dev;
    struct rt_sensor_data data;
    dev = rt_device_find("li_bh1750");
    rt_device_open(dev, RT_DEVICE_FLAG_RDONLY);
    init_LED();

    lis3dh_init();
    htu21d_init();
    fbm320_init();
    while(1){
        if (rt_device_read(dev, 0, &data, 1) == 1){
            sensor.light=data.data.light;
//            rt_mb_send(dmb,(rt_ubase_t)light);
//            rt_kprintf("current light :%5d\n", sensor.light);
        }

        lis3dh_read_data(&sensor.acc_x, &sensor.acc_y, &sensor.acc_z);
//        rt_kprintf("acc[x] = %.1f, acc[y] = %.1f, acc[z] = %.1f\n", sensor.acc_x, sensor.acc_y, sensor.acc_z);//姿态加速度

        sensor.tem=read_temp();
        sensor.hum=read_humi();
//        rt_kprintf("tem = %.1f℃\nhum = %.1f%%\n",sensor.tem, sensor.hum);

        fbm320_read_data(&sensor.idle,&sensor.press);
//        rt_kprintf("pressure = %.1fhPa\n",sensor.press/100.f);
//        rt_mb_send(dmb,(rt_ubase_t)&sensor);
//                rt_kprintf("current light :%5d\n", sensor.light);
//                rt_kprintf("acc[x] = %.1f, acc[y] = %.1f, acc[z] = %.1f\n",sensor.acc_x,sensor.acc_y, sensor.acc_z);//姿态加速度
//                rt_kprintf("tem = %.1f℃\nhum = %.1f%%\n",sensor.tem, sensor.hum);
//                rt_kprintf("pressure = %.1fhPa\n",sensor.press/100.f);
        uwRet = rt_mb_send(dmb, (rt_ubase_t)&sensor);
        if(uwRet == RT_EOK)
            rt_kprintf("mailbox success\n");
        else
            rt_kprintf("mailbox failed\n");
        rt_thread_mdelay(200);
    }
}



int main(void)
{
    dmb=rt_mb_create("dmb", 1, RT_IPC_FLAG_PRIO);
    if(dmb != RT_NULL)
        rt_kprintf("mailbox create success\n");

    th_sensor = rt_thread_create("th_sensor", th_sensor_entry, NULL, 1024, 20, 5);//创建线程
    if(th_sensor==RT_NULL){
        LOG_E("th_sensor_create failed...\n");//打印错误信息
        return -RT_ERROR;
    }
    LOG_D("th_sensor_create success\n");

    rt_thread_t tid_mqtt;

    tid_mqtt = rt_thread_create("kawaii_demo", kawaii_mqtt_demo, RT_NULL, 2048, 17, 10);
    if (tid_mqtt == RT_NULL) {
        return -RT_ERROR;
    }

    rt_thread_startup(tid_mqtt);
    rt_thread_startup(th_sensor);
    return RT_EOK;
}

//#include <rtthread.h>
//#include <rtdevice.h>
//#include <stdio.h>
//#include <stdint.h>
//#include "mqttclient.h"
//
//#define DBG_TAG "main"
//#define DBG_LVL DBG_LOG
//#include <rtdbg.h>
//
//#define SENSOR_DEVICE_NAME    "li_bh1750"    /* 传感器设备名称 */
//
//#ifndef KAWAII_MQTT_SUBTOPIC
//#define KAWAII_MQTT_SUBTOPIC           "rtt-sub"
//#endif
//#ifndef KAWAII_MQTT_PUBTOPIC
//#define KAWAII_MQTT_PUBTOPIC           "rtt_pub_teacher"
//#endif
//#define KAWAII_MQTT_CLIENTID           "rtthread001"
///* 邮箱控制块 */
//static rt_mailbox_t test_mb = RT_NULL;
//
//static void sub_topic_handle1(void* client, message_data_t* msg)
//{
//    (void) client;
//    KAWAII_MQTT_LOG_I("-----------------------------------------------------------------------------------");
//    KAWAII_MQTT_LOG_I("%s:%d %s()...\ntopic: %s\nmessage:%s", __FILE__, __LINE__, __FUNCTION__, msg->topic_name, (char*)msg->message->payload);
//    KAWAII_MQTT_LOG_I("-----------------------------------------------------------------------------------");
//}
//
//
//static int mqtt_publish_handle1(mqtt_client_t *client)
//{
//    mqtt_message_t msg;
//    memset(&msg, 0, sizeof(msg));
//
//    msg.qos = QOS0;
//    msg.payload = (void *)"this is a kawaii mqtt test ...";
//
//    return mqtt_publish(client, KAWAII_MQTT_PUBTOPIC, &msg);
//}
//
//static int mqtt_publish_handle2(mqtt_client_t *client, const char *message)
//{
//    mqtt_message_t msg;
//    memset(&msg, 0, sizeof(msg));
//
//    msg.qos = QOS0;
//    msg.payload = (void *)message;
//
//    return mqtt_publish(client, "rtt_pub_teacher", &msg);
//}
//static void kawaii_mqtt_demo(void *parameter)
//{
//    int rc;
//    mqtt_client_t *client = NULL;
//    rt_uint32_t received_data;
//    char message[64];
//
//    rt_thread_delay(5000);
//
//    mqtt_log_init();
//
//    client = mqtt_lease();
//
//    mqtt_set_host(client, "broker.emqx.io");
//    mqtt_set_port(client, "1883");
//    mqtt_set_user_name(client, "group11");
//    mqtt_set_password(client, "group11");
//    mqtt_set_client_id(client, KAWAII_MQTT_CLIENTID);
//    mqtt_set_clean_session(client, 1);
//
//    KAWAII_MQTT_LOG_I("The ID of the Kawaii client is: %s ", KAWAII_MQTT_CLIENTID);
//
//    rc = mqtt_connect(client);
//    KAWAII_MQTT_LOG_I("mqtt_connect return : %d ", rc);
//
//
//    mqtt_subscribe(client, "rtt_sub_teacher", QOS0, sub_topic_handle1);
//
//    //发布一条消息
//    mqtt_publish_handle1(client);
//
//    while (1) {
//
//        //mqtt_sleep_ms(4 * 1000);
//        if (rt_mb_recv(test_mb, &received_data, RT_WAITING_FOREVER) == RT_EOK)
//        {
//            // 处理接收到的数据
//            rt_kprintf("thread mqtt: received data: 0x%x\n\n", received_data);
//            // 将整型变量转换为字符串
//            snprintf(message, sizeof(message), "Value: %d", received_data);
////            使用修改后的pub函数，发送变量
//            mqtt_publish_handle2(client, message);
//        }
//        mqtt_sleep_ms(500);
//    }
//}
//
//int ka_mqtt(void)
//{
//    rt_thread_t tid_mqtt;
//
//    tid_mqtt = rt_thread_create("kawaii_demo", kawaii_mqtt_demo, RT_NULL, 2048, 17, 10);
//
//    if (tid_mqtt == RT_NULL) {
//        return -RT_ERROR;
//    }
//
//    rt_thread_startup(tid_mqtt);
//
//    return RT_EOK;
//}
//MSH_CMD_EXPORT(ka_mqtt, Kawaii MQTT client test program);
//
//int main(void)
//{
//    int count = 1;
//    rt_err_t uwRet = RT_EOK;
//    struct rt_sensor_data sensor_data;
//    rt_device_t dev;
//
//    dev = rt_device_find(SENSOR_DEVICE_NAME);
//        /* 以只读及轮询模式打开传感器设备 */
//    rt_device_open(dev, RT_DEVICE_FLAG_RDONLY);
//
//    ka_mqtt();
//
//    //创建邮箱
//    test_mb = rt_mb_create("mb_test", 1, RT_IPC_FLAG_PRIO);
//
//    if(test_mb != RT_NULL)
//        rt_kprintf("mailbox create success\n");
//
//    while (1)
//    {
//
//
//        rt_device_read(dev, 0, &sensor_data, 1);
//        //发送邮件
//        uwRet = rt_mb_send(test_mb, (rt_uint32_t)sensor_data.data.light);
//        if(uwRet == RT_EOK)
//            rt_kprintf("mailbox success\n");
//        else
//            rt_kprintf("mailbox failed\n");
//
//        rt_thread_mdelay(1000);
//    }
//
//    return RT_EOK;
//}

