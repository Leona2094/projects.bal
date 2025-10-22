#include "led.h"
#include "ti/driverlib/dl_gpio.h"
#include "ti/driverlib/m0p/dl_core.h"
#include "board.h"
void LED_ON(void)
{
	DL_GPIO_clearPins(LED1_PORT,LED1_PIN_0_PIN);
}

void LED_OFF(void)
{
	DL_GPIO_setPins(LED1_PORT,LED1_PIN_0_PIN);
}

void LED_Toggle(void)
{
	DL_GPIO_togglePins(LED1_PORT,LED1_PIN_0_PIN);
}

void LED_Flash(uint16_t time)
{
	static uint16_t temp;
	if(time==0) LED_ON();
	else if(++temp==time) LED_Toggle(),temp=0;
}


void led(int num, int time)
{
    for (int i=0;i<time;i++)
    {
        DL_GPIO_setPins(LED1_PORT,LED1_PIN_0_PIN);
        delay_ms(num);
        DL_GPIO_clearPins(LED1_PORT,LED1_PIN_0_PIN);
        delay_ms(num);
    }
}