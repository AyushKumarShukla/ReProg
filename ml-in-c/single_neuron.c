#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<math.h>
#define ROW_CNT 5
float data[ROW_CNT][2] = {
//	 x  y
//-----------------------
	{1, 2},
	{2, 4},
	{3, 6},
	{4, 8},
	{5, 10}
};

// MODEL: y = x*w + b
// w is a parameter of the model
// x is the input data
// y is the predicted output


// cost function: Gives how erroneous predictions are
float cost(float w,float b){
	float summed_error = 0;
	for(int i=0;i<=ROW_CNT;i++){
		float x = data[i][0];
		float y = data[i][1];
		float prediction = x*w + b;
		float error = y - prediction;
		float squared_error = error * error;
		summed_error += squared_error;
	}
	summed_error /= ROW_CNT;
	return summed_error;
}

// Gives the direction and intensity of slope
// slope is the tendency of the function's growth
// High values mean high slopes
// Slope of 0 means no slope at all
// Positive slope means function increases with independent variable
// Negative slope means function decreases with independent variable
float eps = 1.0e-3;

float cost_dw(float w, float b){
	float der = (cost(w+eps,b) - cost(w,b))/eps;
	return der;
}

float cost_db(float w, float b){
	float der = (cost(w,b+eps) - cost(w,b))/eps;
	return der;
}

int main(void){
	srand(time(0));
	float w = ((float)rand()/(float)RAND_MAX) * 100;
	float b = ((float)rand()/(float)RAND_MAX) * 100;
	float learning_rate = 1.0e-1;
	float threshold = 1.0e-3;
	int cnt = 0;
	//optimization loop (finding parameter that minimizes cost function)
	while(fabs(cost(w,b)) > threshold){
		w -= learning_rate * cost_dw(w,b);
		b -= learning_rate * cost_db(w,b);
    	printf("step: %d, w: %.5f, b: %.5f, der(w): %.5f, der(b): %.5f, cost: %.5f\n",++cnt,w,b,cost_dw(w,b),cost_db(w,b),cost(w,b));
	}	
	return 0;
}
