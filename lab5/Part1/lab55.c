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

/*-----------------------------------------------------------------------------
-							  Implementation
-----------------------------------------------------------------------------*/
int main(void) {
    int t, b1, b2, b3, b4;
    double ax, ay, az, gx, gy, gz;
    double mag2;
    int period = 0; 	//counts number of lines from ds4rd.exe before free fall (For # of periods)
	int exclam = 0;		//counts  number of lines while in free fall (For # of exclamation marks)
	int val = 0;		//	inefficient way to prevent something from being printed multiple times in the while loop. 
    double fallTime;
    double deltaX;

    double fallDistance2 = 0.0;
    double velocity = 0.0;


    printf("\nIsaiah Pridie \n<insert net id>\n");
    while (1) 
    {
    	scanf("%d, %lf, %lf, %lf, %lf, %lf, %lf, %d, %d, %d, %d", &t, &gx, &gy, &gz, &ax, &ay, &az, &b1, &b2, &b3, &b4);
        mag2 = sqrt( pow(gx, 2.0) + pow(gy, 2.0) + pow(gz, 2.0));

        if((mag2 != 0) && (val == 0)){   //If input is as expected
            printf("Ok, I'm now receiving data. \nI'm Waiting ");
            val = 1;    //make sure this if statement is not repeated
        }
        //////////////////////////////////////////////////////////////
        if(mag2 > 0.9 ){  //while not in free fall
            period = period + 1;
           if(exclam > 0){             //if not in free fall but was
                printf("\n\t\n\t\t");
                //printf("Breaking\n");       //for debugging
                //printf("\n\n\t\t");
                break;
            }
            if(period % 5 == 0){
                printf(". ");   //prints out " ....."
            }
            

                //Temporary
                //printf("Not Falling\n");
        }
        ////////////////////////////////////////////////////////////////
        else if( mag2 < 0.15){           //While in free fall
            if(val == 1){
                printf("\n\n\tHelp me! I'm falling ");
                fallTime = t;           //Set fallTime equal to time at which it starts falling
                val = 2;
            }
            exclam = exclam + 1;
            if(exclam % 5 == 0){
                printf("! ");
                //printf("%lf\t%lf\t%lf\t%lf\n", gx, gy, gz, mag2);     //for debugging
            }
            
                //Temporary
                //printf("Falling\n");
        }

                //Temporary
                //printf("\t%lf\n", mag2);
                fflush(stdout);
    }
/////////////////////////////////////////////////////////////////////////
    fallTime = (t - fallTime);   
    fallTime = fmod((fallTime / 1000.0), 60);  //To get seconds     
    //{
    //Time starts at t
    //fall Time starts when free falling
    //We want to get rid of time before free fallling to get actual fall time
    //Total time - fall start time = total fall time
    //}

    deltaX = (0.5 * 9.80665 * pow(fallTime, 2));
    //  X_f = X_i + v*t + (1/2)*g*(t)^2

////////////////////////////////////////////////////////////////////





    printf("Ouch! I fell %lf meters in %lf seconds.", deltaX, fallTime);
return 0;
}