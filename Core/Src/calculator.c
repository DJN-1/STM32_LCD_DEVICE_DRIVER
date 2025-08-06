#include "calculator.h"
#include "extern.h"

// 계산기 만들기

// read queue = key value
// key value = '=' 연산 해야되잖아
// 그 앞에 +, *, -> 변수 따로담아주고?
// 숫자 변수 따로 담아주고?
// 1 + 4 -> [숫자 배열?]
void calculator_main(void)
{
	//초기화
  	while(1)
	{
		if(!queue_empty()) // empty = 1 !empty = 0
		{
		  uint8_t key_value;
		  uint8_t a, b;
		  key_value = read_queue();

		  printf("Key : %c \n", key_value);	// 키패드에 읽은 값을 출력
		}
	}
}





