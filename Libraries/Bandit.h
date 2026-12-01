#pragma once

#ifndef BANDIT_H
	#define BANDIT_H
	#include<stdbool.h>

	#define MAX_FILENAME 100
	#define MAX_METHODNAME 50

	// Global variables (defined during initialization)
	extern int time; 
	extern double** summary_avg_reward;
	extern double** summary_cum_reward;
	extern double** summary_optimal_action;
	extern int optimal_action;
	extern int max_number_method;

	// General struct construction
	struct BanditInfo_General {
		char method_name[MAX_METHODNAME+1];	//Method name : greedy, e-greedy, OptimisticIV, ...
		double total_reward;				//Total reward that have been accepted by the bandit
		double* num_action;					//Array for number of action that have been taken, size = total_num_action
		double* value;						//Array for estimated Q-value with size = total_num_action
		char file_name[MAX_FILENAME + 1];	//Filename for the output
	};

	//Specific struct construction : 
	//Greedy bandit
	struct GreedyBandit {
		struct BanditInfo_General info;
		double (*Action) (double*, int, bool);
		void (*Value) (struct BanditInfo_General*, int, int, double);
	};

	//epsilon-greedy bandit
	struct EpsilonGreedyBandit {
		struct BanditInfo_General info;
		double epsilon;
		double (*Action) (double*, int, double);
		void (*Value) (struct BanditInfo_General*, int, int, double);
	};

	//Nonstationary bandit with constant step size
	struct NonStationaryBandit {
		struct BanditInfo_General info;
		double epsilon;
		double StepSize;
		double (*Action) (double*, int, double);
		void (*Value) (struct BanditInfo_General*, int, int, double, double);
	};

	//Optimistic bandit with high Initial Value
	struct OptimisticBandit {
		struct BanditInfo_General info;
		double InitialValue;
		double (*Action) (double*, int, bool);	//greedy action selection
		void (*Value) (struct BanditInfo_General*, int, int, double);
	};
#endif