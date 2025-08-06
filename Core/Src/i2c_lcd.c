#if 0

/*
 * i2c_lcd.c
 *
 *  Created on: 2019. 9. 4.
 *      Author: k
 */
#include "main.h"
#include "extern.h"
#include "stm32f4xx_hal.h"
#include <string.h>
#include <stdio.h>
#include "i2c_lcd.h"

extern I2C_HandleTypeDef hi2c1;

void i2c_lcd_main(void);
void i2c_lcd_init(void);

#define I2C_LCD_ADDRESS (0x27 << 1)
unsigned char lcd_test[4] = { '4','3', 0};

void i2c_lcd_main(void)
{
//  while (1)
//  {
//	   while(HAL_I2C_Master_Transmit(&hi2c1, I2C_LCD_ADDRESS,
//			 lcd_test, 2, 100)!=HAL_OK){
//		  //HAL_Delay(1);
//	   }
//	   HAL_Delay(1000);
//  }

#if 1
	uint8_t value=0;
	i2c_lcd_init();


	while(1)
	{
		move_cursor(0,0);
		lcd_string("Hello World!! ");
		move_cursor(1,0);
		lcd_data(value + '0');
		value++;
		if(value>9)value=0;
		HAL_Delay(500);
	}
#endif
}

void lcd_command(uint8_t command){

	uint8_t high_nibble, low_nibble;
	uint8_t i2c_buffer[4];
	high_nibble = command & 0xf0;
	low_nibble = (command<<4) & 0xf0;
	i2c_buffer[0] = high_nibble | 0x04 | 0x08; //en=1, rs=0, rw=0, backlight=1
	i2c_buffer[1] = high_nibble | 0x00 | 0x08; //en=0, rs=0, rw=0, backlight=1
	i2c_buffer[2] = low_nibble  | 0x04 | 0x08; //en=1, rs=0, rw=0, backlight=1
	i2c_buffer[3] = low_nibble  | 0x00 | 0x08; //en=0, rs=0, rw=0, backlight=1
	while(HAL_I2C_Master_Transmit(&hi2c1, I2C_LCD_ADDRESS,
			i2c_buffer, 4, 100)!=HAL_OK){
		//HAL_Delay(1);
	}
	return;
}
void lcd_data(uint8_t data){

	uint8_t high_nibble, low_nibble;
	uint8_t i2c_buffer[4];
	high_nibble = data & 0xf0;
	low_nibble = (data<<4) & 0xf0;
	i2c_buffer[0] = high_nibble | 0x05 | 0x08; //en=1, rs=1, rw=0, backlight=1
	i2c_buffer[1] = high_nibble | 0x01 | 0x08; //en=0, rs=1, rw=0, backlight=1
	i2c_buffer[2] = low_nibble  | 0x05 | 0x08; //en=1, rs=1, rw=0, backlight=1
	i2c_buffer[3] = low_nibble  | 0x01 | 0x08; //en=0, rs=1, rw=0, backlight=1
	while(HAL_I2C_Master_Transmit(&hi2c1, I2C_LCD_ADDRESS,
			i2c_buffer, 4, 100)!=HAL_OK){
		//HAL_Delay(1);
	}
	return;
}
void i2c_lcd_init(void){

	lcd_command(0x33);
	lcd_command(0x32);
	lcd_command(0x28);	//Function Set 4-bit mode
	lcd_command(DISPLAY_ON);
	lcd_command(0x06);	//Entry mode set
	lcd_command(CLEAR_DISPLAY);
	HAL_Delay(2);
}
void lcd_string(uint8_t *str){
	while(*str)lcd_data(*str++);
}
void move_cursor(uint8_t row, uint8_t column){
	lcd_command(0x80 | row<<6 | column);
	return;
}


#else

#include "main.h"
#include "stm32f4xx_hal.h"
#include "i2c_lcd.h"

// RS 핀 제어 함수 (명령/데이터 구분)
void lcd_set_rs(uint8_t rs) {
    HAL_GPIO_WritePin(LCD_GPIO_PORT, LCD_RS, (rs ? GPIO_PIN_SET : GPIO_PIN_RESET));
}

