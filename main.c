
#include "main.h"



void main(void) 
{
	timer0_init_isr(); // Start interrupt-driven button sampling
	i2c_init();
	lcd_init();       // Run hardware bootstrap sequence
	reset_sensor_flags();
	//Initial set to auto mode whenever the machine is start
	flag_btn_mode_selection = CondiionAuto;
	mode_selection();
	
	lcd_cmd(0x80);
	lcd_print("FUTUTRE PRINTING");
		
	relay2_move_output = 1; // relay_up and down the cylinder
	while(!(flag_sensor_3green_triggered));
	//relay3_move_output = 1; not work on this right now
	
	relay1_move_output = 1; // when relay 1 is off cylinder comes to foward direction
	while(!(flag_sensor_1_triggered));
	
	
	flag_btn_stop_pressed = TRUE;	
	flag_btn_mode_pressed = FALSE;
	flag_btn_start_pressed = FALSE;
			
	while(1)
	{
			//Whenever mode button is pressed and also first stop buton is pressed then it will work 
			//Work is for selecton of production type

			// it is default condition because start button is pressed
			if (flag_btn_start_pressed == TRUE)
			{ 
				//for running infinite time when the mode selection is done also there is no interrupt of any button
					switch (flag_btn_mode_selection) // its value is changed as per the mode selection of the button
					{
						case CondiionAuto: 
							
						break;
						
						case CondiionTrans:
							trans_mode_run();
							
						break;
						
						case CondiionCliche:
							cliche_mode_run();
							
						break;
						
						case CondiionProd:
							prod_mode_run();
							
						break;	
					}						
				
			}

	}
	
}