/*********************************************************************************************
* �ļ���
* ���ߣ�
* ˵����
* �޸ģ�
* ע�ͣ�
*********************************************************************************************/
/*********************************************************************************************
* ͷ�ļ�
*********************************************************************************************/
#include "drv_lcd/ili93xx.h"
#ifdef HAL_SRAM_MODULE_ENABLED

#define DEBUG 0

#if DEBUG
#define DEBUG_PRINT       printf
#else
#define DEBUG_PRINT(...)
#endif


void HAL_FSMC_MspInit(void);
void HAL_FSMC_GPIO_MspInit(void);

/*********************************************************************************************
* ȫ�ֱ���
*********************************************************************************************/
typedef struct
{
  short wide;
  short high;
  uint32_t id;
  uint8_t dir;    //���������������ƣ�0��������1��������
  uint8_t wram;//��ʼдgramָ��
  uint8_t rram;//��ʼ��gramָ��
  uint8_t setx;//����x����ָ��
  uint8_t sety;//����y����ָ��
}Ili93xx_dev_t;

Ili93xx_dev_t Ili93xx = {
  .wide = ILI93XX_HIGH,
  .high = ILI93XX_WIDE,
  .rram = 0x22,
  .id = 0,
  .dir = 1,
};

/*********************************************************************************************
* ���ƣ�ILI93xx_WriteReg
* ���ܣ���LCDָ���Ĵ���д������
* ������r:�Ĵ�����ַ; d:Ҫд���ֵ
* ���أ���
* �޸ģ�
* ע�ͣ�
*********************************************************************************************/
void ILI93xx_WriteReg(uint16_t r, uint16_t d)
{
  ILI93XX_WCMD(r);
  ILI93XX_WDATA(d);
}

/*********************************************************************************************
* ���ƣ�ILI93xx_ReadReg
* ���ܣ���ȡ�Ĵ�����ֵ
* ������r:�Ĵ�����ַ
* ���أ�������ֵ
* �޸ģ�
* ע�ͣ�
*********************************************************************************************/
uint16_t ILI93xx_ReadReg(uint16_t r)
{
  uint16_t v;
  ILI93XX_WCMD(r);
  v = ILI93XX_RDATA();
  return v;
}

/*********************************************************************************************
* ���ƣ�Ili93xx_init()
* ���ܣ�Ili93xx��ʼ��
* ��������
* ���أ���
* �޸ģ�
* ע�ͣ�
*********************************************************************************************/
void Ili93xx_GpioInit(void)
{
//  GPIO_InitTypeDef  GPIO_InitStructure;  
//  
//  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
//  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
//  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
//  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
//  //reset
//  // 
//  //black light
//  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);
//  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
//  GPIO_Init(GPIOD, &GPIO_InitStructure);
//  GPIO_SetBits(GPIOD, GPIO_Pin_2);
  
  rt_pin_mode(50, PIN_MODE_OUTPUT);
  rt_pin_write(50, 1);
}

/*********************************************************************************************
* ���ƣ�Ili93xx_IDGet
* ���ܣ�Ili93xxid��ȡ
* ������
* ���أ�
* �޸ģ�
* ע�ͣ�
*********************************************************************************************/
uint32_t Ili93xx_IDGet()
{
  uint32_t id = ILI93xx_ReadReg(0);
  if (id == 0)
  {
    ILI93XX_WCMD(0Xd3);
    int a=ILI93XX_RDATA();	//dummy read
    int b=ILI93XX_RDATA();	//����0X00
    int c=ILI93XX_RDATA();   	//��ȡ93
    int d=ILI93XX_RDATA();  	//��ȡ41
    id = (c << 8) | d;
  }
  if ((id == 0x9325) ||
      (id == 0x9328) ||
      (id == 0xD3D3) ||
      (id == 0x9341))
  {
    return id;
  }
  DEBUG_PRINT("error: Ili93xx can't find lcd ic\r\n");
  return 0;
}

