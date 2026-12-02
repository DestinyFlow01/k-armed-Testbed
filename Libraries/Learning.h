#pragma once

#ifndef LEARNING_H
	#define LEARNING_H
	#include<stdbool.h>

	//Generate a number of agents given their amounts
	struct Bandits GenerateBandits(struct Configuration, char*);

	//Allocating global variables
	void AllocateGlobal(int);

	//For debugging purpose : 
	void Print_Greedy(struct GreedyBandit*, int);
	void Print_EpsilonGreedy(struct EpsilonGreedyBandit*, int);
	void Print_Nonstationary(struct NonStationaryBandit*, int);
	void Print_Optimistic(struct OptimisticBandit*, int);
	void Print_Bandits(struct Bandits*, struct Configuration*);

	//Generate actual value : 
	void GenerateActualValue();

	//Reward function : 
	double StdNormal_RNG();
	double Normal_RNG(double, double);
	double Reward(int, double*);
	
	//Checks : 
	void SizeCheck(int);
	void ActionIndexCheck(int);
	void MallocCheck(void*);

	//Action selection : greedy and e-greedy
	int ActionSelection_EpsilonGreedy(double*, int, double);

	//Updating value function : 
	void UpdateValueFunction_NonStationary(struct BanditInfo_General*, int, int, double, double);

	//Outputting file : 
	//Time, average reward, cumulative reward, optimal action
	void SaveHistory(char*, int);

	//Free unused memories : 
	void DestroyInfo(struct BanditInfo_General*);
	void DestroyBandit(struct Bandits*, struct Configuration*);
	void DestroyGlobal();
#endif