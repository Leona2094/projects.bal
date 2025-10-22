/*
 * Copyright (c) 2021, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "ti_msp_dl_config.h"
#include "led.h"
#include "board.h"
#include "motor.h"
#include <stdio.h>
#include "bsp_mpu6050.h"
#include "inv_mpu.h"

//#include "encoder.h"

uint32_t gpio_interrup,gpio_A,gpio_B,gpio_A_later,gpio_B_later,gpio_key,gpio_key_later;
int i=0,k=1;
int Get_Encoder_countA,encoderA_cnt,Get_Encoder_countB,encoderB_cnt,PWMA,PWMB;
int r2,r1,m,l1,l2;
int A_SPEED,B_SPEED,SPEED_AD_MIN,SPEED_AD_MAX,APWM,BPWM;
int flag=0,flag_bee=0,flag_straight=1,count=0,mode=0,flag_start=0,flag_mode=0,flag_turn=1;

uint8_t status;
float init_yaw,opposite_yaw,st_yaw,now_yaw;
float pitch=0,roll=0,yaw=0;

void mode1(void);
void mode2(void);
void mode3(void);
void mode4(void);

int main(void)
{
    SYSCFG_DL_init();
    DL_Timer_startCounter(PWM_0_INST);//����PWM��ￄ1�7
    

    board_init();
	MPU6050_Init();
	uint8_t ret = 1;

    //mpu6050控制直线行驶
    while( mpu_dmp_init() )
    {
        printf("dmp error\r\n");
        delay_ms(200);
        i=1;
    }
    //NVIC_ClearPendingIRQ(GPIO_MULTIPLE_GPIOA_INT_IRQN);
    //NVIC_ClearPendingIRQ(DIGITAL_GPIOB_INT_IRQN);
    //NVIC_ClearPendingIRQ(TIMER_0_INST_INT_IRQN);
    //NVIC_ClearPendingIRQ(UART_0_INST_INT_IRQN);
    //NVIC_EnableIRQ(GPIO_MULTIPLE_GPIOA_INT_IRQN);
    //NVIC_EnableIRQ(DIGITAL_GPIOB_INT_IRQN);
    //NVIC_EnableIRQ(TIMER_0_INST_INT_IRQN);
    //NVIC_EnableIRQ(UART_0_INST_INT_IRQN);
//����
    while(1){
        status = mpu_dmp_get_data(&pitch,&roll,&yaw);
        //st_yaw=yaw+90;if(st_yaw>180){st_yaw=st_yaw-360;}
        gpio_key=DL_GPIO_readPins(KEY_PORT,KEY_PIN_21_PIN);
        if(gpio_key==0){
            delay_ms(20);gpio_key_later=DL_GPIO_readPins(KEY_PORT,KEY_PIN_21_PIN);
            if(gpio_key_later==0){flag_mode=1;}
            delay_ms(500);gpio_key_later=DL_GPIO_readPins(KEY_PORT,KEY_PIN_21_PIN);
            if(gpio_key_later==0){flag_start=1;}
        }
        if(flag_mode && flag_start==0){
            flag_mode=0;
            mode=(mode+1)%4;
            if(mode==1){
                DL_GPIO_setPins(BEE_PORT,BEE_buzzer_PIN);
                delay_ms(50);
                DL_GPIO_clearPins(BEE_PORT,BEE_buzzer_PIN);
                delay_ms(200);
            }
            if(mode==2){
                for(i=1;i<=mode;i++){
                    DL_GPIO_setPins(BEE_PORT,BEE_buzzer_PIN);
                    delay_ms(50);
                    DL_GPIO_clearPins(BEE_PORT,BEE_buzzer_PIN);
                    delay_ms(200);
                }
            }
            if(mode==3){
                for(i=1;i<=mode;i++){
                    DL_GPIO_setPins(BEE_PORT,BEE_buzzer_PIN);
                    delay_ms(50);
                    DL_GPIO_clearPins(BEE_PORT,BEE_buzzer_PIN);
                    delay_ms(200);
                }
            }
            if(mode==0){
                for(i=1;i<=4;i++){
                    DL_GPIO_setPins(BEE_PORT,BEE_buzzer_PIN);
                    delay_ms(50);
                    DL_GPIO_clearPins(BEE_PORT,BEE_buzzer_PIN);
                    delay_ms(200);
                }
            }
        }
        if(flag_start){
            DL_GPIO_setPins(BEE_PORT,BEE_buzzer_PIN);
            delay_ms(200);
            DL_GPIO_clearPins(BEE_PORT,BEE_buzzer_PIN);
            flag_start=0;
            flag_mode=0;
            delay_ms(1000);
            switch(mode){
                case 1:mode1();break;
                case 2:mode2();break;
                case 3:mode3();break;
                case 0:mode4();break;
            }
        }
    }


//Ѳ��    
/*
    while (1) {

        while(flag){
            
            if(DL_GPIO_readPins(DIGITAL_R2_PORT,DIGITAL_R2_PIN)==DIGITAL_R2_PIN)
                 {r2=1;}else{r2=0;}
            if(DL_GPIO_readPins(DIGITAL_R1_PORT,DIGITAL_R1_PIN)==DIGITAL_R1_PIN)
                 {r1=1;}else{r1=0;}
             if(DL_GPIO_readPins(DIGITAL_M_PORT,DIGITAL_M_PIN)==DIGITAL_M_PIN)
                {m=1;}else{m=0;}
            if(DL_GPIO_readPins(DIGITAL_L1_PORT,DIGITAL_L1_PIN)==DIGITAL_L1_PIN)
                {l1=1;}else{l1=0;}
            if(DL_GPIO_readPins(DIGITAL_L2_PORT,DIGITAL_L2_PIN)==DIGITAL_L2_PIN)
                {l2=1;}else{l2=0;}

            if(m){APWM=A_SPEED;BPWM=B_SPEED;}
            if(l1){APWM=A_SPEED;BPWM=B_SPEED+SPEED_AD_MIN;}
            if(r1){APWM=A_SPEED+SPEED_AD_MIN;BPWM=B_SPEED;}
            if(l2){APWM=A_SPEED-SPEED_AD_MIN;BPWM=B_SPEED+SPEED_AD_MAX;}
            if(r2){APWM=A_SPEED+SPEED_AD_MAX;BPWM=B_SPEED-SPEED_AD_MIN;}
            Set_PWM(APWM, BPWM);

            if(flag_bee){
                DL_GPIO_setPins(BEE_PORT,BEE_buzzer_PIN);
                delay_ms(200);
                DL_GPIO_clearPins(BEE_PORT,BEE_buzzer_PIN);
                flag_bee=0;
            }
            //读取yaw，差值达到某范围：flag=0，flag_straight=1，���出灰度循迄1�7
        }
*/


}


