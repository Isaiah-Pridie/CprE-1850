/*-----------------------------------------------------------------------------
-					         SE/CprE 185 Lab 04
-             Developed for 185-Rursch by T.Tran and K.Wang
-----------------------------------------------------------------------------*/
/*-----------------------------------------------------------------------------
-	                            Includes
-----------------------------------------------------------------------------*/
#include <stdio.h>
#include <math.h>
/*-----------------------------------------------------------------------------
-	                            Defines
-----------------------------------------------------------------------------*/
/*-----------------------------------------------------------------------------
-	                            Prototypes
-----------------------------------------------------------------------------*/
int closeto(double tolerence, double point, double value);

/*-----------------------------------------------------------------------------
-							  Implementation
-----------------------------------------------------------------------------*/
int main(void) {
    int t, b1, b2, b3, b4;
    double ax, ay, az, gx, gy, gz;
    double mag = 0;
    double mag2 = 0;
    int skip;

    while (1) {
        scanf("%d, %lf, %lf, %lf, %lf, %lf, %lf, %d, %d, %d, %d", &t, &ax, &ay, &az, &gx, &gy, &gz, &b1, &b2, &b3, &b4);

                       mag = sqrt( pow(ax, 2) + pow(ay, 2) + pow(az, 2));
                        mag2 = sqrt( pow(gx, 2) + pow(gy, 2) + pow(gz, 2));

            if(mag2 >= 0.9 && mag2 <= 1.1)      // if not shaking
            {
               if(closeto(0.15, 0.0, gx) && closeto(0.15, 0.0, gz))       // if x and z are close to zero
                {
                    if(closeto(0.10, 1.0, gy))       // if y is close to 1 --> top
                    {
                        if(skip != 0) //if skip equals zero, skips output (it has already been output once)
                        {
                            printf("TOP!\n"); 
                        }
                        skip = 0;  //Sets skip to zero so that it bypasses if statement above to prevent multiple outputs. 
                    }
                    else if(closeto(0.2, -1.0, gy))   // if y is close to -1  --> bottom
                    {
                        if(skip != 1)       //if skip != 1, print this out. 
                        {
                            printf("BOTTOM!\n");
                        }
                        skip = 1;       //sets skip to 1 to prevent printing above statement twice
                    }
                }
                else if(closeto(0.15, 0.0, gx) && closeto(0.15, 0.0, gy))     // if x and y are close to zero
                {
                    if(closeto(0.15, 1.0, gz))  // if z is close to 1 --> back
                    {
                        if(skip != 2)       //If skip != 2, continue to print this part out
                        {
                            printf("BACK!\n");
                        }
                        skip = 2;       //sets skip to 2 to prevent printing twice
                    }
                    else if(closeto(0.15, -1.0, gz))     // if z is close to -1   --> front
                    {
                        if(skip != 3)       //If skip hasn't been set to 3 yet, then this is the first time printing it out. Which is good. 
                        {
                            printf("FRONT!\n");
                        }
                        skip = 3;       //sets skip to 3 to prevent printing twice
                    }
                }
                else if(closeto(0.15, 0.0, gy) && closeto(0.15, 0.0, gz))  // if y and z is close to zero
                {
                    if(closeto(0.15, -1.0, gx))       // if x is close to -1  --> LEFT
                    {
                        if(skip != 4)       //
                        {
                            printf("LEFT!\n");
                        }
                        skip = 4;       //sets skip to 4 to prevent printing twice
                    }
                    else if(closeto(0.15, 1.0, gx))     // if x is close to 1  --> RIGHT
                    {
                        if(skip != 5)       //if skip != 5, do this!
                        {
                            printf("RIGHT!\n");
                        }
                        skip = 5;       //sets skip to 5 to prevent printing twice
                    }
                }
            }
            else
            {
                //printf("It Is Moving!!! %lf %f %f %f\n", gx, gy, gz, mag2);     // This should happen when mag2 is too high or low (When it is moving)
                continue;
            }
        fflush(stdout);       // prints to the screen faster (CPU --> RAM --> SCREEN XXX | CPU --> SCREEN 
 
        if(b1 == 1)      //Exits the while loop and ends the program
        {                //B2 = Cirlce  ||  B3 = X  ||  B4 = Square  ||  B1 = Triangle 
            break;
        }
    }
    return 0;
}

/* Put your functions here */
int closeto(double tolerance, double point, double value)
{
    return (value >= (point - tolerance) && value <= (point + tolerance));
}