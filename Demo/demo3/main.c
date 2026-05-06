#include "stm32f10x.h"		// Device header
#include "PinMap.h"				//PinMap header
#include "stdio.h"
#include "string.h"
#include "stdbool.h"

char buffer[100];
char interesting[100];
bool start_change = false;

//wheel counter (no work on PID) 
volatile int L_wheel_count_time = 10000000;	//number of systick for the wheel move 3 times
volatile int R_wheel_count_time = 10000000;	//number of systick for the wheel move 3 times
volatile int L_systick = 10000000;
volatile int R_systick = 10000000;

//PID_L (no work on PID) 
int L_PID(int target_systick);
int L_PID_value;
float L_Kp = 0;		//give by lawrence, need change
float L_Ki = 0;		//give by lawrence, need change
float L_Kd = 0;		//give by lawrence, need change
float L_Error = 0;
float L_Last_Error = 0;
float L_Error_Differential = 0;
float L_Error_Integral = 0;

//PID_R (no work on PID) 
int R_PID(int target_systick);
float R_Kp = 0;		//give by lawrence, need change
float R_Ki = 0;		//give by lawrence, need change
float R_Kd = 0;		//give by lawrence, need change
float R_Error = 0;
float R_Last_Error = 0;
float R_Error_Differential = 0;
float R_Error_Integral = 0;

//SPI2
volatile char raw_Sensor_value;
volatile int Sensor_value[8];	//1=white ; 0=black
volatile int Last_Sensor_value[8];
void SPIGet();
volatile int SPI_systick = 0;

//movement
int counter = 0;
int status = 0;
int L_PWM = 0;
int R_PWM = 0;
int rotate_systick = 0;

void Move(int,int);
void get_Reading();
void antiC_update_Status();
void antiC_follow_Line();
void C_follow_Line();
void C_update_Status();


int L_PID(int target_systick) {
	float current_PID;
	L_Error = (24000 / target_systick) - (24000 / L_wheel_count_time);
	L_Error_Integral = L_Error_Integral + (L_Error / 24000);
	L_Error_Differential = L_Error - L_Last_Error;
	current_PID = L_Kp * L_Error + L_Ki * L_Error_Integral + L_Kd * L_Error_Differential;
	L_Last_Error = L_Error;
	return current_PID;
	//return 0;
}

int R_PID(int target_systick) {
	float current_PID;
	R_Error = 24000 / target_systick - 24000 / R_wheel_count_time;
	R_Error_Integral += R_Error / 24000;
	R_Error_Differential = R_Error - R_Last_Error;
	current_PID = R_Kp * R_Error + R_Ki * R_Error_Integral + R_Kd * R_Error_Differential;
	R_Last_Error = R_Error;
	return current_PID;
	//return 0;
}

void SPIGet(){
	GPIO_SetBits(GPIOB, GPIO_Pin_15);
	SPI_I2S_SendData(SPI2, 0);
	NVIC_EnableIRQ(SPI2_IRQn);
}

void Move(int L, int R){
	if(L >= 0){
		//Left forward
		TIM_SetCompare2(TIM3, L);
		TIM_SetCompare1(TIM3, 0);
	}else{
		//Left backward
		TIM_SetCompare1(TIM3, -L);
		TIM_SetCompare2(TIM3, 0);
	}
		if(R >= 0){
		//Left forward
		TIM_SetCompare3(TIM3, R);
		TIM_SetCompare4(TIM3, 0);
	}else{
		//Left backward
		TIM_SetCompare4(TIM3, -R);
		TIM_SetCompare3(TIM3, 0);
	}
}

void get_Reading(){
	if(start_change){
		start_change = false;
			//changing SPI reading to array
		Sensor_value[0] = ( raw_Sensor_value&128 ) ? 0 : 1;	//most L
		Sensor_value[1] = ( raw_Sensor_value&64 ) ? 0 : 1;
		Sensor_value[2] = ( raw_Sensor_value&32 ) ? 0 : 1;
		Sensor_value[3] = ( raw_Sensor_value&16 ) ? 0 : 1;	//middle
		Sensor_value[4] = ( raw_Sensor_value&8 ) ? 0 : 1;		//middle
		Sensor_value[5] = ( raw_Sensor_value&4 ) ? 0 : 1;
		Sensor_value[6] = ( raw_Sensor_value&2 ) ? 0 : 1;
		Sensor_value[7] = ( raw_Sensor_value&1 ) ? 0 : 1;		//most R
		SPIGet();
	}
}

