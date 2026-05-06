#include "stm32f10x.h"		// Device header

//Car_function						**				Function			**	Pin name
//L_IN1 (montor PWM)(backward)			TIM3_CH1_PWM			PA6
//L_IN2 (montor PWM)(forward)				TIM3_CH2_PWM			PA7
//R_IN1 (montor PWM)(forward)				TIM3_CH3_PWM			PB0
//R_IN2 (montor PWM)(backward)			TIM3_CH4_PWM			PB1

//L_CNT (Wheel counter)							TIM4_CH2					PB7
//R_CNT (Wheel counter)							TIM2_CH2					PA1

//A_S1(IR on/off; load/shift)				SPI2_MOSI					PB15
//A_DATA(MSB)												SPI2_MISO					PB14
//A_CLK															SPI2_SCK					PB13

//TIM3_CH1_PWM
#define TIM3_CH1_PWM_RCC_GPIO		RCC_APB2Periph_GPIOA
#define TIM3_CH1_PWM_GPIO				GPIOA
#define TIM3_CH1_PWM_Pin				GPIO_Pin_6

//TIM3_CH2_PWM
#define TIM3_CH2_PWM_RCC_GPIO		RCC_APB2Periph_GPIOA
#define TIM3_CH2_PWM_GPIO				GPIOA
#define TIM3_CH2_PWM_Pin				GPIO_Pin_7

//TIM3_CH3_PWM
#define TIM3_CH3_PWM_RCC_GPIO		RCC_APB2Periph_GPIOB
#define TIM3_CH3_PWM_GPIO				GPIOB
#define TIM3_CH3_PWM_Pin				GPIO_Pin_0

//TIM3_CH4_PWM
#define TIM3_CH4_PWM_RCC_GPIO		RCC_APB2Periph_GPIOB
#define TIM3_CH4_PWM_GPIO				GPIOB
#define TIM3_CH4_PWM_Pin				GPIO_Pin_1

//TIM4_CH2
#define TIM4_CH2_RCC_GPIO				RCC_APB2Periph_GPIOB
#define TIM4_CH2_GPIO						GPIOB
#define TIM4_CH2_Pin						GPIO_Pin_7

//TIM2_CH2
#define TIM2_CH2_RCC_GPIO				RCC_APB2Periph_GPIOA
#define TIM2_CH2_GPIO						GPIOA
#define TIM2_CH2_Pin						GPIO_Pin_1

//SPI2_MOSI
#define SPI2_MOSI_RCC_GPIO			RCC_APB2Periph_GPIOB
#define SPI2_MOSI_GPIO					GPIOB
#define SPI2_MOSI_Pin						GPIO_Pin_15

//SPI2_MISO
#define SPI2_MISO_RCC_GPIO			RCC_APB2Periph_GPIOB
#define SPI2_MISO_GPIO					GPIOB
#define SPI2_MISO_Pin						GPIO_Pin_14

//SPI2_SCK
#define SPI2_SCK_RCC_GPIO				RCC_APB2Periph_GPIOB
#define SPI2_SCK_GPIO						GPIOB
#define SPI2_SCK_Pin						GPIO_Pin_13

//Function
void TIM3_PWM_init(void);
void TIM4_init(void);
void TIM2_init(void);
void Systick_init(void);
void SPI2_init(void);
void SPI2_EnableSlave(void);
void SPI2_DisableSlave(void);
//for debug-------------------------------------------------------
void USART2_init(void);
void USARTSend(char *toSend, unsigned long size);
uint8_t  USARTGet(void);
