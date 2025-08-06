#include "main.h"
#include "button.h"
#include "extern.h"
#include "dotmatrix.h"
#include "timer.h"

// 화살표 (UP)
uint8_t up_arrow[2][8] = { { 0b00011000, 0b00111100, 0b01111110, 0b11111111,
		0b00011000, 0b00011000, 0b00011000, 0b00011000 }, { 0b00011000,
		0b00100100, 0b01000010, 0b11100111, 0b00100100, 0b00100100, 0b00100100,
		0b00111100 } };

// 화살표 (DOWN)
uint8_t down_arrow[2][8] = { { 0b00011000, 0b00011000, 0b00011000, 0b00011000,
		0b11111111, 0b01111110, 0b00111100, 0b00011000 }, { 0b00111100,
		0b00100100, 0b00100100, 0b00100100, 0b11100111, 0b01000010, 0b00100100,
		0b00011000 } };

uint8_t number_data[20][10] = { { 0b11111001, 0b00010001, 0b00100001,
		0b01000001, 0b10000001, 0b00000000, 0b01111110, 0b01111110 }, // 김
		{ 0b00011000, 0b00100100, 0b00100100, 0b00100100, 0b00011000,
				0b11111111, 0b00100100, 0b00100100 }, // 유
		{ 0b11111001, 0b00010001, 0b00100001, 0b01010001, 0b10001001,
				0b01000000, 0b01000000, 0b01111111 }  // 진
};

unsigned char display_data[8];
unsigned char scroll_buffer[50][8] = { 0 };
int number_of_character = 3;
uint8_t col[4] = { 0, 0, 0, 0 };

void shiftOutByte(uint8_t data) {
	for (int bit = 0; bit < 8; bit++) {
		if (data & (1 << bit))
			*(unsigned int*) GPIOB_ODR |= SER_74HC595_Pin;
		else
			*(unsigned int*) GPIOB_ODR &= ~SER_74HC595_Pin;

		*(unsigned int*) GPIOB_ODR |= CLK_74HC595_Pin;
		*(unsigned int*) GPIOB_ODR &= ~CLK_74HC595_Pin;
	}
}

void sendToShiftRegister(uint8_t *data, uint16_t size) {
	for (int i = 0; i < size; i++) {
		shiftOutByte(data[i]);
	}
	GPIOB->ODR &= ~LATCH_74HC595_Pin;
	GPIOB->ODR |= LATCH_74HC595_Pin;
}

void init_dotmatrix(void) {
	for (int i = 0; i < 8; i++) {
		display_data[i] = number_data[0][i];
	}
	for (int i = 1; i <= number_of_character; i++) {
		for (int j = 0; j < 8; j++) {
			scroll_buffer[i][j] = number_data[i - 1][j];
		}
	}
}

void display_frame(uint8_t frame[8]) {
	for (int i = 0; i < 8; i++) {
		col[0] = ~(1 << i);
		col[1] = frame[i];
		sendToShiftRegister(col, 2);
		delay_us(10000);
	}
}

void display_animation(uint8_t anim[][8], int frame_count) {
	static int frame = 0;
	display_frame(anim[frame]);
	frame = (frame + 1) % frame_count;
}

void display_name_frame(void) {	// 기존 코드에서 이름만 바꿔줌
	static int count = 0;
	static int index = 0;

	for (int i = 0; i < 8; i++) {
		display_data[i] = (scroll_buffer[index][i] >> count)
				| (scroll_buffer[index + 1][i] << (8 - count));
	}

	if (++count == 8) {
		count = 0;
		if (++index == number_of_character + 1)
			index = 0;
	}

	for (int i = 0; i < 8; i++) {
		col[0] = ~(1 << i);
		col[1] = display_data[i];
		sendToShiftRegister(col, 2);
		delay_us(10000);
	}
}

void up_down_arrow(void) {
	enum {
		IDLE = 0, DOWN_ARROW, UP_ARROW
	} mode = IDLE;	// 명령어 받을 enum, 초기값은 IDLE

	init_dotmatrix();	// 매트릭스 초기화

	while (1) {
		if (get_button(GPIOC, GPIO_PIN_0, BTN0) == BUTTON_PRESS) { // 버튼 제어
			if (mode == IDLE || mode == DOWN_ARROW)
				mode = UP_ARROW;		// 만약 IDLE이거나 UP ARROW 상태인 경우 DOWN ARROW로 전환
			else if (mode == UP_ARROW)	//
				mode = DOWN_ARROW;
			TIM11_1ms_counter = 0;
		}

		if (TIM11_1ms_counter >= 30000) { // 30초 = 30000ms
			mode = IDLE;
			TIM11_1ms_counter = 0;
		}

		switch (mode) {
		case IDLE:
			display_name_frame();
			break;
		case DOWN_ARROW:
			display_animation(down_arrow, 2);
			break;
		case UP_ARROW:
			display_animation(up_arrow, 2);
			break;
		}

		delay_us(15000);
	}
}
