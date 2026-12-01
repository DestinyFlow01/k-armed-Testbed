#pragma once

#ifndef LEARNING_H
	#define LEARNING_H
	#include<stdbool.h>

	//Reward function : 
	double StdNormal_RNG();
	double Normal_RNG(double, double);
	double Reward(int, double*);
	
	//Size check : 
	void SizeCheck(int);
	void ActionIndexCheck(int);

	//Action selection : greedy and e-greedy
	double ActionSelection_Greedy(double*, int, bool);
	double ActionSelection_EpsilonGreedy(double*, int, double);

	//Updating value function : 
	void UpdateValueFunction_Stationary(struct BanditInfo_General*, int, int, double);
	void UpdateValueFunction_NonStationary(struct BanditInfo_General*, int, int, double, double);

	//Outputting file : 
	//Time, average reward, cumulative reward, optimal action
	void SaveHistory(char*, int);
#endif