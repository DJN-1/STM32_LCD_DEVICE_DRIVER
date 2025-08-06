
#include "bmp180.h"


static BMP180_CalibData calib;
static int32_t B5;  // 온도 보정에 사용되는 변수

/**
  * @brief  BMP180 캘리브레이션 데이터 읽기 및 초기화
  * @retval 상태: OK (에러 없음) 또는 에러 상태 (예: TRANS_ERROR)
  */
enum state_define bmp180_init()
{
     *(unsigned int* )GPIOA_MODER |= 0x55;
     *(unsigned int* )GPIOC_MODER |= 0x55;

     *(unsigned int* )GPIOA_ODR |= (0x01 << 8);
     *(unsigned int* )GPIOC_ODR |= (0x01 << 9);


    uint8_t calib_raw[22];

    // 0xAA부터 22바이트 읽어 캘리브레이션 데이터 획득
    if (HAL_I2C_Mem_Read(&hi2c3, BMP180_ADDR, BMP180_REG_CALIB, I2C_MEMADD_SIZE_8BIT,
                         calib_raw, 22, 100) != HAL_OK)
    {
        return TRANS_ERROR;
    }

    calib.AC1 = (int16_t)((calib_raw[0] << 8) | calib_raw[1]);
    calib.AC2 = (int16_t)((calib_raw[2] << 8) | calib_raw[3]);
    calib.AC3 = (int16_t)((calib_raw[4] << 8) | calib_raw[5]);
    calib.AC4 = (uint16_t)((calib_raw[6] << 8) | calib_raw[7]);
    calib.AC5 = (uint16_t)((calib_raw[8] << 8) | calib_raw[9]);
    calib.AC6 = (uint16_t)((calib_raw[10] << 8) | calib_raw[11]);
    calib.B1  = (int16_t)((calib_raw[12] << 8) | calib_raw[13]);
    calib.B2  = (int16_t)((calib_raw[14] << 8) | calib_raw[15]);
    calib.MB  = (int16_t)((calib_raw[16] << 8) | calib_raw[17]);
    calib.MC  = (int16_t)((calib_raw[18] << 8) | calib_raw[19]);
    calib.MD  = (int16_t)((calib_raw[20] << 8) | calib_raw[21]);

    return OK;
}

/**
  * @brief  온도 측정을 위한 원시 데이터(UT) 읽기
  * @retval 16비트 원시 온도 값
  */
static uint16_t BMP180_ReadUT()
{
    uint8_t cmd = BMP180_CMD_TEMP;
    // 온도 측정 시작
    if (HAL_I2C_Mem_Write(&hi2c3, BMP180_ADDR, BMP180_REG_CONTROL, I2C_MEMADD_SIZE_8BIT,
                          &cmd, 1, 100) != HAL_OK)
    {
        return 0;
    }
    HAL_Delay(5); // 최소 4.5ms 대기 (여유 있게 5ms)

    uint8_t ut_data[2] = {0};
    if (HAL_I2C_Mem_Read(&hi2c3, BMP180_ADDR, BMP180_REG_DATA, I2C_MEMADD_SIZE_8BIT,
                         ut_data, 2, 100) != HAL_OK)
    {
        return 0;
    }
    return (uint16_t)((ut_data[0] << 8) | ut_data[1]);
}

/**
  * @brief  UT 값을 이용하여 보정된 온도 계산
  * @param  UT: 원시 온도 데이터
  * @retval 온도값 (0.1°C 단위)
  */
static int32_t BMP180_CalcTemperature(uint16_t UT)
{
    int32_t X1 = (((int32_t)UT - calib.AC6) * calib.AC5) >> 15;
    int32_t X2 = ((int32_t)calib.MC << 11) / (X1 + calib.MD);
    B5 = X1 + X2;
    return (B5 + 8) >> 4;  // 온도 (0.1°C 단위)
}

/**
  * @brief  압력 측정을 위한 원시 데이터(UP) 읽기
  * @param  oss: oversampling setting (0 ~ 3)
  * @retval 19비트 원시 압력 값
  */
