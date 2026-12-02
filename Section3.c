#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>

#include "Libraries/Bandit.h"
#include "Libraries/Learning.h"
#include "Libraries/Setup.h"

#if defined _WIN32
	#include<windows.h>
	#include<stdint.h>
	#define OS_NAME "Windows"
#elif defined __linux__
	#define OS_NAME "Linux"
#endif

//Defining global variables in Setup.h
const int total_time_step = 1000;
const int total_num_action = 10; 
const int total_num_bandit_simulation = 2000;
const int output_run = 100;

const int num_greedy = 1; 
const int num_egreedy = 2; 
const int num_NS = 0; 
const int num_optimistic = 0; 
const int num_model = num_greedy + num_egreedy + num_NS + num_optimistic;


//Defining global variables in Bandit.h
int cur_time = 0; 
double **summary_avg_reward = NULL; //Size = num_timestep x num_model 
double **summary_cum_reward = NULL; //Size = num_timestep x num_model
double **summary_optimal_action = NULL; //Size = num_timestep x num_model
int optimal_action_index = -1;
int max_number_method = -1;
double* actual_Value = NULL;	//True value 

void RunSimulation(struct Bandits*, int);
void Emptying_NumAction_Value(struct Bandits*);
void SaveHistories(struct Bandits*);

int main(void) {
	//Creating the configurations
	struct Configuration config = (struct Configuration) {
		.num_greedy = num_greedy, 
		.num_egreedy = num_egreedy, 
		.param_egreedy = (struct ParameterEpsilonGreedy[]) {
			{.epsilon = 0.01}, {.epsilon = 0.1}
		},
		.num_NS = num_NS, .param_NS = NULL,
		.num_optimistic = num_optimistic, .param_optimistic = NULL
	};
	char C_file[] = __FILE__; C_file[strlen(C_file) - 2] = '\0';
	
	
	struct Bandits bandits = GenerateBandits(config, C_file); //Creating the agents
	Print_Bandits(&bandits, &config);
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

	for(int i = 0; i<total_num_bandit_simulation; i++) {
		RunSimulation(&bandits, i);
	} 
	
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
	SaveHistories(&bandits);

	//Destroy :
	DestroyBandit(&bandits, &config);
	DestroyGlobal();
}

void SaveHistories(struct Bandits* bandits) {
	int index = 0; //model index
	//1. Greedy : 
	for(int i = 0; i<num_greedy; i++) SaveHistory( bandits->greedy[i].info.file_name, index++);

	//2. Epsilon greedy : 
	for(int i = 0; i<num_egreedy; i++) SaveHistory(bandits->e_greedy[i].info.file_name, index++);

	//3. Nonstationary : 
	for(int i = 0; i<num_NS; i++) SaveHistory(bandits->nonstationary[i].info.file_name, index++);

	//4. Optimistic IV : 
	for(int i = 0; i<num_optimistic; i++) SaveHistory(bandits->optimistic[i].info.file_name, index++);
}

