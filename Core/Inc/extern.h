
extern uint8_t rx_data;
extern UART_HandleTypeDef huart2;
extern TIM_HandleTypeDef htim2;
extern volatile int TIM11_1ms_counter;
extern volatile int TIM11_sec_counter;
extern t_print o_prt;


extern void led_main(void);
extern void button_led_toggle_test(void);
extern int get_button( GPIO_TypeDef *GPIO, int GPIO_Pin, int button_num);
extern void ds1302_main(void);
extern void pc_command_processing(void);
extern void set_rtc(char *date_time);
extern void show_command(void);
extern void delay_us(int us);
extern void flash_main(void);
extern void flash_set_time(void);
extern HAL_StatusTypeDef flash_read(uint32_t *addr32, int size);
extern HAL_StatusTypeDef flash_write (uint32_t *data32, int size);
extern HAL_StatusTypeDef flash_erase();

extern void i2c_lcd_main(void);
extern void i2c_lcd_init(void);
extern void move_cursor(uint8_t row, uint8_t column);
extern void lcd_string(uint8_t *str);
extern void lcd_data(uint8_t data);
extern void lcd_command(uint8_t command);

extern void buzzer_main(void);
extern void servo_motor_main(void);

extern void dotmatrix_main_test(void);
extern int dotmatrix_main(void);
extern int dotmatrix_main_func(void);
extern void dotmatrix_name_animation(void);
extern void up_down_arrow(void);

extern uint8_t keypadScan();
extern void keypadInit();

extern int queue_empty(void);
extern int queue_full(void);
extern void insert_queue(unsigned char value);
extern unsigned char read_queue();

extern void calculator_main(void);
extern void lcd_hello_world(void);
extern void test_lcd_loop(void);