static uint32_t BMP180_ReadUP(uint8_t oss)
{
    uint8_t cmd = BMP180_CMD_PRESS + (oss << 6);
    if (HAL_I2C_Mem_Write(&hi2c3, BMP180_ADDR, BMP180_REG_CONTROL, I2C_MEMADD_SIZE_8BIT,
                          &cmd, 1, 100) != HAL_OK)
    {
        return 0;
    }
    // oss에 따라 변환 대기 시간 (예: oss=0: 5ms, 1: 8ms, 2: 14ms, 3: 26ms)
    switch(oss)
    {
        case 0: HAL_Delay(5); break;
        case 1: HAL_Delay(8); break;
        case 2: HAL_Delay(14); break;
        case 3: HAL_Delay(26); break;
        default: HAL_Delay(5); break;
    }

    uint8_t up_data[3] = {0};
    if (HAL_I2C_Mem_Read(&hi2c3, BMP180_ADDR, BMP180_REG_DATA, I2C_MEMADD_SIZE_8BIT,
                         up_data, 3, 100) != HAL_OK)
    {
        return 0;
    }
    uint32_t UP = ((uint32_t)up_data[0] << 16) | ((uint32_t)up_data[1] << 8) | up_data[2];
    UP = UP >> (8 - oss); // oss에 따른 오른쪽 정렬
    return UP;
}

/**
  * @brief  압력 계산 알고리즘 (BMP180 datasheet 참조)
  * @param  UP: 원시 압력 값
  * @param  oss: oversampling setting (0 ~ 3)
  * @retval 압력값 (Pa 단위)
  */
static int32_t BMP180_CalcPressure(uint32_t UP, uint8_t oss)
{
    int32_t B6 = B5 - 4000;
    int32_t X1 = (calib.B2 * ((B6 * B6) >> 12)) >> 11;
    int32_t X2 = (calib.AC2 * B6) >> 11;
    int32_t X3 = X1 + X2;
    int32_t B3 = ((((int32_t)calib.AC1 * 4 + X3) << oss) + 2) >> 2;
    X1 = (calib.AC3 * B6) >> 13;
    X2 = (calib.B1 * ((B6 * B6) >> 12)) >> 16;
    X3 = ((X1 + X2) + 2) >> 2;
    uint32_t B4 = (uint32_t)(calib.AC4 * (uint32_t)(X3 + 32768)) >> 15;
    uint32_t B7 = ((uint32_t)UP - B3) * (50000 >> oss);
    int32_t p;
    if(B7 < 0x80000000)
        p = (B7 << 1) / B4;
    else
        p = (B7 / B4) << 1;
    X1 = (p >> 8) * (p >> 8);
    X1 = (X1 * 3038) >> 16;
    X2 = (-7357 * p) >> 16;
    p = p + ((X1 + X2 + 3791) >> 4);
    return p;
}

void BMP180_GetMeasurements(uint8_t oss, int32_t *temperature, int32_t *pressure)
{
    uint16_t UT = BMP180_ReadUT();
    *temperature = BMP180_CalcTemperature(UT);

    uint32_t UP = BMP180_ReadUP(oss);
    *pressure = BMP180_CalcPressure(UP, oss);
}

void bmp180_main()
{
    enum state_define status;
    int32_t temperature, pressure;
    uint8_t oss = 1;  // oversampling 설정 (0: ultra low power 모드)

    char line1[17], line2[17];  // 16자 + null terminator

    /* I2C_LCD 초기화 */
    i2c_lcd_init();

    /* BMP180 센서 초기화 */
    status = bmp180_init();
    if(status != OK)
    {
        move_cursor(0, 0);
        lcd_string((uint8_t *)"BMP180 Init Err");
        return;
    }

    /* 초기화 성공 메시지 출력 */
      move_cursor(0, 0);
      lcd_string((uint8_t *)"BMP180 Ready");
      HAL_Delay(1000);
      lcd_command(0x01);  // LCD 클리어 명령 (제조사에 따라 다를 수 있음)


    /* 무한 루프: 1초 간격으로 측정 후 LCD에 출력 */
    while(1)
    {
        BMP180_GetMeasurements(oss, &temperature, &pressure);

        // UART로 출력 (온도는 0.1°C 단위)
        // 온도는 0.1°C 단위이므로 소수점 형태로 출력
        sprintf(line1, "T:%2d.%1d C", temperature/10, abs(temperature % 10));
        sprintf(line2, "P:%ld Pa", pressure);

        move_cursor(0, 0);
        lcd_string((uint8_t *)line1);
        move_cursor(1, 0);
        lcd_string((uint8_t *)line2);

        HAL_Delay(1000);
        lcd_command(0x01);  // 화면 클리어
    }
}
