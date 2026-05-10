// ======================================================
// HEADER FILE
// ======================================================

// xc.h contains all PIC register definitions,
// configuration settings, delay functions, etc.

#include <xc.h>



// ======================================================
// CONFIGURATION BITS
// ======================================================

// These settings configure internal hardware behavior
// of the PIC microcontroller.

// HS = High Speed crystal oscillator mode
#pragma config FOSC = HS

// Watchdog timer OFF
// Watchdog resets system if software hangs.
// We don't need it now.
#pragma config WDTE = OFF

// Power-up Timer ON
// Gives small startup delay for stable power.
#pragma config PWRTE = ON

// Brown-out Reset ON
// Resets PIC if voltage becomes too low.
#pragma config BOREN = ON

// Low Voltage Programming OFF
#pragma config LVP = OFF

// EEPROM protection OFF
#pragma config CPD = OFF

// Flash memory write protection OFF
#pragma config WRT = OFF

// Code protection OFF
#pragma config CP = OFF



// ======================================================
// CLOCK FREQUENCY
// ======================================================

// Tells compiler crystal frequency.

// Needed for:
// __delay_ms()
// __delay_us()

#define _XTAL_FREQ 20000000

void pedestrian_crossing();

// ======================================================
// INTERRUPT SERVICE ROUTINE (ISR)
// ======================================================

// Special function automatically called
// when interrupt occurs.

void __interrupt() ISR()
{
    // Check if external interrupt occurred

    // INTF = Interrupt Flag

    // If button pressed:
    // INTF becomes 1

    if (INTF)
    {
        // Run pedestrian function

        pedestrian_crossing();

        INTF = 0;
    }
}

// ======================================================
// PEDESTRIAN CROSSING FUNCTION
// ======================================================

void pedestrian_crossing()
{
    // =========================================
    // PORTD BIT STRUCTURE
    // =========================================

    /*
        RD7 RD6 RD5 RD4 RD3 RD2 RD1 RD0
         0   1   0   0   1   0   0   1
    */

    // RD0 = NS RED
    // RD3 = EW RED
    // RD6 = Pedestrian GREEN

    // Value
    // 0b01001001=0x49
    __delay_ms(1000);
    PORTD = 0x49;

    // Wait 5 seconds

    __delay_ms(5000);

    // Turn OFF pedestrian LED

    RD6 = 0;
}



// ======================================================
// MAIN FUNCTION
// ======================================================

// Program execution starts here.

void main()
{
    // =========================================
    // PORT CONFIGURATION
    // =========================================

    // TRIS register decides:
    // INPUT or OUTPUT

    // 0 = OUTPUT
    // 1 = INPUT

    // 0x00 means:
    // all PORTD pins are OUTPUT

    TRISD = 0x00;

    // Initially make all LEDs OFF

    PORTD = 0x00;

    // RB0 as INPUT
    // Used for interrupt push button

    TRISB0 = 1;



    // =========================================
    // INTERRUPT CONFIGURATION
    // =========================================

    // GIE = Global Interrupt Enable

    // Enables all interrupts globally

    GIE = 1;

    // INTE = External Interrupt Enable

    // Enables RB0 interrupt

    INTE = 1;

    // Clear interrupt flag initially

    INTF = 0;

    // Interrupt on Rising Edge

    // 0 ? 1 transition triggers interrupt

    OPTION_REGbits.INTEDG = 1;



    // ==================================================
    // MAIN LOOP
    // ==================================================

    while(1)
    {

        // ==================================================
        // STATE 1
        // NORTH/SOUTH GREEN
        // EAST/WEST RED
        // ==================================================

        /*
            PORTD Bit Mapping

            RD7 RD6 RD5 RD4 RD3 RD2 RD1 RD0
             0   0   0   0   1   1   0   0

             RD2 = NS GREEN ON
             RD3 = EW RED ON
        */

        // Binary:
        // 0b00001100

        // Hex:
        // 0x0C

        PORTD = 0x0C;

        // Wait 5 seconds

        __delay_ms(5000);



        // ==================================================
        // STATE 2
        // NORTH/SOUTH YELLOW
        // EAST/WEST RED
        // ==================================================

        /*
            RD1 = NS YELLOW ON
            RD3 = EW RED ON

            Binary:
            00001010

            Hex:
            0x0A
        */

        PORTD = 0x0A;

        __delay_ms(2000);



        // ==================================================
        // STATE 3
        // NORTH/SOUTH RED
        // EAST/WEST GREEN
        // ==================================================

        /*
            RD0 = NS RED ON
            RD5 = EW GREEN ON

            Binary:
            00100001

            Hex:
            0x21
        */

        PORTD = 0x21;

        __delay_ms(5000);



        // ==================================================
        // STATE 4
        // NORTH/SOUTH RED
        // EAST/WEST YELLOW
        // ==================================================

        /*
            RD0 = NS RED ON
            RD4 = EW YELLOW ON

            Binary:
            00010001

            Hex:
            0x11
        */

        PORTD = 0x11;

        __delay_ms(2000);
    }
}