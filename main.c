
// PIC24FJ128GB202 Configuration Bit Settings

// 'C' source line config statements

// CONFIG4
#pragma config DSWDTPS = DSWDTPS1F      // Deep Sleep Watchdog Timer Postscale Select bits (1:68719476736 (25.7 Days))
#pragma config DSWDTOSC = LPRC          // DSWDT Reference Clock Select (DSWDT uses LPRC as reference clock)
#pragma config DSBOREN = OFF            // Deep Sleep BOR Enable bit (DSBOR Disabled)
#pragma config DSWDTEN = OFF            // Deep Sleep Watchdog Timer Enable (DSWDT Disabled)
#pragma config DSSWEN = OFF             // DSEN Bit Enable (Deep Sleep operation is always disabled)
#pragma config PLLDIV = DISABLED        // USB 96 MHz PLL Prescaler Select bits (PLL Disabled)
#pragma config I2C1SEL = DISABLE        // Alternate I2C1 enable bit (I2C1 uses SCL1 and SDA1 pins)
#pragma config IOL1WAY = OFF            // PPS IOLOCK Set Only Once Enable bit (The IOLOCK bit can be set and cleared using the unlock sequence)

// CONFIG3
#pragma config WPFP = WPFP127           // Write Protection Flash Page Segment Boundary (Page 127 (0x1FC00))
#pragma config SOSCSEL = ON             // SOSC Selection bits (SOSC circuit selected) 
#pragma config WDTWIN = PS25_0          // Window Mode Watchdog Timer Window Width Select (Watch Dog Timer Window Width is 25 percent)
#pragma config PLLSS = PLL_FRC          // PLL Secondary Selection Configuration bit (PLL is fed by the on-chip Fast RC (FRC) oscillator)
#pragma config BOREN = OFF              // Brown-out Reset Enable (Brown-out Reset Disabled)
#pragma config WPDIS = WPDIS            // Segment Write Protection Disable (Disabled)
#pragma config WPCFG = WPCFGDIS         // Write Protect Configuration Page Select (Disabled)
#pragma config WPEND = WPENDMEM         // Segment Write Protection End Page Select (Write Protect from WPFP to the last page of memory)

// CONFIG2
#pragma config POSCMD = NONE            // Primary Oscillator Select (Primary Oscillator Disabled)
#pragma config WDTCLK = FRC             // WDT Clock Source Select bits (WDT uses 31 kHz source from FRC when active in Windowed WDT)
#pragma config OSCIOFCN = ON            // OSCO Pin Configuration (OSCO/CLKO/RA3 functions as port I/O (RA3))
#pragma config FCKSM = CSECMD           // Clock Switching and Fail-Safe Clock Monitor Configuration bits (Clock switching is enabled, Fail-Safe Clock Monitor is disabled)
#pragma config FNOSC = FRCDIV           // Initial Oscillator Select (Fast RC Oscillator with Postscaler (FRCDIV))
#pragma config ALTRB6 = APPEND          // Alternate RB6 pin function enable bit (Append the RP6/ASCL1/PMPD6 functions of RB6 to RA1 pin functions)
#pragma config ALTCMPI = CxINC_RB       // Alternate Comparator Input bit (C1INC is on RB13, C2INC is on RB9 and C3INC is on RA0)
#pragma config WDTCMX = WDTCLK          // WDT Clock Source Select bits (WDT clock source is determined by the WDTCLK Configuration bits)
#pragma config IESO = ON                // Internal External Switchover (Enabled)

// CONFIG1
#pragma config WDTPS = PS32768          // Watchdog Timer Postscaler Select (1:32,768)
#pragma config FWPSA = PR128            // WDT Prescaler Ratio Select (1:128)
#pragma config WINDIS = OFF             // Windowed WDT Disable (Standard Watchdog Timer)
#pragma config FWDTEN = OFF             // Watchdog Timer Enable (WDT disabled in hardware; SWDTEN bit disabled)
#pragma config ICS = PGx1               // Emulator Pin Placement Select bits (Emulator functions are shared with PGEC1/PGED1)
#pragma config LPCFG = OFF              // Low power regulator control (Disabled - regardless of RETEN)
#pragma config GWRP = OFF               // General Segment Write Protect (Write to program memory allowed)
#pragma config GCP = OFF                // General Segment Code Protect (Code protection is disabled)
#pragma config JTAGEN = OFF             // JTAG Port Enable (Disabled)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.

#include <xc.h>


#include "data.c"

unsigned int random_values[16] = {
	0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000,
};

unsigned char random_read = 0, random_write = 8;

void RequestRandom()
{
	random_write++;
	if (random_write >= 16) random_write = 0;
	
	// Request random number
	CRYCONLbits.CRYGO = 1;
	while (CRYCONLbits.CRYGO == 1) { }
	random_values[random_write] = CRYTXTA;
};

unsigned int ReturnRandom()
{
	random_read++;
	if (random_read >= 16) random_read = 0;
	return random_values[random_read];
};

void InitRandom()
{
	// Turn cryptography mode on for random number generation
	CRYCONLbits.CRYON = 1;
	CRYCONLbits.OPMOD = 0xA;

	// Request random numbers
	for (int i=0; i<16; i++)
	{
		RequestRandom();
	}
};

void SendReset()
{  
    LATBbits.LATB13 = 1; // CS high
    
    LATBbits.LATB15 = 0; // RESET low
    
    for (unsigned int i=0; i<65000; i++) { } // delay
    
    LATBbits.LATB15 = 1; // RESET high
    
    for (unsigned int i=0; i<65000; i++) { } // delay
};

void SendCommand(unsigned char val)
{
    LATBbits.LATB14 = 0; // A0 low
    
    LATBbits.LATB13 = 0; // CS low
    
    SPI1BUFL = val; // transfer
    
    while (SPI1STATLbits.SPIRBF == 0) { } // wait to finish
    
    SPI1BUFL; // dummy read
    
    LATBbits.LATB13 = 1; // CS high
};

void SendData(unsigned char val)
{
    LATBbits.LATB14 = 1; // A0 high
    
    LATBbits.LATB13 = 0; // CS low
    
    SPI1BUFL = val; // transfer
    
    while (SPI1STATLbits.SPIRBF == 0) { } // wait to finish
    
    SPI1BUFL; // dummy read
    
    LATBbits.LATB13 = 1; // CS high
};

void ClearScreen()
{
    SendCommand(0xA4); // normal display

    for (unsigned int i=0; i<8; i++)
    {
        SendCommand(0xB0 | i); // page 0
        SendCommand(0x10); // high nibble 0
        SendCommand(0x00); // low nibble 0

        for (unsigned int i=0; i<128; i++)
        {
            SendData(0x00);
        }
    }
};

unsigned int cursor_option = 0;
unsigned int cursor_enabled = 0;
signed int cursor_sect_x = 0;
signed int cursor_sect_y = 0;
signed int cursor_next_x = 0;
signed int cursor_next_y = 0;

const unsigned char cursor_images[8] = {
	0xFF, 0xC3, 0x81, 0x99, 0x99, 0x81, 0xC3, 0xFF
};

void ClearCursor()
{
	SendCommand(0xA4); // normal display

	SendCommand(0xB0 | ((cursor_sect_y << 1) + 3));
	SendCommand(0x10 | (((cursor_sect_x << 4) + 12) >> 4));
	SendCommand(0x00 | (((cursor_sect_x << 4) + 12) & 0x0F));

	for (int i=0; i<8; i++)
	{
		SendData(0x00);
	}
};

