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
		double* value;						//Array for estimated Q-value with size = total_num_action
		char file_name[MAX_FILENAME + 1];	//Filename for the output
	};

	//Parameter struct for each type : 
	struct GeneralParameterBandit{
		double Epsilon; 
		double StepSize;
		double InitialValue;
		double ExploitationDegree; 	//For UCB
	};

	//General purpose bandit : 
	struct GeneralBandit{
		struct BanditInfo_General info;
		struct GeneralParameterBandit parameter;
		int (*Action) (double*, double);
		void (*Value) (struct BanditInfo_General*, int, double, double);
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