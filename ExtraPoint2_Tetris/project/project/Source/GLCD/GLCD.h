/****************************************Copyright (c)**************************************************                         
**
**                                 http://www.powermcu.com
**
**--------------File Info-------------------------------------------------------------------------------
** File name:			GLCD.h
** Descriptions:		Has been tested SSD1289、ILI9320、R61505U、SSD1298、ST7781、SPFD5408B、ILI9325、ILI9328、
**						HX8346A、HX8347A
**------------------------------------------------------------------------------------------------------
** Created by:			AVRman
** Created date:		2012-3-10
** Version:				1.3
** Descriptions:		The original version
**
**------------------------------------------------------------------------------------------------------
** Modified by:			
** Modified date:	
** Version:
** Descriptions:		
********************************************************************************************************/

#ifndef __GLCD_H 
#define __GLCD_H

/* Includes ------------------------------------------------------------------*/
#include "LPC17xx.h"
#include <stdlib.h>
#include "timer.h"
#include "RIT.h"

/* Private define ------------------------------------------------------------*/
#define CELL      16		//each cell is 16 pixels long and wide
#define ROWS      20		// to simulate 20x10 board
#define COLS      10
#define CELL_INNER (CELL-2)		// to leave some pixels around

#define PF_X      0     // playfield top-left x in pixels
#define PF_Y      0     // playfield top-left y in pixels

#define PF_W      (COLS*CELL)   // 160
#define PF_H      (ROWS*CELL)   // 320

#define SHAPE_COUNT 7

enum {
    SHAPE_I = 0,
    SHAPE_O,
    SHAPE_T,
    SHAPE_S,
    SHAPE_Z,
    SHAPE_J,
    SHAPE_L
};

/* LCD Interface */
#define PIN_EN		(1 << 19)
#define PIN_LE		(1 << 20)
#define PIN_DIR		(1 << 21)
#define PIN_CS      (1 << 22)
#define PIN_RS		(1 << 23)
#define PIN_WR		(1 << 24)
#define PIN_RD		(1 << 25)   

#define LCD_EN(x)   ((x) ? (LPC_GPIO0->FIOSET = PIN_EN) : (LPC_GPIO0->FIOCLR = PIN_EN));
#define LCD_LE(x)   ((x) ? (LPC_GPIO0->FIOSET = PIN_LE) : (LPC_GPIO0->FIOCLR = PIN_LE));
#define LCD_DIR(x)  ((x) ? (LPC_GPIO0->FIOSET = PIN_DIR) : (LPC_GPIO0->FIOCLR = PIN_DIR));
#define LCD_CS(x)   ((x) ? (LPC_GPIO0->FIOSET = PIN_CS) : (LPC_GPIO0->FIOCLR = PIN_CS));
#define LCD_RS(x)   ((x) ? (LPC_GPIO0->FIOSET = PIN_RS) : (LPC_GPIO0->FIOCLR = PIN_RS));
#define LCD_WR(x)   ((x) ? (LPC_GPIO0->FIOSET = PIN_WR) : (LPC_GPIO0->FIOCLR = PIN_WR));
#define LCD_RD(x)   ((x) ? (LPC_GPIO0->FIOSET = PIN_RD) : (LPC_GPIO0->FIOCLR = PIN_RD));

/* Private define ------------------------------------------------------------*/
#define DISP_ORIENTATION  0  /* angle 0 90 */ 

#if  ( DISP_ORIENTATION == 90 ) || ( DISP_ORIENTATION == 270 )

#define  MAX_X  320
#define  MAX_Y  240   

#elif  ( DISP_ORIENTATION == 0 ) || ( DISP_ORIENTATION == 180 )

#define  MAX_X  240
#define  MAX_Y  320   

#endif

/* LCD color */
#define White          0xFFFF
#define Black          0x0000
#define Grey           0xF7DE
#define Blue           0x001F
#define Blue2          0x051F
#define Red            0xF800
#define Magenta        0xF81F
#define Green          0x07E0
#define Cyan           0x7FFF
#define Yellow         0xFFE0

/******************************************************************************
* Function Name  : RGB565CONVERT
* Description    : 24位转换16位
* Input          : - red: R
*                  - green: G 
*				   - blue: B
* Output         : None
* Return         : RGB 颜色值
* Attention		 : None
*******************************************************************************/
#define RGB565CONVERT(red, green, blue)\
(uint16_t)( (( red   >> 3 ) << 11 ) | \
(( green >> 2 ) << 5  ) | \
( blue  >> 3 ))

/* Private function prototypes -----------------------------------------------*/
void LCD_Initialization(void);
void LCD_Clear(uint16_t Color);
uint16_t LCD_GetPoint(uint16_t Xpos,uint16_t Ypos);
void LCD_SetPoint(uint16_t Xpos,uint16_t Ypos,uint16_t point);
void LCD_DrawLine( uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1 , uint16_t color );
void PutChar( uint16_t Xpos, uint16_t Ypos, uint8_t ASCI, uint16_t charColor, uint16_t bkColor );
void GUI_Text(uint16_t Xpos, uint16_t Ypos, uint8_t *str,uint16_t Color, uint16_t bkColor);
void DrawPlayfieldBorder(void);
void DrawCell(int row, int col, uint16_t color);
void Game_Init(void);
void Game_ResetStats(void);        /* score=0, lines=0 (highScore kept) */
void Game_AddLines(uint8_t n);     /* increment lines */
void Game_AddScore(uint32_t pts);  /* add points, update high score if needed */
uint32_t Game_GetScore(void);
uint32_t Game_GetHighScore(void);
uint32_t Game_GetLines(void);
void Game_DrawHUD(void);           /* draws SCORE / HI / LINES on screen */
void Game_UpdateHUDValues(void);
void Board_Clear(void);
uint8_t Piece_HasLanded(void);
void Piece_ClearLandedFlag(void);
uint8_t Piece_CanPlace(int row, int col, int type, int rot);
void Piece_Spawn(int type);
uint8_t Game_IsOver(void);
void Game_SetOver(uint8_t v);
void Piece_TryRotate(void);
int RandomBlockType(void);
void SpawnRandomPiece(void);
void Piece_Draw(uint16_t color);
void Piece_Erase(void);
void Piece_TryMoveLeft(void);
void Piece_TryMoveRight(void);
void Piece_TryStepDown(void);
void Piece_LockToBoard(void);
void Board_Draw(void);
uint8_t Board_ClearFullLines(void);
void Game_HandleLanding(void);
void Game_TogglePause(void);
uint8_t Game_IsPaused(void);
void Piece_HardDrop(void);
void Piece_DrawCurrent(void);
void Game_Restart(void);
void PowerUp_CheckSpawn(void);
int Board_FindRandomOccupiedCell(int *outR, int *outC);
void PowerUp_CheckAfterLinesAdded(void);
int Board_RowHasAnyBlock(int r);
void Board_ClearRowAndShiftDown(int r);
void Board_ClearHalfNonEmptyRows(void);
uint8_t Game_IsSlowedDown(void);
void Game_SetSlowedDown(uint8_t v);
void Malus_CheckAfterLinesAdded(void);
void Board_AddMalusLine(void);
void Audio_SetLineClear(uint8_t v);
uint8_t Audio_IsLineClear(void);
#endif 

/*********************************************************************************************************
      END FILE
*********************************************************************************************************/
