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

typedef struct{

	//OR COMPONENT - LAYER 1
	float or_w1;
	float or_w2;
	float or_b;

	//NAND COMPONENT - LAYER 1
	float nand_w1;
	float nand_w2;
	float nand_b;

	//AND COMPONENT - LAYER 2
	float and_w1;
	float and_w2;
	float and_b;

}XOR_Model;

float sigmoidf(float x){
	return (1.f / (1.f + expf(-x)));
}

float feed_forward(XOR_Model m, int x, int y){
	float a = sigmoidf(m.or_w1*x + m.or_w2*y + m.or_b);	
	float b = sigmoidf(m.nand_w1*x + m.nand_w2*y + m.nand_b);
	return sigmoidf(m.and_w1*a + m.and_w2*b + m.and_b);	
}



float cost(XOR_Model m){
	float summed_error = 0;
	for(int i=0;i<=ROW_CNT;i++){
		float x1 = data[i][0];
		float x2 = data[i][1];
		float y = data[i][2];
		float prediction = feed_forward(m,x1,x2);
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

float get_rand_float(){
	return ((float)rand()/(float)RAND_MAX);
}

XOR_Model rand_init(){
	XOR_Model m;

	//OR COMPONENT - LAYER 1
	m.or_w1 = get_rand_float();
	m.or_w2 = get_rand_float();
	m.or_b = get_rand_float();

	//NAND COMPONENT - LAYER 1
	m.nand_w1 = get_rand_float();
	m.nand_w2 = get_rand_float();
	m.nand_b = get_rand_float();

	//AND COMPONENT - LAYER 2
	m.and_w1 = get_rand_float();
	m.and_w2 = get_rand_float();
	m.and_b = get_rand_float();

	return m;
}

void apply_finite_diff(Xor_Model m){
	Xor_Model diff_m;

	//OR COMPONENT - LAYER 1
	m.or_w1 = get_rand_float();
	m.or_w2 = get_rand_float();
	m.or_b = get_rand_float();

	//NAND COMPONENT - LAYER 1
	m.nand_w1 = get_rand_float();
	m.nand_w2 = get_rand_float();
	m.nand_b = get_rand_float();

	//AND COMPONENT - LAYER 2
	m.and_w1 = get_rand_float();
	m.and_w2 = get_rand_float();
	m.and_b = get_rand_float();

	return m;
}



int main(void){
	srand(time(0));
	XOR_Model m = rand_init();

	float learning_rate = 1.0e-1;
	float threshold = 1.0e-3;
	int cnt = 0;
	//optimization loop (finding parameter that minimizes cost function)
	while(fabs(cost(m)) > threshold){
		apply_finite_diff(m);
		print_xor_model(m);
	}
	
	printf("--------------------------------\n");
	for(size_t i=0;i<2;i++){
		for(size_t j=0;j<2;j++)
			printf("%zu | %zu ==> %f ====>%f\n",i,j, (i*w1 + j*w2 + b), sigmoidf(i*w1 + j*w2 + b));	
	}
	return 0;
}
