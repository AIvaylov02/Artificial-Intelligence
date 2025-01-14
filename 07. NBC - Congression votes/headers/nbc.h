#pragma once
#include "class_probability_table.h"
#include "conditional_probability_table.h"
#include <cmath> // for ln

class NaiveBayesClassifier
{
public:
	NaiveBayesClassifier(std::mt19937& generatorToUse, bool skipUncertainVotes);

	// Will add a learning sample to the model
	void addVoter(const Voter& voter);
	// Deletes all learning samples and sets the count to all of them to 0 (the models is entirely fresh)
	void resetModel();

	// Given a learning sample, the model will learn the significance of each of its features (will give them weights)
	void learnWeights();

	/*Intakes test data sample (voter) and will try to classify it based on its accumulated probability model
	If it is yet to be built, the function will built it*/
	CategorizesAs classifyVoter(const Voter& voter);
	void changeLambda(double newLambda);

private:

	// Random engine for trying to predict the missing values
	std::mt19937* generator; // Reference a valid generator

	// Persists of 2 counters for republicans and democrats
	ClassProbabilityTable classProbabilityTable;

	// An array of conditional probabilities - based on row (class - republican, democrat) and row (featureN)
	// On first row are republicans, on the second one are the democrats
	ConditionalProbabilityTable featuresConditionalProbabilitiesTables[DIFFERENT_CLASSES_COUNT][FEATURES_COUNT];

	// Calculates the probabilities (class and conditional) after we have finished adding learning data
	// void calculateProportions();
	double featureWeights[FEATURES_COUNT];

	double computeMutualDependanceInformation(size_t featureIndex);

	double calculateSumOfConditionalProbabiliesLogarithmsOfClass(const Voter& voter, size_t classIndex);
	CategorizesAs classifyVoterBasedOnProbability(const double const probabilityVoterRepresentsEachClass[DIFFERENT_CLASSES_COUNT]) const;
};