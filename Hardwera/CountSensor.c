#include "stm32f10x.h"

uint16_t CountSensor_Count;		// 次数

// 计数传感器初始化
void CountSensor_Init(void)
{
	// 开启外设时钟：外设EXTI、NVIC除外，内核外设不受RCC控制
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);	// 外设GPIOB
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);	// 外设AFIO
	
	// 配置结构体参数
	GPIO_InitTypeDef GPIO_InitStructure;
 	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;			// 上拉输入模式：默认高电平
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		// 最大速度50MHz
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;				// 13号引脚
	// 初始化PB13端口
 	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	
	// 配置中断线路：13号
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource13);
	
 	// 配置结构体参数
	EXTI_InitTypeDef EXTI_InitStructure;
 	EXTI_InitStructure.EXTI_Line = EXTI_Line13;				// 13号中断线路
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;				// 中断线状态：使能
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;		// 中断模式	
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;	// 下降沿触发
	// 初始化外部中断事件控制器
 	EXTI_Init(&EXTI_InitStructure);
	
	// 配置中断优先级：分组2
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	// 配置结构体参数
	NVIC_InitTypeDef NVIC_InitStructure;
 	NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn;		// 中断请求通道：10~15号
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;				// 中断请求通道状态：使能
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;	// 抢占优先级：1	
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;			// 响应优先级：1
	// 初始化嵌套中断向量控制器：10~15号中断请求通道
 	NVIC_Init(&NVIC_InitStructure);
}

// 中断请求通道控制
void EXTI15_10_IRQHandler(void)
{
	// 检查中断线请求状态寄存器的标志位
	if(EXTI_GetITStatus(EXTI_Line13) == SET)	// 14号中断线：中断源触发
	{
		CountSensor_Count ++;									// 计次
		while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13)==0);	// 等待输入电平恢复
		EXTI_ClearITPendingBit(EXTI_Line13);					// 重置标志位
	}
}

// 获取统计次数
uint16_t CountSensor_Get(void)
{
	return CountSensor_Count;
}

