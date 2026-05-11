/* --COPYRIGHT--,BSD
 * Copyright (c) 2017, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 * --/COPYRIGHT--*/

#include "driverlib.h"
#include <msp430.h>
#include <stdint.h>

// #define STEP 5
// #define N    6

// static uint16_t angle[N] = {90,90,90,90,90,90};
// static uint8_t  sel = 0, esc = 0;

// // Pointer array to all 6 CCR registers — avoids a switch statement
// static volatile uint16_t * const CCR[] =
//     // {&TA0CCR1,&TA0CCR2,&TA0CCR3,&TA0CCR4,&TA1CCR1,&TA2CCR1};
//     {&TA0CCR1, &TA2CCR2, &TA0CCR3, &TA0CCR4, &TA1CCR1, &TA2CCR1};

// // static uint16_t a2p(uint16_t a) {           // angle -> pulse ticks (~1us each)
// //     if (a > 180) a = 180;
// //     return 1000 + (uint16_t)((a * 1000UL) / 180);
// // }

// // After: 500-2500us range (full 180 degrees)
// static uint16_t a2p(uint16_t a) {
//     if (a > 180) a = 180;
//     return 500 + (uint16_t)((a * 2000UL) / 180);
// }



// int main(void) {
//     // WDTCTL = WDTPW | WDTHOLD;

//     // // UART (UCA1): P4.4=TX, P4.5=RX, 9600 baud @ 1MHz SMCLK
//     // P4SEL |= BIT4|BIT5;
//     // UCA1CTL1 = UCSWRST | UCSSEL_2;
//     // UCA1BR0 = 109; UCA1BR1 = 0; UCA1MCTL = UCBRS_2;
//     // UCA1CTL1 &= ~UCSWRST;
//     // UCA1IE   |= UCRXIE;

//     // // Timer0_A5: servos 1-4 on P1.2-P1.5 (OUTMOD_7 = Reset/Set)
//     // P1SEL |= BIT2|BIT3|BIT4|BIT5;  P1DIR |= BIT2|BIT3|BIT4|BIT5;
//     // TA0CCR0 = 19999;
//     // TA0CCR1 = TA0CCR2 = TA0CCR3 = TA0CCR4 = 1500;
//     // TA0CCTL1 = TA0CCTL2 = TA0CCTL3 = TA0CCTL4 = OUTMOD_7;
//     // TA0CTL = TASSEL_2|MC_1|TACLR;

//     // // Timer1_A3: servo 5 on P2.0
//     // P2SEL |= BIT0;  P2DIR |= BIT0;
//     // TA1CCR0 = 19999;  TA1CCR1 = 1500;  TA1CCTL1 = OUTMOD_7;
//     // TA1CTL = TASSEL_2|MC_1|TACLR;

//     // // Timer2_A3: servo 6 on P2.2
//     // P2SEL |= BIT2;  P2DIR |= BIT2;
//     // TA2CCR0 = 19999;  TA2CCR1 = 1500;  TA2CCTL1 = OUTMOD_7;
//     // TA2CTL = TASSEL_2|MC_1|TACLR;

//     // __bis_SR_register(LPM0_bits|GIE);

//      WDTCTL = WDTPW | WDTHOLD;

//     // UART
//     P4SEL |= BIT4|BIT5;
//     UCA1CTL1 = UCSWRST | UCSSEL_2;
//     UCA1BR0 = 109; UCA1BR1 = 0; UCA1MCTL = UCBRS_2;
//     UCA1CTL1 &= ~UCSWRST;
//     UCA1IE   |= UCRXIE;

//     // // Timer0_A: servos 1(P1.2), 2(P3.7), 3(P1.4), 4(P1.5)
//     // P1SEL |= BIT2|BIT4|BIT5;  P1DIR |= BIT2|BIT4|BIT5;
//     // P3SEL |= BIT7;             P3DIR |= BIT7;           // ← servo 2 belongs here (TA0.2)
//     // TA0CCR0 = 19999;
//     // TA0CCR1 = TA0CCR2 = TA0CCR3 = TA0CCR4 = 1500;
//     // TA0CCTL1 = TA0CCTL2 = TA0CCTL3 = TA0CCTL4 = OUTMOD_7;
//     // TA0CTL = TASSEL_2|MC_1|TACLR;

//     // // Timer1_A: servo 5 (P2.0)
//     // P2SEL |= BIT0;  P2DIR |= BIT0;
//     // TA1CCR0 = 19999;  TA1CCR1 = 1500;  TA1CCTL1 = OUTMOD_7;
//     // TA1CTL = TASSEL_2|MC_1|TACLR;

//     // // Timer2_A: servo 6 (P2.4)
//     // P2SEL |= BIT4;  P2DIR |= BIT4;                      // ← servo 6 belongs here (TA2.1)
//     // TA2CCR0 = 19999;  TA2CCR1 = 1500;  TA2CCTL1 = OUTMOD_7;
//     // TA2CTL = TASSEL_2|MC_1|TACLR;



