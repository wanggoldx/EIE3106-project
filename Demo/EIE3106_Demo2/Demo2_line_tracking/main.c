/*
Tasks to achieve in this program:
1. Get the readings from the phototransistors and send them to 8 red LEDs.
2. The phototransistor readings are sent to USART2.
3. The PWMs for line tracking are ready.

uVision 5.36 software pack Keil.STM32F1xx_DFP.2.4.0
*/

#include "stm32f10x.h"
static unsigned char reday_to_receive=0;
static unsigned char c;
static unsigned char reading;
static unsigned char state = 1;
static unsigned char incurve = 0;
static unsigned char searchleft = 0;
unsigned char count2=0;
volatile int sensor_value[8];
int light=0;
int countBlackDelay=20000;
int countblack=0;

static __IO uint32_t msTicks;
void DelayMs(uint32_t ms);

void readFloor(void);
void LED8(unsigned char ch);
void getreading();

int main(void)
{
	// Update SystemCoreClock value
	SystemCoreClockUpdate();
	// Configure the SysTick timer to overflow every 1 ms
	SysTick_Config(SystemCoreClock / 1000);

	
  // Enable USART2 and GPIOB clocks
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
  // Configure PA2 and PA3 as USART2 pins
  GPIO_InitTypeDef GPIO_USART2;
  GPIO_USART2.GPIO_Pin = GPIO_Pin_2;
  GPIO_USART2.GPIO_Mode = GPIO_Mode_AF_PP;
  GPIO_USART2.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GPIOA, &GPIO_USART2);

  GPIO_USART2.GPIO_Pin = GPIO_Pin_3;
  GPIO_USART2.GPIO_Mode = GPIO_Mode_IN_FLOATING;
  GPIO_Init(GPIOA, &GPIO_USART2);
	
  USART_InitTypeDef USART_Init2;
  USART_Init2.USART_BaudRate = 115200;
  USART_Init2.USART_WordLength = USART_WordLength_8b;
  USART_Init2.USART_StopBits = USART_StopBits_1;
  USART_Init2.USART_Parity = USART_Parity_No;
  USART_Init2.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
  USART_Init2.USART_Mode = USART_Mode_Tx;
  USART_Init(USART2, &USART_Init2);

  // Enable USART2
  USART_Cmd(USART2, ENABLE);
	
  //pwm
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOB, ENABLE);
  GPIO_InitTypeDef GPIO_InitStructure;
  GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_8|GPIO_Pin_9;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
  GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
  GPIO_Init(GPIOA, &GPIO_InitStructure);
  GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_13|GPIO_Pin_14;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
  GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
  GPIO_Init(GPIOB, &GPIO_InitStructure);
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1,ENABLE);
  TIM_TimeBaseInitTypeDef timerInitStructure; 
  timerInitStructure.TIM_Prescaler = 72-1;//1/(72Mhz/720)=0.01ms=0.00001s
  timerInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
  timerInitStructure.TIM_Period = 10000-1;//0.00001s*200=0.002s=1/500Hz
  timerInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
  timerInitStructure.TIM_RepetitionCounter = 0;
  TIM_TimeBaseInit(TIM1, &timerInitStructure);
  TIM_Cmd(TIM1, ENABLE);
	TIM_OCInitTypeDef CH1;
	CH1.TIM_OCMode = TIM_OCMode_PWM1;
	CH1.TIM_Pulse =1-1;// left wheel
	CH1.TIM_OutputState = TIM_OutputState_Enable;	//moveforward
	CH1.TIM_OCPolarity = TIM_OCPolarity_High;
	//CH1.TIM_OCIdleState=TIM_OCIdleState_Reset;
	CH1.TIM_OutputNState = TIM_OutputNState_Disable;//Nstate is for backward
	CH1.TIM_OCNPolarity = TIM_OCNPolarity_Low;//N
	//CH1.TIM_OCNIdleState=TIM_OCNIdleState_Reset;//N
	TIM_OC1Init(TIM1, &CH1);//PA8 
	
	TIM_OCInitTypeDef CH2;
	CH2.TIM_OCMode = TIM_OCMode_PWM1;
	CH2.TIM_Pulse =1-1;// right wheel
	CH2.TIM_OutputState = TIM_OutputState_Disable;
	CH2.TIM_OCPolarity = TIM_OCPolarity_Low;
	//CH2.TIM_OCIdleState=TIM_OCIdleState_Reset;
	CH2.TIM_OutputNState = TIM_OutputNState_Enable;//N
	CH2.TIM_OCNPolarity = TIM_OCNPolarity_High;//N
	//CH2.TIM_OCNIdleState=TIM_OCNIdleState_Reset;//N
	TIM_OC2Init(TIM1, &CH2);//PA9

  TIM_OC1PreloadConfig(TIM1,TIM_OCPreload_Enable);
  TIM_OC2PreloadConfig(TIM1,TIM_OCPreload_Enable);
  TIM_CtrlPWMOutputs(TIM1,ENABLE);
	
  while(1)
  {
	if(reday_to_receive == 0) readFloor();
	if(reday_to_receive == 0) LED8(reading);
	//modify below
	if (light==8)//sense all black
	{
		if(countBlackDelay>2400)
		{
			countblack = countblack+1;
			countBlackDelay = 0;
		}
		if(countblack==1)// leftward
		{
			TIM_SetCompare1(TIM1,1500);
			TIM_SetCompare2(TIM1,3500);	
			DelayMs(300);
		}
		if(countblack==3)
		{
			TIM_SetCompare1(TIM1,500);
			TIM_SetCompare2(TIM1,3300);	
			DelayMs(100);
		}
		if(countblack==5)
		{
			TIM_SetCompare1(TIM1,4000);
			TIM_SetCompare2(TIM1,3000);	
			DelayMs(220);
			searchleft=1;
			incurve=1;
			state=1;
		}
		else if (countblack==6)
		{
			incurve=0;
			TIM_SetCompare1(TIM1,600);
			TIM_SetCompare2(TIM1,5500);	
			DelayMs(100);
		}
		else if(countblack==8)
		{
			TIM_SetCompare1(TIM1,3800);
			TIM_SetCompare2(TIM1,2);		
			DelayMs(100);
		}
		else if(countblack==10)
		{
			countblack++;
			CH2.TIM_OutputState = TIM_OutputState_Enable;	//moveforward
			CH2.TIM_OutputNState = TIM_OutputNState_Disable;	//moveforward
			CH1.TIM_Pulse =6000-1;// left wheel
			TIM_OC1Init(TIM1, &CH1);//PA8 
			CH2.TIM_Pulse =3000-1;// right wheel
			TIM_OC2Init(TIM1, &CH2);//PA9		
			DelayMs(350);
			CH2.TIM_OutputNState = TIM_OutputNState_Enable;	//moveforward
			CH2.TIM_OutputState = TIM_OutputState_Disable;	//moveforward
			CH1.TIM_Pulse =3000-1;// left wheel
			TIM_OC1Init(TIM1, &CH1);//PA8 
			CH2.TIM_Pulse =2-1;// right wheel
			TIM_OC2Init(TIM1, &CH2);//PA9		
			readFloor();	
			DelayMs(50);
			
			while(!((c&(1<<1))&&(c&(1<<4))))
			{					
				//getNewC
				readFloor();					
				DelayMs(10);//can not too fast, maybe need to clear some flag
				CH1.TIM_Pulse =3000-1;// left wheel
				TIM_OC1Init(TIM1, &CH1);//PA8 
				CH2.TIM_Pulse =1-1;// right wheel
			}
			incurve=1;
			}
			else if(countblack==12)
			{
				incurve=0;
				TIM_SetCompare1(TIM1,3000);
				TIM_SetCompare2(TIM1,1000);	
			}
			else
			{
				TIM_SetCompare1(TIM1,1700);
				TIM_SetCompare2(TIM1,1700);
				DelayMs(100);
				TIM_SetCompare1(TIM1,1500);
				TIM_SetCompare2(TIM1,1500);
				DelayMs(40);
			}
				c=0xff;
		}

	
	
	if (countblack<17)
	{
		if (state==1)
		{
			if (incurve==0)
			{
				TIM_SetCompare1(TIM1,2500);
				TIM_SetCompare2(TIM1,2500);
			}
			else
			{
				TIM_SetCompare1(TIM1,2000);
				TIM_SetCompare2(TIM1,2000);
			}
			if(searchleft==1)
			{
					while(!c&(1<<5))
					{
						readFloor();	//getNewC
						DelayMs(10);//can not too fast, maybe need to clear some flag
						TIM_SetCompare1(TIM1,0);
						TIM_SetCompare2(TIM1,5000);
					}
					searchleft=0;
					state=5;
			}
			else
			{
				//check sensor
				if (!(c&(1<<2)))// rightward, sensor in the right, sensor 2 is black
				{
					state=2;
				}
				if (!(c&(1<<5)))// leftward, sensor in the left, sensor 5 is black
				{
					state=3;
				}
			}		
		}
		//if ((sensor_value[3]==1&&(light!=8)) || (sensor_value[4]==1&&(light!=8)))// rightward
		if (state==2)// go rightward, sensor in the right, sensor_value[1]==1
		{
			if (incurve==1)
			{
				TIM_SetCompare1(TIM1,0);
				TIM_SetCompare2(TIM1,3400);
			}
			else
			{
				TIM_SetCompare1(TIM1,0);
				TIM_SetCompare2(TIM1,2800);
			}
			DelayMs(10);
			if (!c&(1<<1))// rightward, sensor in the left
			{
				state=4;
			}
			if(count2>60)
			{
					state=5;
					count2=0;
			}
			if (c&(1<<2)&&(c!=0xFF))
			{		
				state=1;
				count2=0;
				}else{
					count2++;
				}

		}
		if (state==4)// go rightward, sensor in the right, sensor_value[3]==1
		{
			TIM_SetCompare1(TIM1,1000);
			TIM_SetCompare2(TIM1,5000);
			if (c&(1<<2))
			{
				state=1;
			}
		}
		
		
		if (state==3)// go leftward, sensor in the left, sensor_value[5]==1
		{
			if(incurve==1)
			{
				TIM_SetCompare1(TIM1,3400);
				TIM_SetCompare2(TIM1,0);
			}
			else
			{
				TIM_SetCompare1(TIM1,2800);
				TIM_SetCompare2(TIM1,0);
			}
			if(!c&(1<<6))
			{
				state=5;
			}
			DelayMs(10);
			if(count2>60)
			{	
				state=5;
				count2=0;
			}
				
	
			if(c&(1<<5)&&(c!=0xFF))
			{		
				state=1;
				count2=0;
			}
			else
			{
				count2++;
			}
		}
		if (state==5)//go leftward, sensor in the left, sensor_value[6]==1
		{
			TIM_SetCompare1(TIM1,5000);
			TIM_SetCompare2(TIM1,1000);
			if (c&(1<<5))
			{
				state=1;
			}
		}
	}

	}
}

