/*
 * i2c_lcd.h
 *
 *  Created on: 2019. 9. 4.
 *      Author: k
 */

#ifndef SRC_I2C_LCD_H_
#define SRC_I2C_LCD_H_

#define I2C_LCD_ADDRESS (0x27<<1)
#define BACKLIGHT_ON 0x08

/* LCD command   */
#define DISPLAY_ON		0x0C // Display ON, Cursor OFF
#define DISPLAY_OFF 	0x08 // Display OFF
#define CLEAR_DISPLAY 	0x01
#define ENTRY_MODE 		0x06 // Entry Mode Set
#define BIT_MODE_4 		0x28 // Function Set: 4bit, 2 line, 5x8 font

#define RS_DATA			1
#define RS_COMMAND		0


// GPIO 핀 매핑
#define LCD_RS     		GPIO_PIN_0
#define LCD_E      		GPIO_PIN_1
#define LCD_D4     		GPIO_PIN_2
#define LCD_D5     		GPIO_PIN_3
#define LCD_D6     		GPIO_PIN_4
#define LCD_D7     		GPIO_PIN_5
#define LCD_GPIO_PORT  	GPIOB

void lcd_hello_world(void);
void lcd_init(void);
void lcd_string(uint8_t *str);
void move_cursor(uint8_t row, uint8_t column);
void lcd_data(uint8_t data);
void lcd_command(uint8_t command);
void lcd_send_nibble(uint8_t nibble);
void lcd_pulse_enable(void);
void lcd_set_rs(uint8_t rs);
void test_lcd_loop(void);

//void lcd_command(uint8_t command);
//void lcd_data(uint8_t data);
//void i2c_lcd_init(void);
//void lcd_string(uint8_t *str);
//void move_cursor(uint8_t row, uint8_t column);


#endif /* SRC_I2C_LCD_H_ */
