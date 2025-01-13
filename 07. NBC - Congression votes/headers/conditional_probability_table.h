#pragma once
#include "voter.h"
#include "random"
#include "../headers/constants.h"

class ConditionalProbabilityTable
{
public:
	ConditionalProbabilityTable();

	static int LAPLACE_SMOOTHING_LAMBDA;

	void addVoter(Voter voter, size_t characteristicsIndex);
	// Given the currently added frequencies (and uncertainties), calculate the proportions
	void calculateProportions(bool skipUncertainVotes);

	// add a method to get the proportion based on searched type (approaver/dissaprover)
	double probabilityForVoterToBe(bool toBeApprover) const;

private:

	// Store the proportions so that after we finish adding all the training data, 
	// we can calculate the probabilities for the classifier only once!
	double approversProportion;
	double disapproversProportion;

	int uncertainCount; // Some of the votes have missing values, we treat them differently
	int approvers;
	int disapprovers;

	void calculateProportionsOnCertainAnswers(int approximatedApprovers, int approximatedDisapprovers);
};