void DrawCursor()
{
	if (cursor_enabled > 0)
	{
		SendCommand(0xA4); // normal display

		SendCommand(0xB0 | ((cursor_sect_y << 1) + 3));
		SendCommand(0x10 | (((cursor_sect_x << 4) + 12) >> 4));
		SendCommand(0x00 | (((cursor_sect_x << 4) + 12) & 0x0F));

		for (int i=0; i<8; i++)
		{
			SendData(cursor_images[i]);
		}
	}
};

unsigned int neko_behavior = 0;
unsigned int neko_change = 0;
unsigned int neko_switch = 0;
unsigned int neko_random = 0;
unsigned int neko_frame = 0;
unsigned int neko_animation = 0;
unsigned int neko_variable = 0;
signed int neko_pos_x = 0;
signed int neko_pos_y = 0;
signed int neko_min_x = 0;
signed int neko_min_y = 0;
signed int neko_max_x = 32;
signed int neko_max_y = 32;
signed int neko_target_x = 0;
signed int neko_target_y = 0;
signed int neko_circle_x = 32;
signed int neko_circle_y = 16;
signed int neko_bounds_x = 64;
signed int neko_move_speed = 2;
signed int neko_anim_speed = 8;
signed int neko_tired = 0;
signed int neko_hungry = 0;
signed int neko_bored = 0;

unsigned char neko_circle_pos[16] = {
	32, 10,
	22, 0,
	10, 0,
	0, 10,
	0, 22,
	10, 32,
	22, 32,
	32, 22,
};

