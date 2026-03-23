/* 185 Lab 3 Template */

#include <stdio.h>
#include <math.h>

/* Put your function prototypes here */
double mag(double X, double Y, double Z);

int minutes(int t);

int seconds(int t);

int millis(int t);

int main(void) {
    /* DO NOT MODIFY THESE VARIABLE DECLARATIONS */
    int t;
    double  ax, ay, az;     


    /* This while loop makes your code repeat. Don't get rid of it. */
    while (1) {
        scanf("%d,%lf,%lf,%lf", &t, &ax, &ay, &az); 

/* CODE SECTION 0 */
     //  printf("Echoing output: %8.3lf, %7.4lf, %7.4lf, %7.4lf\n", (double) t/1000.0, ax, ay, az);

/* CODE SECTION 1 */
        //printf("At %d ms, the acceleration's magnitude was: %lf\n", 
            //t, mag(ax, ay, az));  
            
/* CODE SECTION 2 */
        printf("At %d minutes, %d seconds, and %d milliseconds it was: %lf\n", 
        minutes(t), seconds(t), millis(t), mag(ax,ay,az)); 

    }

return 0;
}

/* Put your functions here */

double mag(double X, double Y, double Z)
{
	return sqrt( pow(X, 2) + pow(Y, 2) + pow(Z, 2));
}

int minutes(int t)
{
	return t/60000;
}

int seconds(int t)
{
	return (t / 1000) % 60;
}

int millis(int t)
{
	return t % 100;
}