/*********************************************************************************************
* ���ƣ�Ili93xx_init()
* ���ܣ�Ili93xx��ʼ��
* ��������
* ���أ���
* �޸ģ�
* ע�ͣ�
*********************************************************************************************/
uint8_t Ili93xx_init(void)
{
  HAL_FSMC_GPIO_MspInit();
  HAL_FSMC_MspInit();
  
  delay_ms(50);
  Ili93xx_GpioInit();
  Ili93xx.id = Ili93xx_IDGet();
  if(Ili93xx.id == 0)
    return 1;
  
  if (Ili93xx.id == 0x9341)
  {
    Ili93xx.wram = 0x2C;
    ILI93XX_WCMD(0xCF);
    ILI93XX_WDATA(0x00);
    ILI93XX_WDATA(0xC1);
    ILI93XX_WDATA(0X30);
    ILI93XX_WCMD(0xED);
    ILI93XX_WDATA(0x64);
    ILI93XX_WDATA(0x03);
    ILI93XX_WDATA(0X12);
    ILI93XX_WDATA(0X81);
    ILI93XX_WCMD(0xE8);
    ILI93XX_WDATA(0x85);
    ILI93XX_WDATA(0x10);
    ILI93XX_WDATA(0x7A);
    ILI93XX_WCMD(0xCB);
    ILI93XX_WDATA(0x39);
    ILI93XX_WDATA(0x2C);
    ILI93XX_WDATA(0x00);
    ILI93XX_WDATA(0x34);
    ILI93XX_WDATA(0x02);
    ILI93XX_WCMD(0xF7);
    ILI93XX_WDATA(0x20);
    ILI93XX_WCMD(0xEA);
    ILI93XX_WDATA(0x00);
    ILI93XX_WDATA(0x00);
    ILI93XX_WCMD(0xC0);                                           //Power control
    ILI93XX_WDATA(0x1B);                                          //VRH[5:0]
    ILI93XX_WCMD(0xC1);                                           //Power control
    ILI93XX_WDATA(0x01);                                          //SAP[2:0];BT[3:0]
    ILI93XX_WCMD(0xC5);                                           //VCM control
    ILI93XX_WDATA(0x30); 	                                        //3F
    ILI93XX_WDATA(0x30); 	                                        //3C
    ILI93XX_WCMD(0xC7);                                           //VCM control2
    ILI93XX_WDATA(0XB7);
    
    ILI93XX_WCMD(0x36);                                           // Memory Access Control
    
    if(Ili93xx.dir)
      ILI93XX_WDATA((1<<7)|(1<<6)|(1<<5)|ILI93XX_RS_PIN);                 //���µ���,������
    else
      ILI93XX_WDATA((0<<7)|(0<<6)|(0<<5)|ILI93XX_RS_PIN);                 //������,���ϵ���
    
    ILI93XX_WCMD(0x3A);
    ILI93XX_WDATA(0x55);
    ILI93XX_WCMD(0xB1);
    ILI93XX_WDATA(0x00);
    ILI93XX_WDATA(0x1A);
    ILI93XX_WCMD(0xB6);                                           // Display Function Control
    ILI93XX_WDATA(0x0A);
    ILI93XX_WDATA(0xA2);
    ILI93XX_WCMD(0xF2);                                           // 3Gamma Function Disable
    ILI93XX_WDATA(0x00);
    ILI93XX_WCMD(0x26);                                           //Gamma curve selected
    ILI93XX_WDATA(0x01);
    ILI93XX_WCMD(0xE0);                                           //Set Gamma
    ILI93XX_WDATA(0x0F);
    ILI93XX_WDATA(0x2A);
    ILI93XX_WDATA(0x28);
    ILI93XX_WDATA(0x08);
    ILI93XX_WDATA(0x0E);
    ILI93XX_WDATA(0x08);
    ILI93XX_WDATA(0x54);
    ILI93XX_WDATA(0XA9);
    ILI93XX_WDATA(0x43);
    ILI93XX_WDATA(0x0A);
    ILI93XX_WDATA(0x0F);
    ILI93XX_WDATA(0x00);
    ILI93XX_WDATA(0x00);
    ILI93XX_WDATA(0x00);
    ILI93XX_WDATA(0x00);
    ILI93XX_WCMD(0XE1);                                           //Set Gamma
    ILI93XX_WDATA(0x00);
    ILI93XX_WDATA(0x15);
    ILI93XX_WDATA(0x17);
    ILI93XX_WDATA(0x07);
    ILI93XX_WDATA(0x11);
    ILI93XX_WDATA(0x06);
    ILI93XX_WDATA(0x2B);
    ILI93XX_WDATA(0x56);
    ILI93XX_WDATA(0x3C);
    ILI93XX_WDATA(0x05);
    ILI93XX_WDATA(0x10);
    ILI93XX_WDATA(0x0F);
    ILI93XX_WDATA(0x3F);
    ILI93XX_WDATA(0x3F);
    ILI93XX_WDATA(0x0F);
    
    ILI93XX_WCMD(0x2B);
    ILI93XX_WDATA(0x00);
    ILI93XX_WDATA(0x00);
    ILI93XX_WDATA(0x00);                                          //ILI93XX_WDATA(0x01);
    ILI93XX_WDATA(0xef);                                          //ILI93XX_WDATA(0x3f);
    ILI93XX_WCMD(0x2A);
    ILI93XX_WDATA(0x00);
    ILI93XX_WDATA(0x00);
    ILI93XX_WDATA(0x01);                                          //ILI93XX_WDATA(0x00);
    ILI93XX_WDATA(0x3f);                                          //ILI93XX_WDATA(0xef);
    
    ILI93XX_WCMD(0x11);                                           //Exit Sleep
    delay_ms(120);
    ILI93XX_WCMD(0x29);                                           //display on
    
    Ili93xx_SetWindow(0, 0, Ili93xx.wide, Ili93xx.high);              //���ô���Ϊ������Ļ
  }
  else if ((Ili93xx.id == 0x9325) || (Ili93xx.id == 0x9328) || (Ili93xx.id == 0xD3D3))            //ILI9328   OK
  {
    Ili93xx.wram = 0x22;
    char sm = 0;
    char ss = 1;
    char gs = 1;
    if(Ili93xx.dir)
      gs = 0;
    ILI93xx_WriteReg(0x00EC,0x108F);                            // internal timeing
    ILI93xx_WriteReg(0x00EF,0x1234);                            // ADD
    ILI93xx_WriteReg(0x0001,0x0000|(ss<<8) | (sm<<10));
    ILI93xx_WriteReg(0x0002,0x0700);                            //��Դ����
    //DRIVE TABLE(�Ĵ��� 03H)
    //BIT3=AM BIT4:5=ID0:1
    //AM      ID0     ID1               FUNCATION
    // 0      0       0	                R->L    D->U
    // 1      0       0	                D->U	R->L
    // 0      1       0	                L->R    D->U
    // 1      1       0                 D->U	L->R
    // 0      0       1	                R->L    U->D
    // 1      0       1                 U->D	R->L
    // 0      1       1                 L->R    U->D �����������.
    // 1      1       1	                U->D	L->R
    if(Ili93xx.dir)
      ILI93xx_WriteReg(0x0003,(1<<12)|(1<<5)|(1<<4)|(1<<3));      //65K
    else
      ILI93xx_WriteReg(0x0003,(1<<12)|(0<<5)|(0<<4)|(0<<3));      //65K
    
    ILI93xx_WriteReg(0x0004,0x0000);
    ILI93xx_WriteReg(0x0008,0x0202);
    ILI93xx_WriteReg(0x0009,0x0000);
    ILI93xx_WriteReg(0x000a,0x0000);                            //display setting
    ILI93xx_WriteReg(0x000c,0x0001);                            //display setting
    ILI93xx_WriteReg(0x000d,0x0000);                            //0f3c
    ILI93xx_WriteReg(0x000f,0x0000);
    //��Դ����
    ILI93xx_WriteReg(0x0010,0x0000);
    ILI93xx_WriteReg(0x0011,0x0007);
    ILI93xx_WriteReg(0x0012,0x0000);
    ILI93xx_WriteReg(0x0013,0x0000);
    ILI93xx_WriteReg(0x0007,0x0001);
    delay_ms(50);
    ILI93xx_WriteReg(0x0010,0x1490);
    ILI93xx_WriteReg(0x0011,0x0227);
    delay_ms(50);
    ILI93xx_WriteReg(0x0012,0x008A);
    delay_ms(50);
    ILI93xx_WriteReg(0x0013,0x1a00);
    ILI93xx_WriteReg(0x0029,0x0006);
    ILI93xx_WriteReg(0x002b,0x000d);
    delay_ms(50);
    ILI93xx_WriteReg(0x0020,0x0000);
    ILI93xx_WriteReg(0x0021,0x0000);
    delay_ms(50);
    //٤��У��
    ILI93xx_WriteReg(0x0030,0x0000);
    ILI93xx_WriteReg(0x0031,0x0604);
    ILI93xx_WriteReg(0x0032,0x0305);
    ILI93xx_WriteReg(0x0035,0x0000);
    ILI93xx_WriteReg(0x0036,0x0C09);
    ILI93xx_WriteReg(0x0037,0x0204);
    ILI93xx_WriteReg(0x0038,0x0301);
    ILI93xx_WriteReg(0x0039,0x0707);
    ILI93xx_WriteReg(0x003c,0x0000);
    ILI93xx_WriteReg(0x003d,0x0a0a);
    delay_ms(50);
    ILI93xx_WriteReg(0x0050,0x0000);                            //ˮƽGRAM��ʼλ��
    ILI93xx_WriteReg(0x0051,0x00ef);                            //ˮƽGRAM��ֹλ��
    
    ILI93xx_WriteReg(0x0052,0x0000);                            //��ֱGRAM��ʼλ��
    ILI93xx_WriteReg(0x0053,0x013f);                            //��ֱGRAM��ֹλ��
    
    ILI93xx_WriteReg(0x0060,(gs<<15)|0x2700);                   //320 line
    
    ILI93xx_WriteReg(0x0061,0x0001);
    ILI93xx_WriteReg(0x006a,0x0000);
    ILI93xx_WriteReg(0x0080,0x0000);
    ILI93xx_WriteReg(0x0081,0x0000);
    ILI93xx_WriteReg(0x0082,0x0000);
    ILI93xx_WriteReg(0x0083,0x0000);
    ILI93xx_WriteReg(0x0084,0x0000);
    ILI93xx_WriteReg(0x0085,0x0000);
    
    ILI93xx_WriteReg(0x0090,0x0010);
    ILI93xx_WriteReg(0x0092,0x0600);
    //������ʾ����
    ILI93xx_WriteReg(0x0007,0x0133);
    
    Ili93xx_SetWindow(0, 0, Ili93xx.wide, Ili93xx.high);              //���ô���Ϊ������Ļ
  }
  
  Ili93xx_FillColor(0, 0, Ili93xx.wide-1, Ili93xx.high-1, 0x0000);
  return 0;
}


