/****************************************Copyright (c)**************************************************                         
**
**                                 http://www.powermcu.com
**
**--------------File Info-------------------------------------------------------------------------------
** File name:			GLCD.c
** Descriptions:		Has been tested SSD1289、ILI9320、R61505U、SSD1298、ST7781、SPFD5408B、ILI9325、ILI9328、
**						HX8346A、HX8347A
**------------------------------------------------------------------------------------------------------
** Created by:			AVRman
** Created date:		2012-3-10
** Version:					1.3
** Descriptions:		The original version
**
**------------------------------------------------------------------------------------------------------
** Modified by:			Paolo Bernardi
** Modified date:		03/01/2020
** Version:					2.0
** Descriptions:		simple arrangement for screen usage
********************************************************************************************************/

/* Includes ------------------------------------------------------------------*/
#include "GLCD.h" 
#include "AsciiLib.h"


/* Private variables ---------------------------------------------------------*/
static uint8_t LCD_Code;

/* Private define ------------------------------------------------------------*/
#define  ILI9320    0  /* 0x9320 */
#define  ILI9325    1  /* 0x9325 */
#define  ILI9328    2  /* 0x9328 */
#define  ILI9331    3  /* 0x9331 */
#define  SSD1298    4  /* 0x8999 */
#define  SSD1289    5  /* 0x8989 */
#define  ST7781     6  /* 0x7783 */
#define  LGDP4531   7  /* 0x4531 */
#define  SPFD5408B  8  /* 0x5408 */
#define  R61505U    9  /* 0x1505 0x0505 */
#define  HX8346A		10 /* 0x0046 */  
#define  HX8347D    11 /* 0x0047 */
#define  HX8347A    12 /* 0x0047 */	
#define  LGDP4535   13 /* 0x4535 */  
#define  SSD2119    14 /* 3.5 LCD 0x9919 */
extern uint32_t cc;
/*******************************************************************************
* Function Name  : Lcd_Configuration
* Description    : Configures LCD Control lines
* Input          : None
* Output         : None
* Return         : None
* Attention		 : None
*******************************************************************************/
static void LCD_Configuration(void)
{
	/* Configure the LCD Control pins */
	
	/* EN = P0.19 , LE = P0.20 , DIR = P0.21 , CS = P0.22 , RS = P0.23 , RS = P0.23 */
	/* RS = P0.23 , WR = P0.24 , RD = P0.25 , DB[0.7] = P2.0...P2.7 , DB[8.15]= P2.0...P2.7 */  
	LPC_GPIO0->FIODIR   |= 0x03f80000;
	LPC_GPIO0->FIOSET    = 0x03f80000;
}

/*******************************************************************************
* Function Name  : LCD_Send
* Description    : LCD写数据
* Input          : - byte: byte to be sent
* Output         : None
* Return         : None
* Attention		 : None
*******************************************************************************/
static __attribute__((always_inline)) void LCD_Send (uint16_t byte) 
{
	LPC_GPIO2->FIODIR |= 0xFF;          /* P2.0...P2.7 Output */
	LCD_DIR(1)		   				    				/* Interface A->B */
	LCD_EN(0)	                        	/* Enable 2A->2B */
	LPC_GPIO2->FIOPIN =  byte;          /* Write D0..D7 */
	LCD_LE(1)                         
	LCD_LE(0)														/* latch D0..D7	*/
	LPC_GPIO2->FIOPIN =  byte >> 8;     /* Write D8..D15 */
}

/*******************************************************************************
* Function Name  : wait_delay
* Description    : Delay Time
* Input          : - nCount: Delay Time
* Output         : None
* Return         : None
* Return         : None
* Attention		 : None 
*******************************************************************************/
static void wait_delay(int count)
{
	while(count--);
}

/*******************************************************************************
* Function Name  : LCD_Read
* Description    : LCD读数据
* Input          : - byte: byte to be read
* Output         : None
* Return         : 返回读取到的数据
* Attention		 : None
*******************************************************************************/
static __attribute__((always_inline)) uint16_t LCD_Read (void) 
{
	uint16_t value;
	
	LPC_GPIO2->FIODIR &= ~(0xFF);              /* P2.0...P2.7 Input */
	LCD_DIR(0);		   				           				 /* Interface B->A */
	LCD_EN(0);	                               /* Enable 2B->2A */
	wait_delay(30);							   						 /* delay some times */
	value = LPC_GPIO2->FIOPIN0;                /* Read D8..D15 */
	LCD_EN(1);	                               /* Enable 1B->1A */
	wait_delay(30);							   						 /* delay some times */
	value = (value << 8) | LPC_GPIO2->FIOPIN0; /* Read D0..D7 */
	LCD_DIR(1);
	return  value;
}

/*******************************************************************************
* Function Name  : LCD_WriteIndex
* Description    : LCD写寄存器地址
* Input          : - index: 寄存器地址
* Output         : None
* Return         : None
* Attention		 : None
*******************************************************************************/
static __attribute__((always_inline)) void LCD_WriteIndex(uint16_t index)
{
	LCD_CS(0);
	LCD_RS(0);
	LCD_RD(1);
	LCD_Send( index ); 
	wait_delay(22);	
	LCD_WR(0);  
	wait_delay(1);
	LCD_WR(1);
	LCD_CS(1);
}

/*******************************************************************************
* Function Name  : LCD_WriteData
* Description    : LCD写寄存器数据
* Input          : - index: 寄存器数据
* Output         : None
* Return         : None
* Attention		 : None
*******************************************************************************/
static __attribute__((always_inline)) void LCD_WriteData(uint16_t data)
{				
	LCD_CS(0);
	LCD_RS(1);   
	LCD_Send( data );
	LCD_WR(0);     
	wait_delay(1);
	LCD_WR(1);
	LCD_CS(1);
}