void antiC_update_Status(){
	//check status
	if( Sensor_value[0] == 0 && Sensor_value[1] == 0 && SPI_systick >= 7000){
		status++;
		SPI_systick = 0;
	}
}

void antiC_follow_Line(){
	//turning the car to follow the black line
	if( Sensor_value[5] == 1 ){
		//it need move right
		L_PWM = 2030;
		R_PWM = 0;
	}else if( Sensor_value[2] == 1 ){
		//it need move left
		L_PWM = 0;
		R_PWM = 2030;
	}
}

void C_follow_Line(){
	//turning the car to follow the black line
	if( Sensor_value[2] == 1 ){
		//it need move right
		L_PWM = 0;
		R_PWM = 2030;
	}else if( Sensor_value[5] == 1 ){
		//it need move left
		L_PWM = 2030;
		R_PWM = 0;
	}
}

void C_update_Status(){
	//check status
	if( Sensor_value[6] == 0 && Sensor_value[7] == 0 && SPI_systick >= 7000){
		status++;
		SPI_systick = 0;
	}
}
//----------------------------------------------------------------------

void SysTick_Handler() {
	L_systick++;
	R_systick++;
	SPI_systick++;
}

void TIM4_IRQHandler(void) {
	if (TIM_GetITStatus(TIM4, TIM_IT_Update) != RESET) {
		L_wheel_count_time = L_systick;
		L_systick = 0;
	}
	TIM_ClearITPendingBit(TIM4, TIM_IT_Update);
}

void TIM2_IRQHandler(void) {
	if (TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET) {
		R_wheel_count_time = R_systick;
		R_systick = 0;
	}
	TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
}

void SPI2_IRQHandler(){
	char c = (char)SPI_I2S_ReceiveData(SPI2) & 0xff;

	if (GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_15) == 1)	{
		GPIO_ResetBits(GPIOB, GPIO_Pin_15);
		SPI_I2S_SendData(SPI2, 0);
	}
	else{
		raw_Sensor_value = c;
		start_change = true;
		NVIC_DisableIRQ(SPI2_IRQn);
	}
}

int main(void) {
	TIM3_PWM_init();
	TIM4_init();
	TIM2_init();
	Systick_init();
	USART2_init();
	SPI2_init();
	
	SPIGet();
	
	while (1) {
		get_Reading();
		if(status <= 12){	antiC_follow_Line(); }
		else{ C_follow_Line(); }
		
		if(status >=0 && status < 4){
			//A->B->C->D->A
			Move(L_PWM, R_PWM);
			antiC_update_Status();
			
		}else	if(status == 4){
			//rotate the car at A
			do{
				Move(0,1980);
				get_Reading();
			}while( !(Sensor_value[6] == 0 && Sensor_value[5] == 0 && SPI_systick >= 4500) );
			SPI_systick = 0;
			status++;
			
		}else if(status == 5 || status == 6){
			//A->X->C
			Move(1960, 1960);
			antiC_update_Status();
			
		}else if(status == 7){
			//rotate the car at C
			do{
				Move(1500,-1980);
				get_Reading();
			}while( !(Sensor_value[6] == 0 && Sensor_value[5] == 0 && SPI_systick >= 7000 ) );
			SPI_systick = 0;
			status++;
			
		}else if(status == 8){
			//C->X->A
			Move(L_PWM, R_PWM);
			antiC_update_Status();
			
		}else if(status == 9){
			
			Move(L_PWM, R_PWM);
			antiC_update_Status();
			
		}else if(status == 10 || status == 11){
			
			Move(L_PWM, R_PWM);
			antiC_update_Status();
			
		}else if(status == 12){
			
			Move(L_PWM, R_PWM);
			antiC_update_Status();
			
		}else if(status == 13){
			
			Move(L_PWM, R_PWM);
			C_update_Status();
			
		}	else{ Move(0,0); }
		
	}
}