/*********************************************************************************************
* ���ƣ�
* ���ܣ�
* ������
* ���أ�
* �޸ģ�
* ע�ͣ�
//DRIVE TABLE(�Ĵ��� 03H)
//BIT3=AM BIT4:5=ID0:1
//AM      ID0     ID1               FUNCATION
// 0      0       0	                R->L  D->U
// 1      0       0	                D->U  R->L
// 0      1       0	                L->R  D->U
// 1      1       0                 D->U  L->R
// 0      0       1	                R->L  U->D
// 1      0       1                 U->D  R->L
// 0      1       1                 L->R  U->D
// 1      1       1	                U->D  L->R
*********************************************************************************************/
uint8_t Ili93xx_DirectionSet(uint8_t dir)
{
  if(dir>8) return 1;
  uint16_t regVal = 0;
  //l-r/u-d
  regVal = ILI93xx_ReadReg(0x0003);
  regVal &= ~(7<<3);
  regVal |= (dir<<3);
  ILI93xx_WriteReg(0x0003,regVal);
  return 0;
}



/*********************************************************************************************
* ���ƣ�Ili93xx_prepare_write()
* ���ܣ�
* ��������
* ���أ���
* �޸ģ�
* ע�ͣ�
*********************************************************************************************/
void Ili93xx_PrepareWrite()
{
  ILI93XX_WCMD(Ili93xx.wram);
}