void GROUP1_IRQHandler(void)
{
    //灰度传感器中斄1�7
    gpio_A = DL_GPIO_getEnabledInterruptStatus(GPIOA,DIGITAL_R2_PIN|DIGITAL_R1_PIN);
    gpio_B = DL_GPIO_getEnabledInterruptStatus(GPIOB,DIGITAL_M_PIN|DIGITAL_L1_PIN|DIGITAL_L2_PIN);
    if(gpio_A != 0 || gpio_B != 0){
        delay_ms(20);
        gpio_A_later = DL_GPIO_getEnabledInterruptStatus(GPIOA,DIGITAL_R2_PIN|DIGITAL_R1_PIN);
        gpio_B_later = DL_GPIO_getEnabledInterruptStatus(GPIOB,DIGITAL_M_PIN|DIGITAL_L1_PIN|DIGITAL_L2_PIN);
        if((gpio_A == gpio_A_later)&&(gpio_B == gpio_B_later)&&flag_straight)
            {flag=1;flag_bee=1;flag_straight=0;}
    }
    DL_GPIO_clearInterruptStatus(GPIOA,DIGITAL_R2_PIN|DIGITAL_R1_PIN);
    DL_GPIO_clearInterruptStatus(GPIOB,DIGITAL_M_PIN|DIGITAL_L1_PIN|DIGITAL_L2_PIN);
}

/*void TIMER_0_INST_IRQHandler(void)
{
     status = mpu_dmp_get_data(&pitch,&roll,&yaw);
}*/

void mode1(void){
    status = mpu_dmp_get_data(&pitch,&roll,&yaw);
    init_yaw=yaw+90;
    if(init_yaw>180){init_yaw=init_yaw-360;}
    st_yaw=init_yaw;
    flag=0;flag_straight=1;

    DL_GPIO_setPins(BEE_PORT,BEE_buzzer_PIN);
    DL_GPIO_setPins(LED1_PORT,LED1_PIN_0_PIN);
    delay_ms(200);
    DL_GPIO_clearPins(BEE_PORT,BEE_buzzer_PIN);
    DL_GPIO_clearPins(LED1_PORT,LED1_PIN_0_PIN);

    while(!flag) 
    {
        A_SPEED=600;B_SPEED=600;
        SPEED_AD_MIN=100;SPEED_AD_MAX=500;

        status = mpu_dmp_get_data(&pitch,&roll,&yaw);
        now_yaw=yaw+90;if(now_yaw>180){now_yaw=now_yaw-360;}

        if((now_yaw-st_yaw<5)&&(now_yaw-st_yaw>-5)){APWM=A_SPEED;BPWM=B_SPEED;}
        else if(now_yaw>st_yaw){APWM=A_SPEED+SPEED_AD_MIN;BPWM=B_SPEED;}
        else if(now_yaw<st_yaw){APWM=A_SPEED;BPWM=B_SPEED+SPEED_AD_MIN;} 
        Set_PWM(APWM, BPWM);
        delay_ms(20);

        //��ѯ�Ҷ�״̬
        gpio_A = DL_GPIO_readPins(GPIOA,DIGITAL_R2_PIN|DIGITAL_R1_PIN);
        gpio_B = DL_GPIO_readPins(GPIOB,DIGITAL_M_PIN|DIGITAL_L1_PIN|DIGITAL_L2_PIN);
        if(gpio_A != 0 || gpio_B != 0){
            delay_ms(20);
            gpio_A_later = DL_GPIO_readPins(GPIOA,DIGITAL_R2_PIN|DIGITAL_R1_PIN);
            gpio_B_later = DL_GPIO_readPins(GPIOB,DIGITAL_M_PIN|DIGITAL_L1_PIN|DIGITAL_L2_PIN);
            if((gpio_A == gpio_A_later)&&(gpio_B == gpio_B_later)&&flag_straight)
                {flag=1;flag_straight=0;}
        }

    }
    APWM=0;BPWM=0;
    Set_PWM(APWM,BPWM);
    DL_GPIO_setPins(BEE_PORT,BEE_buzzer_PIN);
    DL_GPIO_setPins(LED1_PORT,LED1_PIN_0_PIN);
    delay_ms(200);
    DL_GPIO_clearPins(BEE_PORT,BEE_buzzer_PIN);
    DL_GPIO_clearPins(LED1_PORT,LED1_PIN_0_PIN);
    return;
}

