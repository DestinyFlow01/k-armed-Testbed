#pragma once

#ifndef BANDIT_H
	#define BANDIT_H
	#include<stdbool.h>

	#define MAX_FILENAME 100
	#define MAX_METHODNAME 50

	// General struct construction
	struct BanditInfo_General {
		char method_name[MAX_METHODNAME+1];	//Method name : greedy, e-greedy, OptimisticIV, ...
		double total_reward;				//Total reward that have been accepted by the bandit
		double* num_action;					//Array for number of action that have been taken, size = total_num_action
		double* value;						//Array for estimated Q-value with size = total_num_action, used also for numerical preferences in gradient bandit
		char file_name[MAX_FILENAME + 1];	//Filename for the output

		//For gradient bandit : 
		double average_reward;
		double* probabilities;	//Probability for selecting action
	};

	//Parameter struct for each type : 
	struct GeneralParameterBandit{
		double Epsilon; 
		double StepSize;	//In nongradient bandit, -1 means sample average. In gradient bandit, it is used purely in updating value function
		double InitialValue;
		double ExploitationDegree; 	//For UCB

		//For gradient bandit : 
		bool enable_gradient;
		bool enable_benchmark;
		//In gradient bandit, epsilon, initialvalue and UCB exploitation degree won't be used. We will only be using step size and whether we want to use benchmark or not as required in the task 
	};

	//General purpose bandit : 
	struct GeneralBandit{
		struct BanditInfo_General info;
		struct GeneralParameterBandit parameter;
		int (*Action) (double*, double);
		void (*Value) (struct BanditInfo_General*, int, double, double, bool);
	};


	//Configuration struct : 
	struct ConfigurationNew{
		int num_model;
		struct GeneralParameterBandit* parameters;
	};
	

	// Global variables (defined in implementation)
	extern double** summary_avg_reward;
	extern double** summary_cum_reward;
	extern double** summary_optimal_action;
	extern int optimal_action_index;
	extern int max_number_method;
	extern double* actual_Value;
#endif