void MoveNeko()
{
	neko_tired++;
	if (neko_tired > 2000) neko_tired = 2000;

	neko_hungry++;
	if (neko_hungry > 2000) neko_hungry = 2000;

	neko_bored++;
	if (neko_bored > 2000) neko_bored = 2000;

	if (neko_change > 0) // ready to change animations
	{
		neko_switch = 0;

		neko_random++;
	
		if (neko_random > 32) // lingers on current animation
		{
			RequestRandom();
			if (((ReturnRandom() & 0x01FF) - 32) < neko_random)
			{
				neko_switch = 1; // ready to switch animations 
			}
		}
	}
	else
	{
		neko_switch = 0;

		neko_random = 0;
	}

	if (neko_tired > 1000)
	{
		if (neko_switch > 0)
		{
			neko_behavior = 1; // sleep
			neko_variable = 0;
			neko_random = 0;
			neko_change = 0;
		}
	}
	else if (cursor_enabled > 0 && cursor_option == 1 && neko_hungry > 250 && 
		((neko_tired < 1000 && neko_behavior != 1) || (neko_tired < 500 && neko_behavior == 1)))
	{
		if (neko_change > 0 || neko_behavior <= 3 || neko_behavior == 9 || neko_behavior >= 10)
		{
			neko_target_x = (cursor_sect_x << 4);
			neko_target_y = (cursor_sect_y << 4);

			neko_behavior = 9; // run to food (now something there)
			neko_variable = 1;
			neko_random = 0;
			neko_change = 0;
		}
	}
	else if (neko_hungry > 1000)
	{
		if (neko_switch > 0)
		{
			RequestRandom();
			neko_target_x = 127;
			while (neko_target_x > 32)
			{
				neko_target_x = ((ReturnRandom() & 0x03) << 4);
			}

			RequestRandom();
			neko_target_y = 127;
			while (neko_target_y > 32)
			{
				neko_target_y = ((ReturnRandom() & 0x03) << 4);
			}

			neko_behavior = 9; // run to food (but nothing there)
			neko_variable = 0;
			neko_random = 0;
			neko_change = 0;
		}
	}
	else if (cursor_enabled > 0 && cursor_option == 0 && 
		((neko_hungry < 1000 && neko_behavior != 9) || (neko_hungry < 500 && neko_behavior == 9)) &&
		((neko_tired < 1000 && neko_behavior != 1) || (neko_tired < 500 && neko_behavior == 1)))
	{
		if (neko_change > 0 || neko_behavior <= 3 || neko_behavior == 8 || neko_behavior >= 10)
		{
			neko_target_x = (cursor_sect_x << 4);
			neko_target_y = (cursor_sect_y << 4);

			neko_behavior = 8; // run to play
			neko_variable = 0;
			neko_random = 0;
			neko_change = 0;
		}
	}
	else if (neko_bored > 1000)
	{
		if (neko_switch > 0)
		{
			RequestRandom();
			neko_behavior = (ReturnRandom() & 0x03) + 4; // claw
			neko_variable = 0;
			neko_random = 0;
			neko_change = 0;
		}
	}
	else if (neko_bored < 250 && neko_hungry < 250 && neko_tired < 250)
	{
		if (neko_switch > 0)
		{
			neko_behavior = 10; // run in circles
			neko_variable = 0;
			neko_random = 0;
			neko_change = 0;
		}
	}
	else
	{
		if (neko_switch > 0)
		{
			RequestRandom();
			neko_variable = (ReturnRandom() & 0x07);
			if (neko_variable < 3) neko_behavior = 2; // clean
			else if (neko_variable < 6) neko_behavior = 3; // scratch
			else neko_behavior = 11; // off-screen
			neko_variable = 0;
			neko_random = 0;
			neko_change = 0;
		}
	}

	switch (neko_behavior)
	{
		case 0: // sit awake
		{
			neko_animation += neko_anim_speed;

			neko_frame = (((neko_animation >> 5) & 0x01) + 28);
			if (neko_frame != 28) neko_frame = 29;

			neko_change = 1;

			break;
		}
		case 1: // sit yawn to sleep
		{
			if (neko_variable < 32)
			{
				neko_animation += neko_anim_speed;

				neko_frame = (((neko_animation >> 5) & 0x01) + 28);
				if (neko_frame != 28) neko_frame = 31;

				neko_variable++;

				neko_change = 0;
			}
			else
			{
				neko_animation += neko_anim_speed;

				neko_frame = (((neko_animation >> 5) & 0x01) + 26);

				if (neko_tired > 500 || (neko_tired > 0 && neko_hungry < 1000))
				{
					neko_tired -= 10; // remove tired
					neko_change = 0;
				}
				else
				{
					neko_change = 1;
					neko_random = 127;
				}
			}
			
			break;
		}
		case 2: // sit clean
		{
			neko_animation += neko_anim_speed;

			neko_frame = (((neko_animation >> 5) & 0x01) + 28);
			if (neko_frame != 28) neko_frame = 30;

			neko_change = 1;

			break;
		}
		case 3: // sit scratch
		{
			neko_animation += neko_anim_speed;

			neko_frame = (((neko_animation >> 5) & 0x01) + 24);

			neko_change = 1;

			break;
		}
		case 4: // right wall to claw
		{
			if (neko_pos_x < neko_max_x) // run
			{
				neko_pos_x += neko_move_speed;

				neko_animation += neko_anim_speed;

				neko_frame = (((neko_animation >> 4) & 0x01) + 0);

				neko_change = 0;
			}
			else // claw
			{
				neko_pos_x = neko_max_x;

				neko_animation += neko_anim_speed;

				neko_frame = (((neko_animation >> 4) & 0x01) + 16);

				neko_change = 1;
			}
	
			break;
		}
		case 5: // up wall to claw
		{
			if (neko_pos_y > neko_min_y) // run
			{
				neko_pos_y -= neko_move_speed;

				neko_animation += neko_anim_speed;

				neko_frame = (((neko_animation >> 4) & 0x01) + 4);

				neko_change = 0;
			}
			else // claw
			{
				neko_pos_y = neko_min_y;

				neko_animation += neko_anim_speed;

				neko_frame = (((neko_animation >> 4) & 0x01) + 18);

				neko_change = 1;
			}

			break;
		}
		case 6: // left wall to claw
		{
			if (neko_pos_x > neko_min_x) // run
			{
				neko_pos_x -= neko_move_speed;

				neko_animation += neko_anim_speed;

				neko_frame = (((neko_animation >> 4) & 0x01) + 8);

				neko_change = 0;
			}
			else // claw
			{
				neko_pos_x = neko_min_x;

				neko_animation += neko_anim_speed;

				neko_frame = (((neko_animation >> 4) & 0x01) + 20);

				neko_change = 1;
			}

			break;
		}
		case 7: // down wall to claw
		{
			if (neko_pos_y < neko_max_y) // run
			{
				neko_pos_y += neko_move_speed;

				neko_animation += neko_anim_speed;

				neko_frame = (((neko_animation >> 4) & 0x01) + 12);

				neko_change = 0;
			}
			else // claw
			{
				neko_pos_y = neko_max_y;

				neko_animation += neko_anim_speed;

				neko_frame = (((neko_animation >> 4) & 0x01) + 22);

				neko_change = 1;
			}
		
			break;
		}
		case 8: // run to play
		{
			if (neko_pos_x < neko_target_x && neko_pos_y < neko_target_y)
			{
				neko_pos_x += (neko_move_speed >> 1);
				neko_pos_y += (neko_move_speed >> 1);

				if (neko_pos_x >= neko_target_x) neko_pos_x = neko_target_x;
				if (neko_pos_y >= neko_target_y) neko_pos_y = neko_target_y;

				neko_animation += neko_anim_speed;
				neko_frame = (((neko_animation >> 4) & 0x01) + 14);

				if (neko_bored > 0 && cursor_enabled > 0) neko_bored -= 10; // remove bored

				neko_change = 0;
			}
			else if (neko_pos_x > neko_target_x && neko_pos_y < neko_target_y)
			{
				neko_pos_x -= (neko_move_speed >> 1);
				neko_pos_y += (neko_move_speed >> 1);

				if (neko_pos_x <= neko_target_x) neko_pos_x = neko_target_x;
				if (neko_pos_y >= neko_target_y) neko_pos_y = neko_target_y;

				neko_animation += neko_anim_speed;
				neko_frame = (((neko_animation >> 4) & 0x01) + 10);

				if (neko_bored > 0 && cursor_enabled > 0) neko_bored -= 10; // remove bored

				neko_change = 0;
			}
			else if (neko_pos_x > neko_target_x && neko_pos_y > neko_target_y)
			{
				neko_pos_x -= (neko_move_speed >> 1);
				neko_pos_y -= (neko_move_speed >> 1);

				if (neko_pos_x <= neko_target_x) neko_pos_x = neko_target_x;
				if (neko_pos_y <= neko_target_y) neko_pos_y = neko_target_y;

				neko_animation += neko_anim_speed;
				neko_frame = (((neko_animation >> 4) & 0x01) + 6);

				if (neko_bored > 0 && cursor_enabled > 0) neko_bored -= 10; // remove bored

				neko_change = 0;
			}
			else if (neko_pos_x < neko_target_x && neko_pos_y > neko_target_y)
			{
				neko_pos_x += (neko_move_speed >> 1);
				neko_pos_y -= (neko_move_speed >> 1);

				if (neko_pos_x >= neko_target_x) neko_pos_x = neko_target_x;
				if (neko_pos_y <= neko_target_y) neko_pos_y = neko_target_y;

				neko_animation += neko_anim_speed;
				neko_frame = (((neko_animation >> 4) & 0x01) + 2);

				if (neko_bored > 0 && cursor_enabled > 0) neko_bored -= 10; // remove bored

				neko_change = 0;
			}
			else if (neko_pos_x < neko_target_x && neko_pos_y == neko_target_y)
			{
				neko_pos_x += neko_move_speed;
				if (neko_pos_x >= neko_target_x) neko_pos_x = neko_target_x;

				neko_animation += neko_anim_speed;
				neko_frame = (((neko_animation >> 4) & 0x01) + 0);

				if (neko_bored > 0 && cursor_enabled > 0) neko_bored -= 10; // remove bored

				neko_change = 0;
			}
			else if (neko_pos_x > neko_target_x && neko_pos_y == neko_target_y)
			{
				neko_pos_x -= neko_move_speed;
				if (neko_pos_x <= neko_target_x) neko_pos_x = neko_target_x;

				neko_animation += neko_anim_speed;
				neko_frame = (((neko_animation >> 4) & 0x01) + 8);

				if (neko_bored > 0 && cursor_enabled > 0) neko_bored -= 10; // remove bored

				neko_change = 0;
			}
			else if (neko_pos_x == neko_target_x && neko_pos_y < neko_target_y)
			{
				neko_pos_y += neko_move_speed;
				if (neko_pos_y >= neko_target_y) neko_pos_y = neko_target_y;

				neko_animation += neko_anim_speed;
				neko_frame = (((neko_animation >> 4) & 0x01) + 12);

				if (neko_bored > 0 && cursor_enabled > 0) neko_bored -= 10; // remove bored

				neko_change = 0;
			}
			else if (neko_pos_x == neko_target_x && neko_pos_y > neko_target_y)
			{
				neko_pos_y -= neko_move_speed;
				if (neko_pos_y <= neko_target_y) neko_pos_y = neko_target_y;

				neko_animation += neko_anim_speed;
				neko_frame = (((neko_animation >> 4) & 0x01) + 4);

				if (neko_bored > 0 && cursor_enabled > 0) neko_bored -= 10; // remove bored

				neko_change = 0;
			}
			else
			{
				neko_animation += neko_anim_speed;
				neko_frame = (((neko_animation >> 4) & 0x01) + 28);
				if (neko_frame != 28) neko_frame = 29;

				if (cursor_enabled > 0) neko_change = 0;
				else neko_change = 1;
			}				

			break;
		}
		case 9: // run to food
		{
			if (neko_pos_x < neko_target_x && neko_pos_y < neko_target_y)
			{
				neko_pos_x += (neko_move_speed >> 1);
				neko_pos_y += (neko_move_speed >> 1);

				if (neko_pos_x >= neko_target_x) neko_pos_x = neko_target_x;
				if (neko_pos_y >= neko_target_y) neko_pos_y = neko_target_y;

				neko_animation += neko_anim_speed;
				neko_frame = (((neko_animation >> 4) & 0x01) + 14);

				neko_change = 0;
			}
			else if (neko_pos_x > neko_target_x && neko_pos_y < neko_target_y)
			{
				neko_pos_x -= (neko_move_speed >> 1);
				neko_pos_y += (neko_move_speed >> 1);

				if (neko_pos_x <= neko_target_x) neko_pos_x = neko_target_x;
				if (neko_pos_y >= neko_target_y) neko_pos_y = neko_target_y;

				neko_animation += neko_anim_speed;
				neko_frame = (((neko_animation >> 4) & 0x01) + 10);

				neko_change = 0;
			}
			else if (neko_pos_x > neko_target_x && neko_pos_y > neko_target_y)
			{
				neko_pos_x -= (neko_move_speed >> 1);
				neko_pos_y -= (neko_move_speed >> 1);

				if (neko_pos_x <= neko_target_x) neko_pos_x = neko_target_x;
				if (neko_pos_y <= neko_target_y) neko_pos_y = neko_target_y;

				neko_animation += neko_anim_speed;
				neko_frame = (((neko_animation >> 4) & 0x01) + 6);

				neko_change = 0;
			}
			else if (neko_pos_x < neko_target_x && neko_pos_y > neko_target_y)
			{
				neko_pos_x += (neko_move_speed >> 1);
				neko_pos_y -= (neko_move_speed >> 1);

				if (neko_pos_x >= neko_target_x) neko_pos_x = neko_target_x;
				if (neko_pos_y <= neko_target_y) neko_pos_y = neko_target_y;

				neko_animation += neko_anim_speed;
				neko_frame = (((neko_animation >> 4) & 0x01) + 2);

				neko_change = 0;
			}
			else if (neko_pos_x < neko_target_x && neko_pos_y == neko_target_y)
			{
				neko_pos_x += neko_move_speed;
				if (neko_pos_x >= neko_target_x) neko_pos_x = neko_target_x;

				neko_animation += neko_anim_speed;
				neko_frame = (((neko_animation >> 4) & 0x01) + 0);

				neko_change = 0;
			}
			else if (neko_pos_x > neko_target_x && neko_pos_y == neko_target_y)
			{
				neko_pos_x -= neko_move_speed;
				if (neko_pos_x <= neko_target_x) neko_pos_x = neko_target_x;

				neko_animation += neko_anim_speed;
				neko_frame = (((neko_animation >> 4) & 0x01) + 8);

				neko_change = 0;
			}
			else if (neko_pos_x == neko_target_x && neko_pos_y < neko_target_y)
			{
				neko_pos_y += neko_move_speed;
				if (neko_pos_y >= neko_target_y) neko_pos_y = neko_target_y;

				neko_animation += neko_anim_speed;
				neko_frame = (((neko_animation >> 4) & 0x01) + 12);

				neko_change = 0;
			}
			else if (neko_pos_x == neko_target_x && neko_pos_y > neko_target_y)
			{
				neko_pos_y -= neko_move_speed;
				if (neko_pos_y <= neko_target_y) neko_pos_y = neko_target_y;

				neko_animation += neko_anim_speed;
				neko_frame = (((neko_animation >> 4) & 0x01) + 4);

				neko_change = 0;
			}
			else
			{
				if (neko_variable > 0)
				{
					neko_animation += neko_anim_speed;
					neko_frame = (((neko_animation >> 5) & 0x01) + 32);

					if (neko_hungry > 500 || (neko_hungry > 0 && neko_bored < 1000))
					{
						neko_hungry -= 10; // remove hungry
						neko_change = 0;
					}
					else
					{
						neko_change = 1;
						if (neko_random < 32) neko_random = 32;
					}
				}
				else
				{
					neko_animation += neko_anim_speed;
					neko_frame = (((neko_animation >> 4) & 0x01) + 28);
					if (neko_frame != 28) neko_frame = 29;
				
					neko_change = 1;
				}
			}

			break;
		}
		case 10: // run in circle
		{
			if (neko_pos_x == neko_target_x && neko_pos_y == neko_target_y && neko_variable < 2)
			{
				neko_variable = 2;
			}

			if (neko_variable == 0)
			{
				neko_target_x = ((neko_max_x + neko_min_x) >> 1);
				neko_target_y = ((neko_max_y + neko_min_y) >> 1);

				if (neko_pos_y > neko_target_y) // run up
				{
					neko_pos_y -= neko_move_speed;
					if (neko_pos_y <= neko_target_y) neko_pos_y = neko_target_y;

					neko_animation += neko_anim_speed;

					neko_frame = (((neko_animation >> 4) & 0x01) + 4);

					neko_change = 0;
				}
				else if (neko_pos_y < neko_target_y) // run down
				{
					neko_pos_y += neko_move_speed;
					if (neko_pos_y >= neko_target_y) neko_pos_y = neko_target_y;

					neko_animation += neko_anim_speed;

					neko_frame = (((neko_animation >> 4) & 0x01) + 12);

					neko_change = 0;
				}
				else neko_variable = 1;
			}
			else if (neko_variable == 1)
			{
				neko_target_x = (neko_max_x);
				neko_target_y = ((neko_max_y + neko_min_y) >> 1);

				if (neko_pos_x < neko_target_x) // run right
				{
					neko_pos_x += neko_move_speed;
					if (neko_pos_x >= neko_target_x) neko_pos_x = neko_target_x;

					neko_animation += neko_anim_speed;

					neko_frame = (((neko_animation >> 4) & 0x01) + 0);

					neko_change = 0;
				}
				else neko_variable = 2;
			}
			else if (neko_variable < 10) // around the circle
			{
				neko_target_x = neko_circle_pos[((neko_variable-2)<<1)+0];
				neko_target_y = neko_circle_pos[((neko_variable-2)<<1)+1];

				if (neko_pos_x < neko_target_x && neko_pos_y < neko_target_y)
				{
					neko_pos_x += (neko_move_speed >> 1);
					neko_pos_y += (neko_move_speed >> 1);

					if (neko_pos_x >= neko_target_x) neko_pos_x = neko_target_x;
					if (neko_pos_y >= neko_target_y) neko_pos_y = neko_target_y;

					neko_animation += neko_anim_speed;
					neko_frame = (((neko_animation >> 4) & 0x01) + 14);

					neko_change = 0;
				}
				else if (neko_pos_x > neko_target_x && neko_pos_y < neko_target_y)
				{
					neko_pos_x -= (neko_move_speed >> 1);
					neko_pos_y += (neko_move_speed >> 1);

					if (neko_pos_x <= neko_target_x) neko_pos_x = neko_target_x;
					if (neko_pos_y >= neko_target_y) neko_pos_y = neko_target_y;

					neko_animation += neko_anim_speed;
					neko_frame = (((neko_animation >> 4) & 0x01) + 10);

					neko_change = 0;
				}
				else if (neko_pos_x > neko_target_x && neko_pos_y > neko_target_y)
				{
					neko_pos_x -= (neko_move_speed >> 1);
					neko_pos_y -= (neko_move_speed >> 1);

					if (neko_pos_x <= neko_target_x) neko_pos_x = neko_target_x;
					if (neko_pos_y <= neko_target_y) neko_pos_y = neko_target_y;

					neko_animation += neko_anim_speed;
					neko_frame = (((neko_animation >> 4) & 0x01) + 6);

					neko_change = 0;
				}
				else if (neko_pos_x < neko_target_x && neko_pos_y > neko_target_y)
				{
					neko_pos_x += (neko_move_speed >> 1);
					neko_pos_y -= (neko_move_speed >> 1);

					if (neko_pos_x >= neko_target_x) neko_pos_x = neko_target_x;
					if (neko_pos_y <= neko_target_y) neko_pos_y = neko_target_y;

					neko_animation += neko_anim_speed;
					neko_frame = (((neko_animation >> 4) & 0x01) + 2);

					neko_change = 0;
				}
				else if (neko_pos_x < neko_target_x && neko_pos_y == neko_target_y)
				{
					neko_pos_x += neko_move_speed;
					if (neko_pos_x >= neko_target_x) neko_pos_x = neko_target_x;

					neko_animation += neko_anim_speed;
					neko_frame = (((neko_animation >> 4) & 0x01) + 0);

					neko_change = 0;
				}
				else if (neko_pos_x > neko_target_x && neko_pos_y == neko_target_y)
				{
					neko_pos_x -= neko_move_speed;
					if (neko_pos_x <= neko_target_x) neko_pos_x = neko_target_x;

					neko_animation += neko_anim_speed;
					neko_frame = (((neko_animation >> 4) & 0x01) + 8);

					neko_change = 0;
				}
				else if (neko_pos_x == neko_target_x && neko_pos_y < neko_target_y)
				{
					neko_pos_y += neko_move_speed;
					if (neko_pos_y >= neko_target_y) neko_pos_y = neko_target_y;

					neko_animation += neko_anim_speed;
					neko_frame = (((neko_animation >> 4) & 0x01) + 12);

					neko_change = 0;
				}
				else if (neko_pos_x == neko_target_x && neko_pos_y > neko_target_y)
				{
					neko_pos_y -= neko_move_speed;
					if (neko_pos_y <= neko_target_y) neko_pos_y = neko_target_y;

					neko_animation += neko_anim_speed;
					neko_frame = (((neko_animation >> 4) & 0x01) + 4);

					neko_change = 0;
				}
				else
				{
					neko_variable++;

					neko_change = 0;
				}
			}
			else if (neko_variable == 10)
			{
				neko_target_x = ((neko_max_x + neko_min_x) >> 1);
				neko_target_y = ((neko_max_y + neko_min_y) >> 1);

				if (neko_pos_y > neko_target_y) // run up
				{
					neko_pos_y -= neko_move_speed;

					neko_animation += neko_anim_speed;

					neko_frame = (((neko_animation >> 4) & 0x01) + 4);

					neko_change = 0;
				}
				else neko_variable = 11;
			}
			else
			{
				neko_animation += neko_anim_speed;
				neko_frame = (((neko_animation >> 5) & 0x01) + 28);
				if (neko_frame != 28) neko_frame = 29;

				neko_change = 1;
			}

			break;
		}
		case 11: // run off screen
		{
			if (neko_variable == 0)
			{
				if (neko_pos_x > neko_min_x - 32) // run left
				{
					neko_pos_x -= neko_move_speed;

					neko_animation += neko_anim_speed;

					neko_frame = (((neko_animation >> 4) & 0x01) + 8);

					neko_change = 0;
				}
				else neko_variable = 1;
			}
			else if (neko_variable < 32)
			{
				neko_variable++;

				RequestRandom();

				neko_pos_y = (ReturnRandom() & 0x1F); // change y position
			}
			else if (neko_variable == 32)
			{
				if (neko_pos_x < ((neko_max_x + neko_min_x) >> 1)) // run right
				{
					neko_pos_x += neko_move_speed;

					neko_animation += neko_anim_speed;

					neko_frame = (((neko_animation >> 4) & 0x01) + 0);

					neko_change = 0;
				}
				else neko_variable = 33;
			}
			else
			{
				neko_animation += neko_anim_speed;
				neko_frame = (((neko_animation >> 5) & 0x01) + 28);
				if (neko_frame != 28) neko_frame = 29;

				neko_change = 1;
			}

			break;
		}
		default:
		{
			neko_animation += neko_anim_speed;
			neko_frame = (((neko_animation >> 4) & 0x01) + 28);
			if (neko_frame != 28) neko_frame = 29;

			neko_change = 1;

			break;
		}
	}
};

