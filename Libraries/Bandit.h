#pragma once

#ifndef BANDIT_H
	#define BANDIT_H
	#include<stdbool.h>

	#define MAX_FILENAME 100
	#define MAX_METHODNAME 50

	// General struct construction
	/* 
		The naming standard for method name is as follows : 
		- If the agent is "greedy", the naming convention should be "greedy_{number}"
		- If the agent is "nongreedy", the naming convention should be "egreedy_{epsilon * 100}_{number}"
		- If the agent is "nonstationary", the naming convention should be "NS_e{epsilon * 100}_a{stepsize}_{number}"
		- If the agent is "optimistic", the naming convention should be "Opt_IV_{Initial Value}_{number}"

	*/
	struct BanditInfo_General {
		char method_name[MAX_METHODNAME+1];	//Method name : greedy, e-greedy, OptimisticIV, ...
		double total_reward;				//Total reward that have been accepted by the bandit
		double* num_action;					//Array for number of action that have been taken, size = total_num_action
		double* value;						//Array for estimated Q-value with size = total_num_action
		char file_name[MAX_FILENAME + 1];	//Filename for the output
	};

	//Parameter struct for each type : 
	struct ParameterEpsilonGreedy {
		double epsilon;
	};

	struct ParameterNonstationary {
		double epsilon;
		double StepSize;
	};

	struct ParameterOptimistic {
		double InitialValue;
	};

	//Greedy bandit
	struct GreedyBandit {
		struct BanditInfo_General info;
		int (*Action) (double*, int, double);
		void (*Value) (struct BanditInfo_General*, int, int, double, double);
	};

	//epsilon-greedy bandit
	struct EpsilonGreedyBandit {
		struct BanditInfo_General info;
		struct ParameterEpsilonGreedy parameter;
		int (*Action) (double*, int, double);
		void (*Value) (struct BanditInfo_General*, int, int, double, double);
	};

	//Nonstationary bandit with constant step size
	struct NonStationaryBandit {
		struct BanditInfo_General info;
		struct ParameterNonstationary parameter;
		int (*Action) (double*, int, double);
		void (*Value) (struct BanditInfo_General*, int, int, double, double);
	};

	//Optimistic bandit with high Initial Value
	struct OptimisticBandit {
		struct BanditInfo_General info;
		struct ParameterOptimistic parameter;
		int (*Action) (double*, int, double);
		void (*Value) (struct BanditInfo_General*, int, int, double, double);
	};


	//Configuration struct : 
	struct Configuration {
		int num_greedy; 
		int num_egreedy; struct ParameterEpsilonGreedy *param_egreedy;
		int num_NS; struct ParameterNonstationary *param_NS;
		int num_optimistic; struct ParameterOptimistic *param_optimistic;
	};

	//Bandits struct : 
	struct Bandits {
		struct GreedyBandit *greedy;
		struct EpsilonGreedyBandit *e_greedy;
		struct NonStationaryBandit *nonstationary;
		struct OptimisticBandit *optimistic;
	};
	

	// Global variables (defined in implementation)
	extern int cur_time; 
	extern double** summary_avg_reward;
	extern double** summary_cum_reward;
	extern double** summary_optimal_action;
	extern int optimal_action_index;
	extern int max_number_method;
	extern double* actual_Value;
#endif