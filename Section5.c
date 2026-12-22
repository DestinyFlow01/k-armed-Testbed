#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>
#include<string.h>

#include "Libraries/Bandit.h"
#include "Libraries/Learning.h"
#include "Libraries/Setup.h"

//Defining global variables in Setup.h
const int total_time_step = 10000;
const int total_num_action = 10; 
const int total_num_bandit_simulation = 2000;
const int output_run = 100;

const int num_model = 2;
struct GeneralParameterBandit GeneralParameter[] = {
	{.Epsilon = 0, .InitialValue = 0, .StepSize = -1},
	{.Epsilon = 0.1, .InitialValue = 0, .StepSize = 0.1}
};











#if defined _WIN32
	#include<windows.h>
	#include<stdint.h>
	#define OS_NAME "Windows"
#elif defined __linux__
	#define OS_NAME "Linux"
#endif

//Defining global variables in Bandit.h
int cur_time = 0; 
double **summary_avg_reward = NULL; //Size = num_timestep x num_model 
double **summary_cum_reward = NULL; //Size = num_timestep x num_model
double **summary_optimal_action = NULL; //Size = num_timestep x num_model
int optimal_action_index = -1;
int max_number_method = -1;
double* actual_Value = NULL;	//True value 

void RunSimulation(struct GeneralBandit*, int);
void Emptying_NumAction_Value(struct GeneralBandit*);
void SaveHistories(struct GeneralBandit*);

int main(void) {
	//Creating the configurations
	// -1 in step size indicates the sentinel for sample average
	struct ConfigurationNew config = (struct ConfigurationNew) {
		.num_model = num_model, 
		.parameters = GeneralParameter
	};
	char C_file[] = __FILE__; C_file[strlen(C_file) - 2] = '\0';
	
	struct GeneralBandit* bandits = GenerateGeneralBandit(&config, C_file);
	Print_GeneralBandits(bandits);
	AllocateGlobal(num_model); //Allocating global variables

	srand((unsigned) time(NULL));
	
	//Starting simulation :

	//Begin time measurement : 
	printf("\nRunning in %s : \n\n", OS_NAME);
	#ifdef _WIN32
		LARGE_INTEGER frequency, start, end;
		QueryPerformanceFrequency(&frequency);
		QueryPerformanceCounter(&start);
	#elif defined __linux__
		struct timespec begin, end; 
		clock_gettime(CLOCK_MONOTONIC, &begin);
	#endif 

	for(int i = 0; i<total_num_bandit_simulation ; i++) RunSimulation(bandits, i);
	
	for(int i = 0; i<total_time_step; i++) {
		for(int mdl = 0; mdl < num_model; mdl++) {
			summary_avg_reward[i][mdl] /= total_num_bandit_simulation;
			summary_optimal_action[i][mdl] /= total_num_bandit_simulation/100;
		}
	}

	//Ending the measurement : 
	double elapsed_time;
	#ifdef _WIN32
		QueryPerformanceCounter(&end);
		uint64_t elapsed_ticks = end.QuadPart - start.QuadPart;
		elapsed_time = (elapsed_ticks * 1000000000ULL)/frequency.QuadPart; 
	#elif defined __linux__ 
		clock_gettime(CLOCK_MONOTONIC, &end);
		elapsed_time = (end.tv_sec - begin.tv_sec)*1e9 + (end.tv_nsec - begin.tv_nsec);
	#endif
	printf("Simulation time = %.9lg s\n\n", elapsed_time/1e9);

	//Saving history :
	SaveHistories(bandits);

	//Destroy :
	DestroyGeneralBandit(bandits);
	DestroyGlobal();
}

void SaveHistories(struct GeneralBandit* bandit) {
	for(int i = 0; i<num_model; i++) SaveHistory(bandit[i].info.file_name, i);
}

// void RunSimulation(struct GeneralBandit *bandit, int run) {
// 	GenerateActualValue();
	

// 	double CurrentReward[total_time_step][num_model] = {};
// 	double reward = 0; 

// 	for(int i = 0; i<total_time_step; i++) {
// 		double sqrt_lnt = sqrt(log(i+1));
// 		for(int mdl = 0; mdl < num_model; mdl++) {
// 			struct GeneralParameterBandit parameter = bandit[mdl].parameter;

// 			//1. Action selection
// 			double value[total_num_action]; memcpy(value, bandit[mdl].info.value, total_num_action * sizeof(double));
// 			for(int idx = 0; idx < total_num_action; idx++) {
// 				if(bandit[mdl].info.num_action[idx] == 0) value[idx] = INFINITY;
// 				else value[idx] += parameter.ExploitationDegree * sqrt_lnt / sqrt(bandit[mdl].info.num_action[idx]);
// 			}
// 			int action_index = bandit[mdl].Action(bandit[mdl].info.value, parameter.Epsilon);
// 			summary_optimal_action[i][mdl] += (action_index == optimal_action_index);

// 			//2, Reward : 
// 			reward = Reward(action_index, actual_Value);
// 			summary_avg_reward[i][mdl] += reward;

// 			//3. Update value function : 
// 			if(parameter.StepSize == -1) bandit[mdl].Value(&bandit[mdl].info, action_index, reward, 1/(bandit[mdl].info.num_action[action_index] + 1));
// 			else bandit[mdl].Value(&bandit[mdl].info, action_index, reward, parameter.StepSize);
			
