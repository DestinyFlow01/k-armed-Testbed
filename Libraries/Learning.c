#include<stdlib.h>
#include<stdio.h>
#include<math.h>
#include<stdbool.h>
#include<string.h>

#include "Bandit.h"
#include "Learning.h"
#include "Setup.h"

static const double PI = 3.14159265;

//Generate a number of agents given their amounts
//The available options for now are greedy, e-greedy, Nonstationary and Optimistic IV
struct Bandits GenerateBandits(struct Configuration config, char* C_filename) {
	int num_greedy = config.num_greedy; 
	int num_epsgreedy = config.num_egreedy;
	int num_nonstationary = config.num_NS;
	int num_optimistic = config.num_optimistic;
	
	struct Bandits bandits;

	if(num_greedy > 0) {
		bandits.greedy = malloc(sizeof(struct GreedyBandit) * num_greedy); 
		#ifdef DEBUG
			MallocCheck(bandits.greedy);
		#endif
	} else bandits.greedy = NULL;
	
	if(num_epsgreedy > 0) {
		bandits.e_greedy = malloc(sizeof(struct EpsilonGreedyBandit) * num_epsgreedy);
		#ifdef DEBUG
			MallocCheck(bandits.e_greedy);
		#endif
	} else bandits.e_greedy = NULL;
	
	if(num_nonstationary > 0) {
		bandits.nonstationary = malloc(sizeof(struct NonStationaryBandit) * num_nonstationary);
		#ifdef DEBUG
			MallocCheck(bandits.nonstationary);
		#endif
	} else bandits.nonstationary = NULL;

	if(num_optimistic > 0) {
		bandits.optimistic = malloc(sizeof(struct OptimisticBandit) * num_optimistic);
		#ifdef DEBUG
			MallocCheck(bandits.optimistic);
		#endif
	} else bandits.optimistic = NULL;

	

	struct BanditInfo_General info;

	//Greedy :
	for(int i = 0; i<num_greedy; i++) {
		// Constructing the element for BanditInfo :
		snprintf(info.method_name, MAX_METHODNAME + 1, "greedy_%d", i+1);
		double* num_action = malloc(sizeof(*(info.num_action)) * total_num_action);
		#ifdef DEBUG
			MallocCheck(num_action);
		#endif
		double* value = malloc(sizeof(*(info.value)) * total_num_action);
		#ifdef DEBUG
			MallocCheck(value);
		#endif
		snprintf(info.file_name, MAX_FILENAME + 1, "%s_greedy_%d.csv", C_filename, i+1);
		
		info.total_reward = 0; 
		info.num_action = num_action;
		info.value = value;

		bandits.greedy[i] = (struct GreedyBandit) {
			.info = info, 
			.Action = ActionSelection_EpsilonGreedy, 
			.Value = UpdateValueFunction_NonStationary
		};
	}

	//Epsilon greedy : 
	for(int i = 0; i<num_epsgreedy; i++) {
		// Constructing the element for BanditInfo :
		snprintf(info.method_name, MAX_METHODNAME + 1, "egreedy_%lg_%d", config.param_egreedy[i].epsilon * 100, i+1);
		double* num_action = malloc(sizeof(*(info.num_action)) * total_num_action);
		#ifdef DEBUG
			MallocCheck(num_action);
		#endif
		double* value = malloc(sizeof(*(info.value)) * total_num_action);
		#ifdef DEBUG
			MallocCheck(value);
		#endif
		snprintf(info.file_name, MAX_FILENAME + 1, "%s_egreedy_%lg_%d.csv", C_filename, config.param_egreedy[i].epsilon * 100, i+1);

		info.total_reward = 0; 
		info.num_action = num_action;
		info.value = value;

		bandits.e_greedy[i] = (struct EpsilonGreedyBandit) {
			.info = info, 
			.parameter = config.param_egreedy[i],
			.Action = ActionSelection_EpsilonGreedy, 
			.Value = UpdateValueFunction_NonStationary
		};
	}

