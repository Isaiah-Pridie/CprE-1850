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

// I (ISAIAH PRIDIE) ADDED THIS
#define BUFFER 2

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
	
	for(Ci = 0; Ci < NUMROWS; Ci++){		
		for(Ri = 0; Ri < NUMCOLS; Ri++){
			randNum = rand() % (100);	//Max Bound - Min Bound
			if(randNum < difficulty){
			/*in Col 1, generate entire row, move to C2 and repeat. So For
			Loop for Columns is on the outside. Rows is nested in Columns. 

			If randomum number is less than difficulty, generate random 
			number. 
			Having a higher difficulty will make it more likely for the 
			random number to be less than difficulty, making it more likely
			to print an obstace. 										*/
				MAZE[Ci][Ri] = WALL;		//Generate obstacle '*';
			}
			else{
				MAZE[Ci][Ri] = EMPTY_SPACE;		//Generate space ' ';
			}
		}
	}
	MAZE[0][NUMCOLS/2] = EMPTY_SPACE;
}

// PRE: MAZE[][] has been initialized by generate_maze()
// POST: Draws the maze to the screen 
void draw_maze(void){
	int Ri;
	int Ci;
	for(Ci = 0; Ci < NUMROWS; Ci++){
		for(Ri = 0; Ri < NUMCOLS; Ri++){
			mvaddch(Ci, Ri, MAZE[Ci][Ri] );		//printf()
		}
	}
}

// PRE: 0 < x < COLS, 0 < y < ROWS, 0 < use < 255
// POST: Draws character use to the screen and position x,y
//DONT TOUCH THIS FUNCTION! THIS IS ISAIAH WRITING THIS
void draw_character(int x, int y, char use);

// PRE: -1.0 < x_mag < 1.0
// POST: Returns tilt magnitude scaled to -1.0 -> 1.0
// You may want to reuse the roll function written in previous labs.  
double calc_roll(double x_mag){
	if(x_mag < -1){
		x_mag = -1;
	}
	if(x_mag > 1){
		x_mag = 1;
	}

	return x_mag * -1;	// Inverted. "* -1" is to invert it back to normal. 
}

int buckets(int x, int y);	

