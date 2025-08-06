#include "main.h"

#define GPIOB_ODR 0x040020414

void dotmatrix_main_test(void);
void init_dotmatrix(void);
int dotmatrix_main(void);
int dotmatrix_main_func(void);
void up_down_arrow(void);
void dotmatrix_name_animation(void);
void sendToShiftRegister(uint8_t *data, uint16_t size);
void shiftOutByte(uint8_t data);