	//Nonstationary : 
	for(int i = 0; i<num_nonstationary; i++) {
		// Constructing the element for BanditInfo :
		snprintf(info.method_name, MAX_METHODNAME + 1, "NS_e%lg_a%lg_%d",config. param_NS[i].epsilon * 100, config.param_NS[i].StepSize, i+1);
		double* num_action = malloc(sizeof(*(info.num_action)) * total_num_action);
		#ifdef DEBUG
			MallocCheck(num_action);
		#endif
		double* value = malloc(sizeof(*(info.value)) * total_num_action);
		#ifdef DEBUG
			MallocCheck(value);
		#endif
		snprintf(info.file_name, MAX_FILENAME + 1, "%s_NS_e%lg_a%lg_%d.csv", C_filename, config.param_NS[i].epsilon * 100, config.param_NS[i].StepSize, i+1);

		info.total_reward = 0; 
		info.num_action = num_action;
		info.value = value;

		bandits.nonstationary[i] = (struct NonStationaryBandit) {
			.info = info, 
			.parameter = config.param_NS[i],
			.Action = ActionSelection_EpsilonGreedy, 
			.Value = UpdateValueFunction_NonStationary
		};
	}

	//Optimistic
	for(int i = 0; i<num_optimistic; i++) {
		// Constructing the element for BanditInfo :
		snprintf(info.method_name, MAX_METHODNAME + 1, "Opt_IV_%lg_%d", config.param_optimistic[i].InitialValue, i+1);
		double* num_action = malloc(sizeof(*(info.num_action)) * total_num_action);
		#ifdef DEBUG
			MallocCheck(num_action);
		#endif
		double* value = malloc(sizeof(*(info.value)) * total_num_action);
		#ifdef DEBUG
			MallocCheck(value);
		#endif
		for(int i = 0; i<total_num_action; i++) value[i] = config.param_optimistic[i].InitialValue;
		snprintf(info.file_name, MAX_FILENAME + 1, "%s_Opt_IV_%lg_%d.csv", C_filename, config.param_optimistic[i].InitialValue, i+1);

		info.total_reward = 0; 
		info.num_action = num_action;
		info.value = value;

		bandits.optimistic[i] = (struct OptimisticBandit) {
			.info = info, 
			.parameter = config.param_optimistic[i],
			.Action = ActionSelection_EpsilonGreedy, 
			.Value = UpdateValueFunction_NonStationary
		};
	}
	return bandits;
}

void AllocateGlobal(int num_model) {
	summary_avg_reward = malloc(sizeof(*summary_avg_reward) * total_time_step);
	#ifdef DEBUG
		MallocCheck(summary_avg_reward);
	#endif
	summary_cum_reward = malloc(sizeof(*summary_cum_reward) * total_time_step);
	#ifdef DEBUG
		MallocCheck(summary_cum_reward);
	#endif
	summary_optimal_action = malloc(sizeof(*summary_optimal_action) * total_time_step);
	#ifdef DEBUG
		MallocCheck(summary_optimal_action);
	#endif

	for(int i = 0; i<total_time_step; i++) {
		summary_avg_reward[i] = calloc(num_model, sizeof(*summary_avg_reward[i]));
		#ifdef DEBUG
			MallocCheck(summary_avg_reward[i]);
		#endif
		summary_cum_reward[i] = calloc(num_model, sizeof(*summary_cum_reward[i]));
		#ifdef DEBUG
			MallocCheck(summary_cum_reward[i]);
		#endif
		summary_optimal_action[i] = calloc(num_model, sizeof(*summary_optimal_action[i]));
		#ifdef DEBUG
			MallocCheck(summary_optimal_action[i]);
		#endif
	}

	actual_Value = malloc(sizeof(*actual_Value) * total_num_action);
	#ifdef DEBUG
		MallocCheck(actual_Value);
	#endif
}

void Print_Greedy(struct GreedyBandit *greedy, int num) {
	for(int i = 0; i<num; i++) {
		printf("Greedy %d : \n", i+1);
		printf("Method name : %s\n", greedy[i].info.method_name);
		printf("File name : %s\n\n", greedy[i].info.file_name);
	}
}

void Print_EpsilonGreedy(struct EpsilonGreedyBandit *e_greedy ,int num) {
	for(int i = 0; i<num; i++) {
		printf("Epsilon Greedy %d : \n", i+1);
		printf("Method name : %s\n", e_greedy[i].info.method_name);
		printf("File name : %s\n", e_greedy[i].info.file_name);
		printf("Epsilon : %lg\n\n", e_greedy[i].parameter.epsilon);
	}
}