/*******************************************************************************
* Function Name  : LCD_ReadData
* Description    : 读取控制器数据
* Input          : None
* Output         : None
* Return         : 返回读取到的数据
* Attention		 : None
*******************************************************************************/
static __attribute__((always_inline)) uint16_t LCD_ReadData(void)
{ 
	uint16_t value;
	
	LCD_CS(0);
	LCD_RS(1);
	LCD_WR(1);
	LCD_RD(0);
	value = LCD_Read();
	
	LCD_RD(1);
	LCD_CS(1);
	
	return value;
}

/*******************************************************************************
* Function Name  : LCD_WriteReg
* Description    : Writes to the selected LCD register.
* Input          : - LCD_Reg: address of the selected register.
*                  - LCD_RegValue: value to write to the selected register.
* Output         : None
* Return         : None
* Attention		 : None
*******************************************************************************/
static __attribute__((always_inline)) void LCD_WriteReg(uint16_t LCD_Reg,uint16_t LCD_RegValue)
{ 
	/* Write 16-bit Index, then Write Reg */  
	LCD_WriteIndex(LCD_Reg);         
	/* Write 16-bit Reg */
	LCD_WriteData(LCD_RegValue);  
}

/*******************************************************************************
* Function Name  : LCD_WriteReg
* Description    : Reads the selected LCD Register.
* Input          : None
* Output         : None
* Return         : LCD Register Value.
* Attention		 : None
*******************************************************************************/
static __attribute__((always_inline)) uint16_t LCD_ReadReg(uint16_t LCD_Reg)
{
	uint16_t LCD_RAM;
	
	/* Write 16-bit Index (then Read Reg) */
	LCD_WriteIndex(LCD_Reg);
	/* Read 16-bit Reg */
	LCD_RAM = LCD_ReadData();      	
	return LCD_RAM;
}

/*******************************************************************************
* Function Name  : LCD_SetCursor
* Description    : Sets the cursor position.
* Input          : - Xpos: specifies the X position.
*                  - Ypos: specifies the Y position. 
* Output         : None
* Return         : None
* Attention		 : None
*******************************************************************************/
static void LCD_SetCursor(uint16_t Xpos,uint16_t Ypos)
{
    #if  ( DISP_ORIENTATION == 90 ) || ( DISP_ORIENTATION == 270 )
	
 	uint16_t temp = Xpos;

			 Xpos = Ypos;
			 Ypos = ( MAX_X - 1 ) - temp;  

	#elif  ( DISP_ORIENTATION == 0 ) || ( DISP_ORIENTATION == 180 )
		
	#endif

  switch( LCD_Code )
  {
     default:		 /* 0x9320 0x9325 0x9328 0x9331 0x5408 0x1505 0x0505 0x7783 0x4531 0x4535 */
          LCD_WriteReg(0x0020, Xpos );     
          LCD_WriteReg(0x0021, Ypos );     
	      break; 

     case SSD1298: 	 /* 0x8999 */
     case SSD1289:   /* 0x8989 */
	      LCD_WriteReg(0x004e, Xpos );      
          LCD_WriteReg(0x004f, Ypos );          
	      break;  

     case HX8346A: 	 /* 0x0046 */
     case HX8347A: 	 /* 0x0047 */
     case HX8347D: 	 /* 0x0047 */
	      LCD_WriteReg(0x02, Xpos>>8 );                                                  
	      LCD_WriteReg(0x03, Xpos );  

	      LCD_WriteReg(0x06, Ypos>>8 );                           
	      LCD_WriteReg(0x07, Ypos );    
	
	      break;     
     case SSD2119:	 /* 3.5 LCD 0x9919 */
	      break; 
  }
}

/*******************************************************************************
* Function Name  : LCD_Delay
* Description    : Delay Time
* Input          : - nCount: Delay Time
* Output         : None
* Return         : None
* Return         : None
* Attention		 : None
*******************************************************************************/
static void delay_ms(uint16_t ms)    
{ 
	uint16_t i,j; 
	for( i = 0; i < ms; i++ )
	{ 
		for( j = 0; j < 1141; j++ );
	}
} 


