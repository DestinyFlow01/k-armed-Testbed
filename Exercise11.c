#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<math.h>
#include<string.h>

#include "Libraries/Bandit.h"
#include "Libraries/Learning.h"

//Defining global variables in Setup.h
const int total_time_step = 100000;
const int total_num_action = 10; 
const int total_num_bandit_simulation = 2000;
const int output_run = 100;

struct GeneralParameterBandit GeneralParameter[] = {
	//Epsilon greedy sample average: 
	{.Epsilon = 1./128, .StepSize = -1},
	{.Epsilon = 1./64, .StepSize = -1},
	{.Epsilon = 1./32, .StepSize = -1},
	{.Epsilon = 1./16, .StepSize = -1},
	{.Epsilon = 1./8, .StepSize = -1},
	{.Epsilon = 1./4, .StepSize = -1},

	//Epsilon greedy constant step size: 
	{.Epsilon = 1./128, .StepSize = 0.1},
	{.Epsilon = 1./64, .StepSize = 0.1},
	{.Epsilon = 1./32, .StepSize = 0.1},
	{.Epsilon = 1./16, .StepSize = 0.1},
	{.Epsilon = 1./8, .StepSize = 0.1},
	{.Epsilon = 1./4, .StepSize = 0.1},

	// //Greedy and Optimistic Initialization : 
	{.InitialValue = 1./4, .StepSize = 0.1},
	{.InitialValue = 1./2, .StepSize = 0.1},
	{.InitialValue = 1.0, .StepSize = 0.1},
	{.InitialValue = 2.0, .StepSize = 0.1},
	{.InitialValue = 4.0, .StepSize = 0.1},

	// //UCB : 
	{.ExploitationDegree = 1./16, .StepSize = -1},
	{.ExploitationDegree = 1./8, .StepSize = -1},
	{.ExploitationDegree = 1./4, .StepSize = -1},
	{.ExploitationDegree = 1./2, .StepSize = -1},
	{.ExploitationDegree = 1., .StepSize = -1},
	{.ExploitationDegree = 2., .StepSize = -1},
	{.ExploitationDegree = 4., .StepSize = -1},

	// //Gradient bandit :
	{.enable_gradient = true, .enable_benchmark = true, .StepSize = 1./32}, 
	{.enable_gradient = true, .enable_benchmark = true, .StepSize = 1./16},
	{.enable_gradient = true, .enable_benchmark = true, .StepSize = 1./8},
	{.enable_gradient = true, .enable_benchmark = true, .StepSize = 1./4},
	{.enable_gradient = true, .enable_benchmark = true, .StepSize = 1./2},
	{.enable_gradient = true, .enable_benchmark = true, .StepSize = 1.0},
	{.enable_gradient = true, .enable_benchmark = true, .StepSize = 2.0},
	{.enable_gradient = true, .enable_benchmark = true, .StepSize = 3.0},      
};
const int num_model = sizeof(GeneralParameter)/sizeof(GeneralParameter[0]);










#if defined _WIN32
	#include<windows.h>
	#include<stdint.h>
	#define OS_NAME "Windows"
#elif defined __linux__
	#define OS_NAME "Linux"
#endif

//Defining global variables in Bandit.h
double **summary_avg_reward = NULL; //Size = num_timestep x num_model 
double **summary_cum_reward = NULL; //Size = num_timestep x num_model
double **summary_optimal_action = NULL; //Size = num_timestep x num_model
int optimal_action_index = -1;
int max_number_method = -1;
double* actual_Value = NULL;	//True value 

void RunSimulation(struct GeneralBandit*, int);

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
	for(int i = 0; i<num_model; i++) SaveHistory(bandits[i].info.file_name, i);

	//Destroy :
	DestroyGeneralBandit(bandits);
	DestroyGlobal();
}

void RunSimulation(struct GeneralBandit *bandit, int run) {
	GenerateActualValue(0, 1);

	double CurrentReward[total_time_step][num_model] = {};
	double reward = 0; 

	for(int i = 0; i<total_time_step; i++) {
		double sqrt_lnt = sqrt(log(i+1));
		double inv_ip1 = 1.0/(i+1);
		for(int mdl = 0; mdl < num_model; mdl++) {
			struct GeneralBandit* agent = &bandit[mdl];
			struct GeneralParameterBandit* parameter = &agent->parameter;
			struct BanditInfo_General* info = &agent->info;

			//1. Action selection
			int action_index = ActionSelection(agent, sqrt_lnt); 
			summary_optimal_action[i][mdl] += (action_index == optimal_action_index);

			//2, Reward : 
			reward = Reward(action_index, actual_Value);
			summary_avg_reward[i][mdl] += reward;
			if(parameter->enable_gradient && parameter->enable_benchmark) info->average_reward += inv_ip1 * (reward - info->average_reward);

			//3. Update value function : 
			UpdateValueFunction(agent, action_index, reward);
			
			if(i == 0) CurrentReward[i][mdl] = reward;
			else CurrentReward[i][mdl] = CurrentReward[i-1][mdl] + reward;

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
	Emptying_NumAction_Value(bandit, num_model);
}
