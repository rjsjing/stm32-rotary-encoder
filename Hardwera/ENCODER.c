#include "stm32f10x.h"

int16_t Encoder_Count;		// 次数

// 计数传感器初始化
void Encoder_Init(void)
{
	// 开启外设时钟：外设EXTI、NVIC除外，内核外设不受RCC控制
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);	// 外设GPIOB
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);	// 外设AFIO
	
	// 配置结构体参数
	GPIO_InitTypeDef GPIO_InitStructure;
 	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;			// 上拉输入模式：默认高电平
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		// 最大速度50MHz
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_3;				// 2,3号引脚

	// 初始化PA2,3端口
 	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	
	// 配置中断线路：2,3号
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource2);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource3);
	
 	// 配置结构体参数
	EXTI_InitTypeDef EXTI_InitStructure;
 	EXTI_InitStructure.EXTI_Line = EXTI_Line2 | EXTI_Line3;				// 2,3号中断线路
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;				// 中断线状态：使能
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;		// 中断模式	
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling;	// 下降沿触发
	// 初始化外部中断事件控制器
 	EXTI_Init(&EXTI_InitStructure);
	
	// 配置中断优先级：分组2
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	// 配置结构体参数
	NVIC_InitTypeDef NVIC_InitStructure;
 	NVIC_InitStructure.NVIC_IRQChannel = EXTI2_IRQn;		// 中断请求通道：2号
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;				// 中断请求通道状态：使能
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;	// 抢占优先级：1	
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;			// 响应优先级：1
 	NVIC_Init(&NVIC_InitStructure);
	// 初始化嵌套中断向量控制器：2号中断请求通道

 	NVIC_InitStructure.NVIC_IRQChannel = EXTI3_IRQn;		// 中断请求通道：3号
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;				// 中断请求通道状态：使能
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;	// 抢占优先级：1	
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;			// 响应优先级：1
	
	// 初始化嵌套中断向量控制器：3号中断请求通道
 	NVIC_Init(&NVIC_InitStructure);
}

int16_t Encoder_Get(void)
{
	int16_t temp;
	temp = Encoder_Count;
	Encoder_Count=0;
	return temp;
}


void EXTI2_IRQHandler(void)
{
	if (EXTI_GetITStatus(EXTI_Line2) == SET)		//判断是否是外部中断0号线触发的中断
	{
		/*如果出现数据乱跳的现象，可再次判断引脚电平，以避免抖动*/
		if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_2) == 0)
		{
			if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_3) == 0)		//PB0的下降沿触发中断，此时检测另一相PB1的电平，目的是判断旋转方向
			{
				Encoder_Count --;					//此方向定义为反转，计数变量自减
			}
		}
		EXTI_ClearITPendingBit(EXTI_Line2);			//清除外部中断0号线的中断标志位
													//中断标志位必须清除
													//否则中断将连续不断地触发，导致主程序卡死
	}
}

/**
  * 函    数：EXTI3外部中断函数
  * 参    数：无
  * 返 回 值：无
  * 注意事项：此函数为中断函数，无需调用，中断触发后自动执行
  *           函数名为预留的指定名称，可以从启动文件复制
  *           请确保函数名正确，不能有任何差异，否则中断函数将不能进入
  */
void EXTI3_IRQHandler(void)
{
	if (EXTI_GetITStatus(EXTI_Line3) == SET)		//判断是否是外部中断1号线触发的中断
	{
		/*如果出现数据乱跳的现象，可再次判断引脚电平，以避免抖动*/
		if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_3) == 0)
		{
			if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_2) == 0)		//PA3的下降沿触发中断，此时检测另一相PA2的电平，目的是判断旋转方向
			{
				Encoder_Count ++;					//此方向定义为正转，计数变量自增
			}
		}
		EXTI_ClearITPendingBit(EXTI_Line3);			//清除外部中断1号线的中断标志位
													//中断标志位必须清除
													//否则中断将连续不断地触发，导致主程序卡死
	}
}
