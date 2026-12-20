// Converts a Black and White 160x32 BMP to hex code for the DOG128 LCD Display

#include <stdio.h>
#include <stdlib.h>

unsigned char pixels[160][32];

int main(const int argc, const char **argv)
{
	if (argc < 3)
	{
		printf("Arguments: <input.bmp> <output.hex>\n");
		return 0;
	}

	FILE *input = NULL;
	input = fopen(argv[1], "rb");
	if (!input)
	{
		printf("Cannot open input file!\n");
		return 0;
	}

	unsigned char buffer, red, green, blue;

	for (int i=0; i<54; i++) fscanf(input, "%c", &buffer); // header

	for (int i=31; i>=0; i--)
	{
		for (int j=0; j<160; j++)
		{
			fscanf(input, "%c%c%c", &blue, &green, &red);

			if (red > 0x80 || green > 0x80 || blue > 0x80)
			{
				pixels[j][i] = 0x00; // white
			}
			else
			{
				pixels[j][i] = 0xFF; // black
			}
		}
	}

	fclose(input);

	FILE *output = NULL;
	output = fopen(argv[2], "wt");
	if (!output)
	{
		printf("Cannot open output file!\n");
		return 0;
	}

	for (int d=0; d<10; d++)
	{
		for (int i=0; i<4; i++) // pages
		{
			for (int j=0; j<16; j++) // columns
			{
				buffer = 0x00;

				for (int k=0; k<8; k++) // rows
				{
					buffer = (buffer >> 1);

					if (pixels[d*16+j][i*8+k] > 0x00) buffer |= 0x80;
					else buffer &= 0x7F;
				}

				fprintf(output, "0x%02X,", buffer);
			}

			fprintf(output, "\n");
		}

		fprintf(output, "\n");
	}

	fclose(output);

	printf("Success!\n");

	return 1;
}