// 			if(i == 0) CurrentReward[i][mdl] = reward;
// 			else CurrentReward[i][mdl] = CurrentReward[i-1][mdl] + reward;

// 			//Updating True value :
// 			for(int i = 0; i<total_num_action; i++) actual_Value[i] += Normal_RNG(0, 0.01);
			
// 			//Choosing the optimal action index : 
// 			optimal_action_index = 0; 
// 			double optimal_action_value = actual_Value[0];

// 			for(int i = 1; i<total_num_action; i++) {
// 				if(actual_Value[i] > optimal_action_value) {
// 					optimal_action_index = i; 
// 					optimal_action_value = actual_Value[i];
// 				}
// 			}
// 		}
// 	}

// 	if(run % output_run == 0 || run == total_num_bandit_simulation-1) {
// 		printf("Run %d : \n", run);
// 		for(int i = 0; i < num_model; i++) printf("Model %d : reward = %lg\n", i, CurrentReward[total_time_step - 1][i]);
// 		printf("\n");
// 	}

// 	//Proceeding to summary for cumulative reward : 
// 	double n = (double) (run + 1);
// 	for(int i = 0; i<total_time_step; i++) {
// 		for(int mdl = 0; mdl<num_model; mdl++) {
// 			summary_cum_reward[i][mdl] += (CurrentReward[i][mdl] - summary_cum_reward[i][mdl])/n;
// 		}
// 	}

// 	//Emptying for future use : 
// 	Emptying_NumAction_Value(bandit);
// }

void RunSimulation(struct GeneralBandit *bandit, int run) {
	GenerateActualValue(0, 1);

	double CurrentReward[total_time_step][num_model] = {};
	double reward = 0; 

	for(int i = 0; i<total_time_step; i++) {
		double sqrt_lnt = sqrt(log(i+1));
		for(int mdl = 0; mdl < num_model; mdl++) {
			struct GeneralBandit* agent = &bandit[mdl];
			struct GeneralParameterBandit* parameter = &agent->parameter;
			struct BanditInfo_General* info = &agent->info;

			//1. Action selection
			double value[total_num_action]; memcpy(value, info->value, total_num_action * sizeof(double));
			int action_index;
			if(parameter->enable_gradient) {
				CalculateProbabilities(info);
				action_index = agent->Action(info->probabilities, 0);
			} 
			else {
				if (parameter->ExploitationDegree > 0) {
					for (int idx = 0; idx < total_num_action; idx++) {
						if (info->num_action[idx] == 0) value[idx] = INFINITY;
						else value[idx] += parameter->ExploitationDegree * sqrt_lnt / sqrt(info->num_action[idx]);
					}
				}
				action_index = agent->Action(value, parameter->Epsilon);
			} 
			summary_optimal_action[i][mdl] += (action_index == optimal_action_index);

			//2, Reward : 
			reward = Reward(action_index, actual_Value);
			// printf("Reward = %lg, actual_Value = %lg\n", reward, actual_Value[action_index]);
			summary_avg_reward[i][mdl] += reward;

			//3. Update value function : 
			if(!parameter->enable_gradient) {
				if(parameter->StepSize == -1) agent->Value(info, action_index, reward, 1/(info->num_action[action_index] + 1), false);
				else agent->Value(info, action_index, reward, parameter->StepSize, false);
			}
			else {
				agent->Value(info, action_index, reward, parameter->StepSize, true);

				//Updating average reward : 
				if(parameter->enable_benchmark) info->average_reward += 1.0/(i+1) * (reward - info->average_reward);
				else info->average_reward = 0;

				// printf("Model %d : Average reward = %lg, reward = %lg\n", mdl, info->average_reward, reward);
			} 
			
			if(i == 0) CurrentReward[i][mdl] = reward;
			else CurrentReward[i][mdl] = CurrentReward[i-1][mdl] + reward;

			//Updating True value :
			for(int i = 0; i<total_num_action; i++) actual_Value[i] += Normal_RNG(0, 0.01);
			
			//Choosing the optimal action index : 
			optimal_action_index = 0; 
			double optimal_action_value = actual_Value[0];

			for(int i = 1; i<total_num_action; i++) {
				if(actual_Value[i] > optimal_action_value) {
					optimal_action_index = i; 
					optimal_action_value = actual_Value[i];
				}
			}
		}
	}

	if(run % output_run == 0 || run == total_num_bandit_simulation-1) {
		printf("Run %d : \n", run);
		for(int i = 0; i < num_model; i++) printf("Model %d : reward = %lg\n", i, CurrentReward[total_time_step - 1][i]);
		printf("\n");
	}

	//Proceeding to summary for cumulative reward : 
	double n = (double) (run + 1);
	for(int i = 0; i<total_time_step; i++) {
		for(int mdl = 0; mdl<num_model; mdl++) {
			summary_cum_reward[i][mdl] += (CurrentReward[i][mdl] - summary_cum_reward[i][mdl])/n;
		}
	}

	//Emptying for future use : 
	Emptying_NumAction_Value(bandit);
}

void Emptying_NumAction_Value(struct GeneralBandit* bandit) {
	for(int i = 0; i<num_model; i++) {
		struct GeneralBandit* agent = bandit + i;
		memset(agent->info.num_action, 0, sizeof(*agent->info.num_action) * total_num_action);
		for(int j = 0; j < total_num_action; j++) agent->info.value[j] = agent->parameter.InitialValue;
		agent->info.average_reward = 0;
		agent->info.total_reward = 0; 
	}
}