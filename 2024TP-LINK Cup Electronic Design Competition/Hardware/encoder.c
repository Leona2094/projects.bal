#include "encoder.h"
#include "led.h"

/*uint32_t gpio_interrup,gpio_A,gpio_B,gpio_A_later,gpio_B_later;
extern int32_t Get_Encoder_countA,encoderA_cnt,Get_Encoder_countB,encoderB_cnt;
extern int32_t flag,flag_bee,count;
/* ******************************************************
�������ܣ��ⲿ�ж�ģ���������ź�
���ں�������
����  ֵ����
********************************************************** */
/*void GROUP1_IRQHandler(void)
{
    gpio_A = DL_GPIO_getEnabledInterruptStatus(GPIOA,DIGITAL_R2_PIN|DIGITAL_R1_PIN);
    gpio_B = DL_GPIO_getEnabledInterruptStatus(GPIOB,DIGITAL_M_PIN|DIGITAL_L1_PIN|DIGITAL_L2_PIN);
    if(gpio_A != 0 || gpio_B != 0){
        delay_ms(20);
        gpio_A_later = DL_GPIO_getEnabledInterruptStatus(GPIOA,DIGITAL_R2_PIN|DIGITAL_R1_PIN);
        gpio_B_later = DL_GPIO_getEnabledInterruptStatus(GPIOB,DIGITAL_M_PIN|DIGITAL_L1_PIN|DIGITAL_L2_PIN);
        if((gpio_A == gpio_A_later)&&(gpio_B == gpio_B_later))
            {flag=1;flag_bee=1;count++;}
    }
    DL_GPIO_clearInterruptStatus(GPIOA,DIGITAL_R2_PIN|DIGITAL_R1_PIN);
    DL_GPIO_clearInterruptStatus(GPIOB,DIGITAL_M_PIN|DIGITAL_L1_PIN|DIGITAL_L2_PIN);*/

	/*//ʹ����˾D157B����ģ��ʱ��E1A����PA16��E1B����PA15��E2A����PA17��E2B����PA22
	//��ȡ�ж��ź�
	gpio_interrup = DL_GPIO_getEnabledInterruptStatus(GPIOA,ENCODERA_E1A_PIN|ENCODERA_E1B_PIN|ENCODERB_E2A_PIN|ENCODERB_E2B_PIN);
	//encoderA
	if((gpio_interrup & ENCODERA_E1A_PIN)==ENCODERA_E1A_PIN)
	{
		if(!DL_GPIO_readPins(GPIOA,ENCODERA_E1B_PIN))
		{
			Get_Encoder_countA--;
		}
		else
		{
			Get_Encoder_countA++;
		}
	}
	else if((gpio_interrup & ENCODERA_E1B_PIN)==ENCODERA_E1B_PIN)
	{
		if(!DL_GPIO_readPins(GPIOA,ENCODERA_E1A_PIN))
		{
			Get_Encoder_countA++;
		}
		else
		{
			Get_Encoder_countA--;
		}
	}
	//encoderB
	if((gpio_interrup & ENCODERB_E2A_PIN)==ENCODERB_E2A_PIN)
	{
		if(!DL_GPIO_readPins(GPIOA,ENCODERB_E2B_PIN))
		{
			Get_Encoder_countB--;
		}
		else
		{
			Get_Encoder_countB++;
		}
	}
	else if((gpio_interrup & ENCODERB_E2B_PIN)==ENCODERB_E2B_PIN)
	{
		if(!DL_GPIO_readPins(GPIOA,ENCODERB_E2A_PIN))
		{
			Get_Encoder_countB++;
		}
		else
		{
			Get_Encoder_countB--;
		}
	}
	DL_GPIO_clearInterruptStatus(GPIOA,ENCODERA_E1A_PIN|ENCODERA_E1B_PIN|ENCODERB_E2A_PIN|ENCODERB_E2B_PIN);*/

//}
