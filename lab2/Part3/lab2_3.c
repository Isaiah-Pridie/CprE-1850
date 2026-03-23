/*-----------------------------------------------------------------------------
-					          CPRE 185 Lab 02
-	Name: Isaiah Pridie
- 	Section: F
-	NetID: 537951793
-	Date: 9.12.2024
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
-							 Implementation
-----------------------------------------------------------------------------*/
int main()
{
    // Put your code after this line
	
int integerResult;
    double decimalResult;

    integerResult = 77 / 5;		//Integer Division
    printf("The value of 77/5 is %lf, using integer math\n", integerResult);  //Integer being printed to screen as a double. Prints out 0. 

    integerResult = 2 + 3;
    printf("The value of 2+3 is %d\n");  //No specific variable being pointed to in memory when trying to print a value to the screen. Prints out as 0. 

    decimalResult = 1.0 / 22.0;
    printf("The value 1.0/22.0 is %d\n", decimalResult);   //Printing out a double as a integer. Prints trash to the screen instead. 


    return 0;
}

