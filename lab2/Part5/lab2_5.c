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
	
  double A;
  double B;
  double C;
    double filler;
	
    /* Put your code after this line */


printf("Enter a value for side A: ");
scanf("%lf", &A);
printf("You entered %.2lf\n\n", A);

printf("Enter a value for side B: ");
scanf("%lf", &B);
printf("You entered %.2lf\n\n", B);

filler = pow(A , 2) + pow(B , 2);

    /*  This next line will calculate the square root of whatever value is inside the parenthesis and assigns it to the variable filler. */
	
C = sqrt(filler);
printf("C = %.2lf", C);


    return 0;
}