void Print_Nonstationary(struct NonStationaryBandit *nonstationary, int num) {
	for(int i = 0; i<num; i++) {
		printf("Nonstationary %d : \n", i+1);
		printf("Method name : %s\n", nonstationary[i].info.method_name);
		printf("File name : %s\n\n", nonstationary[i].info.file_name);
		printf("Epsilon : %lg\n", nonstationary[i].parameter.epsilon);
		printf("Step size : %lg\n\n", nonstationary[i].parameter.StepSize);
	}
}

void Print_Optimistic(struct OptimisticBandit *optimistic, int num) {
	for(int i = 0; i<num; i++) {
		printf("Nonstationary %d : \n", i+1);
		printf("Method name : %s\n", optimistic[i].info.method_name);
		printf("File name : %s\n\n", optimistic[i].info.file_name);
		printf("Step size : %lg\n\n", optimistic[i].parameter.InitialValue);
	}
}

void Print_Bandits(struct Bandits *bandits, struct Configuration *config) {
	Print_Greedy(bandits->greedy, config->num_greedy);
	Print_EpsilonGreedy(bandits->e_greedy, config->num_egreedy);
	Print_Nonstationary(bandits->nonstationary, config->num_NS);
	Print_Optimistic(bandits->optimistic, config->num_optimistic);
}


//Generate actual value : 
void GenerateActualValue() {
	optimal_action_index = 0; 
	double optimal_action_value = StdNormal_RNG();
	actual_Value[0] = optimal_action_value;

	for(int i = 1; i<total_num_action; i++) {
		if( (actual_Value[i] = StdNormal_RNG()) > optimal_action_value) {
			optimal_action_value = actual_Value[i];
			optimal_action_index = i;
		}
	}
}

//Reward function : 
//Box-Muller transformation : 
double StdNormal_RNG() {
	//Uniform distribution : 
	double U1 = rand() / ((double) RAND_MAX + 1);
	double U2 = rand() / ((double) RAND_MAX + 1);

	//Transformation : 
	double Z = sqrt(-2 * log(U1 + 1e-8)) * sin(2*PI*U2);
	return Z;
}

double Normal_RNG(double mean, double std) {
	return mean + std * StdNormal_RNG();
}

double Reward(int action_index, double* mean) {
	ActionIndexCheck(action_index);
	return Normal_RNG(mean[action_index], 1);
}

//Common error checking : 
void ActionIndexCheck(int action_index) {
	if(action_index < 0 || action_index >= total_num_action) {
		fprintf(stderr, "Action index must be between 0 and %d-1. Terminating...\n", total_num_action);
		exit(EXIT_FAILURE);
	}
}

void MallocCheck(void* var) {
	if(var == NULL) {
		fprintf(stderr, "Malloc fails. Terminating...\n");
		exit(EXIT_FAILURE);
	}
}

//Action selection
int ActionSelection_EpsilonGreedy(double* value, double epsilon) {
	#ifdef DEBUG
		if(epsilon < 0 || epsilon > 1) {
			fprintf(stderr, "Epsilon (The probability for exploring) must be between 0 and 1. Terminating...\n");
			exit(EXIT_FAILURE);
		}
	#endif

	//Taking a random number : 
	double prob = rand() / ((double) RAND_MAX + 1);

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

//Updating value function : 
void UpdateValueFunction_NonStationary(struct BanditInfo_General* bandit, int action_index, double next_reward, double step_size) {
	#ifdef DEBUG
		ActionIndexCheck(action_index);
	#endif

	bandit->num_action[action_index]++;
	bandit->total_reward += next_reward;
	
	double old_value = bandit->value[action_index];
	bandit->value[action_index] += (next_reward - old_value) * step_size;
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
void DestroyInfo(struct BanditInfo_General *info) {
	free(info->num_action);
	free(info->value);
}

void DestroyBandit(struct Bandits *bandit, struct Configuration* config) {
	for(int i = 0; i<config->num_greedy; i++) DestroyInfo(&bandit->greedy[i].info);
	free(bandit->greedy);
	bandit->greedy = NULL;

	for(int i = 0; i<config->num_egreedy; i++) DestroyInfo(&bandit->e_greedy[i].info);
	free(bandit->e_greedy);
	bandit->e_greedy = NULL;

	for(int i = 0; i<config->num_NS; i++) DestroyInfo(&bandit->nonstationary[i].info);
	free(bandit->nonstationary);
	bandit->nonstationary = NULL;

	for(int i = 0; i<config->num_optimistic; i++) DestroyInfo(&bandit->optimistic[i].info);
	free(bandit->optimistic);
	bandit->optimistic = NULL;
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