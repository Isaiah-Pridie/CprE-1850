//Isaiah Pridie
//ipridie@iastate.edu
//CPRE 185 Section
//Programming Practice 1

/*
What was I trying to learn or achieve?
        I was trying to write a code to kind of summaraize data. Easiest way to get a data set is 
        to randomly generate it. That's what I did. I wanted to get my data set, store it in an 
        array, print the data set, find basic statistics like mean, max, min, and then later on I 
        wanted to make a frequency chart. I also sorted it because I thought it would make the last
        part easier. It didn't. But the output also looks pretty nice. 

Was I successful? Why or why not?
        Yes, I was successful. I was successful because assuming the user doesn't input something 
        wrong like a character or nothing, the code works great. It works for integers and it should
        be able to work with very large integers as well since I used type doubles for variable declarations
        instead of integers or floaters. 

Would you do anything differently if starting this program over? If so, explain what.
        I wouldn't have made the frequency chart. The frequency chart was really hard for me to think about
        and implement on my own. I had to think in terms of two arrays, and it gets complicated for me when 
        I have to consider both their values and indexes and worrying about being out of bounds. 

Think about the most important thing you learned when writing this peice of code. What was it and explain why it was significant.
        The most important thing I learned aside from like practicing on things like arrays would be the qsort() 
        function. It is a function that also uses the compare function which needs to be defined outside of main, 
        kind of like the closeto() function. It is useful and significant because in the compare function, if
        what I read was correct, any variable type can be input to the function since you typecast it to a 
        different variable type in the function. Also it uses file pointers. 

        Also memset and learning to initialze arrays after compilation. This also extremely important because it
        allows me to create more dynamic codes that rely more on the user input. Initializing the arrays post 
        compilation was another reason why I wanted to do this, but I kind of regret it since it took me like 3 hours... :(


<other questions/comments for Instructor (optional)>
To cite my sources, 
I got information for qsort() from https://www.geeksforgeeks.org/c-program-to-sort-an-array-in-ascending-order/
I got information for memset from the AI when you google search. I will try to attatch a screen shot of this as I don't know how to better cite it. 


*/

#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>


double IntCheck(double Number){       //To check if it is a whole number
    return fmod(Number, 1);
}

int compare(const void *a, const void *b){      //Had help with this one. Used for qsrt() function to sort an array
return (*(int*)a - *(int*)b);
}

int RandGen(int U, int L){                  //rand() % (T2 - B2 + 1) + B2;
    return (rand() % (U - L + 1) + L);
}

int main(void){

double Bottom;     //Used for lower boundary
double Top;        //Used for higher boundary
double Num;
double Mean = 0;
int i;              //Used for for loop(s)
int j;              //Used for for loop(s)
int IndexVal = 0;   //Used for counting frequency of values

srand(time(NULL));

printf("This program will generate 'x' amount of random numbers from ranges 'y' to 'z'.\n\n");
printf("Pick a positive integer value for y: ");

    while(1){
        scanf("%lf", &Bottom);   //Need Failure conditions before success condition, specifically for if it is negative. 
            if(IntCheck(Bottom) != 0 ){
                printf("ERROR: Not an Integer \nTry Again: ");
            }
            else if(Bottom < 0){
                printf("ERROR: Less than 0 \nTry Again: ");
            }
            else if(IntCheck(Bottom) == 0 ){
                break;
            }
            else{
                printf("ERROR: Unknown \nTry Again: ");
            }
    }

printf("\nPick a positive integer value for z that is greater than y: ");

    while(1){
        scanf("%lf", &Top);
            if(IntCheck(Top) != 0){
                printf("ERROR: Not an Integer \nTry Again: ");
            }
            else if(Top <= Bottom){
                printf("ERROR: Less than Y \nTry Again: ");
            }
            else if(IntCheck(Top) == 0 ){
                break;
            }
            else{
                printf("ERROR: Unknown \nTry Again: ");
            } 
    }

printf("\nRanges: %.0lf to %.0lf", Bottom, Top);

printf("\n\nEnter how many random numbers to generate: ");

    while(1){
        scanf("%lf", &Num);
            if(IntCheck(Num) != 0 ){
                printf("ERROR: Not an Integer \nTry Again: ");
            }
            else if(Num < 0){
                printf("ERROR: Less than 0 \nTry Again: ");
            }
            else if(IntCheck(Num) == 0 ){
                break;
            }
            else{
                printf("ERROR: Unknown \nTry Again: ");
            }
}
    printf("\n\nRandom Numbers to generate: %.0lf\n\n", Num);



int B2 = (int) Bottom;
int T2 = (int) Top;
int N2 = (int) Num;

int Max = B2;       //Can only go up from here. 
int Min = T2;       //Can only go down from here. 
//^^^^^^^^^^^ Was initialized as 0. Problem: Min was initialized as 0 and stayed at 0. 

int MyArray [N2];
int MyGraph [T2-B2+1];
memset(MyGraph, 0, sizeof(MyGraph));


printf("Array: \n");
for(i = 0; i < Num; i++){
    MyArray[i] = RandGen(T2, B2);       //rand() % (T2 - B2 + 1) + B2;

    Mean = Mean + MyArray[i];       //Sums up all values in Array

    if(MyArray[i] < Min){           //Finding Minimum in set
        Min = MyArray[i];
    }

    if(MyArray[i] > Max){           //Finding Maximum in set
        Max = MyArray[i];
    }
    printf("%d\t%d\n", i+1 , MyArray[i]);
}
printf("\n//////////////////////////////\n\n");
printf("Sorted Array:\n");

////////////////////////////////////////////////////
for(i = 0; i < N2; i++){                              //Counts frequency of numbers
    IndexVal = MyArray[i] - B2; 
/* ^^^^^^^^^^^^^^^^^^^^^^^^         Fixed Value in MyArray accessed by i. Even though i changes, MyArray may come
                                    across the same value multiple times. Subtract Bottom Range (B2), and I get the
                                    index for this value. I can add 1 for every time this happens to count frequency.   */  
        if(IndexVal >= 0 && IndexVal <= (T2-B2)){    //Making sure it doesn't access memory outside of array --> Big Bad / Generate Trash / Crash
       MyGraph[IndexVal]++;          //Counts up Frequence of numbers. 
   }
}
//////////////////////////////////////////////////
qsort(MyArray, N2, sizeof(int), compare);       //Sorts the array from lowest to highest 
for(i = 0; i < Num; i++){                       //Prints Sorted Array
    printf("%d\n", MyArray[i]);
}

printf("//////////////////////////////\n\n");

Mean = Mean / Num;
printf("Mean: %lf\n", Mean);
printf("Max: %d\n", Max);
printf("Min: %d\n", Min);

printf("\n//////////////////////////////\n\n");

printf("Frequency Chart:\n\n");
    for(i = B2; i <= T2; i++){
        printf("%d\t", i);
            for(j = 0; j < MyGraph[i - B2]; j++){
                printf("X");
            }
        printf("\n");
    }
return 0;
}

