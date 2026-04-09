/****************************************Copyright (c)****************************************************
**                                      
**                                 http://www.powermcu.com
**
**--------------File Info---------------------------------------------------------------------------------
** File name:               main.c
** Descriptions:            The GLCD application function
**
**--------------------------------------------------------------------------------------------------------
** Created by:              AVRman
** Created date:            2010-11-7
** Version:                 v1.0
** Descriptions:            The original version
**
**--------------------------------------------------------------------------------------------------------
** Modified by:             Paolo Bernardi
** Modified date:           03/01/2020
** Version:                 v2.0
** Descriptions:            basic program for LCD and Touch Panel teaching
**
*********************************************************************************************************/

/* Includes ------------------------------------------------------------------*/
#include "LPC17xx.h"
#include "GLCD.h" 
#include "TouchPanel.h"
#include "timer.h"
#include "RIT.h"
#include "joystick.h"
#include "led.h"
#include "button.h"
#include "adc.h"

#ifdef SIMULATOR
extern uint8_t ScaleFlag; // <- ScaleFlag needs to visible in order for the emulator to find the symbol (can be placed also inside system_LPC17xx.h but since it is RO, it needs more work)
#endif


int main(void)
{
  SystemInit();  												/* System Initialization (i.e., PLL)  */
	LPC_SC->PCONP |= (1<<22);									// set power to timer 2
	LPC_SC->PCLKSEL1 &= ~(3<<12);							// select clock = pclk/4 = 25MHz
	LPC_SC->PCONP |= (1<<23);									// set power to timer 2
	LPC_SC->PCLKSEL1 &= ~(3<<14);							// select clock = pclk/4 = 25MHz
  BUTTON_init();												/* BUTTON Initialization              */
	LED_init();
	joystick_init();											/* Joystick Initialization            */
	/* music initialization */
	LPC_PINCON->PINSEL1 |= (1<<21);
	LPC_PINCON->PINSEL1 &= ~(1<<20);			/* pin 0.26 is AOUT */
	//LPC_GPIO0->FIODIR |= (1<<26);					/* needed only for software debugging */
	ADC_init();														/* ADC Initialization									*/
  LCD_Initialization();
	Game_Init();
	
	Board_Clear();
	Game_SetOver(0);
	SpawnRandomPiece();
	init_RIT(0x004C4B40);									/* RIT Initialization 50 msec       	*/
	init_timer(1, 0x165A0BC0); 							/* timer1 initialization 15 sec				*/
	enable_RIT();													/* RIT enabled												*/

	init_timer(0, 0x17D7840 );					    /* 1s * 25MHz = 25*10^6 = 0x17D7840 */
	//init_timer(0, 0x1312C0 );
	
	enable_timer(0);
	if(!Game_IsOver()){
		Piece_DrawCurrent();
	}
	else{
		GUI_Text(160,220,(uint8_t*)"GAME OVER", Red, Black);
	}
	LPC_SC->PCON |= 0x1;									/* power-down	mode										*/
	LPC_SC->PCON &= ~(0x2);						
	SCB->SCR |= 0x2;											/* set SLEEPONEXIT */
	__ASM("wfi");
}

/*********************************************************************************************************
      END FILE
*********************************************************************************************************/
