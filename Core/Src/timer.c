#include "timer.h"
#include "extern.h"

//1MHz의 주파수가 TIM2에 공급
// T = 1/f 1/1000000Hz ==> 0.000001 sec (1us) 1개의 펄스 소요 시간
// 1us * 1000개 = 1ms
void delay_us(int us)
{
	// 1. timer 2번의 counter를 reset 시키고
	__HAL_TIM_SET_COUNTER(&htim2, 0);
	// 2. 사용자가 지정한 시간만큼 wait
	while (__HAL_TIM_GET_COUNTER(&htim2) < us)
		;		// 아무것도 안하고 사용자가 지정한 시간만큼 대기 (no operation)
}
