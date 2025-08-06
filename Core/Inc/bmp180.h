#include "main.h"

#include "stm32f4xx_hal.h"
#include <string.h>
#include <stdio.h>
#include "i2c_lcd.h"

#define BMP180_ADDR         (0x77 << 1)  // 7-bit address shifted for HAL

// BMP180 register addresses
#define BMP180_REG_CALIB    0xAA      // 캘리브레이션 데이터 시작 주소 (22바이트)
#define BMP180_REG_CONTROL  0xF4
#define BMP180_REG_DATA     0xF6

// BMP180 명령어
#define BMP180_CMD_TEMP     0x2E      // 온도 측정 명령
#define BMP180_CMD_PRESS    0x34      // 압력 측정 명령 (oss 값에 따라 달라짐)
extern I2C_HandleTypeDef hi2c3;

enum state_define {OK, TIMEOUT, VALUE_ERROR, TRANS_ERROR};      // 에러 없음(OK), 시간 에러(TIMEOUT), 값 에러(VALUE_ERROR), 전송 에러(TRANS_ERROR)
enum state_define dht11_state = OK;

// 캘리브레이션 데이터 구조체
typedef struct {
    int16_t AC1;
    int16_t AC2;
    int16_t AC3;
    uint16_t AC4;
    uint16_t AC5;
    uint16_t AC6;
    int16_t B1;
    int16_t B2;
    int16_t MB;
    int16_t MC;
    int16_t MD;
} BMP180_CalibData;
