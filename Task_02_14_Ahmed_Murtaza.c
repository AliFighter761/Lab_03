#include <xc.h>

// --- Configuration Bits ---
#pragma config FOSC = XT, WDTE = OFF, PWRTE = OFF, BOREN = ON, LVP = OFF, CPD = OFF, WRT = OFF, CP = OFF

#define _XTAL_FREQ 4000000

// --- Global Software Counters ---
unsigned int t0_count = 0; 
unsigned int t1_count = 0; 

// --- Multi-Vector Interrupt Service Routine ---
void __interrupt() ISR(void) {
    // 1. Timer0 Handler (8-bit) [cite: 710]
    if (INTCONbits.TMR0IF) {
        TMR0 = 61;                   // Reload for 50ms [cite: 637, 746]
        t0_count++;
        if (t0_count >= 20) {        // 1 Second Toggle
            PORTBbits.RB0 = ~PORTBbits.RB0; 
            t0_count = 0;
        }
        INTCONbits.TMR0IF = 0;       // Clear flag manually [cite: 656, 739]
    }

    // 2. Timer1 Handler (16-bit) [cite: 710, 736]
    if (PIR1bits.TMR1IF) {
        // Reload 16-bit registers (High then Low) [cite: 744, 747]
        TMR1H = 0xCF;                
        TMR1L = 0x2C;                
        
        t1_count++;
        if (t1_count >= 20) {        // 2 Second Toggle [cite: 708]
            PORTBbits.RB2 = ~PORTBbits.RB2; // LED 3 [cite: 706]
            t1_count = 0;
        }
        PIR1bits.TMR1IF = 0;         // Clear Timer1 flag [cite: 739]
    }
}

int main(void) {
    // I/O Initialization [cite: 662]
    TRISB0 = 0; // LED 1
    TRISB2 = 0; // LED 3 [cite: 706]
    TRISD0 = 0; // LED 2
    PORTB = 0;
    PORTD = 0;

    // Timer0 Configuration (8-bit) [cite: 671]
    OPTION_REG = 0x07;  // 1:256 Prescaler, Internal Clock [cite: 672, 680]
    TMR0 = 61;

    // Timer1 Configuration (16-bit) [cite: 714, 718]
    T1CON = 0x31;       // 1:8 Prescaler, Timer1 ON 
    TMR1H = 0xCF; 
    TMR1L = 0x2C;

    // Interrupt Enabling [cite: 726]
    INTCONbits.TMR0IE = 1; // Timer0 local enable [cite: 730]
    PIE1bits.TMR1IE = 1;   // Timer1 local enable [cite: 730]
    INTCONbits.PEIE = 1;   // Peripheral Interrupt Enable (Required for T1) [cite: 716, 729]
    INTCONbits.GIE = 1;    // Global Interrupt Enable [cite: 687, 727]

    while(1) {
        // Foreground Task: LED 2 blinks every 100ms [cite: 711, 753]
        PORTDbits.RD0 = 1;
        __delay_ms(100);
        PORTDbits.RD0 = 0;
        __delay_ms(100);
    }
}