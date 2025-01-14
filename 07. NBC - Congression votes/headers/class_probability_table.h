#pragma once
#include "voter.h"
#include "../headers/constants.h"

class ClassProbabilityTable
{
public:
	static double LAPLACE_SMOOTHING_LAMBDA;
	ClassProbabilityTable();

	void addVoter(const Voter& voter);
	void resetTable();

	double probabilityForVoterToBe(bool toBeRepublican);

private:

	int republicans;
	int democrats;

	// Store the proportions so that after we finish adding all the training data, 
	// we can calculate the probabilities for the classifier only once!
	double republicansProportion;
	double democratsProportion;

	// Given the currently added frequencies, calculate the proportions
	void calculateProportions();
};