//     // Timer0_A: servos 1(P1.2), 3(P1.4), 4(P1.5)
// P1SEL |= BIT2|BIT4|BIT5;  P1DIR |= BIT2|BIT4|BIT5;
// TA0CCR0 = 19999;
// TA0CCR1 = TA0CCR3 = TA0CCR4 = 1500;
// TA0CCTL1 = TA0CCTL3 = TA0CCTL4 = OUTMOD_7;
// TA0CTL = TASSEL_2|MC_1|TACLR;

// // Timer1_A: servo 5(P2.0)
// P2SEL |= BIT0;  P2DIR |= BIT0;
// TA1CCR0 = 19999;  TA1CCR1 = 1500;  TA1CCTL1 = OUTMOD_7;
// TA1CTL = TASSEL_2|MC_1|TACLR;

// // Timer2_A: servo 2(P2.5), servo 6(P2.4)
// P2SEL |= BIT4|BIT5;  P2DIR |= BIT4|BIT5;
// TA2CCR0 = 19999;  TA2CCR1 = TA2CCR2 = 1500;
// TA2CCTL1 = TA2CCTL2 = OUTMOD_7;
// TA2CTL = TASSEL_2|MC_1|TACLR;

//     __bis_SR_register(LPM0_bits|GIE);
// }

// #pragma vector=USCI_A1_VECTOR
// __interrupt void USCI_A1_ISR(void) {
//     char c = (char)UCA1RXBUF;

//     if      (esc == 1) { esc = (c == '[') ? 2 : 0; }
//     else if (esc == 2) {
//         esc = 0;
//         if      (c=='A'||c=='C') angle[sel] = (angle[sel]+STEP > 180) ? 180 : angle[sel]+STEP;
//         else if (c=='B'||c=='D') angle[sel] = (angle[sel] < STEP)     ? 0   : angle[sel]-STEP;
//         *CCR[sel] = a2p(angle[sel]);
//     }
//     else if (c == 0x1B)              esc = 1;
//     else if (c >= '1' && c <= '6')   sel = c - '1';

//     __bic_SR_register_on_exit(LPM0_bits);
// }



// hand control


#define N   6
#define BUF 32

static volatile uint16_t * const CCR[] =
    {&TA0CCR1, &TA2CCR2, &TA0CCR3, &TA0CCR4, &TA1CCR1, &TA2CCR1};

static char    buf[BUF];
static uint8_t blen = 0;

static uint16_t a2p(uint16_t a) {
    if (a > 180) a = 180;
    return 500 + (uint16_t)((a * 2000UL) / 180);
}

static void parse_line(void) {
    uint8_t idx = 0; uint16_t val = 0; uint8_t i;
    for (i = 0; i <= blen && idx < N; i++) {
        if (buf[i] == ',' || buf[i] == '\0') { *CCR[idx++] = a2p(val); val = 0; }
        else if (buf[i] >= '0' && buf[i] <= '9') val = val*10 + (buf[i]-'0');
    }
}

int main(void) {
    WDTCTL = WDTPW | WDTHOLD;

    // UART
    P4SEL |= BIT4|BIT5;
    UCA1CTL1 = UCSWRST | UCSSEL_2;
    UCA1BR0 = 109; UCA1BR1 = 0; UCA1MCTL = UCBRS_2;
    UCA1CTL1 &= ~UCSWRST;
    UCA1IE   |= UCRXIE;

    // Timer0_A: servo 1(P1.2), 3(P1.4), 4(P1.5)
    P1SEL |= BIT2|BIT4|BIT5;  P1DIR |= BIT2|BIT4|BIT5;
    TA0CCR0 = 19999;
    TA0CCR1 = TA0CCR3 = TA0CCR4 = 1500;
    TA0CCTL1 = TA0CCTL3 = TA0CCTL4 = OUTMOD_7;
    TA0CTL = TASSEL_2|MC_1|TACLR;

    // Timer1_A: servo 5(P2.0)
    P2SEL |= BIT0;  P2DIR |= BIT0;
    TA1CCR0 = 19999;  TA1CCR1 = 1500;  TA1CCTL1 = OUTMOD_7;
    TA1CTL = TASSEL_2|MC_1|TACLR;

    // Timer2_A: servo 2(P2.5), servo 6(P2.4)
    P2SEL |= BIT4|BIT5;  P2DIR |= BIT4|BIT5;
    TA2CCR0 = 19999;  TA2CCR1 = TA2CCR2 = 1500;
    TA2CCTL1 = TA2CCTL2 = OUTMOD_7;
    TA2CTL = TASSEL_2|MC_1|TACLR;

    __bis_SR_register(LPM0_bits|GIE);
}

#pragma vector=USCI_A1_VECTOR
__interrupt void USCI_A1_ISR(void) {
    char c = (char)UCA1RXBUF;
    if (c == '\n') { buf[blen] = '\0'; parse_line(); blen = 0; }
    else if (blen < BUF-1) buf[blen++] = c;
    __bic_SR_register_on_exit(LPM0_bits);
}