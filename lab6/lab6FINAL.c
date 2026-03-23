// 185 lab6.c
//
// This is the outline for your program
// Please implement the functions given by the prototypes below and
// complete the main function to make the program complete.
// You must implement the functions which are prototyped below exactly
//  as they are requested.

#include <stdio.h>
#include <math.h>
#define PI 3.141592653589

//NO GLOBAL VARIABLES ALLOWED

//int closeto(double tolerance, double point, double value)		//To get near values for magnitude in dirctions
//{
//    return (value >= (point - tolerance) && value <= (point + tolerance));
//}

//PRE: Arguments must point to double variables or int variables as appropriate
//This function scans a line of DS4 data, and returns
//  True when the square button is pressed
//  False Otherwise
//This function is the ONLY place scanf is allowed to be used
//POST: it modifies its arguments to return values read from the input line.
int read_line(int* time, double* g_x, double* g_y, double* g_z, int* Button_T, int* Button_X, int* Button_S, int* Button_C)
{

	int result;
	
result = scanf("%d, %lf, %lf, %lf, %d, %d, %d, %d,", time, g_x, g_y, g_z, Button_T, Button_C, Button_S, Button_X);
//printf("%d, %lf, %lf, %lf, %d, %d, %d, %d", time, g_x, g_y, g_z, Button_T, Button_C, Button_X, Button_S);   //for debugging

return(0);
}

// PRE: -1.0 <= x_mag <= 1.0
// This function computes the roll of the DS4 in radians
// if x_mag outside of -1 to 1, treat it as if it were -1 or 1
// POST: -PI/2 <= return value <= PI/2
double roll(double x_mag){
	if(x_mag < -1){
		x_mag = -1;
	}
	else if(x_mag > 1){
		x_mag = 1;
	}
	return asin(x_mag);
}

// PRE: -1.0 <= y_mag <= 1.0
// This function computes the pitch of the DS4 in radians
// if y_mag outside of -1 to 1, treat it as if it were -1 or 1
// POST: -PI/2 <= return value <= PI/2
double pitch(double y_mag){				// gx and gy ~0
	if(y_mag < -1 ){
		y_mag = -1;
	}
	else if(y_mag > 1){
		y_mag = 1;
	}
return asin(y_mag);
}

// PRE: -PI/2 <= rad <= PI/2
// This function scales the roll value to fit on the screen
// POST: -39 <= return value <= 39
int scaleRadsForScreen(double rad){
	int rad2;

	rad2 = -(rad * 39) / (PI / 2);	
	return rad2;
}

// PRE: num >= 0
// This function prints the character use to the screen num times
// This function is the ONLY place printf is allowed to be used
// POST: nothing is returned, but use has been printed num times
void print_chars(int num, char use){
	int i;
	if(num > 0){		
		for(i = 0; i < num; i++){		//prints %c num times
			printf("%c", use);
		}
	}
}

//PRE: -39 <= number <=39
// Uses print_chars to graph a number from -39 to 39 on the screen.
// You may assume that the screen is 80 characters wide.
void graph_line(int number){		//   X/Y --> Roll/Pitch --> scaleRadsForScreen --> graph_line [uses print_chars]
	int i;	//for for loop

	if(number > 39){		//Sets maximum value to 39
		number = 39;
	}
	else if(number < -39){	//sets minimum value to -39
		number = -39;
	}
	
	if(number == 0){
		print_chars(39, ' ');
		print_chars(1, '0');		
	}
	else if(number < 0){
		print_chars(39 + number, ' ');		/*39 total spaces before middle. 
39 - -number will give me spots that shouldn't be an 'l'. Print these out first as spaces.
Then print the rest as 'l'. 	
Also note: number is negative in this branch, so I need 39 PLUS number, not 39 MINUS number */
//^^^^^^^ convincing myself this is the way to do it. 
		print_chars(-number, 'l');	
/*^^^^^^^ This is negative becaues number is negative to begin with. Print_chars is expecting
a positive value. So we need another negative sign to make it positive again.  */
	}
	else{		//if number > 0
		print_chars(39, ' ');		//prints items to the right
		print_chars(number, 'r');
	}
	print_chars(1, '\n');	//Outside of if branches so this executes reguardless of branch
}

int main()
{
	double x, y, z;                             // magnitude values of x, y, and z
	int b_Triangle, b_Circle, b_X, b_Square, b_state = 0;    // variables to hold the button statuses
	double roll_rad, pitch_rad;                 // value of the roll measured in radians
	int scaled_value;           
	int t;                // value of the roll adjusted to fit screen display

	//insert any beginning needed code here

	//do
	do{

		read_line(&t, &x, &y, &z, &b_Triangle, &b_Square, &b_X, &b_Circle);
		// Get line of input

//b_Triangle == 1 || ((b_state == 0 || b_state == 1) && b_X != 1)

		if(b_state == 0){				//sets up button state
			print_chars(1, 'W');
			print_chars(1, 'A');
			print_chars(1, 'I');
			print_chars(1, 'T');
			print_chars(1, 'I');		
			print_chars(1, 'N');
			print_chars(1, 'G');
			print_chars(3, '.');
			print_chars(5, '\n');

			if(b_Triangle == 1){
				b_state = 1;
			}
			else if(b_X == 1){
				b_state = 2;
			}
		}

		else if((b_Triangle == 1) || (b_state == 1)){		//ROLL
				b_state = 1;			//b_state to create a toggle
				if(b_X == 1){
					b_state = 2;
				}
			roll_rad = roll(x);
			scaled_value = scaleRadsForScreen(roll_rad);
			graph_line(scaled_value);
	    }

		else if((b_X == 1) || ( b_state == 2)){				//PITCH
				b_state = 2;
				if(b_Triangle == 1){
					b_state = 1;
				}
			pitch_rad = roll(y);
			scaled_value = scaleRadsForScreen(pitch_rad);
			graph_line(scaled_value);
			
		}

		else{
			//printf("Else-ing\n");		//debugging
		}

	// calculate roll and pitch.  Use the buttons to set the condition for roll and pitch

	// switch between roll and pitch(up vs. down button)

	// Scale your output value

	// Output your graph line

		fflush(stdout);
	} while (b_Square == 0); // Modify to stop when the square button is pressed
	
	return 0;
}