// Main - Run with './ds4rd.exe -t -g -b' piped into STDIN
int main(int argc, char* argv[])
{
srand(time(NULL));		//Added this part for more random number generations

double gx, gy, gz;	//Accelerometer Data
int time; 	//Time Data
//Although I only need X, the -g flag reads in all 3 lines of data
int TempTime;
int i = 0;	//
int Xdist = NUMCOLS / 2; //Place holder for when we need to move it. 

int bT, bC, bX, bS;

int j = 0;
int k;	//for for loop to shift buffer array
double Xarray[BUFFER];
double avgGx = 0;
int lose = 1;
int rollCount = 0; //This limits how often the controller can roll. 

	if (argc <2) { printf("You forgot the difficulty\n"); return 1;}
	int difficulty = atoi(argv[1]); // get difficulty from first command line arg
	// setup screen    
	initscr();
	refresh();

	// Generate and draw the maze, with initial avatar
		generate_maze(difficulty);
		draw_maze();
		refresh();

	// Event loop
	do
	{
		// Read data, update average
		scanf("%d, %lf, %lf, %lf, %d, %d, %d, %d", &time, &gx, &gy, &gz, &bT, &bC, &bX, &bS);

		if(j < BUFFER){		//used to fill initial buffer array
			Xarray[j] = gx;
			j++;
		}

if(j > BUFFER-1){		//give time for moving average to fill.
		/////////////////////////////////////////////////////////////
		TempTime = time; //Sets TempTime as Time 
		avgGx = 0;	//Reset avg to get average X accelerometer value. --> WE DON'T WANT AN ACCUMULATION!
		while(time < TempTime + 250){		//This Delays the screen inputs by 0.5 seconds. 
			scanf("%d, %lf, %lf, %lf, %d, %d, %d, %d", &time, &gx, &gy, &gz, &bT, &bC, &bX, &bS);
			//Time to move left and/or right
			rollCount++;
			for(k = 0; k < BUFFER-1; k++){
				Xarray[k] = Xarray[k+1];	//Shifts elements left by 1 --> 	0 <-- 1  |  1 <-- 2  |  2 <-- 3  ...
				avgGx = avgGx + Xarray[k];	//This is okay b/c this is after the index is shifted
			}

			// /// //  For Moving Average  // /// //
			Xarray[BUFFER-1] = gx;		//Replace last element in the array with the most recent. 
			avgGx = avgGx + Xarray[BUFFER-1];		//Here is actual sum of buffer array
			avgGx = avgGx / BUFFER;			//Here is actual average of buffer array
			
			// /// //  For Movement  // /// //
			if((rollCount % 10) == 0){	//This is to limit how fast it can roll
			Xdist = Xdist + floor( (calc_roll(avgGx) / 0.8));	//This is actually what moves AVATAR
			// ^^^^ last value determines how many places AVATAR moves based off the magnitude of avgGx
			// ^^^^ Update X
			if(Xdist < 0){
				Xdist = 0;
			}
			if(Xdist > 99){
				Xdist = 99;
			}
			draw_maze();	//erase previous avatar
			if(MAZE[i][Xdist] == WALL){		//If a WALL exists where AVATAR will be printed, AVATAR hit a WALL.
				printf("\n\nYou Smashed into a wall\n");
				printf("%d", i-1);
				sleep(2);
				endwin();
				return 0;
			}
			draw_character(Xdist, i, AVATAR);
			//^^^^ Avatar is placed through this function
			//^^^^ Move Right or Left 
			}
			/*
			Calc_roll return ~(-1, 1). Dividing by 0.3 and rounding down will 
			return a value between -2 and 2. This is how far the avatar can move per cycle. 
			The value in the denominator can also be changed 
			Note: I changed it. 

			Also note: It moving the avatar left and right in huge bursts.
			So I made it so it can only roll once every 3 cylces. 
			This can also be changed, and likely will be. 
			*/
			continue;
		}
		//Time to fall here:
		if(MAZE[i][Xdist] != WALL){	//Can I fall?
			draw_maze();	//Yes. Place new Avatar
			draw_character(Xdist, i, AVATAR);
            i++;	//Update Y
		}
        else{	//No. You hit a wall. You dead. 
           printf("\n\nHit Wall Below\n");
		   printf("%d", i);
		   sleep(2);
		   endwin();
		   return 0;
        }
}
	} while((buckets(Xdist,i) == 1 && i < 72) && lose == 1); // Change this to end game at right time 

	// Print the win message
	sleep(5);	
	endwin();		
		if(i == 71){	//Did I win?
			printf("YOU WIN\n");
			printf("%d", i);
		}
		else{
			printf("You Lose :(\n");
			printf("%d", i);
		}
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

int buckets(int x, int y){
// /// //  Small Bucket  // /// //
	int wR = 0;
	int wL = 0;
	int wD = 0;
	int Counts = 0;
	if(MAZE[y][x-1] == WALL){
		wL = 1;
	}
	if(MAZE[y][x+1] == WALL){
		wR = 1;
	}
	if(MAZE[y+1][x] == WALL){
		wD = 1;
	}
	if(Counts == 3){
		printf("\n\nSmall Bucket\n");
		return 0;	//You lose. 
	}

// /// //  Big Bucket  // /// //
	int i;
	int wallRight;
	int wallLeft;
	if(MAZE[y+1][x] == EMPTY_SPACE){	//If space below, continue.
		return 1;	//Continue
	}

	for(i = x; i >= 0; i--){		//Spots wall left of avatar
		if(MAZE[y][i] == WALL){
			break;
		}
	}
	wallLeft = i;	

	for(i = x; i < NUMCOLS; i++){	//Spots wall right of avatar
		if(MAZE[y][i] == WALL){
			break;
		}
	}
	wallRight = i;

	for(i = wallLeft + 1; i <= wallRight - 1; i++){	//Looks for space between walls. 
		if(MAZE[y+1][i] == EMPTY_SPACE){
			return 1;	//Continue. Not bucket. 
		}
	}
	printf("\n\n\nBucket\n");
	return 0;	//You lose. 
}