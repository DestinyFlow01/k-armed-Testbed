#include<stdlib.h>
#include<stdio.h>
#include<math.h>
#include<stdbool.h>
#include "Bandit.h"
#include "Learning.h"
#include "Setup.h"

static const double PI = 3.14159265;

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

//Action selection : 
void SizeCheck(int size) {
	if(size < 0) {
		fprintf(stderr, "Value array size can't be negative. Terminating...\n");
		exit(EXIT_FAILURE);
	}

	if(size > total_num_action) {
		fprintf(stderr, "Value array size can't be larger than the total number of action. Terminating...\n"); 
		exit(EXIT_FAILURE);
	}
}

void ActionIndexCheck(int action_index) {
	if(action_index < 0 || action_index >= total_num_action) {
		fprintf(stderr, "Action index must be between 0 and %d-1. Terminating...\n", total_num_action);
		exit(EXIT_FAILURE);
	}
}

double ActionSelection_Greedy(double* value, int size, bool check) {
	if(check) SizeCheck(size);
	
	int index_max = 0, value_max = value[0];

	for(int i = 1; i<size; i++) {
		if(value_max < value[i]) {
			value_max = value[i];
			index_max = i;
		}
	}
	return index_max;
}

double ActionSelection_EpsilonGreedy(double* value, int size, double epsilon) {
	if(epsilon < 0 && epsilon > 1) {
		fprintf(stderr, "Epsilon (The probability for exploring) must be between 0 and 1. Terminating...\n");
		exit(EXIT_FAILURE);
	}

	SizeCheck(size);

	//Taking a random number : 
	int prob = rand() / ((double) RAND_MAX + 1);

	//Exploitation or exploration : 
	if(prob < epsilon) return rand() % size; //Taking random action selection
	else return ActionSelection_Greedy(value, size, false);	
}

//Updating value function : 
void UpdateValueFunction_Stationary(struct BanditInfo_General* bandit, int size, int action_index, double next_reward) {
	SizeCheck(size);
	ActionIndexCheck(action_index);

	bandit->num_action[action_index]++;
	bandit->total_reward += next_reward;
	
	double old_value = bandit->value[action_index];
	bandit->value[action_index] += (next_reward - old_value)/bandit->num_action[action_index];
}

void UpdateValueFunction_NonStationary(struct BanditInfo_General* bandit, int size, int action_index, double next_reward, double step_size) {
	SizeCheck(size);
	ActionIndexCheck(action_index);

	bandit->num_action[action_index]++;
	bandit->total_reward += next_reward;
	
	double old_value = bandit->value[action_index];
	bandit->value[action_index] += (next_reward - old_value) * step_size;
}

//Outputting file : 
void SaveHistory(char* filename, int method_idx) {
	FILE* fp = fopen(filename, "w");
	if(fp == NULL) {
		fprintf(stderr, "Filename `%s` can't be opened. Terminating...\n");
		exit(EXIT_FAILURE);
	}

	fprintf(fp, "time,avg_reward,cum_reward,opt_action\n");
	int index = 0; 
	for(
		const double *avg = summary_avg_reward[method_idx], 
		*cum = summary_cum_reward[method_idx], 
		*opt = summary_optimal_action[method_idx];
		avg < summary_avg_reward[method_idx] + total_time_step && 
		cum < summary_cum_reward[method_idx] + total_time_step &&
		opt < summary_optimal_action[method_idx] + total_time_step; 
		avg++, cum++, opt++, index++
	) {
		fprintf(fp, "%d,%lf,%lf,%lf\n", index, *avg, *cum, *opt);
	}

	fclose(fp);
}