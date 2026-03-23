// WII-MAZE Skeleton code written by Jason Erbskorn 2007
// Edited for ncurses 2008 Tom Daniels
// Updated for Esplora 2013 TeamRursch185
// Updated for DualShock 4 2016 Rursch


// Headers
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ncurses/ncurses.h>
#include <unistd.h>

#include <time.h>

// Mathematical constants
#define PI 3.14159

// Screen geometry
// Use ROWS and COLS for the screen height and width (set by system)
// MAXIMUMS
#define NUMCOLS 100
#define NUMROWS 72

// Character definitions taken from the ASCII table
#define AVATAR 'A'
#define WALL '*'
#define EMPTY_SPACE ' '


// 2D character array which the maze is mapped into
char MAZE[NUMROWS][NUMCOLS];


// POST: Generates a random maze structure into MAZE[][]
//You will want to use the rand() function and maybe use the output %100.  
//You will have to use the argument to the command line to determine how 
//difficult the maze is (how many maze characters are on the screen).
void generate_maze(int difficulty){
  int randNum; //Stores Random Number to output
  int Ri;	//Used in Row for loop
  int Ci; 	//used in Column for loop
	
	for(Ci = 0; Ci < NUMCOLS; Ci++){		
		for(Ri = 0; Ri < NUMROWS; Ri++){
			randNum = rand() % (100);	//Max Bound - Min Bound
			if(randNum < difficulty){
			/*in Col 1, generate entire row, move to C2 and repeat. So For
			Loop for Columns is on the outside. Rows is nested in Columns. 

			If randomum number is less than difficulty, generate random 
			number. 
			Having a higher difficulty will make it more likely for the 
			random number to be less than difficulty, making it more likely
			to print an obstace. 										*/
				MAZE[Ri][Ci] = WALL;		//Generate obstacle '*';
			}
			else{
				MAZE[Ri][Ci] = EMPTY_SPACE;		//Generate space ' ';
			}
		}
	}
}

// PRE: MAZE[][] has been initialized by generate_maze()
// POST: Draws the maze to the screen 
void draw_maze(void){
	int Ri;
	int Ci;
	for(Ci = 0; Ci < NUMCOLS; Ci++){
		for(Ri = 0; Ri < NUMROWS; Ri++){
			mvaddch(Ci, Ri, MAZE[Ri][Ci] );		//printf()
		}
	}
}

// PRE: 0 < x < COLS, 0 < y < ROWS, 0 < use < 255
// POST: Draws character use to the screen and position x,y
//DONT TOUCH THIS FUNCTION! THIS IS ISAIAH WRITING THIS. SO IT'S LEGIT!!!
void draw_character(int x, int y, char use);

// PRE: -1.0 < x_mag < 1.0
// POST: Returns tilt magnitude scaled to -1.0 -> 1.0
// You may want to reuse the roll function written in previous labs.  
float calc_roll(float x_mag);


// Main - Run with './ds4rd.exe -t -g -b' piped into STDIN
int main(int argc, char* argv[])
{
srand(time(NULL));		//Added this part for more random number generations

	if (argc <2) { printf("You forgot the difficulty\n"); return 1;}
	int difficulty = atoi(argv[1]); // get difficulty from first command line arg
	// setup screen    
	initscr();
	refresh();

	// Generate and draw the maze, with initial avatar
		generate_maze(difficulty);
		draw_maze();
		//draw_character(90, 36, AVATAR);		//initializes at the top. 
		refresh();
		

	// Read gyroscope data to get ready for using moving averages.    

float gx, gy, gz;	//Accelerometer Data
int time; 	//Time Data
//Although I only need X, the -g flag reads in all 3 lines of data
int TempTime;
int i = 0;	//
int Xdist = 36; //Place holder for when we need to move it. 

int bT, bC, bX, bS;


//Get this into a moving average later. Having trouble with X: Drive
	// Event loop
	do
	{
		
		// Read data, update average
		scanf("%d, %f, %f, %f, %d, %d, %d, %d", &time, &gx, &gy, &gz, &bT, &bC, &bX, &bS);
		/////////////////////////////////////////////////////////////

		// Is it time to move?  if so, then move avatar
		TempTime = time; //Sets TempTime as Time 
		while(time < TempTime + 500){		//This Delays the screen inputs by 0.5 seconds. 
			scanf("%d, %f, %f, %f, %d, %d, %d, %d", &time, &gx, &gy, &gz, &bT, &bC, &bX, &bS);
			continue;
		//Put scanf statement here to update time while stuck in second loop. 
		}

		draw_maze();
		draw_character(Xdist, i, AVATAR);
		i++;
	
	} while(1); // Change this to end game at right time 

	// Print the win message
	endwin();
	
	printf("YOU WIN!\n");
	return 0;
}

// PRE: 0 < x < COLS, 0 < y < ROWS, 0 < use < 255
// POST: Draws character use to the screen and position x,y
//THIS CODE FUNCTIONS FOR PLACING THE AVATAR AS PROVIDED.
//
//    >>>>DO NOT CHANGE THIS FUNCTION.<<<<
void draw_character(int x, int y, char use)
{
	mvaddch(y,x,use);    
	refresh();
}


