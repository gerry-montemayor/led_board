#include <led.h>
#include <MKL46Z4.h>


#define RED_LED_PIN   16
#define BLUE_LED_PIN  2
#define GREEN_LED_PIN 6




// Interface with LED0 Functions
void led_init(void) {

	SIM->SCGC5 |= SIM_SCGC5_PORTE_MASK;

	// Set up blue LED and turn off
	PORTE->PCR[2] = PORT_PCR_MUX(001);
	PTE->PDDR |= (1<<2);
	PTE->PSOR = (1 << 2);

	// Set up green LED and turn off
	PORTE->PCR[6] = PORT_PCR_MUX(001);
	PTE->PDDR |= (1<<6);
	PTE->PSOR = (1 << 6);

	// Set up red LED and turn off
	PORTE->PCR[16] = PORT_PCR_MUX(001);
	PTE->PDDR |= (1<<16);
	PTE->PSOR = (1 << 16);

	// Set up the serial LEDs
	PORTE->PCR[3] = PORT_PCR_MUX(001);
	PTE->PDDR |= (1<<3);
	PTE->PSOR = (1<<3);
}

// Red LED functions
void red_on(void) {
	PTE->PCOR = (1 << RED_LED_PIN);
}

void red_off(void) {
	PTE->PSOR = (1 << RED_LED_PIN);
}

void red_toggle(void) {
	PTE->PTOR = (1 << RED_LED_PIN);
}

// Blue LED functions
void blue_on(void) {
	PTE->PCOR = (1 << BLUE_LED_PIN);
}

void blue_off(void) {
	PTE->PSOR = (1 << BLUE_LED_PIN);
}

void blue_toggle(void) {
	PTE->PTOR = (1 << BLUE_LED_PIN);
}

// Green LED functions
void green_on(void) {
	PTE->PCOR = (1 << GREEN_LED_PIN);
}

void green_off(void) {
	PTE->PSOR = (1 << GREEN_LED_PIN);
}

void green_toggle(void) {
	PTE->PTOR = (1 << GREEN_LED_PIN);
}



void all_leds_off(void) {
	red_off();
	blue_off();
	green_off();
}


// Interface with LED1 Functions
void led_off(void) {
	grb32_t off_stream;
	off_stream.red = 0;
	off_stream.green = 0;
	off_stream.blue = 0;
	off_stream.__filler = 0;
	set_led(off_stream);
}


void set_leds(grb32_t * rgb_vals, uint32_t num_led) {
	for (int i = 0; i < 255; i++) {
		set_led(rgb_vals[i]);
	}
}


void leds_off(uint32_t num_led) {
	for (int i = 0; i < num_led; i++) {
		led_off();
	}
}

/*
 * This function should add the color setting capability of the serial LEDs
 * to your RGB led by setting the power output in software. You should be able
 * to use set_led0(gbr_t) exactly the same as set_led, except that it should
 * set LED0 instead of a serial LED.
 */
volatile uint8_t counter = 0;
volatile uint8_t red_amt, green_amt, blue_amt;

void PIT_IRQHandler(void) {
    if (PIT->CHANNEL[0].TFLG & PIT_TFLG_TIF_MASK) {
        PIT->CHANNEL[0].TFLG = PIT_TFLG_TIF_MASK;
        (counter < red_amt) ? red_on() : red_off();
        (counter < green_amt) ? green_on() : green_off();
        (counter < blue_amt) ? blue_on() : blue_off();
        counter++;
        if (counter >= 255) {
            counter = 0;
        }
    }
}

void PIT0_init(void) {
    SIM->SCGC6 |= SIM_SCGC6_PIT_MASK;
    PIT->MCR &= ~PIT_MCR_MDIS_MASK;
    PIT->CHANNEL[0].LDVAL = 300;
    PIT->CHANNEL[0].TCTRL = PIT_TCTRL_TIE_MASK | PIT_TCTRL_TEN_MASK;
    NVIC_EnableIRQ(PIT_IRQn);
}

void set_led0(grb32_t rgb_val) {
    led_init();
    red_amt   = rgb_val.red;
    green_amt = rgb_val.green;
    blue_amt  = rgb_val.blue;
    PIT0_init();
}