void DrawNeko()
{
	unsigned int buffer;
	signed int sx, tx, ty;

	if ((neko_pos_x-4) < 0)
	{
		sx = -neko_pos_x+4;
		tx = 0;
	}
	else
	{
		sx = 0;
		tx = (neko_pos_x-4);
	}

	if ((neko_pos_y) < 0) ty = 0;
	else ty = (neko_pos_y);
	
	SendCommand(0xA4); // normal display

	for (signed int i=-1; i<5; i++)
	{
		SendCommand(0xB0 | ((ty >> 3) + i));
		SendCommand(0x10 | (tx >> 4));
		SendCommand(0x00 | (tx & 0x0F));

		for (signed int j=sx; j<40; j++)
		{
			buffer = 0x0000;
			if (j >= 4 && j < 36)
			{
				if (i > 0) buffer = (neko_images[neko_frame*128 + (i-1)*32 + (j-4)] & 0x00FF);
				if (i >= 0 && i < 4) buffer = (buffer | ((neko_images[neko_frame*128 + i*32 + (j-4)] & 0x00FF) << 8));
			}
			buffer = (buffer << ((ty & 0x07) & 0x07));
			
			if (neko_pos_x+j >= 0 && neko_pos_x+j < neko_bounds_x+4)
			{
				SendData((buffer >> 8));
			}
		}
	}
};

