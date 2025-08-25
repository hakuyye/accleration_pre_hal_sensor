#include "drv_lcd.h"

#ifdef HAL_SRAM_MODULE_ENABLED
#if LCD_FONT_EN
#include "font.h"
#include "gbk_st16.h"
#endif
#include <string.h>
//#define DRV_DEBUG

#define LOG_TAG "drv.lcd"
#include <drv_log.h>

#define LCD_DEVICE(dev) (struct drv_lcd_device *)(dev)
struct drv_lcd_device
{
    struct rt_device parent;

    struct rt_device_graphic_info lcd_info;
};
static struct drv_lcd_device _lcd;

//rt驱动层需要使用的函数
struct rt_device_graphic_ops fsmc_lcd_ops ={RT_NULL,};

static rt_err_t drv_lcd_init(struct rt_device *device)
{
  if(St7789_init() == 0)
  {
  	//    lcd_dev.screen->id = 0x7789;
		_lcd.lcd_info.width=ST7789_WIDE;
		_lcd.lcd_info.height=ST7789_HIGH;

		fsmc_lcd_ops.set_pixel=rt_St7789_Fast_DrawPoint;
		fsmc_lcd_ops.get_pixel=rt_St7789_ReadPoint;
		fsmc_lcd_ops.draw_hline=rt_St7789_HLine;
		fsmc_lcd_ops.blit_line=rt_St7789_BlitLine;
    return 0;
  }
  else if(Ili93xx_init() == 0)
  {
  	//    lcd_dev.screen->id = 0x93FF;
		_lcd.lcd_info.width=ILI93XX_HIGH;
		_lcd.lcd_info.height=ILI93XX_WIDE;

		fsmc_lcd_ops.set_pixel=rt_Ili93xx_Fast_DrawPoint;
		fsmc_lcd_ops.get_pixel=rt_Ili93xx_ReadPoint;
		fsmc_lcd_ops.draw_hline=rt_Ili93xx_HLine;
		fsmc_lcd_ops.blit_line=rt_Ili93xx_BlitLine;
    return 0;
  }
	LOG_E("LCD Initializaion Fail");
  return 1;
}

static rt_err_t drv_lcd_control(struct rt_device *device, int cmd, void *args)
{
    struct drv_lcd_device *lcd = LCD_DEVICE(device);
    switch (cmd)
    {
    case RTGRAPHIC_CTRL_GET_INFO:
    {
        struct rt_device_graphic_info *info = (struct rt_device_graphic_info *)args;

        RT_ASSERT(info != RT_NULL);

        //this needs to be replaced by the customer
        info->pixel_format  = lcd->lcd_info.pixel_format;
        info->bits_per_pixel = lcd->lcd_info.bits_per_pixel;
        info->width = lcd->lcd_info.width;
        info->height = lcd->lcd_info.height;
    }
    break;
    }

    return RT_EOK;
}

#ifdef RT_USING_DEVICE_OPS
const static struct rt_device_ops lcd_ops =
    {
        drv_lcd_init,
        RT_NULL,
        RT_NULL,
        RT_NULL,
        RT_NULL,
        drv_lcd_control};
#endif

int drv_lcd_hw_init(void)
{
    rt_err_t result = RT_EOK;
    struct rt_device *device = &_lcd.parent;
    /* memset _lcd to zero */
    memset(&_lcd, 0x00, sizeof(_lcd));

    _lcd.lcd_info.bits_per_pixel = 16;
    _lcd.lcd_info.pixel_format = RTGRAPHIC_PIXEL_FORMAT_RGB565;

    device->type = RT_Device_Class_Graphic;
#ifdef RT_USING_DEVICE_OPS
    device->ops = &lcd_ops;
#else
    device->init = drv_lcd_init;
    device->control = drv_lcd_control;
#endif
    device->user_data = &fsmc_lcd_ops;
    /* register lcd device */
    rt_device_register(device, "lcd", RT_DEVICE_FLAG_RDWR | RT_DEVICE_FLAG_STANDALONE);

    return result;
}
INIT_DEVICE_EXPORT(drv_lcd_hw_init);

#endif  //HAL_SRAM_MODULE_ENABLED
