#include "main.h"



/**
 * Core utility function that outputs a 4-bit nibble to P1.4-P1.7
 * and generates the precise physical falling-edge latch pulse.
 */
 
void lcd_send_nibble(unsigned char nibble) {
    unsigned char current_p1 = P1;
    
    // Mask out only the upper data pins (P1.4-P1.7), preserve lower pins safely!
    current_p1 = (current_p1 & 0x0F) | (nibble & 0xF0); 
    P1 = current_p1; 
    
    E = 1;
    hold_ms(2); // Slightly increased setup time for simulator stability
    E = 0;
    hold_ms(2);
}

/**
 * Splits an 8-bit configuration command byte and pushes it to the control register
 */
void lcd_cmd(unsigned char cmd) {
    RS = 0;           // Select instruction register (0 = Command Mode)
    
    // Step A: Send the upper 4 bits
    lcd_send_nibble(cmd & 0xF0);
    
    // Step B: Send the lower 4 bits (shifted left by 4 to align with P1.4-P1.7)
    lcd_send_nibble(cmd << 4);
}

/**
 * Splits an 8-bit ASCII text byte and pushes it to the display register
 */
void lcd_char(unsigned char text_char) {
    RS = 1;           // Select data register (1 = Text Mode)
    
    // Step A: Send the upper 4 bits
    lcd_send_nibble(text_char & 0xF0);
    
    // Step B: Send the lower 4 bits (shifted left by 4 to align with P1.4-P1.7)
    lcd_send_nibble(text_char << 4);
}

/**
 * Loops through standard string character pointer memory arrays
 */
void lcd_print(unsigned char *str) {
    while(*str) {
        lcd_char(*str++);
    }
}


/**
 * Specialized 4-Bit initialization protocol for the HD44780 controller core
 */
void lcd_init(void) {
    hold_ms(20);      // Wait for internal LCD power rails to stabilize
	
		RS = 0;
    
    // Device structural wake-up sequence
    lcd_send_nibble(0x30);
    hold_ms(5);
    lcd_send_nibble(0x30);
    hold_ms(1);
    lcd_send_nibble(0x30);
    
    // Step 1: Force HD44780 interface explicitly into 4-bit mode execution
    lcd_send_nibble(0x20); 
    
    // Step 2: Now that it runs in 4-bit mode, issue full 8-bit configurations
    lcd_cmd(0x28);    // Function Set: 4-bit mode, 2 display lines, 5x7 font layout
    lcd_cmd(0x0C);    // Display Control: Turn display ON, completely hide cursor line
    lcd_cmd(0x06);    // Entry Mode: Set cursor auto-increment rightward
    lcd_cmd(0x01);    // Clear Display: Flush DDRAM and home cursor position
    hold_ms(5);       // Give clear execution command extra breathing time
}

