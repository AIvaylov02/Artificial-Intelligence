#pragma once
#include "class_probability_table.h"
#include "conditional_probability_table.h"
#include <cmath> // for ln

class NaiveBayesClassifier
{
public:
	NaiveBayesClassifier(std::mt19937& generatorToUse);

	// Will add a learning sample to the model
	void addVoter(const Voter& voter);

	// Calculates the probabilities (class and conditional) after we have finished adding learning data
	void calculateProportions(bool skipUncertainVotes);

	// Intakes test data sample (voter) and will try to classify it based on its accumulated probability model
	CategorizesAs classifyVoter(const Voter& voter, bool skipUncertainVotes) const;

	void resetModel();
private:

	// Random engine for trying to predict the missing values
	std::mt19937* generator; // Reference a valid generator

	// Persists of 2 counters for republicans and democrats
	ClassProbabilityTable classProbabilityTable;

	// An array of conditional probabilities - based on row (class - republican, democrat) and row (featureN)
	// On first row are republicans, on the second one are the democrats
	ConditionalProbabilityTable featuresConditionalProbabilitiesTables[DIFFERENT_CLASSES_COUNT][FEATURES_COUNT];

	double calculateSumOfConditionalProbabiliesLogarithmsOfClass(const Voter& voter, bool skipUncertainVotes, size_t classIndex) const;
	CategorizesAs classifyVoterBasedOnProbability(const double const probabilityVoterRepresentsEachClass[DIFFERENT_CLASSES_COUNT]) const;
};