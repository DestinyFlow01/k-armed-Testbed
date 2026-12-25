#include<stdlib.h>
#include<stdio.h>
#include<math.h>
#include<stdarg.h>
#include<stdbool.h>
#include<string.h>

#include "Bandit.h"
#include "Learning.h"
#include "Setup.h"

static const double PI = 3.14159265;
static const double inv_RANDMAX = 1 / ((double) RAND_MAX + 1);

//Generate a number of agents given their amounts
#ifdef DEBUG
	#define ALLOCATE_AGENT(num,ptr,type) do{\
		if((num) > 0) {\
			(ptr) = malloc(sizeof(type) * (num)); MallocCheck((ptr));	\
		} else (ptr) = NULL; \
	} while(0)
#else
	#define ALLOCATE_AGENT(num,ptr,type) do{\
		if((num) > 0) (ptr) = malloc(sizeof(type) * (num));	\
		else (ptr) = NULL; \
	} while(0)
#endif

static struct BanditInfo_General CreateInfo(const char* C_filename, int total_num_action, double initial_value, const char* fmt_methodname, ...) {
	struct BanditInfo_General info = {.total_reward = 0};

	va_list ap;
	va_start(ap, fmt_methodname);
	vsnprintf(info.method_name, MAX_METHODNAME+1, fmt_methodname, ap);
	va_end(ap);

	snprintf(info.file_name, MAX_FILENAME + 1, "%s_%s.csv", C_filename, info.method_name);
	ALLOCATE_AGENT(total_num_action, info.num_action, double);
	ALLOCATE_AGENT(total_num_action, info.value, double);
	for(int i = 0; i<total_num_action; i++) info.value[i] = initial_value;
	ALLOCATE_AGENT(total_num_action, info.probabilities, double);
	info.average_reward = 0;

	return info;
}

struct GeneralBandit* GenerateGeneralBandit(struct ConfigurationNew* config, char* C_filename) {
	struct GeneralBandit* bandit = malloc(sizeof(struct GeneralBandit) * num_model);
	#ifdef DEBUG
		MallocCheck(bandit);
	#endif

	for(int i = 0; i<num_model; i++) {
		struct GeneralParameterBandit parameter = config->parameters[i];
		struct BanditInfo_General info;
		
		if(parameter.enable_gradient) {
			if(parameter.enable_benchmark) info = CreateInfo(C_filename, total_num_action, 0, "Model_%d_Gradient_EnableBenchmark_a_%lg", i+1, parameter.StepSize);

			else info = CreateInfo(C_filename, total_num_action, 0, "Model_%d_Gradient_NotEnableBenchmark_a_%lg", i+1, parameter.StepSize);
		}
		else {
			if(parameter.StepSize != -1 && parameter.InitialValue != 0) info = CreateInfo(C_filename, total_num_action, parameter.InitialValue, "Model_%d_e_%lg_c_%lg_a_%lg_IV_%lg", i+1, parameter.Epsilon, parameter.ExploitationDegree, parameter.StepSize, parameter.InitialValue);
		
			else if (parameter.StepSize != -1 && parameter.InitialValue == 0) info = CreateInfo(C_filename, total_num_action, 0, "Model_%d_e_%lg_c_%lg_a_%lg", i+1, parameter.Epsilon, parameter.ExploitationDegree, parameter.StepSize);

			else if (parameter.StepSize == -1 && parameter.InitialValue == 0) info = CreateInfo(C_filename, total_num_action, 0, "Model_%d_e_%lg_c_%lg", i+1, parameter.Epsilon, parameter.ExploitationDegree);
			
			else info = CreateInfo(C_filename, total_num_action, parameter.InitialValue, "Model_%d_e_%lg_c_%lg_a_%lg", 
						i+1, parameter.Epsilon, parameter.ExploitationDegree, parameter.StepSize);
		}
		bandit[i] = (struct GeneralBandit) {.info = info, .parameter = parameter};
	}
	return bandit;
}

#ifdef DEBUG
	#define MALLOC_GLOBAL(ptr) ptr = malloc(sizeof(*ptr) * total_time_step); MallocCheck(ptr);
	#define MALLOC_ELEMENT_GLOBAL(ptr) ptr = calloc(num_model, sizeof(*ptr)); MallocCheck(ptr);
#else
	#define MALLOC_GLOBAL(ptr) ptr = malloc(sizeof(*ptr) * total_time_step);
	#define MALLOC_ELEMENT_GLOBAL(ptr) ptr = calloc(num_model, sizeof(*ptr));
#endif