/********************************************************************************************/
void Ili93xx_SetCursorPos(short x,short y)
{
  if (Ili93xx.id == 0x9341)
  {
    ILI93XX_WCMD(0X2A);
    ILI93XX_WDATA(x>>8);
    ILI93XX_WDATA(x&0XFF);
    ILI93XX_WCMD(0X2B);
    ILI93XX_WDATA(y>>8);
    ILI93XX_WDATA(y&0XFF);
  }
  else if ((Ili93xx.id == 0x9325) || (Ili93xx.id == 0x9328))
  {
    ILI93xx_WriteReg(0x21, x);
    ILI93xx_WriteReg(0x20, y);
  }
}

/*********************************************************************************************
* ���ƣ�Ili93xx_set_activie_window()
* ���ܣ�
* ������x1 --
*       y1 --
*       x2 --
*       y2 --
* ���أ���
* �޸ģ�
* ע�ͣ�
*********************************************************************************************/
void Ili93xx_SetWindow(short x1, short y1, short x2, short y2)
{
  if (Ili93xx.id == 0x9341)
  {
    ILI93XX_WCMD(0X2A);
    ILI93XX_WDATA(x1>>8);
    ILI93XX_WDATA(x1&0XFF);
    ILI93XX_WDATA(x2>>8);
    ILI93XX_WDATA(x2&0XFF);
    ILI93XX_WCMD(0X2B);
    ILI93XX_WDATA(y1>>8);
    ILI93XX_WDATA(y1&0XFF);
    ILI93XX_WDATA(y2>>8);
    ILI93XX_WDATA(y2&0XFF);
  }
  else
  {
    ILI93xx_WriteReg(0x52, x1);
    ILI93xx_WriteReg(0x53, x2);  	
    ILI93xx_WriteReg(0x50, y1); 
    ILI93xx_WriteReg(0x51, y2);                      
  }
}


