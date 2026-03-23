// Lab 9 DS4Talker Skeleton Code

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#define MAXWORDS 100
#define WORDLEN 11
#define DEBUG 1   // set to 0 to disable debug output
/// My own global variables ///
#define COLS 5
#define ArrRows 20      //(Actually need 20)
#define ArrCols 90      //(Actually 75 + 15)
/// My own global variables ///

// reads words from the file
// into wl and trims the whitespace off of the end of each word
// DO NOT MODIFY THIS Prototype
int readWords(char* wl[MAXWORDS], char* filename, int k) {
	int i = 0;
	k = 0;

	FILE *f = fopen(filename, "r");
	while(feof(f) != 1) {
		wl[i] = (char*)malloc(WORDLEN * sizeof(char));
		fscanf(f, "%10s", wl[i]);

		printf("%15s", wl[i]);		//Sums up number of characters in the string + 1 for NULL 
		//printf("\t %d", i);	
		i++;
		k++;

		if(k % COLS == 0){
			printf("\n");
		}
	}

	fclose(f); //Clean up our mess
	return i;
}

//modifies s to trim white space off the right side
// DO NOT MODIFY THIS Prototype
void trimws(char* s) {
	int i;
	i = strlen(s);

	s[i-2] = '\0';	
	// -1 b/c it starts at 0
	// -1 to get to index of space (last character before the NULL)
}

//void GenArr(char arr)

int main(int argc, char* argv[]) {
	char* wordlist[MAXWORDS];
	int wordCount;
	int i;
	int j = 0;  //For spaces

	wordCount = readWords(wordlist, argv[1], j);

	if (DEBUG) {
		printf("\nRead %d words from %s \n",wordCount, argv[1]);
		// add code to print the words to the screen here for part 1 
		}

// most of your code for part 2 goes here. Don't forget to include the ncurses library 
    return 0;
	}