/*******************************************************************************
* Function Name  : LCD_Initializtion
* Description    : Initialize TFT Controller.
* Input          : None
* Output         : None
* Return         : None
* Attention		 : None
*******************************************************************************/
void LCD_Initialization(void)
{
	uint16_t DeviceCode;
	
	LCD_Configuration();
	delay_ms(100);
	DeviceCode = LCD_ReadReg(0x0000);		/* 读取屏ID	*/	
	
	if( DeviceCode == 0x9325 || DeviceCode == 0x9328 )	
	{
		LCD_Code = ILI9325;
		LCD_WriteReg(0x00e7,0x0010);      
		LCD_WriteReg(0x0000,0x0001);  	/* start internal osc */
		LCD_WriteReg(0x0001,0x0100);     
		LCD_WriteReg(0x0002,0x0700); 	/* power on sequence */
		LCD_WriteReg(0x0003,(1<<12)|(1<<5)|(1<<4)|(0<<3) ); 	/* importance */
		LCD_WriteReg(0x0004,0x0000);                                   
		LCD_WriteReg(0x0008,0x0207);	           
		LCD_WriteReg(0x0009,0x0000);         
		LCD_WriteReg(0x000a,0x0000); 	/* display setting */        
		LCD_WriteReg(0x000c,0x0001);	/* display setting */        
		LCD_WriteReg(0x000d,0x0000); 			        
		LCD_WriteReg(0x000f,0x0000);
		/* Power On sequence */
		LCD_WriteReg(0x0010,0x0000);   
		LCD_WriteReg(0x0011,0x0007);
		LCD_WriteReg(0x0012,0x0000);                                                                 
		LCD_WriteReg(0x0013,0x0000);                 
		delay_ms(50);  /* delay 50 ms */		
		LCD_WriteReg(0x0010,0x1590);   
		LCD_WriteReg(0x0011,0x0227);
		delay_ms(50);  /* delay 50 ms */		
		LCD_WriteReg(0x0012,0x009c);                  
		delay_ms(50);  /* delay 50 ms */		
		LCD_WriteReg(0x0013,0x1900);   
		LCD_WriteReg(0x0029,0x0023);
		LCD_WriteReg(0x002b,0x000e);
		delay_ms(50);  /* delay 50 ms */		
		LCD_WriteReg(0x0020,0x0000);                                                            
		LCD_WriteReg(0x0021,0x0000);           
		delay_ms(50);  /* delay 50 ms */		
		LCD_WriteReg(0x0030,0x0007); 
		LCD_WriteReg(0x0031,0x0707);   
		LCD_WriteReg(0x0032,0x0006);
		LCD_WriteReg(0x0035,0x0704);
		LCD_WriteReg(0x0036,0x1f04); 
		LCD_WriteReg(0x0037,0x0004);
		LCD_WriteReg(0x0038,0x0000);        
		LCD_WriteReg(0x0039,0x0706);     
		LCD_WriteReg(0x003c,0x0701);
		LCD_WriteReg(0x003d,0x000f);
		delay_ms(50);  /* delay 50 ms */		
		LCD_WriteReg(0x0050,0x0000);        
		LCD_WriteReg(0x0051,0x00ef);   
		LCD_WriteReg(0x0052,0x0000);     
		LCD_WriteReg(0x0053,0x013f);
		LCD_WriteReg(0x0060,0xa700);        
		LCD_WriteReg(0x0061,0x0001); 
		LCD_WriteReg(0x006a,0x0000);
		LCD_WriteReg(0x0080,0x0000);
		LCD_WriteReg(0x0081,0x0000);
		LCD_WriteReg(0x0082,0x0000);
		LCD_WriteReg(0x0083,0x0000);
		LCD_WriteReg(0x0084,0x0000);
		LCD_WriteReg(0x0085,0x0000);
		  
		LCD_WriteReg(0x0090,0x0010);     
		LCD_WriteReg(0x0092,0x0000);  
		LCD_WriteReg(0x0093,0x0003);
		LCD_WriteReg(0x0095,0x0110);
		LCD_WriteReg(0x0097,0x0000);        
		LCD_WriteReg(0x0098,0x0000);  
		/* display on sequence */    
		LCD_WriteReg(0x0007,0x0133);
		
		LCD_WriteReg(0x0020,0x0000);  /* 行首址0 */                                                          
		LCD_WriteReg(0x0021,0x0000);  /* 列首址0 */     
	}

    delay_ms(50);   /* delay 50 ms */	
}

/*******************************************************************************
* Function Name  : LCD_Clear
* Description    : 将屏幕填充成指定的颜色，如清屏，则填充 0xffff
* Input          : - Color: Screen Color
* Output         : None
* Return         : None
* Attention		 : None
*******************************************************************************/
void LCD_Clear(uint16_t Color)
{
	uint32_t index;
	
	if( LCD_Code == HX8347D || LCD_Code == HX8347A )
	{
		LCD_WriteReg(0x02,0x00);                                                  
		LCD_WriteReg(0x03,0x00);  
		                
		LCD_WriteReg(0x04,0x00);                           
		LCD_WriteReg(0x05,0xEF);  
		                 
		LCD_WriteReg(0x06,0x00);                           
		LCD_WriteReg(0x07,0x00);    
		               
		LCD_WriteReg(0x08,0x01);                           
		LCD_WriteReg(0x09,0x3F);     
	}
	else
	{	
		LCD_SetCursor(0,0); 
	}	

	LCD_WriteIndex(0x0022);
	for( index = 0; index < MAX_X * MAX_Y; index++ )
	{
		LCD_WriteData(Color);
	}
}

/******************************************************************************
* Function Name  : LCD_BGR2RGB
* Description    : RRRRRGGGGGGBBBBB 改为 BBBBBGGGGGGRRRRR 格式
* Input          : - color: BRG 颜色值  
* Output         : None
* Return         : RGB 颜色值
* Attention		 : 内部函数调用
*******************************************************************************/
static uint16_t LCD_BGR2RGB(uint16_t color)
{
	uint16_t  r, g, b, rgb;
	
	b = ( color>>0 )  & 0x1f;
	g = ( color>>5 )  & 0x3f;
	r = ( color>>11 ) & 0x1f;
	
	rgb =  (b<<11) + (g<<5) + (r<<0);
	
	return( rgb );
}

/******************************************************************************
* Function Name  : LCD_GetPoint
* Description    : 获取指定座标的颜色值
* Input          : - Xpos: Row Coordinate
*                  - Xpos: Line Coordinate 
* Output         : None
* Return         : Screen Color
* Attention		 : None
*******************************************************************************/
uint16_t LCD_GetPoint(uint16_t Xpos,uint16_t Ypos)
{
	uint16_t dummy;
	
	LCD_SetCursor(Xpos,Ypos);
	LCD_WriteIndex(0x0022);  
	
	switch( LCD_Code )
	{
		case ST7781:
		case LGDP4531:
		case LGDP4535:
		case SSD1289:
		case SSD1298:
             dummy = LCD_ReadData();   /* Empty read */
             dummy = LCD_ReadData(); 	
 		     return  dummy;	      
	    case HX8347A:
	    case HX8347D:
             {
		        uint8_t red,green,blue;
				
				dummy = LCD_ReadData();   /* Empty read */

		        red = LCD_ReadData() >> 3; 
                green = LCD_ReadData() >> 2; 
                blue = LCD_ReadData() >> 3; 
                dummy = (uint16_t) ( ( red<<11 ) | ( green << 5 ) | blue ); 
		     }	
	         return  dummy;

        default:	/* 0x9320 0x9325 0x9328 0x9331 0x5408 0x1505 0x0505 0x9919 */
             dummy = LCD_ReadData();   /* Empty read */
             dummy = LCD_ReadData(); 	
 		     return  LCD_BGR2RGB( dummy );
	}
}

