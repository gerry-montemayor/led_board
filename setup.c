#include "MKL46Z4.h"
#include <pin_mux.h>
#include <clock_config.h>
#include <board.h>
#include <fsl_debug_console.h>
#include <stdint.h>
#include <stdio.h>
#include <led.h>
#include <ECE3140Lab2.h>


#define BUF_SIZE 238

volatile char color_buffer[BUF_SIZE];
volatile uint32_t buf_indx = 0;

grb32_t led_vals[240];

// Define colors user can draw with
grb32_t RED = { .blue = 0, .red = 250, .green = 0, .__filler = 0 };
grb32_t ORANGE = { .blue = 0, .red = 250, .green = 105, .__filler = 0 };
grb32_t YELLOW = { .blue = 0, .red = 230, .green = 220, .__filler = 0 };
grb32_t GREEN  = { .blue = 0, .red = 0,   .green = 240, .__filler = 0 };
grb32_t BLUE   = { .blue = 250, .red = 0, .green = 0,   .__filler = 0 };
grb32_t PURPLE = { .blue = 240, .red = 100, .green = 0, .__filler = 0 };
grb32_t WHITE = { .blue = 40, .red = 40, .green = 40, .__filler = 0 };

// Initializes connection to receive bytes over UART
void UART_Init0(void) {

    SIM->SOPT2 |= SIM_SOPT2_UART0SRC(1);
    SIM->SCGC4 |= SIM_SCGC4_UART0_MASK;
    SIM->SCGC5 |= SIM_SCGC5_PORTA_MASK;
    PORTA->PCR[1] = (PORTA->PCR[1] & ~(PORT_PCR_MUX_MASK)) | PORT_PCR_MUX(2);
    PORTA->PCR[2] = (PORTA->PCR[2] & ~(PORT_PCR_MUX_MASK)) | PORT_PCR_MUX(2);
    UART0->C2 = 0x00;
    UART0->C4 = UART0_C4_OSR(15);

    UART0->BDH = 0;
    UART0->BDL = 0x88;
    UART0->C4 = UART0_C4_OSR(15);
    UART0->C2 = UART0_C2_TE_MASK | UART0_C2_RE_MASK;
}

// Waits to read a byte of information
unsigned char UART_InChar(void) {
    while (!(UART0->S1 & UART0_S1_RDRF_MASK));
    return (unsigned char)UART0->D;
}

// Waits to send a byte of information
void UART_OutChar(unsigned char data) {
    while (!(UART0->S1 & UART0_S1_TDRE_MASK));
    UART0->D = data;
}

int main(void) {

	UART_Init0();
    led_init();

    while (1) {
    	for (buf_indx = 0; buf_indx < BUF_SIZE; buf_indx++) {
			color_buffer[buf_indx] = UART_InChar();
			UART_OutChar(color_buffer[buf_indx]);
    	 }

    	// process 238 byte stream
    	for (int i = 2; i < 240; i++) {
    	    switch (color_buffer[i - 2]) {
    	        case 'r':
    	            led_vals[i] = RED;
    	            break;
    	        case 'o':
    	            led_vals[i] = ORANGE;
    	            break;
    	        case 'y':
    	            led_vals[i] = YELLOW;
    	            break;
    	        case 'g':
    	            led_vals[i] = GREEN;
    	            break;
    	        case 'b':
    	            led_vals[i] = BLUE;
    	            break;
    	        case 'p':
    	            led_vals[i] = PURPLE;
    	            break;
    	        case 'w':
    	            led_vals[i] = WHITE;
    	            break;
    	        default:
    	            led_vals[i] = (grb32_t){ .red = 0, .green = 0, .blue = 0, .__filler = 0 };
    	            break;
    	    }
    	}
		set_leds(led_vals, 240);
    }
    return 0;
}