void LED8(unsigned char ch)
{
	
	GPIO_AFIODeInit();//Deinitializes the Alternate Functions
	
	SPI_InitTypeDef   SPI_InitStructure;
	GPIO_InitTypeDef GPIO_InitStructure;
	
	// Enable SPI1
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_SPI1|RCC_APB2Periph_AFIO, ENABLE);
	
	//SPIx_SCK
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	//SPIx_MOSI
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	//SPIx_MISO
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	//SPIx_NSS
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

 	SPI_I2S_DeInit(SPI1);
	// SPI initialization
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

  	SPI_Cmd(SPI1, ENABLE);
	while(SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);	
	SPI_I2S_SendData(SPI1,ch);
	while(SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET);	
	GPIO_WriteBit(GPIOA, GPIO_Pin_4, Bit_SET);
	GPIO_WriteBit(GPIOA, GPIO_Pin_4, Bit_RESET);
	SPI_Cmd(SPI1, DISABLE);
	
}	

void readFloor() 
{
	reday_to_receive=1;
	// Setup PA5 and PA7
	// PA5 = SPI1_SCK, PA7 = IR LED / MODE
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	RCC_APB2PeriphClockCmd(RCC_APB2ENR_SPI1EN, ENABLE);

	SPI_InitTypeDef SPI_InitStructure;
	SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
  	SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
  	SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;
  	SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;
  	SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;
  	SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;
  	// 36 MHz / 256 = 140.625 kHz
  	SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_256;
  	SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_LSB;
  	SPI_Init(SPI1, &SPI_InitStructure);
	// Enable the receive interrupt
	SPI_I2S_ITConfig(SPI1, SPI_I2S_IT_RXNE, ENABLE);
  	// Enable SPI1
  	SPI_Cmd(SPI1, ENABLE);

	// Set PA7 to 1 around 3ms
	for(long int o = 0;o < 216000; o++)//72Mhz/1000*3
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_7);
	}
	// Initialize the data transmission from the master to the slave
	SPI_I2S_SendData(SPI1, 0);
	// Enable the interrupt to receive data by using the ISR handler
	NVIC_EnableIRQ(SPI1_IRQn);
	while (SPI1->SR & SPI_SR_BSY);
}

