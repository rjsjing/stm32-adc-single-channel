#include "stm32f10x.h"                  // Device header

void AD_Init()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);   		  //ADC频率 = 72MHz/6=12MHz
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;		      //AIN模拟输入
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);						
	
	ADC_RegularChannelConfig(ADC1,ADC_Channel_0,1,ADC_SampleTime_71Cycles5);    //选择使用ADC1（STM32F1常用ADC
																				//选择ADC通道0 → 对应硬件引脚PA0
																				//转换顺序排名为第1位（单通道固定填1
	                                                                            //设置采样时间为71.5个ADC时钟周期
	//ADC_RegularChannelConfig(ADC1,ADC_Channel_1,2,ADC_SampleTime_71Cycles5);
	
	ADC_InitTypeDef ADC_InitStructure;

	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;       // 独立模式（单ADC）
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;           // ❌ 非扫描模式
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;      // ❌ 单次转换（非连续）
	///ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;    //连续转换
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None; // 外部触发none，软件触发
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;  // 右对齐
	ADC_InitStructure.ADC_NbrOfChannel = 1;                  // 通道数量 1
	
	ADC_Init(ADC1, &ADC_InitStructure);
	
	ADC_Cmd(ADC1, ENABLE);
	
	ADC_ResetCalibration(ADC1);                          // 复位校准
	while(ADC_GetResetCalibrationStatus(ADC1) == SET);    // 等待完成

	ADC_StartCalibration(ADC1);                           // 开始校准
	while(ADC_GetCalibrationStatus(ADC1) == SET);         // 等待完成
	
}

uint16_t AD_GetValue(void)
{
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);           //使能软件触发（启动转换）
	while(ADC_GetFlagStatus(ADC1,ADC_FLAG_EOC) == RESET);             //1/12MHz*68 = 5.6us
	return ADC_GetConversionValue(ADC1);                              //读取
}