void mode2(void){
    status = mpu_dmp_get_data(&pitch,&roll,&yaw);
    init_yaw=yaw+90;
    if(init_yaw>180){init_yaw=init_yaw-360;}

    if(init_yaw<0){opposite_yaw=init_yaw+180;}
    if(init_yaw>=0){opposite_yaw=init_yaw-180;}
    st_yaw=init_yaw;
    count=0;
    flag_bee=1;
    // opposite_yaw+=5;
    while(count<2) 
    {
        A_SPEED=600;B_SPEED=600;
        SPEED_AD_MIN=100;SPEED_AD_MAX=500;
        i=2;
        status = mpu_dmp_get_data(&pitch,&roll,&yaw);
        now_yaw=yaw+90;if(now_yaw>180){now_yaw=now_yaw-360;}

        if((now_yaw-st_yaw<5)&&(now_yaw-st_yaw>-5)){APWM=A_SPEED;BPWM=B_SPEED;}
        else if(now_yaw>st_yaw){APWM=A_SPEED+SPEED_AD_MIN;BPWM=B_SPEED;}
        else if(now_yaw<st_yaw){APWM=A_SPEED;BPWM=B_SPEED+SPEED_AD_MIN;} 
        Set_PWM(APWM, BPWM);
        delay_ms(20);

        //��ѯ�Ҷ�״̬
        gpio_A = DL_GPIO_readPins(GPIOA,DIGITAL_R2_PIN|DIGITAL_R1_PIN);
        gpio_B = DL_GPIO_readPins(GPIOB,DIGITAL_M_PIN|DIGITAL_L1_PIN|DIGITAL_L2_PIN);
        if(gpio_A != 0 || gpio_B != 0){
            delay_ms(20);
            gpio_A_later = DL_GPIO_readPins(GPIOA,DIGITAL_R2_PIN|DIGITAL_R1_PIN);
            gpio_B_later = DL_GPIO_readPins(GPIOB,DIGITAL_M_PIN|DIGITAL_L1_PIN|DIGITAL_L2_PIN);
            if((gpio_A == gpio_A_later)&&(gpio_B == gpio_B_later)&&flag_straight)
                {flag=1;flag_bee=1;flag_straight=0;}
        }

        //ABCD点（进出循迹），声光提示
        if(flag_bee){
            DL_GPIO_setPins(BEE_PORT,BEE_buzzer_PIN);
            DL_GPIO_setPins(LED1_PORT,LED1_PIN_0_PIN);
            delay_ms(200);
            DL_GPIO_clearPins(BEE_PORT,BEE_buzzer_PIN);
            DL_GPIO_clearPins(LED1_PORT,LED1_PIN_0_PIN);
            flag_bee=0;
        }
        
        if(flag){Set_PWM(800,200);delay_ms(100);}
        while(flag){
            A_SPEED=600;B_SPEED=600;
            SPEED_AD_MIN=200;SPEED_AD_MAX=500;
            if(DL_GPIO_readPins(DIGITAL_L1_PORT,DIGITAL_L1_PIN)==DIGITAL_L1_PIN)
                {l1=1;}else{l1=0;}
            if(DL_GPIO_readPins(DIGITAL_L2_PORT,DIGITAL_L2_PIN)==DIGITAL_L2_PIN)
                {l2=1;}else{l2=0;}
            if(DL_GPIO_readPins(DIGITAL_M_PORT,DIGITAL_M_PIN)==DIGITAL_M_PIN)
                {m=1;}else{m=0;}
            if(DL_GPIO_readPins(DIGITAL_R2_PORT,DIGITAL_R2_PIN)==DIGITAL_R2_PIN)
                {r2=1;}else{r2=0;}
            if(DL_GPIO_readPins(DIGITAL_R1_PORT,DIGITAL_R1_PIN)==DIGITAL_R1_PIN)
                {r1=1;}else{r1=0;}

            if(l1){APWM=A_SPEED;BPWM=B_SPEED+SPEED_AD_MIN;}
            if(l2){APWM=A_SPEED-SPEED_AD_MIN;BPWM=B_SPEED+SPEED_AD_MIN;}
            if(m){APWM=A_SPEED;BPWM=B_SPEED;}
            if(r1){APWM=A_SPEED+SPEED_AD_MIN;BPWM=B_SPEED;}
            if(r2){APWM=A_SPEED+SPEED_AD_MAX;BPWM=B_SPEED-SPEED_AD_MIN;}
            Set_PWM(APWM, BPWM);
            delay_ms(50);

            status = mpu_dmp_get_data(&pitch,&roll,&yaw);
            now_yaw=yaw+90;if(now_yaw>180){now_yaw=now_yaw-360;}
            if(((opposite_yaw-now_yaw<20)&&(opposite_yaw-now_yaw>-20))){
                flag=0;flag_straight=1;flag_bee=1;
                st_yaw=opposite_yaw;
                while(!((now_yaw-opposite_yaw<15) && (now_yaw-opposite_yaw>-15))){
                    if(now_yaw>opposite_yaw){Set_PWM(500,100);}
                    else{Set_PWM(100,500);}
                    status = mpu_dmp_get_data(&pitch,&roll,&yaw);
                    now_yaw=yaw+90;if(now_yaw>180){now_yaw=now_yaw-360;}
                }
                count++;
                opposite_yaw=init_yaw;init_yaw=st_yaw;
            }
        }
    }
    APWM=0;BPWM=0;
    Set_PWM(APWM,BPWM);
    DL_GPIO_setPins(BEE_PORT,BEE_buzzer_PIN);
    DL_GPIO_setPins(LED1_PORT,LED1_PIN_0_PIN);
    delay_ms(200);
    DL_GPIO_clearPins(BEE_PORT,BEE_buzzer_PIN);
    DL_GPIO_clearPins(LED1_PORT,LED1_PIN_0_PIN);
    flag_bee=0;
    
    return;
}