/******************************************************************************
* Function Name  : LCD_SetPoint
* Description    : 在指定座标画点
* Input          : - Xpos: Row Coordinate
*                  - Ypos: Line Coordinate 
* Output         : None
* Return         : None
* Attention		 : None
*******************************************************************************/
void LCD_SetPoint(uint16_t Xpos,uint16_t Ypos,uint16_t point)
{
	if( Xpos >= MAX_X || Ypos >= MAX_Y )
	{
		return;
	}
	LCD_SetCursor(Xpos,Ypos);
	LCD_WriteReg(0x0022,point);
}

/******************************************************************************
* Function Name  : LCD_DrawLine
* Description    : Bresenham's line algorithm
* Input          : - x1: A点行座标
*                  - y1: A点列座标 
*				   - x2: B点行座标
*				   - y2: B点列座标 
*				   - color: 线颜色
* Output         : None
* Return         : None
* Attention		 : None
*******************************************************************************/	 
void LCD_DrawLine( uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1 , uint16_t color )
{
    short dx,dy;      /* 定义X Y轴上增加的变量值 */
    short temp;       /* 起点 终点大小比较 交换数据时的中间变量 */

    if( x0 > x1 )     /* X轴上起点大于终点 交换数据 */
    {
	    temp = x1;
		x1 = x0;
		x0 = temp;   
    }
    if( y0 > y1 )     /* Y轴上起点大于终点 交换数据 */
    {
		temp = y1;
		y1 = y0;
		y0 = temp;   
    }
  
	dx = x1-x0;       /* X轴方向上的增量 */
	dy = y1-y0;       /* Y轴方向上的增量 */

    if( dx == 0 )     /* X轴上没有增量 画垂直线 */ 
    {
        do
        { 
            LCD_SetPoint(x0, y0, color);   /* 逐点显示 描垂直线 */
            y0++;
        }
        while( y1 >= y0 ); 
		return; 
    }
    if( dy == 0 )     /* Y轴上没有增量 画水平直线 */ 
    {
        do
        {
            LCD_SetPoint(x0, y0, color);   /* 逐点显示 描水平线 */
            x0++;
        }
        while( x1 >= x0 ); 
		return;
    }
	/* 布兰森汉姆(Bresenham)算法画线 */
    if( dx > dy )                         /* 靠近X轴 */
    {
	    temp = 2 * dy - dx;               /* 计算下个点的位置 */         
        while( x0 != x1 )
        {
	        LCD_SetPoint(x0,y0,color);    /* 画起点 */ 
	        x0++;                         /* X轴上加1 */
	        if( temp > 0 )                /* 判断下下个点的位置 */
	        {
	            y0++;                     /* 为右上相邻点，即（x0+1,y0+1） */ 
	            temp += 2 * dy - 2 * dx; 
	 	    }
            else         
            {
			    temp += 2 * dy;           /* 判断下下个点的位置 */  
			}       
        }
        LCD_SetPoint(x0,y0,color);
    }  
    else
    {
	    temp = 2 * dx - dy;                      /* 靠近Y轴 */       
        while( y0 != y1 )
        {
	 	    LCD_SetPoint(x0,y0,color);     
            y0++;                 
            if( temp > 0 )           
            {
                x0++;               
                temp+=2*dy-2*dx; 
            }
            else
			{
                temp += 2 * dy;
			}
        } 
        LCD_SetPoint(x0,y0,color);
	}
} 

/******************************************************************************
* Function Name  : PutChar
* Description    : 将Lcd屏上任意位置显示一个字符
* Input          : - Xpos: 水平坐标 
*                  - Ypos: 垂直坐标  
*				   - ASCI: 显示的字符
*				   - charColor: 字符颜色   
*				   - bkColor: 背景颜色 
* Output         : None
* Return         : None
* Attention		 : None
*******************************************************************************/
void PutChar( uint16_t Xpos, uint16_t Ypos, uint8_t ASCI, uint16_t charColor, uint16_t bkColor )
{
	uint16_t i, j;
    uint8_t buffer[16], tmp_char;
    GetASCIICode(buffer,ASCI);  /* 取字模数据 */
    for( i=0; i<16; i++ )
    {
        tmp_char = buffer[i];
        for( j=0; j<8; j++ )
        {
            if( ((tmp_char >> (7 - j)) & 0x01) == 0x01 )
            {
                LCD_SetPoint( Xpos + j, Ypos + i, charColor );  /* 字符颜色 */
            }
            else
            {
                LCD_SetPoint( Xpos + j, Ypos + i, bkColor );  /* 背景颜色 */
            }
        }
    }
}