void RunSimulation(struct Bandits *bandits, int run) {
	GenerateActualValue();
	

	double CurrentReward[total_time_step][num_model] = {};
	double reward = 0; 

	for(int i = 0; i<total_time_step; i++) {
		int model_index = 0; 

		//1. Greedy : 
		for(int mdl = 0; mdl < num_greedy; mdl++) {
			struct GreedyBandit *greedy = &bandits->greedy[mdl];
			//1. Determine action index
			int action_index = greedy->Action(greedy->info.value, total_num_action, 0);
			summary_optimal_action[i][model_index] += (action_index == optimal_action_index);

			//2. Reward : 
			reward = Reward(action_index, actual_Value);
			summary_avg_reward[i][model_index] += reward;

			//3. Update value function : 
			greedy->Value(&greedy->info, total_num_action, action_index, reward, 1.0/(greedy->info.num_action[action_index]+1));

			if(i == 0) CurrentReward[i][model_index] = reward;
			else CurrentReward[i][model_index] = CurrentReward[i - 1][model_index] + reward;

			model_index++;

			// printf("Greedy %d time step %d : action_index = %d, reward = %lg, value = %lg\n", mdl, i, action_index, reward, greedy.info.value[action_index]);
		}

		//2. Epsilon greedy : 
		for(int mdl = 0; mdl < num_egreedy; mdl++) {
			struct EpsilonGreedyBandit *e_greedy = &bandits->e_greedy[mdl];
			//1. Determine action index
			int action_index = e_greedy->Action(e_greedy->info.value, total_num_action, e_greedy->parameter.epsilon);
			summary_optimal_action[i][model_index] += (action_index == optimal_action_index);

			//2. Reward : 
			reward = Reward(action_index, actual_Value);
			summary_avg_reward[i][model_index] += reward;

			//3. Update value function : 
			e_greedy->Value(&e_greedy->info, total_num_action, action_index, reward, 1.0/(e_greedy->info.num_action[action_index]+1));

			if(i == 0) CurrentReward[i][model_index] = reward;
			else CurrentReward[i][model_index] = CurrentReward[i - 1][model_index] + reward;

			model_index++;
		}

		//3. Nonstationary : 
		for(int mdl = 0; mdl < num_NS; mdl++) {
			struct NonStationaryBandit *NS = &bandits->nonstationary[mdl];
			//1. Determine action index
			int action_index = NS->Action(NS->info.value, total_num_action, NS->parameter.epsilon);
			summary_optimal_action[i][model_index] += (action_index == optimal_action_index);

			//2. Reward : 
			reward = Reward(action_index, actual_Value);
			summary_avg_reward[i][model_index] += reward;

			//3. Update value function : 
			NS->Value(&NS->info, total_num_action, action_index, reward, NS->parameter.StepSize);

			if(i == 0) CurrentReward[i][model_index] = reward;
			else CurrentReward[i][model_index] = CurrentReward[i - 1][model_index] + reward;

			model_index++;
		}

		//4. Optimistic IV : 
		for(int mdl = 0; mdl < num_optimistic; mdl++) {
			struct OptimisticBandit *optimistic = &bandits->optimistic[mdl];
			//1. Determine action index
			int action_index = optimistic->Action(optimistic->info.value, total_num_action, 0);
			summary_optimal_action[i][model_index] += (action_index == optimal_action_index);

			//2. Reward : 
			reward = Reward(action_index, actual_Value);
			summary_avg_reward[i][model_index] += reward;

			//3. Update value function : 
			optimistic->Value(&optimistic->info, total_num_action, action_index, reward, 1.0/(optimistic->info.num_action[action_index]+1));

			if(i == 0) CurrentReward[i][model_index] = reward;
			else CurrentReward[i][model_index] = CurrentReward[i - 1][model_index] + reward;

			model_index++;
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
	Emptying_NumAction_Value(bandits);
}

void Emptying_NumAction_Value(struct Bandits* bandits) {
	for(int i = 0; i<num_greedy; i++) {
		struct GreedyBandit *greedy = &bandits->greedy[i];
		memset(greedy->info.num_action, 0, sizeof(*greedy->info.num_action) * total_num_action);
		memset(greedy->info.value, 0, sizeof(*greedy->info.value) * total_num_action);
	}

	for(int i = 0; i<num_egreedy; i++) {
		struct EpsilonGreedyBandit *e_greedy = &bandits->e_greedy[i];
		memset(e_greedy->info.num_action, 0, sizeof(*e_greedy->info.num_action) * total_num_action);
		memset(e_greedy->info.value, 0, sizeof(*e_greedy->info.value) * total_num_action);
	}

	for(int i = 0; i<num_NS; i++) {
		struct NonStationaryBandit *nonstationary = &bandits->nonstationary[i];
		memset(nonstationary->info.num_action, 0, sizeof(*nonstationary->info.num_action) * total_num_action);
		memset(nonstationary->info.value, 0, sizeof(*nonstationary->info.value) * total_num_action);
	}

	for(int i = 0; i<num_optimistic; i++) {
		struct OptimisticBandit *optimistic = &bandits->optimistic[i];
		memset(optimistic->info.num_action, 0, sizeof(*optimistic->info.num_action) * total_num_action);
		for(int j = 0; j < total_num_action; j++) optimistic->info.value[j] = optimistic->parameter.InitialValue;
	}
}