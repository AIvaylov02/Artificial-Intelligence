#pragma once
#include "voter.h"
#include "random"
#include "../headers/constants.h"

class ConditionalProbabilityTable
{
public:
	ConditionalProbabilityTable();

	static double LAPLACE_SMOOTHING_LAMBDA;

	void addVoter(const Voter& voter, size_t characteristicsIndex);

	// In the functions below, use the mt19937 engine to predict missing values by using Bernoulli trials
	// Given the currently added frequencies (and uncertainties), calculate the proportions
	void calculateProportions(bool skipUncertainVotes, std::mt19937& generator);

	// Tries to predict the feature value of a voter based on probabilities (Bernoulli trial)
	bool guessIfVoterIsApproverOfFeature(const Voter& uncertainVoter, std::mt19937& generator) const;
	
	double probabilityForVoterToBe(bool toBeApprover) const;

	void resetTable();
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