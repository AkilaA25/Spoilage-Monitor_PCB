#include <driverlib.h>
#include <stdio.h>

#define LED1_PORT   GPIO_PORT_P6
#define LED1_PIN    GPIO_PIN0          // P6.0, pin 22, TB3.1
#define LED2_PORT   GPIO_PORT_P6
#define LED2_PIN    GPIO_PIN1          // P6.1, pin 21, TB3.2
#define LED3_PORT   GPIO_PORT_P6
#define LED3_PIN    GPIO_PIN2          // P6.2, pin 20, TB3.3
#define LED4_PORT   GPIO_PORT_P6
#define LED4_PIN    GPIO_PIN3          // P6.3, pin 19, TB3.4

#define BTN1_PORT   GPIO_PORT_P2
#define BTN1_PIN    GPIO_PIN3          // P2.3, pin 27
#define BTN2_PORT   GPIO_PORT_P2
#define BTN2_PIN    GPIO_PIN2          // P2.2, pin 28

static void all_leds_off(void)
{
    GPIO_setOutputLowOnPin(LED1_PORT, LED1_PIN);
    GPIO_setOutputLowOnPin(LED2_PORT, LED2_PIN);
    GPIO_setOutputLowOnPin(LED3_PORT, LED3_PIN);
    GPIO_setOutputLowOnPin(LED4_PORT, LED4_PIN);
}

int main(void)
{
    WDT_A_hold(WDT_A_BASE);

    GPIO_setAsOutputPin(LED1_PORT, LED1_PIN);
    GPIO_setAsOutputPin(LED2_PORT, LED2_PIN);
    GPIO_setAsOutputPin(LED3_PORT, LED3_PIN);
    GPIO_setAsOutputPin(LED4_PORT, LED4_PIN);
    all_leds_off();

    GPIO_setAsInputPin(BTN1_PORT, BTN1_PIN);   // external pull-up on PCB
    GPIO_setAsInputPin(BTN2_PORT, BTN2_PIN);   // external pull-up on PCB

    PMM_unlockLPM5();

    while (1)
    {
        // Active-low button: pressed = LOW
        if (GPIO_getInputPinValue(BTN2_PORT, BTN2_PIN) == GPIO_INPUT_PIN_LOW)
        {
            unsigned int hold_ticks = 0;   // each tick ~50 ms

            // Light LEDs progressively while held
            while (GPIO_getInputPinValue(BTN2_PORT, BTN2_PIN) == GPIO_INPUT_PIN_LOW)
            {
                if (hold_ticks >= 0)  GPIO_setOutputHighOnPin(LED1_PORT, LED1_PIN);
                if (hold_ticks >= 8)  GPIO_setOutputHighOnPin(LED2_PORT, LED2_PIN);  // ~400 ms
                if (hold_ticks >= 16) GPIO_setOutputHighOnPin(LED3_PORT, LED3_PIN);  // ~800 ms
                if (hold_ticks >= 24) GPIO_setOutputHighOnPin(LED4_PORT, LED4_PIN);  // ~1.2 s

                __delay_cycles(50000);     // ~50 ms at 1 MHz default DCO
                if (hold_ticks < 0xFFFF) hold_ticks++;   // saturate to avoid wrap
            }

            // Released — clear everything; next press starts from LED1 again
            all_leds_off();
        }
    }
}
