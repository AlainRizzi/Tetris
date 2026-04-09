/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_RIT.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    RIT.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include "LPC17xx.h"
#include "RIT.h"
#include "../led/led.h"
#include "GLCD.h"
#include "timer.h"

/******************************************************************************
** Function name:		RIT_IRQHandler
**
** Descriptions:		REPETITIVE INTERRUPT TIMER handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/

volatile int down=0;

void RIT_IRQHandler (void)
{		
	
	if(Game_IsOver() || Game_IsPaused()){			// in case game ended or paused immediately leave rit handler
		LPC_RIT->RICTRL |= 0x1;	/* clear interrupt flag */
		LPC_RIT->RICOUNTER=0;
		return;
	}
	
	
	static int up=0;					
	static int left=0;					
	static int right=0;					
	static int bottom=0;
	
	
	if((LPC_GPIO1->FIOPIN & (1<<29)) == 0){	// in case joystick is up and made sure each joystick input is read once and if kept pressed it registers it as one input
		/* Joytick UP pressed */
		if(up==0){
		Piece_TryRotate();
		up=1;}
	}
	else{
		if(up==1)
			up=0;
	}

	if((LPC_GPIO1->FIOPIN & (1<<26)) == 0){	// makes sure if button continuously pressed to continue soft drop
		/* Joytick DOWN pressed */
		if(bottom==0){
			reset_timer(0);			// essential if timer had a value higher than this limit which is half of the previous
			bottom=1;
			init_timer(0, 0xBEBC20 );					    /* 0.5s * 25MHz = 125*10^5 = 0xBEBC20 */
			enable_timer(0);
		}
		}
	else{
		if(bottom==1){
			bottom=0;
			init_timer(0, 0x17D7840 );					    /* 1s * 25MHz = 25*10^6 = 0x17D7840 */
			enable_timer(0);}
	}
	if((LPC_GPIO1->FIOPIN & (1<<27)) == 0){	// behaves similar to up functionality
		/* Joytick LEFT pressed */
		if(left==0){
		Piece_TryMoveLeft();
		left=1;}
	}
	else{
		if (left==1)
			left=0;}
	if((LPC_GPIO1->FIOPIN & (1<<28)) == 0){	// behaves similr to up funcionality
		/* Joytick RIGHT pressed */
		if(right==0){
		Piece_TryMoveRight();
		right=1;}
	}
	else{
		if(right==1)
			right=0;}
  
	LPC_RIT->RICOUNTER=0;		/* this is only for cases if rit continues and doesnt reset for a bug that happened when i scaled rit to emulator time */
  LPC_RIT->RICTRL |= 0x1;	/* clear interrupt flag */
}

/******************************************************************************
**                            End Of File
******************************************************************************/