void AllocateGlobal(int num_model) {
	MALLOC_GLOBAL(summary_avg_reward);
	MALLOC_GLOBAL(summary_cum_reward);
	MALLOC_GLOBAL(summary_optimal_action);

	for(int i = 0; i<total_time_step; i++) {
		MALLOC_ELEMENT_GLOBAL(summary_avg_reward[i]);
		MALLOC_ELEMENT_GLOBAL(summary_cum_reward[i]);
		MALLOC_ELEMENT_GLOBAL(summary_optimal_action[i]);
	}

	actual_Value = malloc(sizeof(*actual_Value) * total_num_action);
	#ifdef DEBUG
		MallocCheck(actual_Value);
	#endif
}

//The new one : 
void Print_GeneralBandits(struct GeneralBandit* bandit) {
	printf("Default : \n\t- Initial value = 0\n\t- Step size is not printed if it is -1 with the sample-average is used\n\n");
	for(int i = 0; i<num_model; i++) {
		struct GeneralParameterBandit parameter = bandit[i].parameter;
		printf("Model %d : \n", i+1);
		printf("Method name : %s\n", bandit[i].info.method_name);
		printf("File name : %s\n", bandit[i].info.file_name);
		if(parameter.Epsilon != 0) printf("Epsilon : %lg\n", parameter.Epsilon);
		if(parameter.StepSize != -1) printf("Step size : %lg\n", parameter.StepSize);
		if(parameter.InitialValue != 0) printf("Initial Value : %lg\n\n", parameter.InitialValue);

		printf("\n");
	}
}

//Generate actual value : 
void GenerateActualValue(double mean, double std) {
	optimal_action_index = 0; 
	double optimal_action_value = Normal_RNG(mean, std);
	actual_Value[0] = optimal_action_value;

	for(int i = 1; i<total_num_action; i++) {
		if( (actual_Value[i] = Normal_RNG(mean, std)) > optimal_action_value) {
			optimal_action_value = actual_Value[i];
			optimal_action_index = i;
		}
	}
}

//Reward function : 
//Box-Muller transformation : 
inline double StdNormal_RNG() {
	//Uniform distribution : 
	double U1 = rand() * inv_RANDMAX;
	double U2 = rand() * inv_RANDMAX;

	//Transformation : 
	double Z = sqrt( fabs(-2 * log(U1 + 1e-8))) * sin(2*PI*U2);
	return Z;
}

inline double Normal_RNG(double mean, double std) {
	return mean + std * StdNormal_RNG();
}

inline double Reward(int action_index, double* mean) {
	ActionIndexCheck(action_index);
	return Normal_RNG(mean[action_index], 1);
}

//Common error checking : 
inline void ActionIndexCheck(int action_index) {
	if(action_index < 0 || action_index >= total_num_action) {
		fprintf(stderr, "Action index must be between 0 and %d-1. Terminating...\n", total_num_action);
		exit(EXIT_FAILURE);
	}
}

inline void MallocCheck(void* var) {
	if(var == NULL) {
		fprintf(stderr, "Malloc fails. Terminating...\n");
		exit(EXIT_FAILURE);
	}
}

//Action selection
int ActionSelection(struct GeneralBandit* bandit, double sqrt_lnt) {
	if(bandit->parameter.enable_gradient) {
		//Calculating probabilities
		CalculateProbabilities(&bandit->info);

		//Proceed to action selection
		double* probabilities = bandit->info.probabilities;

		double threshold_probabilities[total_num_action + 1];
		threshold_probabilities[0] = 0; threshold_probabilities[1] = probabilities[0];
		for(int i = 1; i<total_num_action; i++) threshold_probabilities[i+1] = threshold_probabilities[i] + probabilities[i];
		
		//Taking random number from 0 to 1 : 
		double random_number = rand() * inv_RANDMAX;
		for(int i = 0; i<total_num_action; i++) {
			double num_left = threshold_probabilities[i], num_right = threshold_probabilities[i+1];

			if(random_number >= num_left && random_number < num_right) return i;
		}
		return total_num_action - 1;
	}
	
	//Nongradient bandit
	struct BanditInfo_General* info = &bandit->info;
	struct GeneralParameterBandit* parameter = &bandit->parameter;

	//Preprocessing
	double value[total_num_action]; memcpy(value, info->value, total_num_action * sizeof(double));
	if (parameter->ExploitationDegree > 0) {
		for (int idx = 0; idx < total_num_action; idx++) {
			if (info->num_action[idx] == 0) value[idx] = INFINITY;
			else value[idx] += parameter->ExploitationDegree * sqrt_lnt / sqrt(info->num_action[idx]);
		}
	}

	//Proceed to the action selection
	double epsilon = parameter->Epsilon;
	#ifdef DEBUG
		if(epsilon < 0 || epsilon > 1) {
			fprintf(stderr, "Epsilon (The probability for exploring) must be between 0 and 1. Terminating...\n");
			exit(EXIT_FAILURE);
		}
	#endif

	//Taking a random number : 
	double prob = rand() * inv_RANDMAX ;

	//Exploration : 
	if(prob < epsilon) return rand() % total_num_action; //Taking random action selection
	
	//Exploitation
	int index_highest_val[total_num_action]; memset(index_highest_val, 0, total_num_action * sizeof(index_highest_val[0]));
	double max_val = value[0];
	int index = 0;
	index_highest_val[index++] = 0;
	for(int i = 1; i < total_num_action; i++) {
		if(max_val < value[i]) {
			max_val = value[i];
			index = 0; 
			index_highest_val[index++] = i;
		}
		else if (max_val == value[i]) index_highest_val[index++] = i;
	}

	if(index != 1) {
		//Select at random : 
		return index_highest_val[rand() % index];
	}
	else return index_highest_val[0];	
}

