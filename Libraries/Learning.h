#pragma once

#ifndef LEARNING_H
	#define LEARNING_H

	struct GeneralBandit* GenerateGeneralBandit(struct ConfigurationNew*, char*);

	//Allocating global variables
	void AllocateGlobal(int);

	//For debugging purpose : 
	void Print_GeneralBandits(struct GeneralBandit*);

	//Generate actual value : 
	void GenerateActualValue(double, double);

	//Reward function : 
	double StdNormal_RNG();
	double Normal_RNG(double, double);
	double Reward(int, double*);
	
	//Checks : 
	void ActionIndexCheck(int);
	void MallocCheck(void*);

	//Action selection : 
	int ActionSelection_EpsilonGreedy(double*, double); // greedy and e-greedy, value, epsilon
	int ActionSelection_GradientBandit(double*, double); // for gradient bandit, probabilities, nope. The second parameter is not to be used.

	//Calculating probabilities : 
	void CalculateProbabilities(struct BanditInfo_General*); //just pass the whole info

	//Updating value function : 
	void UpdateValueFunction_NonStationary(struct BanditInfo_General*, int, double, double, bool); //info, action_index, next_reward, step_size, using_gradient_bandit

	//Outputting file : 
	//Time, average reward, cumulative reward, optimal action
	void SaveHistory(char*, int);

	//Free unused memories : 
	void DestroyInfo(struct BanditInfo_General*);
	void DestroyGeneralBandit(struct GeneralBandit*);
	void DestroyGlobal();
#endif