// put the readings to the variable c
void SPI1_IRQHandler() 
{
	while (SPI1->SR & SPI_SR_BSY);
	// the received character has all the readings
	 c = (char) SPI_I2S_ReceiveData(SPI1) & 0xff;
	// Check PA7. If it is 1, it means the data is ready
	getreading();
	if (GPIO_ReadOutputDataBit(GPIOA, GPIO_Pin_7) == 1) 
	{
	  // Set PA7 to 0 to trigger the shift register
	  GPIO_ResetBits(GPIOA, GPIO_Pin_7);
	  // Go to get the next reading
	  SPI_I2S_SendData(SPI1, 0);
	} 
	else 
	{
		//USART2
		for(int u = 0;u < 8; u++)
		{
 			if(c&(1<<u))
			{
				while(USART_GetFlagStatus(USART2, USART_FLAG_TC) == RESET);	
				USART_SendData(USART2,'0');
			}
			else
			{
				while(USART_GetFlagStatus(USART2, USART_FLAG_TC) == RESET);	
				USART_SendData(USART2,'1');
			}		
		}
		USART_SendData(USART2, '\r');
		while(USART_GetFlagStatus(USART2, USART_FLAG_TC) == RESET);
		USART_SendData(USART2, '\n');
	
		reading = c;
		reday_to_receive = 0;
		// disable the interrupt because it is not ready
		NVIC_DisableIRQ(SPI1_IRQn);
		SPI_I2S_ITConfig(SPI1, SPI_I2S_IT_RXNE, DISABLE);
	}
}

void getreading()
{
	light = 0;
	if(c&(1<<0))sensor_value[0]=1;else sensor_value[0]=0;
	if(c&(1<<1))sensor_value[1]=1;else sensor_value[1]=0;
	if(c&(1<<2))sensor_value[2]=1;else sensor_value[2]=0;
	if(c&(1<<3))sensor_value[3]=1;else sensor_value[3]=0;
	if(c&(1<<4))sensor_value[4]=1;else sensor_value[4]=0;
	if(c&(1<<5))sensor_value[5]=1;else sensor_value[5]=0;
	if(c&(1<<6))sensor_value[6]=1;else sensor_value[6]=0;
	if(c&(1<<7))sensor_value[7]=1;else sensor_value[7]=0;
	for (int i=0;i<8;i++)
	{
		light=light+sensor_value[i];
	}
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
	countBlackDelay++;
}