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
#include "led.h"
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
// beat 1/4 = 1.65/4 seconds
#define RIT_SEMIMINIMA 8
#define RIT_MINIMA 16
#define RIT_INTERA 32

#define UPTICKS 1


//SHORTENING UNDERTALE: TOO MANY REPETITIONS
NOTE song[] = 
{
	// 1
	{d3, time_semicroma},
	{d3, time_semicroma},
	{d4, time_croma},
	{a3, time_croma},
	{pause, time_semicroma},
	{a3b, time_semicroma},
	{pause, time_semicroma},
	{g3, time_croma},
	{f3, time_semicroma*2},
	{d3, time_semicroma},
	{f3, time_semicroma},
	{g3, time_semicroma},
	// 2
	{c3, time_semicroma},
	{c3, time_semicroma},
	{d4, time_croma},
	{a3, time_croma},
	{pause, time_semicroma},
	{a3b, time_semicroma},
	{pause, time_semicroma},
	{g3, time_croma},
	{f3, time_semicroma*2},
	{d3, time_semicroma},
	{f3, time_semicroma},
	{g3, time_semicroma},
	// 3
	{c3b, time_semicroma},
	{c3b, time_semicroma},
	{d4, time_croma},
	{a3, time_croma},
	{pause, time_semicroma},
	{a3b, time_semicroma},
	{pause, time_semicroma},
	{g3, time_croma},
	{f3, time_semicroma*2},
	{d3, time_semicroma},
	{f3, time_semicroma},
	{g3, time_semicroma},
	// 4
	{a2b, time_semicroma},
	{a2b, time_semicroma},
	{d4, time_croma},
	{a3, time_croma},
	{pause, time_semicroma},
	{a3b, time_semicroma},
	{pause, time_semicroma},
	{g3, time_croma},
	{f3, time_semicroma*2},
	{d3, time_semicroma},
	{f3, time_semicroma},
	{g3, time_semicroma},
	// 5
	
};

NOTE song2[] =
{
    /* Jingle Bells – verse */
    {e4, time_croma}, {e4, time_croma}, {e4, time_semicroma*2},
    {e4, time_croma}, {e4, time_croma}, {e4, time_semicroma*2},
    {e4, time_croma}, {g4, time_croma}, {c4, time_croma},
    {d4, time_croma}, {e4, time_semicroma*2},
    {f4, time_croma}, {f4, time_croma}, {f4, time_croma},
    {f4, time_croma}, {e4, time_croma},
    {e4, time_croma}, {e4, time_croma},
    {e4, time_croma}, {d4, time_croma}, {d4, time_croma},
    {e4, time_croma}, {d4, time_semicroma*2},
    {g4, time_semicroma*2},
    {pause, time_croma},

    /* chorus */
    {e4, time_croma}, {e4, time_croma}, {e4, time_semicroma*2},
    {e4, time_croma}, {e4, time_croma}, {e4, time_semicroma*2},
    {e4, time_croma}, {g4, time_croma}, {c4, time_croma},
    {d4, time_croma}, {e4, time_semicroma*2},
    {f4, time_croma}, {f4, time_croma}, {f4, time_croma},
    {f4, time_croma}, {e4, time_croma},
    {e4, time_croma}, {e4, time_croma},
    {g4, time_croma}, {g4, time_croma},
    {f4, time_croma}, {d4, time_croma},
    {c4, time_semicroma*4},
    {pause, time_semicroma*2}
};


NOTE lineCleared[]={
	{c3, time_semicroma},
	{e3, time_semicroma},
	{g3, time_croma},
	{c4, time_semicroma},
	{e4, time_semicroma},
	{g4, time_croma}
};

volatile int down=0;

void RIT_IRQHandler (void)
{		
	if(Game_IsOver()){			// in case game ended immediately leave rit handler
		disable_RIT();
		disable_timer(0);
		reset_timer(0);
		disable_timer(1);
		reset_timer(1);
		disable_timer(2);
		reset_timer(2);
		disable_timer(3);
		reset_timer(3);
		LPC_RIT->RICTRL |= 0x1;	/* clear interrupt flag */
		return;
	}
	
	static int up=0;					
	static int left=0;					
	static int right=0;					
	static int bottom=0;
	extern uint32_t cc;
	

	static int resumeIndex=0;
	static int playingLineClear=0;
	static int currentNote = 0;
	static int ticks = 0;
	if(!Game_IsPaused()){
		if(Audio_IsLineClear() && !playingLineClear){
			Audio_SetLineClear(0);
			resumeIndex=currentNote;
			playingLineClear=1;
			currentNote=0;
			disable_timer(2);
			disable_timer(3);
		}
		if(!isNotePlaying())
		{
			++ticks;
			if(ticks == UPTICKS)
			{
				ticks = 0;
				if(playingLineClear){
					playNote(lineCleared[currentNote++]);
					if(currentNote==(sizeof(lineCleared) / sizeof(lineCleared[0]))){
						playingLineClear=0;
						currentNote=resumeIndex;
					}
				}
				else{
					playNote(song2[currentNote++]);
					if(currentNote == (sizeof(song2) / sizeof(song2[0])))
					{
						// choose one of the following
						//disable_RIT();		// stop the music
						 currentNote = 0;	// restart the music
					}
				}
			}
		}
	}
	
	if(!Game_IsPaused()){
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
				if(Game_IsSlowedDown())
					init_timer(0,0xBEBC20);
				else
					init_timer(0, cc/2 );					    /* it sets current speed set by potentiometer/2 */
				enable_timer(0);
			}
		}
		else{
			if(bottom==1){
				bottom=0;
				if(Game_IsSlowedDown())
					init_timer(0,0x17D7840);
				else
					init_timer(0, cc );					    /* it sets current speed set by potentiometer */
				
				enable_timer(0);
			}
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
		if((LPC_GPIO1->FIOPIN & (1<<28)) == 0){	// behaves similar to up funcionality
			/* Joytick RIGHT pressed */
			if(right==0){
			Piece_TryMoveRight();
			right=1;}
		}
		else{
			if(right==1)
				right=0;}
			}
	/*BUTTON DEBOUNCING */		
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
		NVIC_EnableIRQ(EINT2_IRQn);							 /* disable Button interrupts			*/
		LPC_PINCON->PINSEL4    |= (1 << 24);     /* External interrupt 0 pin selection */
		}
	}	
	/* ADC management */
	if(!Game_IsSlowedDown()&&(!bottom)){ // in case down joystick is down
		ADC_start_conversion();
	}
	//LPC_RIT->RICOUNTER=0;		/* this is only for cases if rit continues and doesnt reset for a bug that happened when i scaled rit to emulator time */
  LPC_RIT->RICTRL |= 0x1;	/* clear interrupt flag */
}

/******************************************************************************
**                            End Of File
******************************************************************************/
