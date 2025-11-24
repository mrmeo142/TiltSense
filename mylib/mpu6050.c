#include "MPU6050.h"

#define ADR  0x68 << 1
#define RTD  57.2957795131

MPU mpu;
int16_t ax = 0, ay = 0, az = 0, gx = 0, gy = 0, gz = 0, temp = 0;
float AX, AY, AZ, GX, GY, GZ;
float pitch = 0, roll = 0;
void MPU_init(void){
	uint8_t Data, param;
	HAL_I2C_Mem_Read(mpu.hi2c,ADR, 0x75, 1, &Data, 1, 1000);
	if(Data == 0x68){
		param = 0;
		HAL_I2C_Mem_Write(mpu.hi2c,ADR, 0x6B, 1, &param, 1, 1000);
		param = 0;
		HAL_I2C_Mem_Write(mpu.hi2c,ADR, 0x19, 1, &param, 1, 1000);
		param = 0;
		HAL_I2C_Mem_Write(mpu.hi2c,ADR, 0x1B, 1, &param, 1, 1000);
		param = 0;
		HAL_I2C_Mem_Write(mpu.hi2c,ADR, 0x1C, 1, &param, 1, 1000);
	}
}

void Read_Gyroscope(void){
	uint8_t DataG[6];
	HAL_I2C_Mem_Read(mpu.hi2c,ADR, 0x43, 1, DataG, 6, 1000);
	gx = (int16_t)(DataG[0] << 8 | DataG[1]);
	gy = (int16_t)(DataG[2] << 8 | DataG[3]);
	gz = (int16_t)(DataG[4] << 8 | DataG[5]);
	GX = (float)gx/131.0;
	GY = (float)gy/131.0;
	GZ = (float)gz/131.0;
}

void Read_Accelerometer(void){
	uint8_t DataA[6];
	HAL_I2C_Mem_Read(mpu.hi2c,ADR, 0x3B, 1, DataA, 6, 1000);
	ax = (int16_t)(DataA[0] << 8 | DataA[1]);
	ay = (int16_t)(DataA[2] << 8 | DataA[3]);
	az = (int16_t)(DataA[4] << 8 | DataA[5]);
	AX = (float)ax/16384.0;
	AY = (float)ay/16384.0;
	AZ = (float)az/16384.0;
}

void Read_Temperature(void){
	uint8_t DataT[2];
	HAL_I2C_Mem_Read(mpu.hi2c,ADR, 0x41, 1, DataT, 2, 1000);
	temp = (int16_t)(DataT[0] << 8 | DataT[1]);
}

void value_read(){
	float pitchG = pitch + GX*(10000/1000000.0f);
	float rollG = roll + GY*(10000/1000000.0f);
	
	float pitchA = atan2(AY, sqrt(AX*AX + AZ*AZ))*RTD; // 180/pi = 57.2957
	float rollA = atan2(AX, sqrt(AY*AY + AZ*AZ))*RTD;
	
	pitch = 0.98*pitchG + 0.02*pitchA;
	roll = 0.98*rollG + 0.02*rollA; 
}

float get_roll(){
	return roll;
}

float get_acc(){
	float acc_total = sqrt(AX*AX + AY*AY + AZ*AZ);  
	return acc_total;
}

float get_pitch(){
	return pitch;
}

float get_tilt(){
	float tilt = sqrt(roll * roll + pitch * pitch);
	return tilt;
}
