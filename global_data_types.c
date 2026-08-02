#include "main.h"
/*

struct user_data_function1
{
	unsigned char f1:1;
	
	
};

*/

unsigned long counter_address_memory = 0x05;


// used for 
volatile bit flag_btn_start_pressed = 0;
volatile bit flag_btn_stop_pressed  = 0;
volatile bit flag_btn_up_pressed    = 0;
volatile bit flag_btn_mode_pressed = 0;
volatile unsigned char flag_btn_mode_selection = 1; //for changing its value when mode button is pressed and stop button is also pressed once a time

// Global bit declarations for the first 5 sensors
volatile bit flag_sensor_1_triggered;
volatile bit flag_sensor_2_triggered;
volatile bit flag_sensor_3green_triggered;
volatile bit flag_sensor_4blue_triggered;
volatile bit flag_sensor_5_triggered;

volatile bit interrupt_button_exit; // for all while exit
