#include "lpc2129.h"
#include "lcd.h"
#include "keypad.h"

int MyAtoi(char *str) {
    int res = 0;
    while (*str) {
        res = res * 10 + (*str - '0');
        str++;
    }
    return res;
}

void MyItoa(int num, char* str) {
    int i = 0;
    int isNegative = 0;
  
    if (num == 0) {
        str[i++] = '0';
        str[i] = '\0';
        return;
    }
  
    if (num < 0) {
        isNegative = 1;
        num = -num;
    }
  
    while (num != 0) {
        int rem = num % 10;
        str[i++] = (rem > 9) ? (rem - 10) + 'a' : rem + '0';
        num = num / 10;
    }
  
    if (isNegative)
        str[i++] = '-';
  
    str[i] = '\0';
  
    // Reverse string
    int start = 0;
    int end = i - 1;
    while (start < end) {
        char temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

int main(void) {
    char key;
    char buffer[16];
    int bufIndex = 0;
    int op1 = 0, op2 = 0;
    char operator = 0;
    int result = 0;
    int operandStarted = 0;

    LCD_Init();
    Keypad_Init();
    
    LCD_String("Calculator");
    // Simple delay loop
    for(int i=0; i<500000; i++); 
    LCD_Clear();
    
    while (1) {
        key = Keypad_GetKey();
        
        if (key != 0) {
            if (key >= '0' && key <= '9') {
                if (bufIndex < 15) {
                    buffer[bufIndex++] = key;
                    buffer[bufIndex] = '\0';
                    LCD_Data(key); // Echo key
                    operandStarted = 1;
                }
            }
            else if (key == 'C') {
                LCD_Clear();
                bufIndex = 0;
                operator = 0;
                op1 = 0;
                op2 = 0;
                operandStarted = 0;
            }
            else if (key == '+' || key == '-' || key == '*' || key == '/') {
                if (operandStarted) {
                    op1 = MyAtoi(buffer);
                    operator = key;
                    bufIndex = 0; // Reset buffer for next operand
                    buffer[0] = '\0';
                    LCD_Data(key);
                    operandStarted = 0;
                }
            }
            else if (key == '=') {
                if (operandStarted && operator != 0) {
                    op2 = MyAtoi(buffer);
                    
                    switch (operator) {
                        case '+': result = op1 + op2; break;
                        case '-': result = op1 - op2; break;
                        case '*': result = op1 * op2; break;
                        case '/': 
                            if(op2 != 0) result = op1 / op2; 
                            else result = 0; // Error handle needed ideally
                            break;
                    }
                    
                    LCD_Command(0xC0); // Move to second line
                    LCD_Data('=');
                    
                    char resStr[16];
                    MyItoa(result, resStr);
                    LCD_String(resStr);
                    
                    // Reset for next calc, using result as op1? 
                    // For now, clear to reset state completely after viewing
                    // Or keep result. Let's reset buffer, user must press C to new calc or use logic.
                    // Simple logic: Press C to restart.
                }
            }
        }
    }
}
