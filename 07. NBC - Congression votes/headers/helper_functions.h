#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "voter.h"
#include <algorithm> // for shuffling
#include <random> // random engine
#include "../headers/nbc.h"

int getLinesOfFile(std::ifstream& inputFile);
int loadVoteDataFromFile(const std::string& input, std::vector<Voter*>& voters);

// Note that the generator must be non-constant as it needs to change its internal state to generate values
void splitInitialPopulationIntoClasses(const std::vector<Voter*>& voters, std::vector<Voter*>& republicans, std::vector<Voter*>& democrats, std::mt19937& generator);
void trainModel(NaiveBayesClassifier& nbc, const std::vector<Voter*>& republicans, const std::vector<Voter*>& democrats);


size_t testModelOnDataSubset(const NaiveBayesClassifier& nbc, const std::vector<Voter*>& subsetToTest, size_t startIndexOfSubset, size_t subsetSize, bool skipUncertainVotes);

// Will return a number between [0, 1] based on the correct number of assumptions (classification) made
double testModelOnTrainingData(const NaiveBayesClassifier& nbc, const std::vector<Voter*>& republicans, const std::vector<Voter*>& democrats, bool skipUncertainVotes);
double testModelOnTestData(const NaiveBayesClassifier& nbc, const std::vector<Voter*>& republicans, const std::vector<Voter*>& democrats, bool skipUncertainVotes);