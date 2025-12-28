#include "lpc2129.h"
#include "lcd.h"

#define RS (1 << 10) // P0.10
#define EN (1 << 11) // P0.11
// D4-D7 are P0.12-P0.15

static void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for(i = 0; i < ms; i++)
        for(j = 0; j < 12000; j++); // Approx delay
}

static void LCD_Nibble(unsigned char data) {
    // Clear D4-D7 (P0.12 - P0.15)
    IOCLR0 = 0x0000F000;
    // Set D4-D7 based on data (shifted to match pins)
    IOSET0 = ((data & 0x0F) << 12);
    
    // Pulse Enable
    IOSET0 = EN;
    delay_ms(1);
    IOCLR0 = EN;
}

void LCD_Command(unsigned char cmd) {
    IOCLR0 = RS; // Command mode
    LCD_Nibble(cmd >> 4); // Send High Nibble
    LCD_Nibble(cmd);      // Send Low Nibble
    delay_ms(2);
}

void LCD_Data(unsigned char data) {
    IOSET0 = RS; // Data mode
    LCD_Nibble(data >> 4);
    LCD_Nibble(data);
    delay_ms(2);
}

void LCD_Init(void) {
    // Configure pins P0.10 to P0.15 as GPIO Output
    // Assuming PINSEL0 is 0 by default for these pins, which is GPIO
    IODIR0 |= (RS | EN | 0x0000F000);

    delay_ms(20);
    
    // Initialization sequence for 4-bit mode
    LCD_Command(0x02); // Initialize to 4-bit mode
    LCD_Command(0x28); // 2 lines, 5x7 matrix, 4-bit
    LCD_Command(0x0C); // Display ON, Cursor OFF
    LCD_Command(0x06); // Increment cursor
    LCD_Command(0x01); // Clear display
    delay_ms(5);
}

void LCD_String(char *str) {
    while (*str) {
        LCD_Data(*str++);
    }
}

void LCD_Clear(void) {
    LCD_Command(0x01);
    delay_ms(5);
}