unsigned int clock_date_mon[3] = { 'J', 'A', 'N' }; // uses font
unsigned int clock_date_day[2] = { '0', '1' }; // uses font
unsigned int clock_digit[4] = { 0, 0, 0, 0 };
signed int clock_half = 0;
signed int clock_x = 64;
signed int clock_shift[4] = { 1, 0, 2, 1 };
signed int clock_mon = 1;
signed int clock_day = 1;
signed int clock_hour = 0;
signed int clock_min = 0;
signed int clock_sec = 0;
unsigned int clock_val = 0;
unsigned int clock_prev = 0;
unsigned int clock_add = 0;
unsigned int clock_reset = 0;
unsigned int clock_bonus = 0;
unsigned int clock_penalty = 0;
unsigned int clock_option = 0;
unsigned int clock_select = 0;
unsigned int clock_show = 0;
unsigned int clock_flip = 0;
unsigned int clock_preset[4] = { 1, 1, 0, 0 }; // month, day, hour, minute when changing

const unsigned char clock_permon[12] = {
	31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
};

const char clock_text[40] = {
	"  PLAY    FEED    TIME    FLIP    GAME  "
};

void InitClock(unsigned int month, unsigned int day, unsigned int hour, unsigned int minute)
{
	// set SOSCEN (bit 1) with proper unlock
	__builtin_write_OSCCONL(OSCCONL | 0x02);

	 // Unlock sequence (0x55 / 0xAA to NVMKEY) and set RTCWREN
    __builtin_write_RTCWEN();

    // Disable RTCC while we load the values
    RCFGCALbits.RTCEN = 0;

	// Change clock source
	//RTCPWCbits.RTCLK = 0x0; // external 32.768 kHz crystal
	RTCPWCbits.RTCLK = 0x1; // internal oscillator

    // Point to the first register (Year). RTCPTR decrements after each access.
    RCFGCALbits.RTCPTR = 3;

    RTCVAL = 0x0000;   // Year: 0x00YY
    RTCVAL = ((month << 8) | (day & 0x00FF));   // Month and Day: 0xMMDD
    RTCVAL = ((0x0000 << 8) | (hour & 0x00FF));   // Weekday and Hour: 0x0WHH
    RTCVAL = ((minute << 8) | (0x0000 & 0x00FF));   // Minute, Second: 0xMMSS

    // Enable the RTCC
    RCFGCALbits.RTCEN = 1;

    // Re-lock writes
    RCFGCALbits.RTCWREN = 0;

	// Wait for RTCSYNC bit to become zero
	while (RCFGCALbits.RTCSYNC == 1) { }
	
};

void IncClock()
{
	clock_sec++;
	if (clock_sec >= 60)
	{
		clock_sec = 0;
		clock_min++;
		if (clock_min >= 60)
		{
			clock_min = 0;
			clock_hour++;
			if (clock_hour >= 24)
			{
				clock_hour = 0;
				clock_day++;
				if (clock_day >= clock_permon[clock_mon-1])
				{
					clock_day = 1;
					clock_mon++;
					if (clock_mon >= 13)
					{
						clock_mon = 0;
					}
				}
			}
		}
	}
};