/******************************************************************************
* Function Name  : GUI_Text
* Description    : 在指定座标显示字符串
* Input          : - Xpos: 行座标
*                  - Ypos: 列座标 
*				   - str: 字符串
*				   - charColor: 字符颜色   
*				   - bkColor: 背景颜色 
* Output         : None
* Return         : None
* Attention		 : None
*******************************************************************************/
void GUI_Text(uint16_t Xpos, uint16_t Ypos, uint8_t *str,uint16_t Color, uint16_t bkColor)
{
    uint8_t TempChar;
    do
    {
        TempChar = *str++;  
        PutChar( Xpos, Ypos, TempChar, Color, bkColor );    
        if( Xpos < MAX_X - 8 )
        {
            Xpos += 8;
        } 
        else if ( Ypos < MAX_Y - 16 )
        {
            Xpos = 0;
            Ypos += 16;
        }   
        else
        {
            Xpos = 0;
            Ypos = 0;
        }    
    }
    while ( *str != 0 );
}

void DrawPlayfieldBorder(void)			// used to draw the border for the tetris game
{
  // Outer rectangle lines
  LCD_DrawLine(PF_X, PF_Y, PF_X+PF_W-1, PF_Y, White); // top
  LCD_DrawLine(PF_X, PF_Y+PF_H-1, PF_X+PF_W-1, PF_Y+PF_H-1, White); // bottom
  LCD_DrawLine(PF_X, PF_Y, PF_X, PF_Y+PF_H-1, White); // left
  LCD_DrawLine(PF_X+PF_W-1, PF_Y, PF_X+PF_W-1, PF_Y+PF_H-1, White); // right
}

static uint16_t CellX(int col)		//used to determine position in pixels
{
  return PF_X + col * CELL + 1;
}

static uint16_t CellY(int row)
{
  return PF_Y + row * CELL + 1;
}


void DrawCell(int row, int col, uint16_t color)	//used to draw individual cells of the tetrimino based on position of row and column
{
	
	if (row < 0 || row >= ROWS || col < 0 || col >= COLS) return;

  uint16_t x0 = CellX(col);
  uint16_t y0 = CellY(row);
	uint16_t y=0;
  for (y = 0; y < CELL_INNER; y++) {
		uint16_t x=0;
    for ( x= 0; x < CELL_INNER; x++) {
			LCD_SetPoint(x0 + x, y0 + y, color);
    }
  }
}

static const unsigned char tetromino[SHAPE_COUNT][4][4] = {	//defining each if the 7 tetromino block configuration in each case of rotation (0, 90, 180, 270) 
    /* I */
    {
        {0x0, 0xF, 0x0, 0x0},
        {0x2, 0x2, 0x2, 0x2},
        {0x0, 0xF, 0x0, 0x0},
        {0x2, 0x2, 0x2, 0x2}
    },
    /* O */
    {
        {0x0, 0x6, 0x6, 0x0},
        {0x0, 0x6, 0x6, 0x0},
        {0x0, 0x6, 0x6, 0x0},
        {0x0, 0x6, 0x6, 0x0}
    },
    /* T */
    {
        {0x0, 0xE, 0x4, 0x0},
        {0x4, 0xC, 0x4, 0x0},
        {0x4, 0xE, 0x0, 0x0},
        {0x4, 0x6, 0x4, 0x0}
    },
    /* S */
    {
        {0x0, 0x6, 0xC, 0x0},
        {0x8, 0xC, 0x4, 0x0},
        {0x0, 0x6, 0xC, 0x0},
        {0x8, 0xC, 0x4, 0x0}
    },
    /* Z */
    {
        {0x0, 0xC, 0x6, 0x0},
        {0x4, 0xC, 0x8, 0x0},
        {0x0, 0xC, 0x6, 0x0},
        {0x4, 0xC, 0x8, 0x0}
    },
    /* J */
    {
        {0x0, 0xE, 0x2, 0x0},
        {0x4, 0x4, 0xC, 0x0},
        {0x8, 0xE, 0x0, 0x0},
        {0xC, 0x4, 0x4, 0x0}
    },
    /* L */
    {
        {0x0, 0xE, 0x8, 0x0},
        {0xC, 0x4, 0x4, 0x0},
        {0x2, 0xE, 0x0, 0x0},
        {0x4, 0x4, 0x6, 0x0}
    }
};

/* Return 1 if the 4x4 local cell (r,c) is occupied (important to check if cell occupied to be able to move)*/
static unsigned char isFilled(int type, int rot, int r, int c)
{
  unsigned char rowMask;
  unsigned char bit;

  rowMask = tetromino[type][rot][r];   /* 4-bit row */
  bit = (rowMask >> (3 - c)) & 1;     /* col 0 uses bit3 */

  return bit;
}



static uint32_t g_score = 0;
static uint32_t g_highScore = 0;
static uint32_t g_lines = 0;
static uint8_t changedL = 0;   /* lines changed flag */
static uint8_t changedH = 0;   /* high score changed flag */ 
static int g_nextPowerUpAt=5;
static uint32_t g_nextMalusAt=10;
/* no score changed flag needed as it always changes of a minimum of 10*/

void Game_ResetStats(void)
{
	g_score = 0;
  g_lines = 0;
  /* g_highScore kept */
	changedL = 1;
	g_nextMalusAt=10;
	g_nextPowerUpAt=5;
}

void Game_Init(void)			//called once to set up the game
{
  LCD_Clear(Black);
  DrawPlayfieldBorder();

  Game_DrawHUD();
}
void Game_AddLines(uint8_t n)			//increment number of lines cleared by (1-2-3-4)
{
	if (n > 0){
		g_lines += (uint32_t)n;
		changedL = 1;
		PowerUp_CheckAfterLinesAdded();
		Malus_CheckAfterLinesAdded();
	}
}

