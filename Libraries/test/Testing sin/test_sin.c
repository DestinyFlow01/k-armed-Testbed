#include<stdio.h>
#include<math.h>
#include<stdlib.h>
#include<string.h>

#define PRINT(x) printf(#x " = %lf\n", x)
#define TOLERANCE 1e-12
#define PI 3.14159265

//Support only window and linux
#if defined _WIN32
	#include<windows.h>
	#include<stdint.h>
	#define OS_NAME "Windows"
#elif defined __linux__
	#include<time.h>
	#define OS_NAME "Linux"
#endif
#define FILE_NAME_LIBRARY "sin_library_" OS_NAME ".csv"
#define FILE_NAME_PRESENT "sin_present_" OS_NAME ".csv"

struct Result{
	double answer; 
	double time;
};

double my_sin(double);
struct Result test(char*, double);

int main(void) {
	FILE* fp_library; 
	FILE* fp_present; 

	if( (fp_library = fopen(FILE_NAME_LIBRARY, "w")) == NULL ) {
		printf("File %s can't be opened. Terminating...\n", FILE_NAME_LIBRARY);
		exit(EXIT_FAILURE);
	}

	if( (fp_present = fopen(FILE_NAME_PRESENT, "w")) == NULL ) {
		printf("File %s can't be opened. Terminating...\n", FILE_NAME_PRESENT);
		exit(EXIT_FAILURE);
	}

	fprintf(fp_library, "number,value,avg_time\n");
	fprintf(fp_present, "number,value,avg_time\n");
	printf("Running in %s\n\n", OS_NAME);

	int size = 1e6; 
	int repeat_times = 100; 
	double inv_repeat_times = 1.0/repeat_times;

	double sum_timediff_present = 0, sum_timediff_library = 0; 

	for(int i = 0; i<size; i++) {
		double timediff_present = 0, timediff_library = 0;
		double value_present = 0, value_library = 0;
		
		//Repeat for some amount and take the average time
		for(int times = 0; times < repeat_times; times++) {
			struct Result result_library = test("Library", i); 
			timediff_library += result_library.time;
			value_library += result_library.answer;
		}

		for(int times = 0; times < repeat_times; times++) {
			struct Result result_present = test("Present", i); 
			timediff_present += result_present.time;
			value_present += result_present.answer;
		}

		timediff_present *= inv_repeat_times; timediff_library *= inv_repeat_times;
		value_library *= inv_repeat_times; value_present *= inv_repeat_times;
		fprintf(fp_library, "%d,%lf,%lf\n", i, value_library, timediff_library);
		fprintf(fp_present, "%d,%lf,%lf\n", i, value_present, timediff_present);
		sum_timediff_present += timediff_present;
		sum_timediff_library += timediff_library;
	}

	printf("Time difference for library = %lg ns\n", sum_timediff_library);
	printf("Time difference for present = %lg ns\n", sum_timediff_present);
	printf("Ratio present to library = %lg x\n", sum_timediff_present/sum_timediff_library);
	printf("Average time difference for library = %lg ns\n", sum_timediff_library/size);
	printf("Average time difference for present = %lg ns\n", sum_timediff_present/size);

	fclose(fp_library);
	fclose(fp_present);

	double x = -30000;
	printf("For x = %lf :\n", x);
	struct Result test_present = test("Present", x);
	struct Result test_library = test("Library", x);
	printf("Present : sin(%lf) = %lf, time = %lg ns\n", x, test_present.answer, test_present.time);
	printf("Library : sin(%lf) = %lf, time = %lg ns\n\n", x, test_library.answer, test_library.time);
}

double my_sin(double x) {
	double multiplier = 1 - 2 * (x < 0); 
	if(x < 0 || x > 2*PI) {
		x *= 1 - 2 * (x < 0);
		int divisor = x / (2*PI) - ( (x < 0) );
		x -= divisor * 2 * PI;
	}

	double sum = 0; 
	double x2 = x * x;
	int n = 0; 
	double current_term = x;

	while(fabs(current_term) > TOLERANCE) {
		sum += current_term;
		n++;
		current_term *= -x2 / (2*n * (2*n+1));
	}
	return sum * multiplier;
}

struct Result test(char* mode, double value) {
	if ( strcmp(mode, "Present") != 0 &&  strcmp(mode, "Library") != 0) {
		fprintf(stderr, "Mode does not exist. Terminating...\n");
		exit(EXIT_FAILURE);
	}

	//Begin time measurement : 
	#ifdef _WIN32
		LARGE_INTEGER frequency, start, end;
		QueryPerformanceFrequency(&frequency);
		QueryPerformanceCounter(&start);
	#elif defined __linux__
		struct timespec begin, end; 
		clock_gettime(CLOCK_MONOTONIC, &begin);
	#endif

	double sqrt_value;
	if(strcmp(mode, "Present") == 0) sqrt_value = my_sin(value);
	else if (strcmp(mode, "Library") == 0) sqrt_value = sin(value);

	//Ending the measurement : 
	double time;
	#ifdef _WIN32
		QueryPerformanceCounter(&end);
		uint64_t elapsed_ticks = end.QuadPart - start.QuadPart;
		time = (elapsed_ticks * 1000000000ULL)/frequency.QuadPart; 
	#elif defined __linux__ 
		clock_gettime(CLOCK_MONOTONIC, &end);
		time = (end.tv_sec - begin.tv_sec)*1e9 + (end.tv_nsec - begin.tv_nsec);
	#endif
	return (struct Result) {.answer = sqrt_value, .time = time};
}