#pragma once
#include "class_probability_table.h"
#include "conditional_probability_table.h"

class NaiveBayesClassifier
{
public:
	NaiveBayesClassifier();

	void addVoter(Voter voter);
	void calculateProportions(bool skipUncertainVotes);
	CategorizesAs classifyVoter(Voter voter) const;
private:
	ClassProbabilityTable classTable;
	ConditionalProbabilityTable features[DIFFERENT_CLASSES_COUNT][FEATURES_COUNT];
};