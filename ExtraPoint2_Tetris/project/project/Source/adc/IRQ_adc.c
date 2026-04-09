/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_adc.c
** Last modified Date:  20184-12-30
** Last Version:        V1.00
** Descriptions:        functions to manage A/D interrupts
** Correlated files:    adc.h
**--------------------------------------------------------------------------------------------------------       
*********************************************************************************************************/

#include "LPC17xx.h"
#include "adc.h"
#include "timer.h"

/*----------------------------------------------------------------------------
  A/D IRQ: Executed when A/D Conversion is ready (signal from ADC peripheral)
 *----------------------------------------------------------------------------*/

unsigned short AD_current,max=4095;   
double scale;
unsigned short AD_last = 0xFF;     /* Last converted value               */
extern uint32_t cc;

void ADC_IRQHandler(void) {
  	
  AD_current = ((LPC_ADC->ADGDR>>4) & 0xFFF);/* Read Conversion Result             */
	scale=(double)AD_current/max;
  if(AD_current != AD_last){
		cc= 25000000-(scale*20000000);
//		disable_timer(0);
//		reset_timer(0);
		if(LPC_TIM0->TC > cc){
			reset_timer(0);
		}
		init_timer(0,cc);
//		enable_timer(0);
		AD_last = AD_current;
  }	
}