void CalcClock()
{
/*
	// method using external 32.768kHz crystal

	unsigned int buffer;

    RCFGCALbits.RTCPTR = 3;
		
	buffer = RTCVAL; // year

	buffer = RTCVAL; // month/day

	clock_mon = (buffer >> 8);
	clock_day = (buffer & 0x00FF);
		
	buffer = RTCVAL; // weekday/hour
	
	clock_hour = (buffer & 0x00FF);

	buffer = RTCVAL; // minute/second
	
	clock_min = (buffer >> 8);
	clock_sec = (buffer & 0x00FF);

	// display hours/minutes
	clock_digit[0] = (unsigned char)((clock_hour & 0x00F0)>>4);
	clock_digit[1] = (unsigned char)((clock_hour & 0x000F));
	clock_digit[2] = (unsigned char)((clock_min & 0x00F0)>>4);
	clock_digit[3] = (unsigned char)((clock_min & 0x000F));

	// display minutes/seconds
	//clock_digit[0] = (unsigned char)((clock_min & 0x00F0)>>4);
	//clock_digit[1] = (unsigned char)((clock_min & 0x000F));
	//clock_digit[2] = (unsigned char)((clock_sec & 0x00F0)>>4);
	//clock_digit[3] = (unsigned char)((clock_sec & 0x000F));

	clock_date_day[0] = (unsigned char)((clock_day & 0x00F0)>>4) + 0x30;
	clock_date_day[1] = (unsigned char)((clock_day & 0x000F)) + 0x30;

	switch (clock_mon)
	{
		case 0x01: { clock_date_mon[0] = 'J'; clock_date_mon[1] = 'A'; clock_date_mon[2] = 'N'; break; }
		case 0x02: { clock_date_mon[0] = 'F'; clock_date_mon[1] = 'E'; clock_date_mon[2] = 'B'; break; }
		case 0x03: { clock_date_mon[0] = 'M'; clock_date_mon[1] = 'A'; clock_date_mon[2] = 'R'; break; }
		case 0x04: { clock_date_mon[0] = 'A'; clock_date_mon[1] = 'P'; clock_date_mon[2] = 'R'; break; }
		case 0x05: { clock_date_mon[0] = 'M'; clock_date_mon[1] = 'A'; clock_date_mon[2] = 'Y'; break; }
		case 0x06: { clock_date_mon[0] = 'J'; clock_date_mon[1] = 'U'; clock_date_mon[2] = 'N'; break; }
		case 0x07: { clock_date_mon[0] = 'J'; clock_date_mon[1] = 'U'; clock_date_mon[2] = 'L'; break; }
		case 0x08: { clock_date_mon[0] = 'A'; clock_date_mon[1] = 'U'; clock_date_mon[2] = 'G'; break; }
		case 0x09: { clock_date_mon[0] = 'S'; clock_date_mon[1] = 'E'; clock_date_mon[2] = 'P'; break; }
		case 0x10: { clock_date_mon[0] = 'O'; clock_date_mon[1] = 'C'; clock_date_mon[2] = 'T'; break; }
		case 0x11: { clock_date_mon[0] = 'N'; clock_date_mon[1] = 'O'; clock_date_mon[2] = 'V'; break; }
		case 0x12: { clock_date_mon[0] = 'D'; clock_date_mon[1] = 'E'; clock_date_mon[2] = 'C'; break; }
		default: { clock_date_mon[0] = '?'; clock_date_mon[1] = '?'; clock_date_mon[2] = '?'; break; }
	}
*/

	// method using internal oscillator

	// retrieves the min/sec each time
	clock_val = (RTCVAL & 0x00FF);
	
	if (clock_prev != clock_val)
	{
		clock_prev = clock_val;

		// correct drift here
		// calculated 2.757078987% too slow
		// adding 7.002980627 seconds every 254 seconds
		clock_add++;
		if (clock_add >= 36)
		{
			clock_add = 0;
			IncClock();
		}
		clock_reset++;
		if (clock_reset >= 254)
		{
			clock_reset = 0;
			clock_add = 0;	
		}

		// with changes above
		// calculated 0.06650142% too slow
		// adding 0.500090678 seconds every 752 seconds
		clock_bonus++;
		if (clock_bonus >= 1504)
		{
			clock_bonus = 0;
			IncClock();
		}

		// with changes above
		// calculated 0.015199878% too fast
		// removing 0.100015197 seconds every 658 seconds
		clock_penalty++;
		if (clock_penalty >= 6580)
		{
			clock_penalty = 0;
		}
		else
		{
			IncClock();
		}	
	}

	// display hours/minutes
	clock_digit[0] = (unsigned char)(clock_hour / 10);
	clock_digit[1] = (unsigned char)(clock_hour % 10);
	clock_digit[2] = (unsigned char)(clock_min / 10);
	clock_digit[3] = (unsigned char)(clock_min % 10);

	// display minutes/seconds
	//clock_digit[0] = (unsigned char)(clock_min / 10);
	//clock_digit[1] = (unsigned char)(clock_min % 10);
	//clock_digit[2] = (unsigned char)(clock_sec / 10);
	//clock_digit[3] = (unsigned char)(clock_sec % 10);

	clock_date_day[0] = (unsigned char)(clock_day / 10) + 0x30;
	clock_date_day[1] = (unsigned char)(clock_day % 10) + 0x30;

	switch (clock_mon)
	{
		case 0x01: { clock_date_mon[0] = 'J'; clock_date_mon[1] = 'A'; clock_date_mon[2] = 'N'; break; }
		case 0x02: { clock_date_mon[0] = 'F'; clock_date_mon[1] = 'E'; clock_date_mon[2] = 'B'; break; }
		case 0x03: { clock_date_mon[0] = 'M'; clock_date_mon[1] = 'A'; clock_date_mon[2] = 'R'; break; }
		case 0x04: { clock_date_mon[0] = 'A'; clock_date_mon[1] = 'P'; clock_date_mon[2] = 'R'; break; }
		case 0x05: { clock_date_mon[0] = 'M'; clock_date_mon[1] = 'A'; clock_date_mon[2] = 'Y'; break; }
		case 0x06: { clock_date_mon[0] = 'J'; clock_date_mon[1] = 'U'; clock_date_mon[2] = 'N'; break; }
		case 0x07: { clock_date_mon[0] = 'J'; clock_date_mon[1] = 'U'; clock_date_mon[2] = 'L'; break; }
		case 0x08: { clock_date_mon[0] = 'A'; clock_date_mon[1] = 'U'; clock_date_mon[2] = 'G'; break; }
		case 0x09: { clock_date_mon[0] = 'S'; clock_date_mon[1] = 'E'; clock_date_mon[2] = 'P'; break; }
		case 0x0A: { clock_date_mon[0] = 'O'; clock_date_mon[1] = 'C'; clock_date_mon[2] = 'T'; break; }
		case 0x0B: { clock_date_mon[0] = 'N'; clock_date_mon[1] = 'O'; clock_date_mon[2] = 'V'; break; }
		case 0x0C: { clock_date_mon[0] = 'D'; clock_date_mon[1] = 'E'; clock_date_mon[2] = 'C'; break; }
		default: { clock_date_mon[0] = '?'; clock_date_mon[1] = '?'; clock_date_mon[2] = '?'; break; }
	}

	// half-ticks
	clock_half = ((clock_half + 1) & 0x00FF);

};

