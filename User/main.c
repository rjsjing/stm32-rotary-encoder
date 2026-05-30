#include "stm32f10x.h"		// 器件模块
#include "OLED.h"			// OLED模块
#include "Encoder.h"	// 计数传感器模块

int16_t Num;

int main(void)
{	
	// 初始化
	OLED_Init();
	Encoder_Init();
	
	// 显示计数
	OLED_ShowString(1, 1, "Num:");
	while(1)
	{
		Num += Encoder_Get();
		OLED_ShowSignedNum(1,5,Num,6);
		OLED_ShowChar (2,1,'*');
	}

}

