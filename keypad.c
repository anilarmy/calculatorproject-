#include "lpc2129.h"
#include "keypad.h"

// Rows: P1.16 - P1.19 (Outputs)
// Cols: P1.20 - P1.23 (Inputs)

#define R0 (1 << 16)
#define R1 (1 << 17)
#define R2 (1 << 18)
#define R3 (1 << 19)

#define C0 (1 << 20)
#define C1 (1 << 21)
#define C2 (1 << 22)
#define C3 (1 << 23)

void Keypad_Init(void) {
    // Set Rows P1.16-P1.19 as Output
    IODIR1 |= (R0 | R1 | R2 | R3);
    // Set Cols P1.20-P1.23 as Input (Default is Input, but good to be explicit by NOT setting bits)
    IODIR1 &= ~(C0 | C1 | C2 | C3);
}

char Keypad_GetKey(void) {
    unsigned int col;
    
    // Row 0
    IOCLR1 = (R0 | R1 | R2 | R3); // Clear all
    IOSET1 = (R1 | R2 | R3);      // Keep R0 Low, others High (Active Low scan often, or Active High?)
    // Let's use Active Low scanning for columns if we have pull-ups.
    // Standard matrix: Drive row high, check cols? Or Drive row low, check cols?
    // Let's Drive ONE Row HIGH at a time, check if COL is HIGH (assuming pull-downs or standard logic).
    // Actually, simple way: Output 1 to Row, Check 1 at Col.
    
    /* Scanning Logic: Driving Rows HIGH, Checking Cols HIGH */
    
    // Row 0
    IOCLR1 = (R0 | R1 | R2 | R3); IOSET1 = R0;
    if (IOPIN1 & C0) { while(IOPIN1 & C0); return '7'; }
    if (IOPIN1 & C1) { while(IOPIN1 & C1); return '8'; }
    if (IOPIN1 & C2) { while(IOPIN1 & C2); return '9'; }
    if (IOPIN1 & C3) { while(IOPIN1 & C3); return '/'; }

    // Row 1
    IOCLR1 = (R0 | R1 | R2 | R3); IOSET1 = R1;
    if (IOPIN1 & C0) { while(IOPIN1 & C0); return '4'; }
    if (IOPIN1 & C1) { while(IOPIN1 & C1); return '5'; }
    if (IOPIN1 & C2) { while(IOPIN1 & C2); return '6'; }
    if (IOPIN1 & C3) { while(IOPIN1 & C3); return '*'; }

    // Row 2
    IOCLR1 = (R0 | R1 | R2 | R3); IOSET1 = R2;
    if (IOPIN1 & C0) { while(IOPIN1 & C0); return '1'; }
    if (IOPIN1 & C1) { while(IOPIN1 & C1); return '2'; }
    if (IOPIN1 & C2) { while(IOPIN1 & C2); return '3'; }
    if (IOPIN1 & C3) { while(IOPIN1 & C3); return '-'; }

    // Row 3
    IOCLR1 = (R0 | R1 | R2 | R3); IOSET1 = R3;
    if (IOPIN1 & C0) { while(IOPIN1 & C0); return 'C'; } // ON/Clear
    if (IOPIN1 & C1) { while(IOPIN1 & C1); return '0'; }
    if (IOPIN1 & C2) { while(IOPIN1 & C2); return '='; }
    if (IOPIN1 & C3) { while(IOPIN1 & C3); return '+'; }

    return 0; // No key
}