//Calculating probabilities : 
void CalculateProbabilities(struct BanditInfo_General* info) {
	double* numerical_preferences = info->value;
	
	//Determining maximum value of numerical preferences
	double max_preferences = *numerical_preferences;

	for(int i = 1; i < total_num_action; i++) {
		if(max_preferences < numerical_preferences[i]) max_preferences = numerical_preferences[i];
	}

	//Calculating probabilities : 
	double exp_preferences[total_num_action], sum_exp = 0;
	for(int i = 0; i<total_num_action; i++) {
		double exp_val = exp(numerical_preferences[i] - max_preferences);
		exp_preferences[i] = exp_val;
		sum_exp += exp_val;
	}

	for(int i = 0; i<total_num_action; i++) info->probabilities[i] = exp_preferences[i] / sum_exp;
}

//Updating value function :
void UpdateValueFunction(struct GeneralBandit* bandit, int action_index, double next_reward) {
	#ifdef DEBUG
		ActionIndexCheck(action_index);
	#endif

	struct BanditInfo_General* info = &bandit->info;
	struct GeneralParameterBandit* parameter = &bandit->parameter;

	if(!parameter->enable_gradient) {
		double step_size = parameter->StepSize;

		info->num_action[action_index]++;
		info->total_reward += next_reward;
		
		double old_value = info->value[action_index];
		if(step_size != -1) info->value[action_index] += (next_reward - old_value) * step_size;
		
		else info->value[action_index] += (next_reward - old_value) / info->num_action[action_index];

		return;		
	}

	double term = parameter->StepSize * (next_reward - info->average_reward);

	for(int i = 0; i < action_index; i++) info->value[i] -= term * info->probabilities[i];
	info->value[action_index] += term * (1-info->probabilities[action_index]);
	for(int i = action_index + 1; i < total_num_action; i++) info->value[i] -= term * info->probabilities[i];

	//Updating total reward, average reward will be updated in the main loop
	info->total_reward += next_reward; 
}

//Outputting file : 
void SaveHistory(char* filename, int method_idx) {
	printf("Saving into %s with method_idx %d\n", filename, method_idx);

	FILE* fp = fopen(filename, "w");
	#ifdef DEBUG
		if(fp == NULL) {
			fprintf(stderr, "Filename `%s` can't be opened. Terminating...\n", filename);
			exit(EXIT_FAILURE);
		}
	#endif
	
	//Summary : 
	//				Model 1		Model 2
	//Time index
	fprintf(fp, "time,avg_reward,cum_reward,opt_action\n");
	for(int i = 0; i < total_time_step; i++) {
		fprintf(fp, "%d,%lf,%lf,%lf\n", i, 
			summary_avg_reward[i][method_idx], 
			summary_cum_reward[i][method_idx], 
			summary_optimal_action[i][method_idx]
		);
	}

	fclose(fp);
}

//Free unused memories : 
inline void DestroyInfo(struct BanditInfo_General *info) {
	free(info->num_action);
	free(info->value);
	free(info->probabilities);
}

#define DESTROY(num, ptr) for(int i = 0; i<num; i++) DestroyInfo(&ptr[i].info); \
								free(ptr); \
								ptr = NULL;

void DestroyGeneralBandit(struct GeneralBandit* bandit) {
	DESTROY(num_model, bandit);
}

void DestroyGlobal() {
	for(int i = 0; i<total_time_step; i++) {
		free(summary_avg_reward[i]);
		free(summary_cum_reward[i]);
		free(summary_optimal_action[i]);
	}
	free(summary_avg_reward); summary_avg_reward = NULL;
	free(summary_cum_reward); summary_cum_reward = NULL;
	free(summary_optimal_action); summary_optimal_action = NULL;
	free(actual_Value); actual_Value = NULL;
}

void Emptying_NumAction_Value(struct GeneralBandit* bandit, int num_model) {
	for(int i = 0; i<num_model; i++) {
		struct GeneralBandit* agent = bandit + i;
		memset(agent->info.num_action, 0, sizeof(*agent->info.num_action) * total_num_action);
		for(int j = 0; j < total_num_action; j++) agent->info.value[j] = agent->parameter.InitialValue;
		agent->info.average_reward = 0;
		agent->info.total_reward = 0; 
	}
}