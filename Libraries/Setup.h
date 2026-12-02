#pragma once

#ifndef SETUP_H
	#define SETUP_H

	#define DEBUG

	//Global variable reserved for user to tweak
	extern const int total_time_step;
	extern const int total_num_action; 
	extern const int total_num_bandit_simulation;

	//Output run : 
	extern const int output_run; //Time interval for every output
	extern const int num_greedy; 
	extern const int num_egreedy; 
	extern const int num_NS; 
	extern const int num_optimistic; 
	extern const int num_model;
#endif