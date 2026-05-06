//car
#include "stm32f10x.h"                  // Device header
#include "string.h"

char msg[] = " ";
static uint8_t msg_i=0;
static __IO uint32_t msTicks;
void DelayMs(uint32_t ms);
unsigned char character, state=0;
unsigned char led8bit=1;
static int PWMmode=0;
void PWMODE(void);

void USART2_init(void)
{
	//USART2 TX RX
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOA, &GPIO_InitStructure); 
	
	//USART2 ST-LINK USB
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2,ENABLE);
	
	USART_InitTypeDef USART_InitStructure;
	//USART_ClockInitTypeDef USART_ClockInitStructure; 
	
	USART_InitStructure.USART_BaudRate = 115200;
  USART_InitStructure.USART_WordLength = USART_WordLength_8b;
 	USART_InitStructure.USART_StopBits = USART_StopBits_1;
  USART_InitStructure.USART_Parity = USART_Parity_No;
  USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
  USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	
	USART_Init(USART2, &USART_InitStructure);
	USART_Cmd(USART2, ENABLE);
		
	NVIC_InitTypeDef NVIC_InitStructure;
	// Enable the USART2 TX Interrupt 
	USART_ITConfig(USART2, USART_IT_TC, ENABLE );
	NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	// Enable the USART2 RX Interrupt
	USART_ITConfig(USART2, USART_IT_RXNE, ENABLE );
	NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
}

void USART1_init(void)
{
	//USART1 TX RX
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOA, &GPIO_InitStructure); 
	
	//USART1 ST-LINK USB
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
	
	//USART_ClockInitTypeDef USART_ClockInitStructure; 
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate = 9600;
  USART_InitStructure.USART_WordLength = USART_WordLength_8b;
 	USART_InitStructure.USART_StopBits = USART_StopBits_1;
  USART_InitStructure.USART_Parity = USART_Parity_No;
  USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
  USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	
	USART_Init(USART1, &USART_InitStructure);
	USART_Cmd(USART1, ENABLE);
}

void USART3_init(void)
{
	//USART3 TX_B10 RX_B11
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB|RCC_APB2Periph_AFIO, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOB, &GPIO_InitStructure); 
	
	//USART2 ST-LINK USB
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);
	
	USART_InitTypeDef USART_InitStructure;
	//USART_ClockInitTypeDef USART_ClockInitStructure; 
	
	USART_InitStructure.USART_BaudRate = 9600;
  USART_InitStructure.USART_WordLength = USART_WordLength_8b;
 	USART_InitStructure.USART_StopBits = USART_StopBits_1;
  USART_InitStructure.USART_Parity = USART_Parity_No;
  USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
  USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	
	USART_Init(USART3, &USART_InitStructure);
	USART_Cmd(USART3, ENABLE);
	
	// Enable the USART3 TX Interrupt 
	USART_ITConfig(USART3, USART_IT_TC, ENABLE );
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	// Enable the USART3 RX Interrupt
	USART_ITConfig(USART3, USART_IT_RXNE, ENABLE );
	NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
}