void Game_AddScore(uint32_t pts)			// add score depending on pdf
{
  g_score += pts;

  if (g_score > g_highScore) {				// if it exceeds the highscore set changed highscore flag
		g_highScore = g_score;
		changedH = 1;
	}
}
uint32_t Game_GetScore(void)     { return g_score; }
uint32_t Game_GetHighScore(void) { return g_highScore; }
uint32_t Game_GetLines(void)     { return g_lines; }
static void u32_to_str(uint32_t v, char *out) /* C90 simple converter */
{
  char tmp[11];
  int i = 0, j = 0;

  if (v == 0) { out[0] = '0'; out[1] = 0; return; }

  while (v > 0 && i < 10) { tmp[i++] = (char)('0' + (v % 10)); v /= 10; }
  while (i > 0) { out[j++] = tmp[--i]; }
  out[j] = 0;
}

void Game_DrawHUD(void)			//used to add stats at right part of the tetris game
{
	char buf[12];

  /* Labels */
  GUI_Text(170,  20, (uint8_t*)"SCORE", White, Black);
  GUI_Text(170,  80, (uint8_t*)"HI",    White, Black);
  GUI_Text(170, 140, (uint8_t*)"LINES", White, Black);

  /* Values */
  u32_to_str(g_score, buf);
  GUI_Text(170,  40, (uint8_t*)buf, Yellow, Black);

  u32_to_str(g_highScore, buf);
  GUI_Text(170, 100, (uint8_t*)buf, Cyan, Black);

  u32_to_str(g_lines, buf);
  GUI_Text(170, 160, (uint8_t*)buf, Green, Black);
}

void Game_UpdateHUDValues(void)			//used to update stats: score after each landing depending on number of lines cleared and changes highscore in case score>highscore and updates lines only if there was a clearing of a line
{
  char buf[12];

  /* SCORE: always redraw */
  GUI_Text(170,  40, (uint8_t*)"       ", Black, Black);
  u32_to_str(g_score, buf);
  GUI_Text(170,  40, (uint8_t*)buf, Yellow, Black);

  /* HIGH SCORE: only if changed */
  if (changedH) {
		GUI_Text(170, 100, (uint8_t*)"       ", Black, Black);
    u32_to_str(g_highScore, buf);
    GUI_Text(170, 100, (uint8_t*)buf, Cyan, Black);
    changedH = 0;
	}

 /* LINES: only if changed */
	if (changedL) {
		GUI_Text(170, 160, (uint8_t*)"       ", Black, Black);
    u32_to_str(g_lines, buf);
    GUI_Text(170, 160, (uint8_t*)buf, Green, Black);
    changedL = 0;
	}
}

static uint8_t board[ROWS][COLS];   /* 0 = empty, else occupied */

void Board_Clear(void)						// put every point equal to 0
{
  int r, c;
  for (r = 0; r < ROWS; r++) {
		for (c = 0; c < COLS; c++) {
			board[r][c] = 0;
    }
	}
}

static int g_curRow = 0;				//stats for newest piece descending
static int g_curCol = 0;
static int g_curType = 0;
static int g_curRot  = 0;

static uint8_t g_pieceLanded = 0;  /* becomes 1 when piece can't go down */

uint8_t Piece_HasLanded(void)
{
	return g_pieceLanded;
}

void Piece_ClearLandedFlag(void)
{
	g_pieceLanded = 0;
}

uint8_t Piece_CanPlace(int row, int col, int type, int rot)		//checks if piece of specific type and rot can be placed at specified row and col, important to check for collisions before moving
{
	int r, c;
  int br, bc;

	for (r = 0; r < 4; r++) {
		for (c = 0; c < 4; c++) {
			if (!isFilled(type, rot, r, c)) {
				continue; /* ignore empty cells of the 4x4 mask */
      }

			br = row + r;  /* board row for this filled cell */
      bc = col + c;  /* board col for this filled cell */

      /* 1) Border check */
      if (bc < 0 || bc >= COLS) return 0;
      if (br < 0 || br >= ROWS) return 0;
			
      /* 2) Collision with locked blocks */
      if (board[br][bc] != 0) return 0;
		}
	}
	return 1;
}

static uint8_t g_gameOver = 0;
uint8_t Game_IsOver(void) { return g_gameOver; }
void Game_SetOver(uint8_t v) { g_gameOver = v ? 1 : 0; }

void Piece_Spawn(int type)			// spawn piece depending on defined type generated randomly later
{
	g_curType = type;
  g_curRot  = 0;
  g_curRow  = 0;
  g_curCol  = (COLS / 2) - 2;
  g_pieceLanded = 0;

  /* spawn validity check */
  if (!Piece_CanPlace(g_curRow, g_curCol, g_curType, g_curRot)) {
		g_gameOver = 1;   /* GAME OVER: spawn blocked */
  }
}

static uint16_t ColorFromType(int type)		// dedicate color for each type of block
{
	switch (type) {
		case 0: return Cyan;     /* I */
		case 1: return Yellow;   /* O */
		case 2: return Magenta;  /* T */
		case 3: return Green;    /* S */
		case 4: return Red;      /* Z */
		case 5: return Blue;     /* J */
		case 6: return White;    /* L */
		case 7: return Grey;		 /* CLR HALF */
		case 8: return Blue2;		 /* SLOW DOWN */
		default: return Black;
	}
}

void Piece_TryRotate(void)			// used to check if rotation can be valid if so rotate piece
{
	int newRot = (g_curRot + 1) & 3;

  if (!Piece_CanPlace(g_curRow, g_curCol, g_curType, newRot)) {
		return;
	}
	Piece_Erase();
	g_curRot = newRot;
	Piece_Draw(ColorFromType(g_curType));
}

int RandomBlockType(void)			// used to generate random number between 0 and 6
{
	return rand() % 7;   /* 7 tetrominoes: 0..6 */
}


