/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_timer.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    timer.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include <string.h>
#include "LPC17xx.h"
#include "timer.h"
#include "GLCD.h" 
#include "TouchPanel.h"
#include <stdio.h> /*for sprintf*/

/******************************************************************************
** Function name:		Timer0_IRQHandler
**
** Descriptions:		Timer/Counter 0 interrupt handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/

void TIMER0_IRQHandler (void)			// used to push piece down after specific value 
{
	if (!Game_IsOver() && !Game_IsPaused()){
		Piece_TryStepDown();
		if (Piece_HasLanded()){
			Game_HandleLanding();
		}
	}
  LPC_TIM0->IR = 1;			/* clear interrupt flag */
  return;
}


/******************************************************************************
** Function name:		Timer1_IRQHandler
**
** Descriptions:		Timer/Counter 1 interrupt handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
void TIMER1_IRQHandler (void)			// used for button debouncing
{
	static int down=0;	
	static int down1=0;
	static uint8_t position=0;
	
	if((LPC_PINCON->PINSEL4 & (1 << 22)) == 0){
		down++;
		if((LPC_GPIO2->FIOPIN & (1<<11)) == 0){   //key1
			switch(down){
				case 1:
					if( position == 7){
						LED_On(0);
						LED_Off(7);
						position = 0;
					}
					else{
						LED_Off(position);
						LED_On(++position);
					}
					break;
				default:
					break;
			}
		}
		else {	/* button released */
			down=0;
			disable_timer(1);
			reset_timer(1);
			NVIC_EnableIRQ(EINT1_IRQn);							 /* disable Button interrupts			*/
			LPC_PINCON->PINSEL4    |= (1 << 22);     /* External interrupt 0 pin selection */
		}
	}		

	if((LPC_PINCON->PINSEL4 & (1 << 24)) == 0){
		down1++;
		if((LPC_GPIO2->FIOPIN & (1<<12)) == 0){   //key2
			switch(down1){
				case 1:
					if( position == 7){
						LED_On(0);
						LED_Off(7);
						position = 0;
					}
					else{
						LED_Off(position);
						LED_On(++position);
					}
					break;
				default:
					break;
			}
		}
	else {	 /* button released */
			down1=0;
			disable_timer(1);
			reset_timer(1);
			NVIC_EnableIRQ(EINT2_IRQn);							 /* disable Button interrupts			*/
		LPC_PINCON->PINSEL4    |= (1 << 24);     /* External interrupt 0 pin selection */
		}
	}
  LPC_TIM1->IR = 1;			/* clear interrupt flag */
  return;
}

/******************************************************************************
**                            End Of File
******************************************************************************/
