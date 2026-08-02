
#ifndef MAIN_H
#define MAIN_H

#include <intrins.h> // Required for the hardware _nop_() delay function

// 1. Manually map the Special Function Registers (Keil C51 Syntax)
sfr P0 = 0x80;
sfr P1   = 0x90;  // Port 1 hardware address
sfr P2  = 0xA0;
sfr P3 = 0xB0;        // Port 3 Base Address
sfr TMOD = 0x89;  // Timer Mode register
sfr TCON = 0x88;  // Timer Control register
sfr TH0  = 0x8C;  // Timer 0 High Byte
sfr TL0  = 0x8A;  // Timer 0 Low Byte

// 2. Manually map the specific control bits within the SFRs
sbit LED = P3^4;   // Pin 0 of Port 1
sbit TR0 = TCON^4; // Timer 0 Run control bit (1 = Start, 0 = Stop)
sbit TF0 = TCON^5; // Timer 0 Overflow flag (Hardware sets to 1 on rollover)

sbit ET0 = 0xA9; // Interrupt Enable Register bit for Timer 0
sbit EA  = 0xAF; // Global Interrupt Enable bit

// 3. Map your new EEPROM communication pins on Port 1
sbit SCL = P1^0;   // Pin 1 (Serial Clock Line)
sbit SDA = P1^1;   // Pin 2 (Serial Data Line)

// INPUT SENSOR
sbit SENSOR_PIN_0BROWN = P0^0;
sbit SENSOR_PIN_1ORANGE = P0^1;
sbit SENSOR_PIN_2YELLOW = P0^2;
sbit SENSOR_PIN_3GREEN = P0^3;
sbit SENSOR_PIN_4BLUE = P0^4;
sbit SENSOR_PIN_5PURPLE = P0^5;
sbit SENSOR_PIN_6GREY = P0^6;
sbit SENSOR_PIN_7WHITE = P0^7;


// OUTPUT LED
sbit AUTO_MODE_LED1 = P3^4;
sbit TRANS_MODE_LED2 = P3^5;
sbit CLICHE_MODE_LED3 = P3^6;
sbit PROD_MODE_LED4 = P3^7;


//temp input check for port-->2 output used
sbit program_led = P2^7;


// 4. Map the control line bits exactly to your layout specification
sbit RS = P3^0;       // Register Select (Pin 10)
sbit E  = P3^3;       // Enable Pulse (Pin 13)

//RELAY OUTPUT
sbit relay1_move_output = P2^0;
sbit relay2_move_output = P2^1;
sbit relay3_move_output = P2^2;

//BUTTON STATUS
sbit button_upward_input = P2^6;
//sbit button_downward_input = 
sbit button_start_input = P1^2;
sbit button_stop_input = P1^3;
sbit button_mode_input = P3^1;

sbit start_button_led = P2^5;


//Global Declaration

// Event flags set inside ISR (volatile required for interrupt variables)
extern volatile bit flag_btn_start_pressed;
extern volatile bit flag_btn_stop_pressed;
extern volatile bit flag_btn_up_pressed;
extern volatile bit flag_btn_mode_pressed;
extern volatile unsigned char flag_btn_mode_selection;

// Sensor Latched Flags (1 = Triggered, 0 = Idle)
extern volatile bit flag_sensor_1_triggered;
extern volatile bit flag_sensor_2_triggered;
extern volatile bit flag_sensor_3green_triggered;
extern volatile bit flag_sensor_4blue_triggered;
extern volatile bit flag_sensor_5_triggered;

extern volatile bit interrupt_button_exit;



extern unsigned long counter_address_memory;
//extern unsigned long counter;

/**
 * Holds execution for a specified number of milliseconds.
 * This math accurately targets a standard 11.0592 MHz crystal oscillator.
 */
 
#define TRUE 1
#define FALSE 0

 
 //function declaration
void hold_ms(unsigned int ms);
void timer0_init_isr(void);
 
 //lcd
void lcd_send_nibble(unsigned char nibble);
void lcd_cmd(unsigned char cmd);
void lcd_char(unsigned char text_char);
void lcd_print(unsigned char *str);
void lcd_init(void);
 
 // EEPROM Functions
void i2c_init(void);
void eeprom_write(unsigned char cell_address, unsigned char data_value);
unsigned char eeprom_read(unsigned char cell_address);

void eeprom_write_uint32_t(unsigned char cell_address, unsigned long data_value);
unsigned long eeprom_read_uint32_t(unsigned char cell_address);

//function_definition.c
void mode_selection(void);
void auto_mode_run(void);
void trans_mode_run(void);
void cliche_mode_run(void);
void prod_mode_run(void);
void reset_sensor_flags(void);

enum MyModeCheckConditon
{
	CondiionAuto = 1,CondiionTrans = 2,CondiionCliche = 3,CondiionProd = 4
};


#endif