int main(void) {
	
	// Update SystemCoreClock value
	SystemCoreClockUpdate();
	
	// Configure the SysTick timer to overflow every 1 ms
	SysTick_Config(SystemCoreClock / 1000);
	
	USART2_init();
	USART3_init();

	// Setup PA5 and PA4
	// PA5 = SPI2_SCK
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5|GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	RCC_APB2PeriphClockCmd(RCC_APB2ENR_SPI1EN, ENABLE);
	
	// SPI initialization
  SPI_InitTypeDef   SPI_InitStructure;
	SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
  SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
  SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;
  SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;
  SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;
  SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;
  // 36 MHz / 256 = 140.625 kHz
  SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_256;
  SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;
  SPI_Init(SPI1, &SPI_InitStructure);
	
	// Enable the receive interrupt
	SPI_I2S_ITConfig(SPI1, SPI_I2S_IT_RXNE, ENABLE);
  // Enable SPI1
  SPI_Cmd(SPI1, ENABLE);
	
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOB, ENABLE);
	//GPIO set up for PA8(green) PA9(blue) PA10(red) 
	//GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_8|GPIO_Pin_9;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
  GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	//GPIO set up for PB13 
	GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_13|GPIO_Pin_14;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
  GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	//PB6 LED
	GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_6;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOB, &GPIO_InitStructure);	
	
	//Timer 1 set up 
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1,ENABLE);

  TIM_TimeBaseInitTypeDef timerInitStructure; 
  timerInitStructure.TIM_Prescaler = 720-1;//1/(72Mhz/720)=0.01ms=0.00001s
  timerInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
  timerInitStructure.TIM_Period = 200-1;//0.00001s*200=0.002s=1/500Hz
  timerInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
  timerInitStructure.TIM_RepetitionCounter = 0;
  TIM_TimeBaseInit(TIM1, &timerInitStructure);
  TIM_Cmd(TIM1, ENABLE);
	
	TIM_OC1PreloadConfig(TIM1,TIM_OCPreload_Enable);
	TIM_OC2PreloadConfig(TIM1,TIM_OCPreload_Enable);
	
  TIM_CtrlPWMOutputs(TIM1,ENABLE);
	//http://news.eeworld.com.cn/mcu/ic471919.html
	
	while(1) 
	{
		SPI_I2S_SendData(SPI1,led8bit);
		led8bit=(led8bit<<1);
		if(led8bit==0)
		{
			led8bit=1;
		}
		
		
		GPIO_WriteBit(GPIOA, GPIO_Pin_4, Bit_SET);
		DelayMs(8);
		GPIO_WriteBit(GPIOA, GPIO_Pin_4, Bit_RESET);
		DelayMs(8);
		if(PWMmode==2)//_____________________________________________________________forward
		{
			//Enable Tim1 CH1 PWM PA8 PA13
			TIM_OCInitTypeDef CH1;
			CH1.TIM_OCMode = TIM_OCMode_PWM1;
			CH1.TIM_Pulse =188;//
			CH1.TIM_OutputState = TIM_OutputState_Enable;
			CH1.TIM_OCPolarity = TIM_OCPolarity_High;
			//CH1.TIM_OCIdleState=TIM_OCIdleState_Reset;
			CH1.TIM_OutputNState = TIM_OutputNState_Disable;//N
			CH1.TIM_OCNPolarity = TIM_OCNPolarity_Low;//N
			//CH1.TIM_OCNIdleState=TIM_OCNIdleState_Reset;//N
			TIM_OC1Init(TIM1, &CH1);//PA8 
			
			TIM_OCInitTypeDef CH2;
			CH2.TIM_OCMode = TIM_OCMode_PWM1;
			CH2.TIM_Pulse =188;//
			CH2.TIM_OutputState = TIM_OutputState_Disable;
			CH2.TIM_OCPolarity = TIM_OCPolarity_Low;
			//CH2.TIM_OCIdleState=TIM_OCIdleState_Reset;
			CH2.TIM_OutputNState = TIM_OutputNState_Enable;//N
			CH2.TIM_OCNPolarity = TIM_OCNPolarity_High;//N
			//CH2.TIM_OCNIdleState=TIM_OCNIdleState_Reset;//N
			TIM_OC2Init(TIM1, &CH2);//PA9
			
			
			DelayMs(200);
			
			//Enable Tim1 CH1 PWM PA8 PA13
			CH1.TIM_OCMode = TIM_OCMode_PWM1;
			CH1.TIM_Pulse =0;//
			CH1.TIM_OutputState = TIM_OutputState_Enable;
			CH1.TIM_OCPolarity = TIM_OCPolarity_High;
			//CH1.TIM_OCIdleState=TIM_OCIdleState_Reset;
			CH1.TIM_OutputNState = TIM_OutputNState_Disable;//N
			CH1.TIM_OCNPolarity = TIM_OCNPolarity_Low;//N
			//CH1.TIM_OCNIdleState=TIM_OCNIdleState_Reset;//N
			TIM_OC1Init(TIM1, &CH1);//PA8 
			
			CH2.TIM_OCMode = TIM_OCMode_PWM1;
			CH2.TIM_Pulse =0;//
			CH2.TIM_OutputState = TIM_OutputState_Disable;
			CH2.TIM_OCPolarity = TIM_OCPolarity_Low;
			//CH2.TIM_OCIdleState=TIM_OCIdleState_Reset;
			CH2.TIM_OutputNState = TIM_OutputNState_Enable;//N
			CH2.TIM_OCNPolarity = TIM_OCNPolarity_High;//N
			//CH2.TIM_OCNIdleState=TIM_OCNIdleState_Reset;//N
			TIM_OC2Init(TIM1, &CH2);//PA9
		
			
			PWMmode=-1;
		}
		if(PWMmode==3)//_____________________________________________________________backward
		{
			//Enable Tim1 CH1 PWM PA8 PA13
			TIM_OCInitTypeDef DCH1;
			DCH1.TIM_OCMode = TIM_OCMode_PWM1;
			DCH1.TIM_Pulse =188;//
			DCH1.TIM_OutputState = TIM_OutputState_Disable;
			DCH1.TIM_OCPolarity = TIM_OCPolarity_Low;
			//DCH2.TIM_OCIdleState=TIM_OCIdleState_Reset;
			DCH1.TIM_OutputNState = TIM_OutputNState_Enable;//N
			DCH1.TIM_OCNPolarity = TIM_OCNPolarity_High;//N
			//DCH2.TIM_OCNIdleState=TIM_OCNIdleState_Reset;//N
			TIM_OC1Init(TIM1, &DCH1);//PB13 CH1N
			
			TIM_OCInitTypeDef DCH2;
			DCH2.TIM_OCMode = TIM_OCMode_PWM1;
			DCH2.TIM_Pulse =188;//
			DCH2.TIM_OutputState = TIM_OutputState_Enable;
			DCH2.TIM_OCPolarity = TIM_OCPolarity_High;
			//DCH2.TIM_OCIdleState=TIM_OCIdleState_Reset;
			DCH2.TIM_OutputNState = TIM_OutputNState_Disable;//N
			DCH2.TIM_OCNPolarity = TIM_OCNPolarity_Low;//N
			//DCH2.TIM_OCNIdleState=TIM_OCNIdleState_Reset;//N
			TIM_OC2Init(TIM1, &DCH2);//PA9 CH2
		
			DelayMs(200);
			
			//Enable Tim1 CH1 PWM PA8 PA13
			DCH1.TIM_OCMode = TIM_OCMode_PWM1;
			DCH1.TIM_Pulse =0;//
			DCH1.TIM_OutputState = TIM_OutputState_Enable;
			DCH1.TIM_OCPolarity = TIM_OCPolarity_High;
			//DCH1.TIM_OCIdleState=TIM_OCIdleState_Reset;
			DCH1.TIM_OutputNState = TIM_OutputNState_Disable;//N
			DCH1.TIM_OCNPolarity = TIM_OCNPolarity_Low;//N
			//DCH1.TIM_OCNIdleState=TIM_OCNIdleState_Reset;//N
			TIM_OC1Init(TIM1, &DCH1);//PA8 
			
			DCH2.TIM_OCMode = TIM_OCMode_PWM1;
			DCH2.TIM_Pulse =0;//
			DCH2.TIM_OutputState = TIM_OutputState_Disable;
			DCH2.TIM_OCPolarity = TIM_OCPolarity_Low;
			//DCH2.TIM_OCIdleState=TIM_OCIdleState_Reset;
			DCH2.TIM_OutputNState = TIM_OutputNState_Enable;//N
			DCH2.TIM_OCNPolarity = TIM_OCNPolarity_High;//N
			//DCH2.TIM_OCNIdleState=TIM_OCNIdleState_Reset;//N
			TIM_OC2Init(TIM1, &DCH2);//PA9
		
		
			PWMmode=-1;
		}
		if(PWMmode==4)//_____________________________________________________________LEFT
		{
			//Enable Tim1 CH1 PWM PA8 PA13
			TIM_OCInitTypeDef CH1;
			CH1.TIM_OCMode = TIM_OCMode_PWM1;
			CH1.TIM_Pulse =188;//
			CH1.TIM_OutputState = TIM_OutputState_Disable;
			CH1.TIM_OCPolarity = TIM_OCPolarity_Low;
			//CH1.TIM_OCIdleState=TIM_OCIdleState_Reset;
			CH1.TIM_OutputNState = TIM_OutputNState_Enable;//N
			CH1.TIM_OCNPolarity = TIM_OCNPolarity_High;//N
			//CH1.TIM_OCNIdleState=TIM_OCNIdleState_Reset;//N
			TIM_OC1Init(TIM1, &CH1);//PA8 
			
			TIM_OCInitTypeDef CH2;
			CH2.TIM_OCMode = TIM_OCMode_PWM1;
			CH2.TIM_Pulse =188;//
			CH2.TIM_OutputState = TIM_OutputState_Disable;
			CH2.TIM_OCPolarity = TIM_OCPolarity_Low;
			//CH2.TIM_OCIdleState=TIM_OCIdleState_Reset;
			CH2.TIM_OutputNState = TIM_OutputNState_Enable;//N
			CH2.TIM_OCNPolarity = TIM_OCNPolarity_High;//N
			//CH2.TIM_OCNIdleState=TIM_OCNIdleState_Reset;//N
			TIM_OC2Init(TIM1, &CH2);//PA9
		
			
		
			DelayMs(200);
			
			//Enable Tim1 CH1 PWM PA8 PA13
			CH1.TIM_OCMode = TIM_OCMode_PWM1;
			CH1.TIM_Pulse =0;//
			CH1.TIM_OutputState = TIM_OutputState_Enable;
			CH1.TIM_OCPolarity = TIM_OCPolarity_High;
			//CH1.TIM_OCIdleState=TIM_OCIdleState_Reset;
			CH1.TIM_OutputNState = TIM_OutputNState_Disable;//N
			CH1.TIM_OCNPolarity = TIM_OCNPolarity_Low;//N
			//CH1.TIM_OCNIdleState=TIM_OCNIdleState_Reset;//N
			TIM_OC1Init(TIM1, &CH1);//PA8 
			
			CH2.TIM_OCMode = TIM_OCMode_PWM1;
			CH2.TIM_Pulse =0;//
			CH2.TIM_OutputState = TIM_OutputState_Disable;
			CH2.TIM_OCPolarity = TIM_OCPolarity_Low;
			//CH2.TIM_OCIdleState=TIM_OCIdleState_Reset;
			CH2.TIM_OutputNState = TIM_OutputNState_Enable;//N
			CH2.TIM_OCNPolarity = TIM_OCNPolarity_High;//N
			//CH2.TIM_OCNIdleState=TIM_OCNIdleState_Reset;//N
			TIM_OC2Init(TIM1, &CH2);//PA9
		
			PWMmode=-1;
		}
		if(PWMmode==5)//_____________________________________________________________RIGHT
		{
			//Enable Tim1 CH1 PWM PA8 PA13
			TIM_OCInitTypeDef CH1;
			CH1.TIM_OCMode = TIM_OCMode_PWM1;
			CH1.TIM_Pulse =188;//
			CH1.TIM_OutputState = TIM_OutputState_Enable;
			CH1.TIM_OCPolarity = TIM_OCPolarity_High;
			//CH1.TIM_OCIdleState=TIM_OCIdleState_Reset;
			CH1.TIM_OutputNState = TIM_OutputNState_Disable;//N
			CH1.TIM_OCNPolarity = TIM_OCNPolarity_Low;//N
			//CH1.TIM_OCNIdleState=TIM_OCNIdleState_Reset;//N
			TIM_OC1Init(TIM1, &CH1);//PA8 
			
			TIM_OCInitTypeDef CH2;
			CH2.TIM_OCMode = TIM_OCMode_PWM1;
			CH2.TIM_Pulse =188;//
			CH2.TIM_OutputState = TIM_OutputState_Enable;
			CH2.TIM_OCPolarity = TIM_OCPolarity_High;
			//CH2.TIM_OCIdleState=TIM_OCIdleState_Reset;
			CH2.TIM_OutputNState = TIM_OutputNState_Disable;//N
			CH2.TIM_OCNPolarity = TIM_OCNPolarity_Low;//N
			//CH2.TIM_OCNIdleState=TIM_OCNIdleState_Reset;//N
			TIM_OC2Init(TIM1, &CH2);//PA9
		
			DelayMs(200);
			
			//Enable Tim1 CH1 PWM PA8 PA13
			CH1.TIM_OCMode = TIM_OCMode_PWM1;
			CH1.TIM_Pulse =0;//
			CH1.TIM_OutputState = TIM_OutputState_Enable;
			CH1.TIM_OCPolarity = TIM_OCPolarity_High;
			//CH1.TIM_OCIdleState=TIM_OCIdleState_Reset;
			CH1.TIM_OutputNState = TIM_OutputNState_Disable;//N
			CH1.TIM_OCNPolarity = TIM_OCNPolarity_Low;//N
			//CH1.TIM_OCNIdleState=TIM_OCNIdleState_Reset;//N
			TIM_OC1Init(TIM1, &CH1);//PA8 
			
			CH2.TIM_OCMode = TIM_OCMode_PWM1;
			CH2.TIM_Pulse =0;//
			CH2.TIM_OutputState = TIM_OutputState_Disable;
			CH2.TIM_OCPolarity = TIM_OCPolarity_Low;
			//CH2.TIM_OCIdleState=TIM_OCIdleState_Reset;
			CH2.TIM_OutputNState = TIM_OutputNState_Enable;//N
			CH2.TIM_OCNPolarity = TIM_OCNPolarity_High;//N
			//CH2.TIM_OCNIdleState=TIM_OCNIdleState_Reset;//N
			TIM_OC2Init(TIM1, &CH2);//PA9
		
			PWMmode=-1;
		}
		
	}
}

