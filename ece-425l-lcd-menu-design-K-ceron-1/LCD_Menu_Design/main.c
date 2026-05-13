/*
 * @file main.c
 *
 * @brief Main source code for the LCD Menu Design program.
 *
 * This file contains the main entry point and function definitions for the LCD Menu Design program.
 * It interfaces with the following:
 *	- EduBase Board LEDs (LED0 - LED3)
 *	- EduBase Board 16x2 Liquid Crystal Display (LCD)
 *  - PMOD ENC Module (Rotary Encoder)
 *
 * @note For more information regarding the LCD, refer to the HD44780 LCD Controller Datasheet.
 * Link: https://www.sparkfun.com/datasheets/LCD/HD44780.pdf
 *
 * @author
 */

#include "TM4C123GH6PM.h"

#include "SysTick_Delay.h"
#include "EduBase_LCD.h"

#include "PMOD_ENC.h"
#include "Timer_0A_Interrupt.h"

//after task 5
#include "GPIO.h"
#define MAX_COUNT 7

//#define MAX_COUNT 15	

static uint8_t state = 0;
static uint8_t last_state = 0;
static uint8_t pmod_enc_btn_pressed = 0;
static int prev_main_menu_counter = 0xFF;
static int main_menu_counter = 0;

void PMOD_ENC_Task(void);
void Display_Main_Menu(int main_menu_state);
void Process_Main_Menu_Selection(void);

int main(void)
{
	//Initialize the SysTick timer used to provide blocking delay functions
	SysTick_Delay_Init();
	
	//Initialize the 16x2 LCD on the EduBase Board
	EduBase_LCD_Init();
	
	//Create custome characters on the LCD
	EduBase_LCD_Create_Custom_Character(HEART_SHAPE_LOCATION, heart_shape);
	EduBase_LCD_Create_Custom_Character(RIGHT_ARROW_LOCATION, right_arrow);
	
	//Initialize the LEDs on the EduBase board
	EduBase_LEDs_Init();
	
	//Initialize the PMOD ENC (rotary Encoder) module
	PMOD_ENC_Init();
	
	//Initialize Timer 0A to generate periodic interrupts every 1 ms
	// and read the state of the PMOD ENC module
	Timer_0A_Interrupt_Init(&PMOD_ENC_Task);

	//Read the state of the PMOD ENC mdule and assign the value to last_state
	last_state = PMOD_ENC_Get_State();
	
	
	while(1)
	{
		/*
		EduBase_LCD_Set_Cursor(0,0);
		EduBase_LCD_Display_String("LCD TEST");
		
		EduBase_LCD_Set_Cursor(0, 1);
		EduBase_LCD_Display_Integer(123456789);
		
		SysTick_Delay1ms(100);
		*/
		// Previous code segments can stay for PART 2
		/*
		for(int i = 0; i < 7; i++)
		{
			EduBase_LCD_Scroll_Display_Right();
			SysTick_Delay1ms(200);
		}
		
		for (int i = 0; i < 7; i++)
		{
			EduBase_LCD_Scroll_Display_Left();
		SysTick_Delay1ms(200);
		}
		*/
		
		//Comment out the previous Code for PART 3
		/*
			EduBase_LCD_Set_Cursor(0,0);
			EduBase_LCD_Display_String("CURSOR");
			
			EduBase_LCD_Set_Cursor(6,0);
			EduBase_LCD_Enable_Cursor();
			EduBase_LCD_Enable_Cursor_Blink();
			
			SysTick_Delay1ms(500);
		*/
		
		//Comment out the previous code section for PART 4
		/*
		EduBase_LCD_Display_Heart();
		SysTick_Delay1ms(500);
		*/
		
		//Comment out the previous section for PART 5
		//*
		if(prev_main_menu_counter != main_menu_counter)
		{
			EduBase_LCD_Clear_Display();
			Display_Main_Menu(main_menu_counter);
			prev_main_menu_counter = main_menu_counter;
		}
		
		//EduBase_LCD_Set_Cursor(0,0);
		//EduBase_LCD_Display_Integer(main_menu_counter);
		Process_Main_Menu_Selection();
		SysTick_Delay1ms(100);
		//*/
	}
}