void mode3(void){
    status = mpu_dmp_get_data(&pitch,&roll,&yaw);
    init_yaw=yaw+90;
    if(init_yaw>180){init_yaw=init_yaw-360;}

    if(init_yaw<0){opposite_yaw=init_yaw+180;}
    if(init_yaw>=0){opposite_yaw=init_yaw-180;}
    flag_straight=1;flag_turn=1;
    flag=0;flag_bee=1;
    count=0;

    while(count<2)
    {
        //A=>C=>B
        while(count%2==0) 
        {
            st_yaw=init_yaw-38.66;
            
            A_SPEED=600;B_SPEED=600;
            SPEED_AD_MIN=100;SPEED_AD_MAX=500;

            //ABCD点（进入循迹）
            gpio_A = DL_GPIO_readPins(GPIOA,DIGITAL_R2_PIN|DIGITAL_R1_PIN);
            gpio_B = DL_GPIO_readPins(GPIOB,DIGITAL_M_PIN|DIGITAL_L1_PIN|DIGITAL_L2_PIN);
            if(gpio_A != 0 || gpio_B != 0){
                //消抖，防止误判
                delay_ms(20);
                gpio_A_later = DL_GPIO_readPins(GPIOA,DIGITAL_R2_PIN|DIGITAL_R1_PIN);
                gpio_B_later = DL_GPIO_readPins(GPIOB,DIGITAL_M_PIN|DIGITAL_L1_PIN|DIGITAL_L2_PIN);
                //任意一个读到黑线且此时是直线状态flag_straight=1，开始循迹flag=1
                if((gpio_A == gpio_A_later)&&(gpio_B == gpio_B_later)&&flag_straight)
                    {flag=1;flag_bee=1;flag_straight=0;}
            }
            //进入与结束循迹，声光提示
            if(flag_bee){
                    DL_GPIO_setPins(BEE_PORT,BEE_buzzer_PIN);
                    DL_GPIO_setPins(LED1_PORT,LED1_PIN_0_PIN);
                    delay_ms(200);
                    DL_GPIO_clearPins(BEE_PORT,BEE_buzzer_PIN);
                    DL_GPIO_clearPins(LED1_PORT,LED1_PIN_0_PIN);
                    flag_bee=0;
            }

            //原地寻找合适角度1
            status = mpu_dmp_get_data(&pitch,&roll,&yaw);
            now_yaw=yaw+90;if(now_yaw>180){now_yaw=now_yaw-360;}
            if((!((now_yaw-st_yaw > -3) && (now_yaw-st_yaw <3))) && flag_turn){
                while(!((now_yaw-st_yaw > -12) && (now_yaw-st_yaw <12))){
                    status = mpu_dmp_get_data(&pitch,&roll,&yaw);
                    now_yaw=yaw+90;if(now_yaw>180){now_yaw=now_yaw-360;}
                    Set_PWM(400,100);delay_ms(20);
                }
                Set_PWM(-600,-600);delay_ms(20);
                Set_PWM(0,0);
                flag_turn=0;
                //DL_GPIO_setPins(BEE_PORT,BEE_buzzer_PIN);
                //delay_ms(100);
                //DL_GPIO_clearPins(BEE_PORT,BEE_buzzer_PIN);
            }

            //找到角度后直线行驶1
            status = mpu_dmp_get_data(&pitch,&roll,&yaw);
            now_yaw=yaw+90;if(now_yaw>180){now_yaw=now_yaw-360;}
            if((now_yaw-st_yaw<5)&&(now_yaw-st_yaw>-5)){APWM=A_SPEED;BPWM=B_SPEED;}
            else if(now_yaw>st_yaw){APWM=A_SPEED+SPEED_AD_MIN;BPWM=B_SPEED;}
            else if(now_yaw<st_yaw){APWM=A_SPEED;BPWM=B_SPEED+SPEED_AD_MIN;} 
            Set_PWM(APWM, BPWM);
            delay_ms(20);

            //进入循迹前，适当左转
            if(flag){
                Set_PWM(100, 1000);delay_ms(300);                
            }

            //循迹循环
            while(flag){
                A_SPEED=600;B_SPEED=600;
                SPEED_AD_MIN=200;SPEED_AD_MAX=500;
                if(DL_GPIO_readPins(DIGITAL_L1_PORT,DIGITAL_L1_PIN)==DIGITAL_L1_PIN)
                    {l1=1;}else{l1=0;}
                if(DL_GPIO_readPins(DIGITAL_L2_PORT,DIGITAL_L2_PIN)==DIGITAL_L2_PIN)
                    {l2=1;}else{l2=0;}
                if(DL_GPIO_readPins(DIGITAL_M_PORT,DIGITAL_M_PIN)==DIGITAL_M_PIN)
                    {m=1;}else{m=0;}
                if(DL_GPIO_readPins(DIGITAL_R2_PORT,DIGITAL_R2_PIN)==DIGITAL_R2_PIN)
                    {r2=1;}else{r2=0;}
                if(DL_GPIO_readPins(DIGITAL_R1_PORT,DIGITAL_R1_PIN)==DIGITAL_R1_PIN)
                    {r1=1;}else{r1=0;}

                if(l1){APWM=A_SPEED;BPWM=B_SPEED+SPEED_AD_MIN;}
                if(l2){APWM=A_SPEED-SPEED_AD_MIN;BPWM=B_SPEED+SPEED_AD_MIN;}
                if(m){APWM=A_SPEED;BPWM=B_SPEED;}
                if(r1){APWM=A_SPEED+SPEED_AD_MIN;BPWM=B_SPEED;}
                if(r2){APWM=A_SPEED+SPEED_AD_MAX;BPWM=B_SPEED-SPEED_AD_MIN;}
                Set_PWM(APWM, BPWM);
                delay_ms(50);

                status = mpu_dmp_get_data(&pitch,&roll,&yaw);
                now_yaw=yaw+90;if(now_yaw>180){now_yaw=now_yaw-360;}
                if(((opposite_yaw-now_yaw<20)&&(opposite_yaw-now_yaw>-20))){
                    flag=0;flag_straight=1;flag_bee=1;flag_turn=1;
                    count++;//Set_PWM(0,0);delay_ms(20);
                }
            }        
        }
        
        //B=>D=>A
        while(count%2==1) 
        {
            st_yaw=opposite_yaw+33;
            
            A_SPEED=610;B_SPEED=600;
            SPEED_AD_MIN=100;SPEED_AD_MAX=500;
 
            //ABCD点（进入循迹）
            gpio_A = DL_GPIO_readPins(GPIOA,DIGITAL_R2_PIN|DIGITAL_R1_PIN);
            gpio_B = DL_GPIO_readPins(GPIOB,DIGITAL_M_PIN|DIGITAL_L1_PIN|DIGITAL_L2_PIN);
            if(gpio_A != 0 || gpio_B != 0){
                //消抖，防止误判
                delay_ms(20);
                gpio_A_later = DL_GPIO_readPins(GPIOA,DIGITAL_R2_PIN|DIGITAL_R1_PIN);
                gpio_B_later = DL_GPIO_readPins(GPIOB,DIGITAL_M_PIN|DIGITAL_L1_PIN|DIGITAL_L2_PIN);
                //任意一个读到黑线且此时是直线状态flag_straight=1，开始循迹flag=1
                if((gpio_A == gpio_A_later)&&(gpio_B == gpio_B_later)&&flag_straight)
                    {flag=1;flag_bee=1;flag_straight=0;}
            }
            //进入与结束循迹，声光提示
            if(flag_bee){
                DL_GPIO_setPins(BEE_PORT,BEE_buzzer_PIN);
                DL_GPIO_setPins(LED1_PORT,LED1_PIN_0_PIN);
                delay_ms(200);
                DL_GPIO_clearPins(BEE_PORT,BEE_buzzer_PIN);
                DL_GPIO_clearPins(LED1_PORT,LED1_PIN_0_PIN);
                flag_bee=0;
            }

            //原地寻找合适角度2
            status = mpu_dmp_get_data(&pitch,&roll,&yaw);
            now_yaw=yaw+90;if(now_yaw>180){now_yaw=now_yaw-360;}
/*            if((!((yaw-st_yaw > -3) && (yaw-st_yaw <3))) && flag_turn){
                while(!((yaw-st_yaw > -12) && (yaw-st_yaw <12))){
                    status = mpu_dmp_get_data(&pitch,&roll,&yaw);
                    Set_PWM(100,400);delay_ms(20);
                }
                //Set_PWM(0,0);
                //delay_ms(50);
                flag_turn=0;
                DL_GPIO_setPins(BEE_PORT,BEE_buzzer_PIN);
                DL_GPIO_clearPins(BEE_PORT,BEE_buzzer_PIN);
            }
*/
            if((!((now_yaw-st_yaw > -3) && (now_yaw-st_yaw <3))) && flag_turn){
                while(!((now_yaw-st_yaw > -20) && (now_yaw-st_yaw <20))){
                    status = mpu_dmp_get_data(&pitch,&roll,&yaw);
                    now_yaw=yaw+90;if(now_yaw>180){now_yaw=now_yaw-360;}
                    Set_PWM(100,400);delay_ms(20);
                }
                //Set_PWM(-600,-600);delay_ms(20);
                Set_PWM(0,0);delay_ms(20);
                flag_turn=0;
                //DL_GPIO_setPins(BEE_PORT,BEE_buzzer_PIN);
                //delay_ms(100);
                //DL_GPIO_clearPins(BEE_PORT,BEE_buzzer_PIN);
            }
            
            //找到角度后直线行驶
            status = mpu_dmp_get_data(&pitch,&roll,&yaw);
            now_yaw=yaw+90;if(now_yaw>180){now_yaw=now_yaw-360;}
            if((now_yaw-st_yaw<5)&&(now_yaw-st_yaw>-5)){APWM=A_SPEED;BPWM=B_SPEED;}
            else if(now_yaw>st_yaw){APWM=A_SPEED+SPEED_AD_MIN;BPWM=B_SPEED;}
            else if(now_yaw<st_yaw){APWM=A_SPEED;BPWM=B_SPEED+SPEED_AD_MIN;} 
            //APWM=A_SPEED;BPWM=B_SPEED;
            Set_PWM(APWM, BPWM);
            delay_ms(20);

            //进入循迹前，适当右转
            if(flag){
                Set_PWM(1000, 100);delay_ms(300);                
            }
        
            while(flag){
                A_SPEED=600;B_SPEED=600;
                SPEED_AD_MIN=200;SPEED_AD_MAX=500;
                if(DL_GPIO_readPins(DIGITAL_L1_PORT,DIGITAL_L1_PIN)==DIGITAL_L1_PIN)
                    {l1=1;}else{l1=0;}
                if(DL_GPIO_readPins(DIGITAL_L2_PORT,DIGITAL_L2_PIN)==DIGITAL_L2_PIN)
                    {l2=1;}else{l2=0;}
                if(DL_GPIO_readPins(DIGITAL_M_PORT,DIGITAL_M_PIN)==DIGITAL_M_PIN)
                    {m=1;}else{m=0;}
                if(DL_GPIO_readPins(DIGITAL_R2_PORT,DIGITAL_R2_PIN)==DIGITAL_R2_PIN)
                    {r2=1;}else{r2=0;}
                if(DL_GPIO_readPins(DIGITAL_R1_PORT,DIGITAL_R1_PIN)==DIGITAL_R1_PIN)
                    {r1=1;}else{r1=0;}

                if(l1){APWM=A_SPEED;BPWM=B_SPEED+SPEED_AD_MIN;}
                if(l2){APWM=A_SPEED-SPEED_AD_MIN;BPWM=B_SPEED+SPEED_AD_MIN;}
                if(m){APWM=A_SPEED;BPWM=B_SPEED;}
                if(r1){APWM=A_SPEED+SPEED_AD_MIN;BPWM=B_SPEED;}
                if(r2){APWM=A_SPEED+SPEED_AD_MAX;BPWM=B_SPEED-SPEED_AD_MIN;}
                Set_PWM(APWM, BPWM);
                delay_ms(50);

                status = mpu_dmp_get_data(&pitch,&roll,&yaw);
                now_yaw=yaw+90;if(now_yaw>180){now_yaw=now_yaw-360;}
                if(((init_yaw-now_yaw<15)&&(init_yaw-now_yaw>-15))){
                    flag=0;flag_straight=1;flag_bee=1;
                    Set_PWM(600,600);delay_ms(20);
                    count++;                       
                    Set_PWM(0,0);
                }
            }
        }
    }

    APWM=0;BPWM=0;
    Set_PWM(APWM,BPWM);
    DL_GPIO_setPins(BEE_PORT,BEE_buzzer_PIN);
    DL_GPIO_setPins(LED1_PORT,LED1_PIN_0_PIN);
    delay_ms(200);
    DL_GPIO_clearPins(BEE_PORT,BEE_buzzer_PIN);
    DL_GPIO_clearPins(LED1_PORT,LED1_PIN_0_PIN);
    flag_bee=0;
    return;

}

