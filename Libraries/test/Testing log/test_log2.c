#include<stdio.h>
#include<math.h>
#include<stdlib.h>
#include<string.h>

//Support only window and linux
#if defined _WIN32
	#include<windows.h>
	#include<stdint.h>
	#define OS_NAME "Windows"
#elif defined __linux__
	#include<time.h>
	#define OS_NAME "Linux"
#endif
#define FILE_NAME "log_lib2_" OS_NAME ".csv"

struct Result{
	double answer; 
	double time;
};

struct Result test(double);

int main(void) {
	FILE* fp_library; 

	if( (fp_library = fopen(FILE_NAME, "w")) == NULL) {
		printf("File %s can't be opened. Terminating...\n", FILE_NAME);
		exit(EXIT_FAILURE);
	}

	fprintf(fp_library, "number,value,avg_time\n");
	printf("Running in %s\n\n", OS_NAME);

	int size = 1e6; 
	int repeat_times = 100; 
	double inv_repeat_times = 1.0/repeat_times;

	double sum_timediff_library = 0; 

	for(int i = 1; i<=size; i++) {
		double timediff_library = 0;
		double value_library = 0;
		
		//Repeat for some amount and take the average time
		for(int times = 0; times < repeat_times; times++) {
			struct Result result_library = test(i); 
			timediff_library += result_library.time;
			value_library += result_library.answer;
		}

		timediff_library *= inv_repeat_times;
		value_library *= inv_repeat_times; 
		fprintf(fp_library, "%d,%lf,%lf\n", i, value_library, timediff_library);
		sum_timediff_library += timediff_library;
	}

	printf("Time difference for library = %lg ns\n", sum_timediff_library);
	printf("Average time difference for library = %lg ns\n", sum_timediff_library/size);

	fclose(fp_library);
}

struct Result test(double value) {
	//Begin time measurement : 
	#ifdef _WIN32
		LARGE_INTEGER frequency, start, end;
		QueryPerformanceFrequency(&frequency);
		QueryPerformanceCounter(&start);
	#elif defined __linux__
		struct timespec begin, end; 
		clock_gettime(CLOCK_MONOTONIC, &begin);
	#endif

	double log_value = log(value);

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
	return (struct Result) {.answer = log_value, .time = time};
}