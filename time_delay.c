#include "main.h"

volatile unsigned long system_ticks = 0;

// Debounce state counters
static unsigned char debounce_start = 0;
static unsigned char debounce_stop  = 0;
static unsigned char debounce_up    = 0;
static unsigned char debounce_mode  = 0;

// Last stable pin states
static bit last_start_state = 1;
static bit last_stop_state  = 1;
static bit last_up_state    = 1;
static bit last_mode_state  = 1; // FIX: Edge detect state for mode button

void timer0_init_isr(void) {
    TMOD = (TMOD & 0xF0) | 0x01; // Timer 0 Mode 1 (16-bit)
    TH0 = 0xFC;                  // 1ms tick at 11.0592 MHz / 12 MHz
    TL0 = 0x66;
    
    ET0 = 1; // Enable Timer 0 Interrupt
    EA  = 1; // Enable Global Interrupts
    TR0 = 1; // Start Timer 0
}

void Timer0_ISR(void) interrupt 1 {
    // Reload timer registers immediately
    TH0 = 0xFC;
    TL0 = 0x66;
	
    system_ticks++;
	
	
	// --- FAST SENSOR LATCHING (0 = ACTIVE / TRIGGERED) ---
    if (SENSOR_PIN_0BROWN == 0)      { flag_sensor_1_triggered = 1; }
    if (SENSOR_PIN_1ORANGE == 0)      { flag_sensor_2_triggered = 1; }
    if (SENSOR_PIN_2YELLOW == 0) { flag_sensor_3green_triggered = 1; }
    if (SENSOR_PIN_3GREEN == 0)  { flag_sensor_4blue_triggered = 1; }
    if (SENSOR_PIN_4BLUE == 0)      { flag_sensor_5_triggered = 1; }

    // --- 1. START BUTTON DEBOUNCE & EDGE DETECT ---
			if (button_start_input == 0) {
					if (debounce_start < 20) debounce_start++;
			} else {
					debounce_start = 0;
					last_start_state = 1; // Reset edge detector when button is released
			}

			if (debounce_start >= 20 && last_start_state == 1) {
					last_start_state = 0;       // Lock out until released
					// TOGGLE LOGIC:
        if (flag_btn_start_pressed == 1) {
            // STOP/ABORT ACTION (If already running)
            flag_btn_start_pressed = 0;
            flag_btn_stop_pressed = 1;
            interrupt_button_exit = FALSE; // Force exit from active movement loops
            start_button_led = 1;          // LED OFF
        } 
        else {
            // START ACTION (If idle)
            flag_btn_start_pressed = 1;
            flag_btn_stop_pressed = 0;
            flag_btn_mode_pressed = 0;
            interrupt_button_exit = TRUE;  // Allow movement loops to execute
            start_button_led = 0;          // LED ON
        }
			}

    // --- 2. STOP BUTTON DEBOUNCE (FIXED LOCKOUT) ---
    if (button_stop_input == 0) {
        if (debounce_stop < 20) debounce_stop++;
    } else {
        debounce_stop = 0;
        last_stop_state = 1; // Re-arm edge detector when pin goes high
    }
    
    if (debounce_stop >= 20 && last_stop_state == 1) {
        last_stop_state = 0; // FIXED: Prevents 1ms repeated overwrite
        flag_btn_start_pressed = 0;
        flag_btn_stop_pressed = 1;
        start_button_led = 1;          
        interrupt_button_exit = FALSE; 			
    }

    // --- 3. UP BUTTON DEBOUNCE & EDGE DETECT ---
    if (button_upward_input == 0) {
        if (debounce_up < 20) debounce_up++;
    } else {
        debounce_up = 0;
    }
    
    if (debounce_up >= 20 && last_up_state == 1) {
        flag_btn_up_pressed = 1;
        last_up_state = 0;
    } else if (debounce_up == 0) {
        last_up_state = 1;
    }
			
    // --- 4. MODE BUTTON DEBOUNCE & EDGE DETECT (FIXED) ---
    if (button_mode_input == 0) {
        if (debounce_mode < 20) debounce_mode++;
    } else {
        debounce_mode = 0;
        last_mode_state = 1; // Button released: re-arm trigger
    }
    
    // Only execute ONCE per physical button press transition:
    if (debounce_mode >= 20 && last_mode_state == 1) {
        last_mode_state = 0;       // Lock out further increments until released!
        interrupt_button_exit = FALSE;
        flag_btn_mode_pressed = 1;
        
        if (flag_btn_stop_pressed) {
													
            flag_btn_mode_selection++;					
            if (flag_btn_mode_selection > 4) {
                flag_btn_mode_selection = 1;
            }
						mode_selection();
        }
    }
}

void hold_ms(unsigned int ms) {
    unsigned long start_tick = system_ticks;
    while ((unsigned int)(system_ticks - start_tick) < ms) {
        // Wait safely while Timer0 ISR continues reading buttons in background
    }
}