void PMOD_ENC_Task(void)
{
	state = PMOD_ENC_Get_State();
	
	if(PMOD_ENC_Button_Read(state) && !PMOD_ENC_Button_Read(last_state))
	{
		pmod_enc_btn_pressed = 1;
	}
	
		if (main_menu_counter < 0)
		{
			main_menu_counter = 0;
		}
		else if(main_menu_counter > MAX_COUNT)
		{
			main_menu_counter = MAX_COUNT;
		}
		else
		{
			main_menu_counter = main_menu_counter + PMOD_ENC_Get_Rotation(state, last_state);
		}
	last_state = state;
}
void Display_Main_Menu(int main_menu_state)
{
	switch(main_menu_state)
	{
		case 0x00:
		{
			EduBase_LCD_Set_Cursor(0,0);
			EduBase_LCD_Send_Data(0x03);
			EduBase_LCD_Set_Cursor(1, 0);
			EduBase_LCD_Display_String("Turn OFF LEDS");
			EduBase_LCD_Set_Cursor(1,1);
			EduBase_LCD_Display_String("TURN ON LEDS");
			break;
		}
		
		case 0x01:
		{
			EduBase_LCD_Set_Cursor(0,1);
			EduBase_LCD_Send_Data(0x03);
			EduBase_LCD_Set_Cursor(1,0);
			EduBase_LCD_Display_String("Turn OFF LEDS");
			EduBase_LCD_Set_Cursor(1,1);
			EduBase_LCD_Display_String("TURN ON LEDS");
			break;
		}
		
		case 0x02:
		{
			EduBase_LCD_Set_Cursor(0,0);
			EduBase_LCD_Send_Data(0x03);
			EduBase_LCD_Set_Cursor(1,0);
			EduBase_LCD_Display_String("TURN ON LEDS");
			EduBase_LCD_Set_Cursor(1,1);
			EduBase_LCD_Display_String("FLASH LEDS");
			break;
		}
		
		case 0x03:
		{
			EduBase_LCD_Set_Cursor(0,1);
			EduBase_LCD_Send_Data(0x03);
			EduBase_LCD_Set_Cursor(1,0);
			EduBase_LCD_Display_String("TURN ON LEDS");
			EduBase_LCD_Set_Cursor(1,1);
			EduBase_LCD_Display_String("FLASH LEDS");
			break;
		}
		
		case 0x04:
		{
			EduBase_LCD_Set_Cursor(0,0);
			EduBase_LCD_Send_Data(0x03);
			EduBase_LCD_Set_Cursor(1,0);
			EduBase_LCD_Display_String("FLASH LEDS");
			EduBase_LCD_Set_Cursor(1,1);
			EduBase_LCD_Display_String("HEART SEQUENCE");
			break;
		}
		
		case 0x05:
		{
			EduBase_LCD_Set_Cursor(0,1);
			EduBase_LCD_Send_Data(0x03);
			EduBase_LCD_Set_Cursor(1,0);
			EduBase_LCD_Display_String("FLASH LEDS");
			EduBase_LCD_Set_Cursor(1,1);
			EduBase_LCD_Display_String("HEART SEQUENCE");
			break;
		}
		
		case 0x06:
		{
			EduBase_LCD_Set_Cursor(0,0);
			EduBase_LCD_Send_Data(0x03);
			EduBase_LCD_Set_Cursor(1,0);
			EduBase_LCD_Display_String("HEART SEQUENCE");
			EduBase_LCD_Set_Cursor(1,1);
			EduBase_LCD_Display_String("DISPLAY INFO");
			break;
		}
		
		case 0x07:
		{
			EduBase_LCD_Set_Cursor(0,1);
			EduBase_LCD_Send_Data(0x03);
			EduBase_LCD_Set_Cursor(1,0);
			EduBase_LCD_Display_String("HEART SEQUENCE");
			EduBase_LCD_Set_Cursor(1,1);
			EduBase_LCD_Display_String("DISPLAY INFO");
			break;
		}
	}
}

void Process_Main_Menu_Selection(void)
{
	if (pmod_enc_btn_pressed ==1)
	{
		pmod_enc_btn_pressed = 0;
		prev_main_menu_counter = 0xFF;
		
		switch(main_menu_counter)
		{
			case 0x00:
			{
				EduBase_LEDs_Output(EDUBASE_LED_ALL_OFF);
				break;
			}
			
			case 0x01:
			{
				EduBase_LEDs_Output(EDUBASE_LED_ALL_ON);
				break;
			}
			
			case 0x02:
			{
				EduBase_LEDs_Output(EDUBASE_LED_ALL_ON);
				break;
			}
			
			case 0x03:
			{
				/*
				EduBase_LCD_Enable_Display();
				EduBase_LCD_Clear_Display();
				
				EduBase_LCD_Set_Cursor(0,0);
				EduBase_LCD_Display_String("DISPLAY");
				
				EduBase_LCD_Set_Cursor(0, 1);
				EduBase_LCD_Display_String("TEST");
				
				SysTick_Delay1ms(3000);
				EduBase_LCD_Clear_Display();
				*/
				
				for(int i = 0; i<6; ++i)
				{
					EduBase_LEDs_Output(EDUBASE_LED_ALL_ON);
					SysTick_Delay1ms(100);
					EduBase_LEDs_Output(EDUBASE_LED_ALL_OFF);
					SysTick_Delay1ms(100);
				}
				break;
			}
			
			case 0x04:
			{
				for(int i = 0; i<6; ++i)
				{
					EduBase_LEDs_Output(EDUBASE_LED_ALL_ON);
					SysTick_Delay1ms(100);
					EduBase_LEDs_Output(EDUBASE_LED_ALL_OFF);
					SysTick_Delay1ms(100);
				}
				break;
			}
			
			case 0x05:
			{
	

					
				
				for (int i = 0; i < 15; ++i)
					{	
						EduBase_LCD_Display_Heart(i,0);
						SysTick_Delay1ms(200);
					}
					for (int i = 15; i > 0; --i)
					{
							
						EduBase_LCD_Display_Heart(i,1);
						SysTick_Delay1ms(200);
					}
			
					
					
				break;
			}
			
			case 0x06:
			{
					for (int i = 0; i < 15; ++i)
					{	
						EduBase_LCD_Display_Heart(i,0);
						SysTick_Delay1ms(200);
					}
					for (int i = 15; i > 0; --i)
					{
							
						EduBase_LCD_Display_Heart(i,1);
						SysTick_Delay1ms(200);
					}
					break;
			}
			
			
			case 0x07:
			{
				
				EduBase_LCD_Enable_Display();
				EduBase_LCD_Clear_Display();
				
				EduBase_LCD_Set_Cursor(0,0);
				EduBase_LCD_Display_String("KEVIN");
				
				EduBase_LCD_Set_Cursor(0, 1);
				EduBase_LCD_Display_String("CERON");
				
				SysTick_Delay1ms(3000);
				EduBase_LCD_Clear_Display();
				
				break;
			}
		}
	}
}