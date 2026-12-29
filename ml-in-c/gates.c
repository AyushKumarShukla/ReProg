#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<math.h>
#define ROW_CNT 4
float data[ROW_CNT][3] = {
//	 x1, x2, y	OR
//-----------------------
	{0, 0, 0},
	{0, 1, 1},
	{1, 0, 1},
	{1, 1, 0}
};

float sigmoidf(float x){
	return (1.f / (1.f + expf(-x)));
}

float cost(float w1, float w2, float b){
	float summed_error = 0;
	for(int i=0;i<=ROW_CNT;i++){
		float x1 = data[i][0];
		float x2 = data[i][1];
		float y = data[i][2];
		float prediction = sigmoidf(x1*w1 + x2*w2 + b);
		//float prediction = x1*w1 + x2*w2;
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

float cost_dw1(float w1, float w2, float b){
	float der = (cost(w1+eps,w2,b) - cost(w1,w2,b))/eps;
	return der;
}

float cost_dw2(float w1, float w2, float b){
	float der = (cost(w1,w2+eps,b) - cost(w1,w2,b))/eps;
	return der;
}

float cost_db(float w1, float w2, float b){
	float der = (cost(w1,w2,b+eps) - cost(w1,w2,b))/eps;
	return der;
}

int main(void){
	srand(time(0));
	float w1 = ((float)rand()/(float)RAND_MAX);
	float w2 = ((float)rand()/(float)RAND_MAX);
	float b = ((float)rand()/(float)RAND_MAX);

	float learning_rate = 1.0e-1;
	float threshold = 1.0e-3;
	int cnt = 0;
	//optimization loop (finding parameter that minimizes cost function)
	while(fabs(cost(w1,w2,b)) > threshold){
		w1 -= learning_rate * cost_dw1(w1,w2,b);
		w2 -= learning_rate * cost_dw2(w1,w2,b);
		b  -= learning_rate * cost_db(w1,w2,b);
	printf(
		"step: %d, w1: %.5f, w2: %.5f, b: %.5f, der(w1): %.5f, der(w2): %.5f, der(b): %.5f, cost: %.5f\n"
		,++cnt,w1,w2,b, cost_dw1(w1,w2,b),cost_dw2(w1,w2,b),cost_db(w1,w2,b),cost(w1,w2,b));
	}
	
	printf("--------------------------------\n");
	for(size_t i=0;i<2;i++){
		for(size_t j=0;j<2;j++)
			printf("%zu | %zu ==> %f ====>%f\n",i,j, (i*w1 + j*w2 + b), sigmoidf(i*w1 + j*w2 + b));	
	}
	return 0;
}
