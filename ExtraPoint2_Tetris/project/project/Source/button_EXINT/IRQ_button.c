#include "button.h"
#include "LPC17xx.h"
#include "timer.h"
#include "GLCD.h" 
#include "RIT.h"

extern int down;

void EINT0_IRQHandler (void)	  	/* INT0														 */
{		
	
	LPC_SC->EXTINT &= (1 << 0);     /* clear pending interrupt         */
}


void EINT1_IRQHandler (void)	  	/* KEY1														 */
{
	reset_RIT();
	NVIC_DisableIRQ(EINT1_IRQn);		/* disable Button interrupts			 */
	LPC_PINCON->PINSEL4    &= ~(1 << 22);     /* GPIO pin selection */
	if(Game_IsOver()){
		Game_Restart();
		LPC_SC->EXTINT &= (1 << 1);     /* clear pending interrupt         */
		return;
	}
	Game_TogglePause();
	
	if(Game_IsPaused()){
		disable_timer(0);
		if (Game_IsSlowedDown())
			disable_timer(1);
		reset_timer(0);
	}
	else{
		enable_timer(0);
		if (Game_IsSlowedDown())
			enable_timer(1);
	}
	LPC_SC->EXTINT &= (1 << 1);     /* clear pending interrupt         */
}

void EINT2_IRQHandler (void)	  	/* KEY2														 */
{
	if (Game_IsOver() || Game_IsPaused()){
		LPC_SC->EXTINT &= (1 << 2);     /* clear pending interrupt         */ 
		return;}
	reset_RIT();
	NVIC_DisableIRQ(EINT2_IRQn);		/* disable Button interrupts			 */
	LPC_PINCON->PINSEL4    &= ~(1 << 24);     /* GPIO pin selection */
	if(!Game_IsOver() && !Game_IsPaused()){
		disable_timer(0);
		reset_timer(0);
		if (Game_IsSlowedDown())
			disable_timer(1);
		Piece_HardDrop();
		if(Piece_HasLanded()){
			Game_HandleLanding();
			enable_timer(0);
			if (Game_IsSlowedDown())
			enable_timer(1);
		}
	}
  LPC_SC->EXTINT &= (1 << 2);     /* clear pending interrupt         */    
}


