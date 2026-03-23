/* 185 Lab 3 Template */

#include <stdio.h>
#include <math.h>


int Number(int square, int triangle, int circle, int X);

int main(void) 
{
    /* DO NOT MODIFY THESE VARIABLE DECLARATIONS */
    int t;
    double  ax, ay, az;     
	int square;
	int triangle;
	int circle;
	int X;

    /* This while loop makes your code repeat. Don't get rid of it. */
    while (1) 
	{
        scanf("%d,%d,%d,%d", &square, &triangle, &circle, &X); 
        printf("Numbers being pressed: %d\n", Number(square, triangle, circle, X));
		fflush (stdout);
    }

return 0;
}

int Number(int square, int triangle, int circle, int X)
{
	return (square + triangle + circle + X);
}