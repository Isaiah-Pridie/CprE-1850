// 185 Lab 7
//This Code for Excel Output
#include <stdio.h>

#define MAXPOINTS 10000

// compute the average of the first num_items of buffer
double avg(double buffer[], int num_items){
		int i;
		double sum = 0;

		for(i = 0; i < num_items; i++){
			sum = sum + buffer[i];
		}
	sum = sum / num_items;
	//printf("avg: ");			//for debugging
	return sum;
}

//update the max and min of the first num_items of array
void maxmin(double array[], int num_items, double* max, double* min){


	int i;
	*max = array[0];
	*min = array[0];

	for(i = 0; i < num_items; i++){
		if(*max < array[i]){
			*max = array[i];
		}
		
		if(*min > array[i]){
			*min = array[i];
		}
	}

	return;
}


//shift length-1 elements of the buffer to the left and put the 
//new_item on the right.
void updatebuffer(double buffer[], int length, double new_item){		//ME updates the actual array

	int i;
	for(i = 0; i < length - 1; i++){
		buffer[i] = buffer[i+1];			//		if i = 5: 	[5] = [6]	 --> 	shifts index from 6 down to 5 aka shifts left. 
	}
	//printf("↻ ");	//for debugging
	buffer[length - 1] = new_item;					// 		After shifting all elements, we are missing the right most element. This becomes new_item
	//^^^^^^^^^		i, not i+1, b/c it already adds one to i after last iteration of for loop, and fails to go through another iteration

	return;
}

int main(int argc, char* argv[]) {
	
	/* DO NOT CHANGE THIS PART OF THE CODE */

	double x[MAXPOINTS], y[MAXPOINTS], z[MAXPOINTS];			//ME THESE ARE ARRAYS BEING INITIALLIZED WITH SIZE 10,000
	int lengthofavg = 0;
	if (argc>1) {
		sscanf(argv[1], "%d", &lengthofavg );
		printf("You entered a buffer length of %d\n", lengthofavg);
	}
	else {
		printf("Enter a length on the command line\n");
		return -1;
	}
	if (lengthofavg <1 || lengthofavg >MAXPOINTS) {
		printf("Invalid length\n");
		return -1;
	}

	
	/* PUT YOUR CODE HERE */
	double gx, gy, gz;	
	int X, Y, Z, E;		//	Square = X 	 |	 Triangle = Y 	 |	 Circle = Z	  |		Extra = E
	double max;
	double min;
	double t;	//time //I want this to make my graphs nicer. 
	int i=0;
	int skip = 0;
	double hold;


//Make things look nice AND make it easier to copy and paste data into excel.
printf("Time, gx, gy, gz, avg(x), avg(y), avg(z), Xmax, Xmin, Ymax, Ymin, Zmax, Zmin\n");
	
	while(1){
		scanf("%lf, %lf, %lf, %lf, %d, %d, %d, %d", &t, &gx, &gy, &gz, &Y, &Z, &E, &X);

		x[i] = gx;
		y[i] = gy;
		z[i] = gz;
		i+=1;		//if i is less than lengthofavg, update array --> not enough values in array to compute average.

		if(i >= lengthofavg){
			
			if(skip == 0){
				hold = t;		// used for printf statement for time
				skip++;
			}

			//Print Time
			printf("%.3lf,\t", (t - hold)/1000);		// used to print time starting at 0

            //Calling Buffer Array Shifts
			updatebuffer(x, lengthofavg, gx);
			updatebuffer(y, lengthofavg, gy);
			updatebuffer(z, lengthofavg, gz);

            //Printing Accelerometer Data
			printf("%lf,\t", gx);
			printf("%lf,\t", gy);		
        	printf("%lf,\t", gz);		

            //Calling and Printing Averages
			printf("%lf,\t", avg(x, lengthofavg));
			printf("%lf,\t", avg(y, lengthofavg));
			printf("%lf,\t", avg(z, lengthofavg));

            //Call and Print Min/Max of X,Y,Z Buffer Array
			maxmin(x, lengthofavg, &max, &min);
            printf("%lf,\t%lf,\t", max, min);

			maxmin(y, lengthofavg, &max, &min);
            printf("%lf,\t%lf,\t", max, min);

			maxmin(z, lengthofavg, &max, &min);
            printf("%lf,\t%lf,\n", max, min);

		}
		fflush(stdout);
		if(X == 1){
			return 0;
		}
	}

return 0;
}