void SpawnRandomPiece(void)			// used to spawn random tetromino piece
{
  int type = RandomBlockType();
	Piece_Spawn(type);
}


void Piece_Draw(uint16_t color){			// used to draw piece specified
	int r,c;
	int br, bc;
	for (r=0; r < 4; r++){
		for (c = 0; c < 4; c++){
			if (!isFilled(g_curType, g_curRot, r, c)){
				continue;
			}
			br= g_curRow + r;
			bc = g_curCol + c;
			if(br >=0 && br<ROWS && bc>=0 && bc < COLS){
				DrawCell(br, bc,color);
			}
		}
	}
}

void Piece_Erase(void){				// used to delete old piece by drawing black on it instead of redrawing all the board
	Piece_Draw(Black);
}

void Piece_TryMoveLeft(void){			// used to check if moving left can be valid if so move the piece left
	if(!Piece_CanPlace(g_curRow, g_curCol - 1, g_curType, g_curRot)){
		return;
	}
	Piece_Erase();
	g_curCol--;
	Piece_Draw(ColorFromType(g_curType));
}

void Piece_TryMoveRight(void){		// used to check if moving right can be valid if so move the piece right
	if(!Piece_CanPlace(g_curRow, g_curCol + 1, g_curType, g_curRot)){
		return;
	}
	Piece_Erase();
	g_curCol++;
	Piece_Draw(ColorFromType(g_curType));
}

void Piece_TryStepDown(void){		// used to check if moving down can be valid if so move the piece down
	if(!Piece_CanPlace(g_curRow + 1, g_curCol, g_curType, g_curRot)){
		g_pieceLanded=1;
	}
	else{
	Piece_Erase();
	g_curRow ++;
	Piece_Draw(ColorFromType(g_curType));
	}
}

void Piece_LockToBoard(void)			// after making sure piece has landed lock it by writing color on board element
{
	int r,c;
	int br, bc;
	for (r=0; r < 4; r++){
		for ( c=0; c<4; c++){
			if (!isFilled(g_curType, g_curRot, r, c)){
				continue;
			}
			br=g_curRow+r;
			bc=g_curCol+c;
			if(br >=0 && br<ROWS && bc>=0 && bc < COLS){
				board[br][bc]=(uint8_t)(g_curType+1);
			}
		}
	}
}


static uint16_t ColorFromId(uint8_t id)				// use id to get color of block
{
	if (id == 0) return Black;
  return ColorFromType(id - 1);
}



void Board_Draw(void)				// draw board from matrix board
{
	int r, c;
  for (r = 0; r < ROWS; r++) {
		for (c = 0; c < COLS; c++) {
			DrawCell(r, c, ColorFromId(board[r][c]));
    }
	}
}

static uint8_t g_ClrHalf=0;
static uint8_t g_SlowDown=0;

uint8_t Board_ClearFullLines(void)			// check if a row has all 10 columns full
{
	int r, c, rr;
  uint8_t cleared = 0;
	g_ClrHalf=0;
	g_SlowDown=0;
	
  for (r = ROWS - 1; r >= 0; r--) {

		/* check if row r is full */
    uint8_t full = 1;
		for (c = 0; c < COLS; c++) {
			if (board[r][c] == 0) { full = 0; break; }
    }

    if (!full) {
			continue;
    }
	
		/* detect powerups */
		for(c=0; c< COLS; c++) {
			if(board[r][c]==8) g_ClrHalf=1;
			if(board[r][c]==9) g_SlowDown=1;
		}
    /* row is full -> remove it and shift everything above down */
    cleared++;

    for (rr = r; rr > 0; rr--) {
			for (c = 0; c < COLS; c++) {
				board[rr][c] = board[rr - 1][c];
      }
		}

    /* clear top row after shift */
    for (c = 0; c < COLS; c++) {
			board[0][c] = 0;
    }

    /* IMPORTANT: re-check same r because it now contains the shifted row */
    r++;
	}

  return cleared;
}

void Game_HandleLanding(void)			// used after piece has landed
{
	uint8_t cleared;

	disable_RIT();
	disable_timer(0);
	reset_RIT();
	reset_timer(0);
  /* 1) Lock current piece into board
  ColorId mapping: type 0..6 -> id 1..7 */
  Piece_LockToBoard();

  /* 2) Clear lines */
  cleared = Board_ClearFullLines();
	if(cleared!=0){
		Audio_SetLineClear(1);
	}
  /* 3) Score: minimum 10 pts on landing */
  Game_AddScore(10);

  /* Add bonus for cleared lines (simple classic scoring) */
  if (cleared == 1) Game_AddScore(100);
  else if (cleared == 2) Game_AddScore(200);
  else if (cleared == 3) Game_AddScore(300);
  else if (cleared == 4) Game_AddScore(600);


  /* Update lines stats */
  Game_AddLines(cleared);
	
  /* 4) Redraw playfield (after shifts) */
  Board_Draw();


  /* 5) Update HUD numbers using your flags logic */
  Game_UpdateHUDValues();
	
	
	if(g_ClrHalf){
		Board_ClearHalfNonEmptyRows();
	}
	if(g_SlowDown){
		Game_SetSlowedDown(1);
	}

  /* 6) Prepare next piece */
  Piece_ClearLandedFlag();
  SpawnRandomPiece();

  /* If spawn blocked, Piece_Spawn() sets game over */
  if (Game_IsOver()) {
		GUI_Text(160, 220, (uint8_t*)"GAME OVER", Red, Black);
		disable_timer(0);
		reset_timer(0);
  } 
	else {
		/* Draw new falling piece */
    Piece_Draw(ColorFromType(g_curType));
 }
	enable_timer(0);
	enable_RIT();
}