/********************************************************************************************/
void Ili93xx_PrepareFill(short x1, short y1, short x2, short y2)
{
  Ili93xx_SetWindow(x1,y1,x2,y2);
//  Ili93xx_SetCursorPos(x1, y1);
//  Ili93xx_PrepareWrite();
}


/********************************************************************************************/
void Ili93xx_DrawPoint(short x,short y,uint32_t color)
{
  Ili93xx_SetCursorPos(x,y);
  Ili93xx_PrepareWrite();		//��ʼд��GRAM
  ILI93XX_WDATA(color);
}

/********************************************************************************************/
unsigned short LCD_ili9320_BGR2RGB(unsigned short c)
{
 unsigned short r, g, b, rgb;

 b = (c>>0) & 0x1f;
 g = (c>>5) & 0x3f;
 r = (c>>11) & 0x1f;

 rgb = (b<<11) + (g<<5) + (r<<0);

 return(rgb);
}

uint32_t Ili93xx_ReadPoint(short x,short y)
{
  uint32_t r=0,g=0,b=0,color=0;
  Ili93xx_SetCursorPos(x,y);
  ILI93XX_WCMD(Ili93xx.rram);
  color = ILI93XX_RDATA();//dummy Read
  color = ILI93XX_RDATA();
  r = (color>>11)&0x001F;
  b = (color<<11)&0xF800;
  g = color&0x07E0;
  return LCD_ili9320_BGR2RGB(r|g|b);
}