void USART3_IRQHandler() {
	if(USART_GetITStatus(USART3, USART_IT_TC) != RESET) {

		USART_ClearITPendingBit(USART3, USART_IT_TC);
	}
	if(USART_GetITStatus(USART3, USART_IT_RXNE) != RESET) 
	{
	}
}

void USART2_IRQHandler() {
	if(USART_GetITStatus(USART2, USART_IT_TC) != RESET) {
		
		
		USART_ClearITPendingBit(USART2, USART_IT_TC);
	}
	if(USART_GetITStatus(USART2, USART_IT_RXNE) != RESET) 
	{
		character = (unsigned char) USART_ReceiveData(USART2); 
		USART_SendData(USART3, character);
		if(character=='o')
		{
			if(state==0)
			{
				
				GPIO_WriteBit(GPIOB, GPIO_Pin_6, Bit_SET);
				state=1;
			}
			else
			{
				GPIO_WriteBit(GPIOB, GPIO_Pin_6, Bit_RESET);
				state=0;
			}
		}
		if(character=='u')
		{
			PWMmode=2;
		}
		if(character=='d')
		{
			PWMmode=3;
		}	
		if(character=='l')
		{
			PWMmode=4;
		}	
		if(character=='r')
		{
			PWMmode=5;
		}
	
	}
	}


void SPI1_IRQHandler() 
{
//  if (SPI_I2S_GetITStatus(SPI1, SPI_I2S_IT_TXE) == SET) 
//	{
//  
//    SPI_I2S_SendData(SPI1,'5');
//  }
//  if(SPI_I2S_GetITStatus(SPI1, SPI_I2S_IT_RXNE) == SET) 
//	{
//
//  }
}
void DelayMs(uint32_t ms)
{
	// Reload ms value
	msTicks = ms;
	// Wait until msTick reach zero
	while (msTicks);
}

// SysTick_Handler function will be called every 1 ms
void SysTick_Handler()
{
	if (msTicks != 0)
	{
		msTicks--;
	}
}