static uint8_t g_paused=0;

uint8_t Game_IsPaused(void){
	return g_paused;
}

void Game_TogglePause(void)			// to change between phases from paused to resume and vice-versa
{
	g_paused=(g_paused?0:1);
	if(g_paused){
		GUI_Text(170,200,(uint8_t*)"PAUSED", Yellow, Black);
	}
	else{
		GUI_Text(170,200,(uint8_t*)"      ", Black, Black);
	}
}

void Piece_HardDrop(void)				// keep pushing block down until it lands without the need for a timer
{
	if(Game_IsOver()) return;
	if(g_paused) return;
	disable_RIT();
	disable_timer(0);
	reset_RIT();
	reset_timer(0);
	while(Piece_CanPlace(g_curRow + 1, g_curCol, g_curType, g_curRot)){
		Piece_Erase();
		g_curRow++;
		Piece_Draw(ColorFromType(g_curType));
	}
	g_pieceLanded=1;
	enable_RIT();
	enable_timer(0);
}

void Piece_DrawCurrent(void){
	Piece_Draw(ColorFromType(g_curType));
}


void Game_Restart(void){			// restart the game by redoing same steps as in main
	Game_SetOver(0);
	Game_ResetStats();
	Board_Clear();
	Board_Draw();
	Game_UpdateHUDValues();
	GUI_Text(160, 220, (uint8_t*)"         ", Black, Black);
	SpawnRandomPiece();
	enable_RIT();
	enable_timer(0);
	enable_timer(1);
	enable_timer(2);
	enable_timer(3);
	if(!Game_IsOver())
		Piece_DrawCurrent();
	else{
		GUI_Text(160,220,(uint8_t*)"GAME OVER", Red, Black);
	}
}

int Board_FindRandomOccupiedCell(int *outR, int *outC){
	int r,c;
	int tries =100;
	while(tries--){
		r=rand()%ROWS;
		c=rand()%COLS;
		if(board[r][c]>=1 && board[r][c]<=SHAPE_COUNT){
			*outR=r;
			*outC=c;
			return 1;}
	}
	return 0;
}

void PowerUp_CheckSpawn(void){
	int r,c;
	int powerUpType;
	if(Board_FindRandomOccupiedCell(&r,&c)){
		powerUpType=rand()%2;
		board[r][c]=8+powerUpType;
		DrawCell(r,c,ColorFromId(board[r][c]));
	}
	else
		return;
}

void PowerUp_CheckAfterLinesAdded(){
	int total=Game_GetLines();
	while(total>=g_nextPowerUpAt){
		PowerUp_CheckSpawn();
		g_nextPowerUpAt+=5;
	}
}

int Board_RowHasAnyBlock(int r){
	int c;
	for(c=0;c<COLS;c++){
		if(board[r][c]!=0) return 1;
	}
	return 0;
}

void Board_ClearRowAndShiftDown(int r){
	int c, rr;
	for(rr=r; rr>0; rr--){
		for(c=0;c<COLS;c++){
			board[rr][c]=board[rr-1][c];
		}
	}
	for(c=0;c<COLS;c++){
		board[0][c]=0;}
}

void Board_ClearHalfNonEmptyRows(void){
	int r;
	int nonEmpty=0;
	int target=0,clear=0;
	for(r=0;r<ROWS;r++){
		if(Board_RowHasAnyBlock(r)) nonEmpty++;
	}
	target=nonEmpty/2;
	
	if(target<=0) return;
	
	for(r=ROWS-1; r>=0 && clear<target; r--){
		if(Board_RowHasAnyBlock(r)){
			Board_ClearRowAndShiftDown(r);
			clear++;
			r++;
		}
	}
	
	while(target/4!=0){
		Game_AddScore(600);
		target-=4;
	}
	Game_AddScore(target*100);
	
	Board_Draw();
	Game_UpdateHUDValues();
}
static uint8_t slowedDown=0;
uint8_t Game_IsSlowedDown(void){
	return slowedDown;
}

void Game_SetSlowedDown(uint8_t v){
	if(v==0) {
		slowedDown=0;
		reset_timer(0);
		init_timer(0,cc);
		enable_timer(0);
	}	
	else {
		reset_timer(1);			// in case we cleared another slow down block in this state
		slowedDown=1;
		enable_timer(1);
		reset_timer(0);
		init_timer(0,0x17D7840);
		enable_timer(0);
	}
}

void Malus_CheckAfterLinesAdded(){
	int total=Game_GetLines();
	while(total>=g_nextMalusAt){
		Board_AddMalusLine();
		g_nextMalusAt+=10;
	}
}

void Board_AddMalusLine(){
	int r,c,k;
	uint8_t filled[COLS];
	int count=0;
	
	if(Board_RowHasAnyBlock(0)){
		Game_SetOver(1);
		return;
	}
	//shift up everything
	for(r=0;r<ROWS-1;r++){
		for(c=0;c<COLS;c++){
			board[r][c]=board[r+1][c];
		}
	}
	for(c=0;c<COLS;c++) filled[c]=0;
	
	while(count<7){
		k=rand()%COLS;
		if(!filled[k]){
			filled[k]=1;
			count++;
		}
	}
	
	for(c=0;c<COLS;c++){
		if(filled[c]){
			board[ROWS-1][c]=1;
		}
		else{
			board[ROWS-1][c]=0;
		}
	}
}
static uint8_t Game_ReqLineClear=0;

void Audio_SetLineClear(uint8_t v){
	Game_ReqLineClear=v;
}


uint8_t Audio_IsLineClear(void){
	return Game_ReqLineClear;
}


/*********************************************************************************************************
      END FILE
*********************************************************************************************************/