/*********************************************************************************************
* ���ƣ�Ili93xx_FillColor
* ���ܣ�
* ������
* ���أ���
* �޸ģ�
* ע�ͣ�
*********************************************************************************************/
void Ili93xx_FillColor(short x1,short y1,short x2,short y2,uint32_t color)
{
  uint16_t x, y;
  Ili93xx_SetWindow(x1,y1,x2,y2);
  Ili93xx_SetCursorPos(x1, y1);
  Ili93xx_PrepareWrite();
  for (x=x1; x<=x2; x++)
  {
    for (y=y1; y<=y2; y++)
    {
      ILI93XX_WDATA(color);
    }
  }
  Ili93xx_SetWindow(0,0,Ili93xx.wide,Ili93xx.high);
}

/*********************************************************************************************
* ���ƣ�Ili93xx_FillData
* ���ܣ�
* ��������
* ���أ���
* �޸ģ�
* ע�ͣ�
*********************************************************************************************/
void Ili93xx_FillData(short x1,short y1,short x2,short y2,unsigned short* dat)
{
  short x, y;
  Ili93xx_SetWindow(x1,y1,x2,y2);
  Ili93xx_PrepareWrite();
  for (y=y1; y<=y2; y++)
  {
    for (x=x1; x<=x2; x++)
    {
      ILI93XX_WDATA(*dat++);
      //dat++;
    }
  }
}

/*********************************************************************************************
* 下面四个函数为了兼容rtt官方的lcd驱动程序，用于emwin
*********************************************************************************************/
void rt_Ili93xx_Fast_DrawPoint(const char *pixel, int x, int y)
{
	uint16_t color = *((uint16_t *)pixel);
  Ili93xx_SetCursorPos(x,y);
  Ili93xx_PrepareWrite();		//��ʼд��GRAM
  ILI93XX_WDATA(color);
}

void rt_Ili93xx_ReadPoint(char *pixel, int x, int y)
{
  uint16_t *color = (uint16_t *)pixel;
  uint32_t r=0,g=0,b=0,data=0;
  if (x >= Ili93xx.wide || y >= Ili93xx.high)
  {
      *color = 0; //超过了范围,直接返回
      return;
  }
  Ili93xx_SetCursorPos(x,y);
  ILI93XX_WCMD(Ili93xx.rram);
  data = ILI93XX_RDATA();//dummy Read
  data = ILI93XX_RDATA();
  r = (data>>11)&0x001F;
  b = (data<<11)&0xF800;
  g = data&0x07E0;
  *color=LCD_ili9320_BGR2RGB(r|g|b);
}

//同种颜色画线
void rt_Ili93xx_HLine(const char *pixel, int x1, int x2, int y)
{
	int xsize = x2 - x1 + 1;
  Ili93xx_SetCursorPos(x1,y);
  Ili93xx_PrepareWrite();
	uint16_t *p = (uint16_t *)pixel;
	for (; xsize > 0; xsize--)
		ILI93XX_WDATA(*p);
}

//按点颜色画线
void rt_Ili93xx_BlitLine(const char *pixel, int x, int y, rt_size_t size)
{
  Ili93xx_SetCursorPos(x, y);
  Ili93xx_PrepareWrite();
	uint16_t *p = (uint16_t *)pixel;
	for (; size > 0; size--, p++)
		ILI93XX_WDATA(*p);
}

#endif //HAL_SRAM_MODULE_ENABLED