// Enable 핀에 펄스 주기
// (E를 1로 올렸다가 0으로 내려서 데이터 읽게 함)
void lcd_pulse_enable(void) {
    HAL_GPIO_WritePin(LCD_GPIO_PORT, LCD_E, GPIO_PIN_SET);    // E 핀 HIGH
    delay_us(5);                                              // Enable pulse width HIGH > 450ns (데이터시트)
    HAL_GPIO_WritePin(LCD_GPIO_PORT, LCD_E, GPIO_PIN_RESET);  // E 핀 LOW (Falling Edge)
    delay_us(5);                                              // Enable cycle time > 1us (데이터시트)
}

// 4bit 데이터 전송 함수 (상위 4bit 또는 하위 4bit)
void lcd_send_nibble(uint8_t nibble) {
    // 각 비트를 D4~D7 핀에 매핑
    HAL_GPIO_WritePin(LCD_GPIO_PORT, LCD_D4, (nibble >> 0) & 0x01);
    HAL_GPIO_WritePin(LCD_GPIO_PORT, LCD_D5, (nibble >> 1) & 0x01);
    HAL_GPIO_WritePin(LCD_GPIO_PORT, LCD_D6, (nibble >> 2) & 0x01);
    HAL_GPIO_WritePin(LCD_GPIO_PORT, LCD_D7, (nibble >> 3) & 0x01);

    lcd_pulse_enable();  // 데이터 전송 확정 (E 펄스 주기)
}

// 명령어(command) 전송 함수
void lcd_command(uint8_t command) {
    lcd_set_rs(RS_COMMAND);               // RS=0, 명령어 모드

    lcd_send_nibble(command >> 4);         // 상위 4bit 먼저 전송
    lcd_send_nibble(command & 0x0F);       // 하위 4bit 다음 전송

    HAL_Delay(2);                          // 명령어 처리 시간 > 37us 이상 요구 (안전하게 2ms 대기)
}

// 데이터(data) 전송 함수
void lcd_data(uint8_t data) {
    lcd_set_rs(RS_DATA);                   // RS=1, 데이터 모드

    lcd_send_nibble(data >> 4);             // 상위 4bit 전송
    lcd_send_nibble(data & 0x0F);           // 하위 4bit 전송

    HAL_Delay(2);                          // 데이터 쓰기 사이클 > 37us 이상 (2ms 확보)
}

// 커서 위치 이동 함수 (row=0/1, column=0~15)
void move_cursor(uint8_t row, uint8_t column) {
    uint8_t address[] = {0x00, 0x40};       // DDRAM 시작 주소 (1행:0x00, 2행:0x40)
    lcd_command(0x80 | (address[row] + column));  // Set DDRAM Address 명령어
}

// 문자열 출력 함수 (null 문자 만날 때까지 반복 출력)
void lcd_string(uint8_t *str) {
    while (*str) {
        lcd_data(*str++);                  // 한 글자씩 lcd_data로 출력
    }
}

// LCD 초기화 함수
void lcd_init(void) {
    HAL_Delay(40);                         // Power on 후 40ms 이상 대기 (데이터시트)

    lcd_set_rs(RS_COMMAND);                // RS=0, 명령어 모드 설정

    // 초기화 시퀀스: 8bit 모드로 신호 준다 (초기 불안정 상태 대비)
    lcd_send_nibble(0x03);                 // Function set 8bit 모드 전송 (8bit 모드 기본)
    lcd_pulse_enable();                    // E 펄스 주기
    HAL_Delay(5);                          // 4.1ms 이상 대기 요구

    lcd_send_nibble(0x02);                 // 4bit 모드 진입 명령
    lcd_pulse_enable();
    delay_us(150);

    // 4bit 모드 이후 정상 명령어 세팅
    lcd_command(BIT_MODE_4);               // 4bit, 2라인, 5x8 Dot 설정 (Function Set)
    lcd_command(DISPLAY_ON);               // Display ON, Cursor OFF
    lcd_command(ENTRY_MODE);               // Entry Mode Set (커서 오른쪽 이동)
    lcd_command(CLEAR_DISPLAY);            // Display Clear (화면 지우기)
    HAL_Delay(2);                          // Clear 명령은 1.52ms 이상 필요 -> 안전하게 2ms 대기
}

//// 테스트용
//void lcd_hello_world(void) {
//    i2c_lcd_init();
//    move_cursor(0, 0);
//    lcd_string((uint8_t*)"Hello World!");
//}
//
//void test_lcd_loop(void)
//{
//    i2c_lcd_init();
//
//    while(1)
//    {
//        move_cursor(0, 0);
//        lcd_string((uint8_t*)"TEST");
//        HAL_Delay(100);  				// 100ms 기다리고 다시
//    }
//}
#endif







