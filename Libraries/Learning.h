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
	int ActionSelection(struct GeneralBandit*, double); 	//the whole bandit

	//Calculating probabilities : 
	void CalculateProbabilities(struct BanditInfo_General*); //just pass the whole info

	//Updating value function : 
	void UpdateValueFunction(struct GeneralBandit*, int, double); //the whole bandit, action_index, next_reward

	//Outputting file : 
	//Time, average reward, cumulative reward, optimal action
	void SaveHistory(char*, int);

	//Free unused memories : 
	void DestroyInfo(struct BanditInfo_General*);
	void DestroyGeneralBandit(struct GeneralBandit*);
	void DestroyGlobal();

	//Emptying bandits info
	void Emptying_NumAction_Value(struct GeneralBandit* bandit, int);
#endif