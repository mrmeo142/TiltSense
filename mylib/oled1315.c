#include "OLED1315.h"


OLED oled;
Font6x8 mfont = {8, 6, font6x8};


void OLED_sendCMD(uint8_t cmd){
	HAL_GPIO_WritePin(oled.GPIOx, oled.GPIO_CS, 0);
	HAL_GPIO_WritePin(oled.GPIOx, oled.GPIO_DC, 0);
	HAL_SPI_Transmit(oled.hspi, &cmd, 1, 1000);
	HAL_GPIO_WritePin(oled.GPIOx, oled.GPIO_CS, 1);
}

void OLED_sendDATA(uint8_t data){
	HAL_GPIO_WritePin(oled.GPIOx, oled.GPIO_CS, 0);
	HAL_GPIO_WritePin(oled.GPIOx, oled.GPIO_DC, 1);
	HAL_SPI_Transmit(oled.hspi, &data, 1, 1000);
	HAL_GPIO_WritePin(oled.GPIOx, oled.GPIO_CS, 1);
}

void OLED_init(){
	HAL_GPIO_WritePin(oled.GPIOx, oled.GPIO_RS, 0);
	HAL_Delay(20);
	HAL_GPIO_WritePin(oled.GPIOx, oled.GPIO_RS, 1);
	HAL_Delay(200);
	
	for (uint8_t i = 0; i < sizeof(init_cmds); i++)
	{
			OLED_sendCMD(init_cmds[i]);
	}
}

void OLED_SetPos(uint8_t x, uint8_t y)
{
    OLED_sendCMD(0xB0 + y);        // page
    OLED_sendCMD((x & 0x0F));      // lower col
    OLED_sendCMD((x >> 4) | 0x10); // higher col
}

void OLED_Fill(uint8_t data)
{
    for(uint8_t page = 0; page < 8; page++)   // SSD1315 có 8 page x 8 dòng
    {
        OLED_SetPos(0, page);
        for(uint8_t col = 0; col < 128; col++)
        {
            OLED_sendDATA(data);
        }
    }
}

void OLED_PutChar(char c){
		if(c < 32) return;
		uint16_t index = (c - 32) * mfont.width;
    for (int i = 0; i < mfont.width; i++)
        OLED_sendDATA(mfont.data[index + i]); // ~mfont.data[index + i] de hien chu den
}


void OLED_PutString(uint8_t x, uint8_t y, char *str1, char *str2)
{
    char *ptr = str1;
		OLED_SetPos(x, y);
    while (*ptr){
        OLED_PutChar(*ptr++);
				x += mfont.width;
				OLED_SetPos(x, y);
    }
		ptr = str2;
		while (*ptr){
        OLED_PutChar(*ptr++);
    }
}

void float_to_str(float value, char *buf, uint8_t index){
	// X? lý âm
    if (value < 0) {
        *buf++ = '-';
        value = -value;
    }

    int32_t int_part = (int32_t)value;
    float frac_part = value - int_part;

    char int_buf[12];
    int i = 0;
    if (int_part == 0) {
        int_buf[i++] = '0';
    } else {
        while (int_part > 0) {
            int_buf[i++] = '0' + (int_part % 10);
            int_part /= 10;
        }
    }

    for (int j = 0; j < i; j++) {
        buf[j] = int_buf[i - j - 1];
    }
    buf += i;

    if (index > 0) {
        *buf++ = '.';
        for (int k = 0; k < index; k++) {
            frac_part *= 10;
            int digit = (int)frac_part;
            *buf++ = '0' + digit;
            frac_part -= digit;
        }
    }
    *buf = '\0'; 
}

