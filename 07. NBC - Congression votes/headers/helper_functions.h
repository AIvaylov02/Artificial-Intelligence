#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "voter.h"
#include <algorithm> // for shuffling
#include <random> // random engine
#include "../headers/nbc.h"
#include <iomanip> // for formatted printing (up to 2 places after decimal separator)

int getLinesOfFile(std::ifstream& inputFile);
int loadVoteDataFromFile(const std::string& input, std::vector<Voter*>& voters);

void addClassToTrainingAndTestingData(const std::vector<Voter*> classRepresentatives, std::vector<Voter*>& trainingData, std::vector<Voter*>& testingData);
// Note that the generator must be non-constant as it needs to change its internal state to generate values
void splitInitialPopulationIntoClasses(const std::vector<Voter*>& voters, std::vector<Voter*>& trainingData, std::vector<Voter*>& testingData, std::mt19937& generator);
void trainModel(NaiveBayesClassifier& nbc, const std::vector<Voter*>& trainingData);

// Will return a number between [0, 1] based on the correct number of assumptions (classification) made
double testModelOnData(NaiveBayesClassifier& nbc, const std::vector<Voter*>& data);
void print8020Result(double proportionOfCorrectlyGuessed, bool isTrainingSet);

double calculateMean(const double accuracyPercentages[], int partitions);
double calculateStandardDeviation(const double accuracyPercentages[], int partitions, double mean);
void apply10FoldCrossValidation(NaiveBayesClassifier& nbc, const std::vector<Voter*>& data, size_t partitionsCount, double accuracyPercentages[], double& average, double& standardDeviation);
void applyAndShow10FoldCrossValidation(NaiveBayesClassifier& nbc, const std::vector<Voter*>& data);