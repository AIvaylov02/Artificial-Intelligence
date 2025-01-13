#pragma once
#include "voter.h"
#include "../headers/constants.h"

class ClassProbabilityTable
{
public:
	ClassProbabilityTable();

	static double LAPLACE_SMOOTHING_LAMBDA;

	void addVoter(const Voter& voter);
	// Given the currently added frequencies, calculate the proportions
	void calculateProportions(); 

	double probabilityForVoterToBe(bool toBeRepublican) const;

	void resetTable();
private:

	int republicans;
	int democrats;

	// Store the proportions so that after we finish adding all the training data, 
	// we can calculate the probabilities for the classifier only once!
	double republicansProportion;
	double democratsProportion;
};