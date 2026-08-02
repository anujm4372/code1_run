#include "main.h"


void mode_selection(void)
{
	flag_btn_mode_pressed = FALSE;
	AUTO_MODE_LED1 = 1;
	TRANS_MODE_LED2 = 1;
	CLICHE_MODE_LED3 = 1;  //TURNING ON THE LED 
	PROD_MODE_LED4 = 1;
		
	if(flag_btn_mode_selection == CondiionAuto)
	{
		// turning ON the led and function for it select
		AUTO_MODE_LED1 = 0;
	}
	else if(flag_btn_mode_selection == CondiionTrans)
	{
		// turning ON the led and function for it select
		TRANS_MODE_LED2 = 0;
	}
	else if(flag_btn_mode_selection == CondiionCliche)
	{
		// turning ON the led and function for it select
		CLICHE_MODE_LED3 = 0;  //TURNING ON THE LED 		
	}
	else if(flag_btn_mode_selection == CondiionProd)
	{
		// turning ON the led and function for it select
		PROD_MODE_LED4 = 0;
	}	
}

	
void prod_mode_run(void)
{
		// OFF BECAUSE WHEN RELAY IS OFF IT WILL COME TO ITS POSITION HOME POSITION
		if((flag_sensor_2_triggered) && (flag_sensor_3green_triggered)) // if back ward sensor is ON
		{
			reset_sensor_flags();
			relay1_move_output = 1; // to turning off the relay
			while(!(flag_sensor_1_triggered) && interrupt_button_exit);
		}
		else if (flag_sensor_4blue_triggered || flag_sensor_5_triggered)
		{
			reset_sensor_flags();
			relay2_move_output = 1; // to go back up side its home position
			while((!flag_sensor_3green_triggered) && interrupt_button_exit);
		}
		else
		{
			if(flag_sensor_3green_triggered && flag_sensor_1_triggered)
			{	
				reset_sensor_flags();
				relay2_move_output = 0;
				while(!(flag_sensor_5_triggered) && interrupt_button_exit);
				reset_sensor_flags();
				relay2_move_output = 1;
				while(!(flag_sensor_3green_triggered) && interrupt_button_exit);
			}		
		}
		// Clean up state completely so START can be pressed again cleanly
		reset_sensor_flags();          // Flush old sensor triggers
		flag_btn_start_pressed = FALSE; // Mark system idle
		flag_btn_stop_pressed = TRUE;   // Re-arm stop state
		interrupt_button_exit = FALSE;  // Lock exit flag for next cycle
		start_button_led = 1;           // Turn OFF START LED (1 = OFF)
}


void cliche_mode_run(void)
{
	
	// WHEN FORWARD SENSOR IS ON THEN IT WILL EXECUTE CONDITION AND TURN BACK TO ITS CLICHE MODE POSTION
	if(flag_sensor_1_triggered)  
	{
		if((flag_sensor_3green_triggered))
		{
			reset_sensor_flags();
			relay1_move_output = 0;
			while(interrupt_button_exit && !(flag_sensor_2_triggered));
		}	
		else 
		{
			reset_sensor_flags();
			relay2_move_output = 1; // turn off up and down the relay then do any thing
			while(!(flag_sensor_3green_triggered) && interrupt_button_exit);
		}		
	}
	else if (flag_btn_start_pressed && flag_sensor_3green_triggered && flag_sensor_2_triggered)
	{
		reset_sensor_flags();
		relay2_move_output = 0;		
		while(!(flag_sensor_4blue_triggered) && interrupt_button_exit);
		reset_sensor_flags();
		relay2_move_output = 1;
		while(!(flag_sensor_3green_triggered) && interrupt_button_exit);
		
	}
	
	// Clean up state completely so START can be pressed again cleanly
	reset_sensor_flags();
	flag_btn_start_pressed = FALSE;
	flag_btn_stop_pressed = TRUE;
	interrupt_button_exit = FALSE;
	start_button_led = 1; // Turn OFF START LED (1 = OFF)
}

void trans_mode_run(void)
{

	while(interrupt_button_exit && flag_btn_start_pressed)
	{				
		// when 3 or up side sensor is ON then it will do anything 
		if(flag_sensor_3green_triggered)
		{
			if(flag_sensor_1_triggered)
			{
				reset_sensor_flags();
				relay1_move_output = 0; // to turn ON the relay
				while(!(flag_sensor_2_triggered) && interrupt_button_exit);
				reset_sensor_flags();
				relay1_move_output = 1; // to turn OFF the relay	
				while((!(flag_sensor_1_triggered)) && (interrupt_button_exit));	
			}
			else
			{
				reset_sensor_flags();
				relay1_move_output = 1;
				while((!(flag_sensor_1_triggered)) && (interrupt_button_exit));		
			}
		}
		else
		{
			reset_sensor_flags();
			relay2_move_output = 1;
			while(interrupt_button_exit && !(flag_sensor_3green_triggered));
		}
	}
	reset_sensor_flags();
	flag_btn_start_pressed = FALSE;
	flag_btn_stop_pressed = TRUE;
	interrupt_button_exit = FALSE;
	start_button_led = 1; // Turn OFF START LED (1 = OFF)
}

void auto_mode_run(void)
{
	
}

void reset_sensor_flags(void)
{
    flag_sensor_1_triggered = 0;
    flag_sensor_2_triggered = 0;
    flag_sensor_3green_triggered = 0;
    flag_sensor_4blue_triggered = 0;
    flag_sensor_5_triggered = 0;
}