void DrawClock()
{
	SendCommand(0xA4); // normal display

	for (signed int i=0; i<4; i++)
	{
		for (signed int j=0; j<4; j++)
		{
			SendCommand(0xB0 | j);
			SendCommand(0x10 | (((clock_x + clock_shift[i]) + (i<<4)) >> 4));
			SendCommand(0x00 | (((clock_x + clock_shift[i]) + (i<<4)) & 0x0F));

			for (signed int k=0; k<15; k++)
			{
				SendData(clock_images[(clock_digit[i]<<6) + (j<<4) + k]);
			}
		}
	}

	// half-ticks
	SendCommand(0xB0 | 1);
	SendCommand(0x10 | (96 >> 4));
	SendCommand(0x00 | (96 & 0x0F));

	if ((clock_half & 0x0004) > 0x00)
	{
		SendData(0x0F);
		SendData(0x0F);
	}
	else
	{
		SendData(0x00);
		SendData(0x00);
	}

	SendCommand(0xB0 | 2);
	SendCommand(0x10 | (96 >> 4));
	SendCommand(0x00 | (96 & 0x0F));

	if ((clock_half & 0x0004) > 0x00)
	{
		SendData(0xF0);
		SendData(0xF0);
	}
	else
	{
		SendData(0x00);
		SendData(0x00);
	}

	// date text
	SendCommand(0xB0 | 4);
	SendCommand(0x10 | (73 >> 4));
	SendCommand(0x00 | (73 & 0x0F));

	for (int i=0; i<3; i++)
	{
		for (int j=0; j<8; j++)
		{
			SendData(font_images[((clock_date_mon[i]-0x20)<<3)+j]);
		}
	}

	for (int j=0; j<8; j++)
	{
		SendData(0x00);
	}

	for (int i=0; i<2; i++)
	{
		for (int j=0; j<8; j++)
		{
			SendData(font_images[((clock_date_day[i]-0x20)<<3)+j]);
		}
	}

	// border for neko
	for (int i=0; i<8; i++)
	{
		SendCommand(0xB0 | i);
		SendCommand(0x10 | (64 >> 4));
		SendCommand(0x00 | (64 & 0x0F));
		SendData(0xFF);
	}

	// option text
	SendCommand(0xB0 | 6);
	SendCommand(0x10 | (65 >> 4));
	SendCommand(0x00 | (65 & 0x0F));

	if (clock_show > 0 && (((clock_half & 0x0004) > 0x00 && clock_select > 0) || clock_select == 0))
	{
		for (int i=0; i<8; i++)
		{
			for (int j=0; j<8; j++)
			{
				SendData(font_images[((clock_text[(clock_option<<3)+i]-0x20)<<3)+j]);
			}
		}
	}
	else
	{
		for (int i=0; i<64; i++)
		{
			SendData(0x00);
		}
	}

/*
	// display moods
	SendCommand(0xB0 | 7);
	SendCommand(0x10 | (65 >> 4));
	SendCommand(0x00 | (65 & 0x0F));
	for (int i=0; i<8; i++) SendData(font_images[((((neko_tired & 0x0F00) >> 8)+0x10)<<3)+i]);
	for (int i=0; i<8; i++) SendData(font_images[((((neko_hungry & 0x0F00) >> 8)+0x10)<<3)+i]);
	for (int i=0; i<8; i++) SendData(font_images[((((neko_bored & 0x0F00) >> 8)+0x10)<<3)+i]);
*/
};

void InitTimer()
{
	T1CON = 0x0000; // clear out register
	T1CONbits.TCS = 0; // use Internal clock Fosc/2
	T1CONbits.TCKPS = 0x1; // 1:8 Pre-Scaler
	TMR1 = 0x0000; // starting amount
	PR1 = 0x208D; // period minus one
	IFS0bits.T1IF = 0; // clear flag
	IEC0bits.T1IE = 1; // enable interrupt
	T1CONbits.TON = 1; // turn timer on
};

signed int button_held = 3;
unsigned int button_change = 0x0000;
unsigned int button_port = 0xFFFF;
unsigned int button_sleep = 120;

void __attribute__((__interrupt__, auto_psv)) _U1RXInterrupt(void)
{
	IFS0bits.U1RXIF = 0; // Clear RX Interrupt flag
};

void __attribute__((__interrupt__, auto_psv)) _U1TXInterrupt(void)
{
	IFS0bits.U1TXIF = 0; // Clear TX Interrupt flag
};

void __attribute__((__interrupt__, auto_psv)) _SPI1Interrupt(void)
{
    IFS0bits.SPI1IF = 0; // clear flag
};

void __attribute__((__interrupt__, auto_psv)) _INT0Interrupt(void)
{
    IFS0bits.INT0IF = 0; // clear flag
	IEC0bits.INT0IE = 0; // Disable the interrupt

	IFS0bits.SPI1IF = 0; // clear flag
	IEC0bits.SPI1IE = 1; // Enable the interrupt

	IFS0bits.T1IF = 0; // clear flag
	IEC0bits.T1IE = 1; // Enable the interrupt	

	SendCommand(0xAF); // turn on LCD

	unsigned int buffer;

    RCFGCALbits.RTCPTR = 3;
		
	buffer = RTCVAL; // year

	buffer = RTCVAL; // month/day

	clock_mon = (buffer >> 8);
	clock_day = (buffer & 0x00FF);
		
	buffer = RTCVAL; // weekday/hour
	
	clock_hour = (buffer & 0x00FF);

	buffer = RTCVAL; // minute/second
	
	clock_min = (buffer >> 8);
	clock_sec = (buffer & 0x00FF);

	if (clock_preset[0] != clock_mon)
	{
		neko_tired += 100;
		neko_hungry += 100;
		neko_bored += 100;
	}
	else if (clock_preset[1] != clock_day)
	{
		neko_tired += 100;
		neko_hungry += 100;
		neko_bored += 100;
	}
	else if (clock_preset[2] != clock_hour)
	{
		neko_tired += 100;
		neko_hungry += 100;
		neko_bored += 100;
	}

	if (neko_tired > 2000) neko_tired = 2000;
	if (neko_hungry > 2000) neko_hungry = 2000;
	if (neko_bored > 2000) neko_bored = 2000;

	neko_pos_x = ((neko_max_x + neko_min_x) >> 1);
	neko_pos_y = ((neko_max_y + neko_min_y) >> 1);
	neko_behavior = 0;
	neko_random = 0;
};

