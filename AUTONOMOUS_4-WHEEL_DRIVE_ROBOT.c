#include <p18f45k22.h>
#include <delays.h>

// CONFIGURATION BITS
#pragma config FOSC = INTIO67
#pragma config LVP = OFF

// --------------------- PIN DEFINITIONS ---------------------
#define IN1 LATAbits.LATA1
#define IN2 LATAbits.LATA2
#define IN3 LATBbits.LATB4
#define IN4 LATBbits.LATB5

#define TRIG LATCbits.LATC5
#define ECHO PORTCbits.RC3
#define LEDR  LATDbits.LATD0;
#define LEDL  LATDbits.LATD1;

#define SERVO_PIN LATBbits.LATB0

// --------------------- VARIABLES ---------------------
unsigned int pulseWidth = 1500;
unsigned int preload;
unsigned char pulseState = 0;
unsigned int ticks;

// --------------------- FUNCTION PROTOTYPES ---------------------
void Setup(void);
void init_timer1(void);
void ISR(void);
void high_vector(void);
void delay_ms(unsigned int ms);
unsigned int measure_distance_cm(void);

// Motors
void forward(void);
void backward(void);
void turn_left(void);
void turn_right(void);
void stop_motors(void);

// --------------------- MAIN FUNCTION ---------------------
void main(void)
{
    unsigned int distance;
    unsigned int left_distance;
    unsigned int right_distance;

    Setup();
    init_timer1();

    while (1)
    {
        distance = measure_distance_cm();

        if (distance > 0 && distance < 20)
        {
            stop_motors();
         //   LED = 1;

            // Scan Left (manual pulseWidth)
            pulseWidth = 2300;  
            delay_ms(500);
            right_distance = measure_distance_cm();

            // Scan Right (manual pulseWidth)
            pulseWidth = 700;  
            delay_ms(500);
            left_distance = measure_distance_cm();

            // Center back
            pulseWidth = 1500;
            delay_ms(300);

            if (left_distance > right_distance)
            {   
                backward();
                delay_ms(250);
                turn_left();
                delay_ms(400);
            }
            else
            {   
                backward();
                delay_ms(250);       
                turn_right();
                delay_ms(400);
            }

            stop_motors();
        }
        else
        {
            forward();
    
        }

        delay_ms(100);
    }
}

// --------------------- SETUP ---------------------
void Setup(void)
{
    OSCCON = 0b01110000;  // 16MHz Internal Oscillator

    TRISD = 0x00;
    LATD = 0x00;

    TRISCbits.TRISC5 = 0;
    TRISCbits.TRISC3 = 1;
    TRISDbits.TRISD0 = 0;
    TRISDbits.TRISD1 = 0;
    ANSELC &= 0b11010111;
    ANSELA &= 0b11111001;
    ANSELB &= 0b11001111;
    TRISAbits.TRISA1 = 0;
    TRISAbits.TRISA2 = 0;
    TRISBbits.TRISB4 = 0;
    TRISBbits.TRISB5 = 0;
    TRISBbits.TRISB0 = 0;
    ANSELB = 0x00;

    INTCONbits.GIE = 1;
    INTCONbits.PEIE = 1;
    
}

// --------------------- TIMER1 FOR SERVO ---------------------
void init_timer1(void)
{
    T1CON = 0b00110001;  // Timer1 ON, prescaler 1:8
    PIR1bits.TMR1IF = 0;
    PIE1bits.TMR1IE = 1;

    ticks = pulseWidth / 4;
    preload = 65536 - ticks;

    TMR1H = preload >> 8;
    TMR1L = preload & 0xFF;

    pulseState = 1;
    SERVO_PIN = 1;
}

// --------------------- SENSOR (TIMER3) ---------------------
unsigned int measure_distance_cm(void)
{
    unsigned int timer_val = 0;
    unsigned int timeout = 0;

    TRIG = 0;
    Delay10TCYx(1);
    TRIG = 1;
    Delay10TCYx(10);
    TRIG = 0;

    timeout = 0;
    while (!ECHO && timeout++ < 30000);

    T3CON = 0b00100001;  // Timer3 ON, prescaler 1:4
    TMR3H = 0;
    TMR3L = 0;

    timeout = 0;
    while (ECHO && timeout++ < 30000);

    T3CONbits.TMR3ON = 0;

    timer_val = ((unsigned int)TMR3H << 8) + TMR3L;
    return timer_val / 58;
}

// --------------------- MOTOR CONTROL ---------------------
void forward(void)
{
    IN1 = 0; IN2 = 1;
    IN3 = 0; IN4 = 1;
}

void backward(void)
{
    IN1 = 1; IN2 = 0;
    IN3 = 1; IN4 = 0;
}

void turn_left(void)
{
    IN1 = 0; IN2 = 0;
    IN3 = 0; IN4 = 1;
}

void turn_right(void)
{
    IN1 = 0; IN2 = 1;
    IN3 = 0; IN4 = 0;
}

void stop_motors(void)
{
    IN1 = 0; IN2 = 0;
    IN3 = 0; IN4 = 0;
}

// --------------------- TIMER1 ISR ---------------------
#pragma interrupt ISR
void ISR(void)
{
    if (PIR1bits.TMR1IF)
    {
        PIR1bits.TMR1IF = 0;

        if (pulseState == 1)
        {
            SERVO_PIN = 0;
            ticks = (20000 - pulseWidth) / 4;
            pulseState = 0;
        }
        else
        {
            SERVO_PIN = 1;
            ticks = pulseWidth / 4;
            pulseState = 1;
        }

        preload = 65536 - ticks;
        TMR1H = preload >> 8;
        TMR1L = preload & 0xFF;
    }
}

// --------------------- INTERRUPT VECTOR ---------------------
#pragma code high_vector = 0x08
void high_vector(void)
{
    _asm GOTO ISR _endasm
}
#pragma code

// --------------------- DELAY FUNCTION ---------------------
void delay_ms(unsigned int ms)
{
    while (ms--)
    {
        Delay1KTCYx(4);
    }
}