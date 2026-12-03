#pragma once

#ifndef LEARNING_H
	#define LEARNING_H

	struct GeneralBandit* GenerateGeneralBandit(struct ConfigurationNew*, char*);

	//Allocating global variables
	void AllocateGlobal(int);

	//For debugging purpose : 
	void Print_GeneralBandits(struct GeneralBandit*);

	//Generate actual value : 
	void GenerateActualValue();

	//Reward function : 
	double StdNormal_RNG();
	double Normal_RNG(double, double);
	double Reward(int, double*);
	
	//Checks : 
	void ActionIndexCheck(int);
	void MallocCheck(void*);

	//Action selection : greedy and e-greedy
	int ActionSelection_EpsilonGreedy(double*, double);

	//Updating value function : 
	void UpdateValueFunction_NonStationary(struct BanditInfo_General*, int, double, double);

	//Outputting file : 
	//Time, average reward, cumulative reward, optimal action
	void SaveHistory(char*, int);

	//Free unused memories : 
	void DestroyInfo(struct BanditInfo_General*);
	void DestroyGeneralBandit(struct GeneralBandit*);
	void DestroyGlobal();
#endif