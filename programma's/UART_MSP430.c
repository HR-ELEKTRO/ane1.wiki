#include <msp430.h>
#include <stdint.h>

static const char msg1[] = "Erwin\n";
static const char msg2[] = "was\n";
static const char msg3[] = "here";

static void clock_1mhz(void)
{
    // TI calibraties voor 1 MHz (MSP430G2553)
    BCSCTL1 = CALBC1_1MHZ;
    DCOCTL  = CALDCO_1MHZ;
}

static void uart_init_9600_1mhz(void)
{
    // P1.1 RXD, P1.2 TXD selecteren voor USCI_A0
    P1SEL  |= BIT1 | BIT2;
    P1SEL2 |= BIT1 | BIT2;

    UCA0CTL1 |= UCSWRST;       // USCI in reset
    UCA0CTL1 |= UCSSEL_2;      // SMCLK

    // 1 MHz / 9600 = ~104.17
    UCA0BR0 = 104;
    UCA0BR1 = 0;

    // Modulation voor 1MHz/9600: gebruikelijke instelling
    UCA0MCTL = UCBRS0;

    UCA0CTL1 &= ~UCSWRST;      // USCI uit reset
}

static void uart_putc(uint8_t c)
{
    while (!(IFG2 & UCA0TXIFG)) { } // wacht tot TX buffer leeg
    UCA0TXBUF = c;
}

static void uart_puts(const char *s)
{
    while (*s) {
        uart_putc((uint8_t)*s++);
    }
}

int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;

    clock_1mhz();
    uart_init_9600_1mhz();

    while (1)
    {
        uart_puts(msg1);
        __delay_cycles(1000);
        uart_puts(msg2);
        __delay_cycles(1000);
        uart_puts(msg3);

        // 1 seconde delay bij 1 MHz
        __delay_cycles(1000000);
    }
}
