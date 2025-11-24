#ifndef MPU6050_H
#define MPU6050_H

#include "math.h"
#include "stdint.h"
#include "stm32f1xx_hal.h"

typedef struct{
	I2C_HandleTypeDef *hi2c;
}MPU;

extern MPU mpu;
void MPU_init(void);
void Read_Gyroscope(void);
void Read_Temperature(void);
void Read_Accelerometer(void);
void value_read(void);
float get_roll(void);
float get_pitch(void);
float get_tilt(void);
float get_acc(void);

#endif