void __attribute__((__interrupt__,auto_psv)) _T1Interrupt(void)
{
    IFS0bits.T1IF = 0; // clear flag

	button_port = (PORTA & 0x000F) | (PORTB & 0x0080);
	
	cursor_next_x = 1;
	cursor_next_y = 1;
	if (cursor_enabled > 0)
	{
		cursor_enabled--;
		if (cursor_enabled == 0)
		{
			ClearCursor();
		}
	}

	if (clock_show > 0)
	{
		clock_show--;

		if (clock_show == 0 && clock_select > 0)
		{
			clock_select = 0;
			clock_show = 60;
			
			button_sleep = 120;
		}
	}

	button_change = 0x0000;

	if ((button_port & 0x0001) == 0x0000) // up
	{
		if (clock_show > 0 && clock_select > 0 && clock_option < 2) cursor_next_y--;	

		if (button_held == 0)
		{		
			if (clock_show > 0 && clock_select == 0)
			{
				clock_select = 1;

				cursor_option = clock_option;
				cursor_enabled = 0;
			}

			clock_show = 60;

		    button_change |= 0x0001;
		    button_held = 3;
		}
	}

	if ((button_port & 0x0002) == 0x0000) // down
    {
		if (clock_show > 0 && clock_select > 0 && clock_option < 2) cursor_next_y++;
		
		if (button_held == 0)
		{		
			if (clock_show > 0 && clock_select == 0)
			{
				clock_show = 0;
				cursor_enabled = 0;
			}
			else
			{
				clock_show = 60;
			}

		    button_change |= 0x0002;
		    button_held = 3;
		}
    }
    
    if ((button_port & 0x0004) == 0x0000) // left
    {
		if (clock_show > 0 && clock_select > 0 && clock_option < 2) cursor_next_x--;

		if (button_held == 0)
		{
			if (clock_show > 0 && clock_select == 0)
			{	
				if (clock_option == 0)
				{
					clock_option = 4; // max clock options
				}
				else clock_option--;
			}

			clock_show = 60;

		    button_change |= 0x0004;
		    button_held = 3;
		}
    }

	if ((button_port & 0x0008) == 0x0000) // right
    {
		if (clock_show > 0 && clock_select > 0 && clock_option < 2) cursor_next_x++;

		if (button_held == 0)
		{
			if (clock_show > 0 && clock_select == 0)
			{
				clock_option++;
				if (clock_option >= 5) // max clock options
				{
					clock_option = 0;
				}
			}

			clock_show = 60;

		    button_change |= 0x0008;
		    button_held = 3;
		}
    }

	if ((button_port & 0x0080) == 0x0000) // menu
    {
		if (button_held == 0)
		{
			button_sleep = 1;

		    button_change |= 0x0080;
		    button_held = 3;
		}
    }
    
    if ((button_port & 0x000F) == 0x000F)
    {
        if (button_held > 0) button_held--;

		if (button_sleep > 0) button_sleep--;
    }
	else
	{
		button_sleep = 120;

		if (clock_show > 0) clock_show = 60;
	}
    
    if (button_change > 0 && clock_select > 0)
    {
		if (clock_option == 2) // time
		{
			clock_preset[0] = clock_mon;
			clock_preset[1] = clock_day;
			clock_preset[2] = clock_hour;
			clock_preset[3] = clock_min;

			if ((button_change & 0x0001) == 0x0001) clock_preset[3]++; // increment minutes
			if ((button_change & 0x0002) == 0x0002) clock_preset[2]++; // increment hours
			if ((button_change & 0x0004) == 0x0004) clock_preset[1]++; // increment days
			if ((button_change & 0x0008) == 0x0008) clock_preset[0]++; // increment months
			
			InitClock(clock_preset[0], clock_preset[1], clock_preset[2], clock_preset[3]);
		}
		else if (clock_option == 3) // flip
		{
			if ((button_change & 0x000F) != 0x0000)
			{
				ClearScreen();

				if (clock_flip == 0)
				{
					clock_flip = 1;

					SendCommand(0xA0);
    				SendCommand(0xC8);
				}
				else
				{
					clock_flip = 0;

					SendCommand(0xA1);
    				SendCommand(0xC0);
				}
			}
		}
		else if (clock_option == 4) // game
		{

		}
    }

	if (cursor_option < 2)
	{
		if (cursor_next_x != cursor_sect_x ||
			cursor_next_y != cursor_sect_y)
		{
			ClearCursor();
		}
	}

	CalcClock();
	DrawClock();

	MoveNeko();
	DrawNeko();

	if (cursor_option < 2)
	{
		if (cursor_next_x != 1 || cursor_next_y != 1)
		{
			cursor_enabled = 60;
		}

		cursor_sect_x = cursor_next_x;
		cursor_sect_y = cursor_next_y;

		DrawCursor();
	}

	if (button_sleep == 0) // sleep mode
	{
		button_sleep = 120;

		clock_preset[0] = clock_mon;
		clock_preset[1] = clock_day;
		clock_preset[2] = clock_hour;
		clock_preset[3] = clock_min;

		ClearScreen();

		SendCommand(0xAE); // turn off LCD

		IEC0bits.SPI1IE = 0; // Disable the interrupt
		IEC0bits.T1IE = 0; // Disable the interrupt

		IFS0bits.INT0IF = 0; // clear flag
		IEC0bits.INT0IE = 1; // Enable the interrupt

		asm volatile("PWRSAV #0"); // Put the device into SLEEP mode
	}
};

int main()
{
    // Initial Pin Configuration
    ANSA = 0x0000;
    ANSB = 0x0000;
    
    TRISA = 0x000F; // buttons on RA0, RA1, RA2, RA3
    TRISB = 0x0880; // buttons on RB7, uart-rx on RB11
    
    LATA = 0x0000;
    LATB = 0x0000;

	// Set internal clock Post-Scaler
	CLKDIVbits.RCDIV = 0x3; // divide by 8 for Fosc = 1MHz, thus Fcy = 500 kHz

	// Setup INT0 interrupt
	INTCON2bits.INT0EP = 1; // negative edge on INT0
	IFS0bits.INT0IF = 0; // Clear the Interrupt flag
    IEC0bits.INT0IE = 0; // Disable the interrupt

	// Initialize random number generator using crypto engine
	InitRandom();

	// Setup UART PPS pins
	RPINR18bits.U1RXR = 0xB; // U1RX = RP11
	RPOR5bits.RP10R = 0x3; // U1TX = RP10

	// Clear Interrupts
	IFS0bits.U1TXIF = 0;
	IFS0bits.U1RXIF = 0;
	IEC0bits.U1TXIE = 0;
	IEC0bits.U1RXIE = 0;

	// U1MODE and U1STA Register Settings
	U1MODEbits.UEN = 0x0; // TX/RX pins only
	U1MODEbits.BRGH = 1; // High Baud Rate
	U1MODEbits.PDSEL = 0x0; // 8 bit data, no parity
	U1MODEbits.STSEL = 0; // 1 stop bit
	U1BRG = 12; // (500000 / (4 * 9600)) - 1 = 12.0208
	U1MODEbits.UARTEN = 1; // Turn module on	
	U1STAbits.URXEN = 1; // RX enabled (after module on!)
	U1STAbits.UTXEN = 1; // TX enabled (after module on!)

	// Send "Hello World" through UART
	while (U1STAbits.UTXBF > 0) { } // wait for buffer to be ready
    U1TXREG = '*'; // send byte
    
    // Setup SPI PPS pins to LCD
    RPOR1 = 0x0807; // RP3 = SCK1OUT, RP2 = SDO1
    
    // Clear Interrupts
    IFS0bits.SPI1IF = 0; // Clear the Interrupt flag
    IEC0bits.SPI1IE = 0; // Disable the interrupt
    
    // SPI1CON1 Register Settings
    SPI1CON1Lbits.DISSCK = 0;   // Internal serial clock is enabled
    SPI1CON1Lbits.DISSDO = 0;   // SDOx pin is controlled by the module
    SPI1CON1Lbits.MODE16 = 0;   // Communication is byte-wide (8 bits)
    SPI1CON1Lbits.MSTEN = 1;    // Master mode enabled
    SPI1CON1Lbits.SMP = 0;      // Input data is sampled at the middle of data output time
    SPI1CON1Lbits.CKE = 1;      // Serial output data changes on transition from
                                // Idle clock state to active clock state
    SPI1CON1Lbits.CKP = 0;      // Idle state for clock is a low level;
                                // active state is a high level
    SPI1CON1Lbits.SPIEN = 1;    // Enable SPI module
    
    // Interrupt Controller Settings
    IFS0bits.SPI1IF = 0; // Clear the Interrupt flag
    IEC0bits.SPI1IE = 1; // Enable the interrupt

    // Send Commands/Data to LCD
    SendReset();
    SendCommand(0x40);
    SendCommand(0xA1);
    SendCommand(0xC0);
    SendCommand(0xA6);
    SendCommand(0xA2);
    SendCommand(0x2F);
    SendCommand(0xF8);
    SendCommand(0x00);
    SendCommand(0x27);
    SendCommand(0x81);
    SendCommand(0x10);
    SendCommand(0xAC);
    SendCommand(0x00);
    SendCommand(0xAF);

	//SendCommand(0xA5); // black screen, only for debug
    
    ClearScreen();

	InitClock(1, 1, 0, 0);
	InitTimer();

	char echo = 0;

	// infinite loop, waiting for interrupt
    while (1)
	{
		if (U1STAbits.URXDA > 0) // check UART
		{
			echo = U1RXREG; // read byte
			while (U1STAbits.UTXBF > 0) { } // wait for buffer to be ready
			U1TXREG = echo; // write byte
		}

		asm volatile("PWRSAV #1"); // Put the device into IDLE mode
	}
}