void mode4(void){
 //设置初始角度，计算相反角度
    status = mpu_dmp_get_data(&pitch,&roll,&yaw);
    init_yaw=yaw+90;
    if(init_yaw>180){init_yaw=init_yaw-360;}

    if(init_yaw<0){opposite_yaw=init_yaw+180;}
    if(init_yaw>=0){opposite_yaw=init_yaw-180;}
    flag_straight=1;flag_turn=1;
    flag=0;flag_bee=1;
    count=0;

    while(count<8)
    {
        //A=>C=>B
        while(count%2==0) 
        {
            if(count==0){st_yaw=init_yaw-38.66;}
            else{st_yaw=init_yaw-38;}
            
            A_SPEED=600;B_SPEED=600;
            SPEED_AD_MIN=100;SPEED_AD_MAX=500;

            //ABCD点（进入循迹）
            gpio_A = DL_GPIO_readPins(GPIOA,DIGITAL_R2_PIN|DIGITAL_R1_PIN);
            gpio_B = DL_GPIO_readPins(GPIOB,DIGITAL_M_PIN|DIGITAL_L1_PIN|DIGITAL_L2_PIN);
            if(gpio_A != 0 || gpio_B != 0){
                //消抖，防止误判
                delay_ms(20);
                gpio_A_later = DL_GPIO_readPins(GPIOA,DIGITAL_R2_PIN|DIGITAL_R1_PIN);
                gpio_B_later = DL_GPIO_readPins(GPIOB,DIGITAL_M_PIN|DIGITAL_L1_PIN|DIGITAL_L2_PIN);
                //任意一个读到黑线且此时是直线状态flag_straight=1，开始循迹flag=1
                if((gpio_A == gpio_A_later)&&(gpio_B == gpio_B_later)&&flag_straight)
                    {flag=1;flag_bee=1;flag_straight=0;}
            }
            //进入与结束循迹，声光提示
            if(flag_bee){
                    DL_GPIO_setPins(BEE_PORT,BEE_buzzer_PIN);
                    DL_GPIO_setPins(LED1_PORT,LED1_PIN_0_PIN);
                    delay_ms(200);
                    DL_GPIO_clearPins(BEE_PORT,BEE_buzzer_PIN);
                    DL_GPIO_clearPins(LED1_PORT,LED1_PIN_0_PIN);
                    flag_bee=0;
            }

            //原地寻找合适角度1
            status = mpu_dmp_get_data(&pitch,&roll,&yaw);
            now_yaw=yaw+90;if(now_yaw>180){now_yaw=now_yaw-360;}
            if((!((now_yaw-st_yaw > -3) && (now_yaw-st_yaw <3))) && flag_turn){
                while(!((now_yaw-st_yaw > -12) && (now_yaw-st_yaw <12))){
                    status = mpu_dmp_get_data(&pitch,&roll,&yaw);
                    now_yaw=yaw+90;if(now_yaw>180){now_yaw=now_yaw-360;}
                    Set_PWM(400,100);delay_ms(20);
                }
                Set_PWM(-600,-600);delay_ms(20);
                Set_PWM(0,0);
                flag_turn=0;
            }

            //找到角度后直线行驶1
            status = mpu_dmp_get_data(&pitch,&roll,&yaw);
            now_yaw=yaw+90;if(now_yaw>180){now_yaw=now_yaw-360;}
            if((now_yaw-st_yaw<5)&&(now_yaw-st_yaw>-5)){APWM=A_SPEED;BPWM=B_SPEED;}
            else if(now_yaw>st_yaw){APWM=A_SPEED+SPEED_AD_MIN;BPWM=B_SPEED;}
            else if(now_yaw<st_yaw){APWM=A_SPEED;BPWM=B_SPEED+SPEED_AD_MIN;} 
            Set_PWM(APWM, BPWM);
            delay_ms(20);

            //进入循迹前，适当左转
            if(flag){
                Set_PWM(100, 1000);delay_ms(300);                
            }

            //循迹循环
            while(flag){
                A_SPEED=600;B_SPEED=600;
                SPEED_AD_MIN=200;SPEED_AD_MAX=500;
                if(DL_GPIO_readPins(DIGITAL_L1_PORT,DIGITAL_L1_PIN)==DIGITAL_L1_PIN)
                    {l1=1;}else{l1=0;}
                if(DL_GPIO_readPins(DIGITAL_L2_PORT,DIGITAL_L2_PIN)==DIGITAL_L2_PIN)
                    {l2=1;}else{l2=0;}
                if(DL_GPIO_readPins(DIGITAL_M_PORT,DIGITAL_M_PIN)==DIGITAL_M_PIN)
                    {m=1;}else{m=0;}
                if(DL_GPIO_readPins(DIGITAL_R2_PORT,DIGITAL_R2_PIN)==DIGITAL_R2_PIN)
                    {r2=1;}else{r2=0;}
                if(DL_GPIO_readPins(DIGITAL_R1_PORT,DIGITAL_R1_PIN)==DIGITAL_R1_PIN)
                    {r1=1;}else{r1=0;}

                if(l1){APWM=A_SPEED;BPWM=B_SPEED+SPEED_AD_MIN;}
                if(l2){APWM=A_SPEED-SPEED_AD_MIN;BPWM=B_SPEED+SPEED_AD_MIN;}
                if(m){APWM=A_SPEED;BPWM=B_SPEED;}
                if(r1){APWM=A_SPEED+SPEED_AD_MIN;BPWM=B_SPEED;}
                if(r2){APWM=A_SPEED+SPEED_AD_MAX;BPWM=B_SPEED-SPEED_AD_MIN;}
                Set_PWM(APWM, BPWM);
                delay_ms(50);

                status = mpu_dmp_get_data(&pitch,&roll,&yaw);
                now_yaw=yaw+90;if(now_yaw>180){now_yaw=now_yaw-360;}
                if(((opposite_yaw-now_yaw<20)&&(opposite_yaw-now_yaw>-20))){
                    flag=0;flag_straight=1;flag_bee=1;flag_turn=1;
                    count++;//Set_PWM(0,0);delay_ms(20);
                }
            }        
        }
        
        //B=>D=>A
        while(count%2==1) 
        {
            st_yaw=opposite_yaw+33;
            
            A_SPEED=610;B_SPEED=600;
            SPEED_AD_MIN=100;SPEED_AD_MAX=500;
 
            //ABCD点（进入循迹）
            gpio_A = DL_GPIO_readPins(GPIOA,DIGITAL_R2_PIN|DIGITAL_R1_PIN);
            gpio_B = DL_GPIO_readPins(GPIOB,DIGITAL_M_PIN|DIGITAL_L1_PIN|DIGITAL_L2_PIN);
            if(gpio_A != 0 || gpio_B != 0){
                //消抖，防止误判
                delay_ms(20);
                gpio_A_later = DL_GPIO_readPins(GPIOA,DIGITAL_R2_PIN|DIGITAL_R1_PIN);
                gpio_B_later = DL_GPIO_readPins(GPIOB,DIGITAL_M_PIN|DIGITAL_L1_PIN|DIGITAL_L2_PIN);
                //任意一个读到黑线且此时是直线状态flag_straight=1，开始循迹flag=1
                if((gpio_A == gpio_A_later)&&(gpio_B == gpio_B_later)&&flag_straight)
                    {flag=1;flag_bee=1;flag_straight=0;}
            }
            //进入与结束循迹，声光提示
            if(flag_bee){
                DL_GPIO_setPins(BEE_PORT,BEE_buzzer_PIN);
                DL_GPIO_setPins(LED1_PORT,LED1_PIN_0_PIN);
                delay_ms(200);
                DL_GPIO_clearPins(BEE_PORT,BEE_buzzer_PIN);
                DL_GPIO_clearPins(LED1_PORT,LED1_PIN_0_PIN);
                flag_bee=0;
            }

            //原地寻找合适角度2
            status = mpu_dmp_get_data(&pitch,&roll,&yaw);
            now_yaw=yaw+90;if(now_yaw>180){now_yaw=now_yaw-360;}

            if((!((now_yaw-st_yaw > -3) && (now_yaw-st_yaw <3))) && flag_turn){
                while(!((now_yaw-st_yaw > -20) && (now_yaw-st_yaw <20))){
                    status = mpu_dmp_get_data(&pitch,&roll,&yaw);
                    now_yaw=yaw+90;if(now_yaw>180){now_yaw=now_yaw-360;}
                    Set_PWM(100,400);delay_ms(20);
                }
                Set_PWM(-600,-600);delay_ms(20);
                Set_PWM(0,0);
                flag_turn=0;
                
            }
            
            //找到角度后直线行驶
            status = mpu_dmp_get_data(&pitch,&roll,&yaw);
            now_yaw=yaw+90;if(now_yaw>180){now_yaw=now_yaw-360;}
            if((now_yaw-st_yaw<5)&&(now_yaw-st_yaw>-5)){APWM=A_SPEED;BPWM=B_SPEED;}
            else if(now_yaw>st_yaw){APWM=A_SPEED+SPEED_AD_MIN;BPWM=B_SPEED;}
            else if(now_yaw<st_yaw){APWM=A_SPEED;BPWM=B_SPEED+SPEED_AD_MIN;} 
            //APWM=A_SPEED;BPWM=B_SPEED;
            Set_PWM(APWM, BPWM);
            delay_ms(20);

            //进入循迹前，适当右转
            if(flag){
                Set_PWM(1000, 100);delay_ms(300);                
            }
        
            while(flag){
                A_SPEED=600;B_SPEED=600;
                SPEED_AD_MIN=200;SPEED_AD_MAX=500;
                if(DL_GPIO_readPins(DIGITAL_L1_PORT,DIGITAL_L1_PIN)==DIGITAL_L1_PIN)
                    {l1=1;}else{l1=0;}
                if(DL_GPIO_readPins(DIGITAL_L2_PORT,DIGITAL_L2_PIN)==DIGITAL_L2_PIN)
                    {l2=1;}else{l2=0;}
                if(DL_GPIO_readPins(DIGITAL_M_PORT,DIGITAL_M_PIN)==DIGITAL_M_PIN)
                    {m=1;}else{m=0;}
                if(DL_GPIO_readPins(DIGITAL_R2_PORT,DIGITAL_R2_PIN)==DIGITAL_R2_PIN)
                    {r2=1;}else{r2=0;}
                if(DL_GPIO_readPins(DIGITAL_R1_PORT,DIGITAL_R1_PIN)==DIGITAL_R1_PIN)
                    {r1=1;}else{r1=0;}

                if(l1){APWM=A_SPEED;BPWM=B_SPEED+SPEED_AD_MIN;}
                if(l2){APWM=A_SPEED-SPEED_AD_MIN;BPWM=B_SPEED+SPEED_AD_MIN;}
                if(m){APWM=A_SPEED;BPWM=B_SPEED;}
                if(r1){APWM=A_SPEED+SPEED_AD_MIN;BPWM=B_SPEED;}
                if(r2){APWM=A_SPEED+SPEED_AD_MAX;BPWM=B_SPEED-SPEED_AD_MIN;}
                Set_PWM(APWM, BPWM);
                delay_ms(50);

                status = mpu_dmp_get_data(&pitch,&roll,&yaw);
                now_yaw=yaw+90;if(now_yaw>180){now_yaw=now_yaw-360;}
                if(((init_yaw-now_yaw<15)&&(init_yaw-now_yaw>-15))){
                    flag=0;flag_straight=1;flag_bee=1;flag_turn=1;
                    Set_PWM(600,600);delay_ms(20);
                    count++;                       
                    Set_PWM(0,0);
                }
            }
        }
    }

    APWM=0;BPWM=0;
    Set_PWM(APWM,BPWM);
    DL_GPIO_setPins(BEE_PORT,BEE_buzzer_PIN);
    DL_GPIO_setPins(LED1_PORT,LED1_PIN_0_PIN);
    delay_ms(200);
    DL_GPIO_clearPins(BEE_PORT,BEE_buzzer_PIN);
    DL_GPIO_clearPins(LED1_PORT,LED1_PIN_0_PIN);
    flag_bee=0;
    return;
}