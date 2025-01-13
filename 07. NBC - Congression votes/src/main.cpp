#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "../headers/voter.h"
#include <algorithm> // for shuffling
#include <random> // random engine
#include <chrono>

int getLinesOfFile(std::ifstream& inputFile)
{
	size_t positionBeforeSeeking = inputFile.tellg();
	inputFile.clear(); // resets the error messages of a stream
	inputFile.seekg(0, inputFile.beg);

	int lines = 0;
	std::string str;
	while (std::getline(inputFile, str))
		lines++;

	inputFile.clear();
	inputFile.seekg(positionBeforeSeeking, inputFile.beg);
	return lines;
}

int loadVoteDataFromFile(const std::string& input, std::vector<Voter*>& voters)
{
	static const std::string PATH_TO_TEST_FOLDER = "./test_data/";
	static const std::string DATA_FILE_EXTENSION = ".data";

	std::string nameOfInputFile(PATH_TO_TEST_FOLDER + input + DATA_FILE_EXTENSION);
	std::ifstream inputFile(nameOfInputFile);
	if (!inputFile.is_open()) {
		std::cout << "Error while opening file " << nameOfInputFile << '\n';
		return 1;
	}

	int inputFileLinesCount = getLinesOfFile(inputFile);
	voters.resize(inputFileLinesCount);
	
	// start reading from the file by creating voter instances
	std::string voterClass;
	std::string otherInput;
	int voterIndex = 0;
	static const char SEPARATOR = ',';

	char features[Voter::FEATURES_COUNT]{};
	while (std::getline(inputFile, voterClass, SEPARATOR))
	{
		std::getline(inputFile, otherInput);
		size_t lineReminderSize = otherInput.size();
		for (size_t stringIndex = 0; stringIndex < lineReminderSize; stringIndex += 2)
		{
			features[stringIndex / 2] = otherInput[stringIndex];
		}
		voters[voterIndex++] = new Voter(voterClass, features);
	}

	inputFile.close();
	if (inputFile.is_open())
	{
		for (auto& voter : voters)
			delete voter;
		std::cout << "Error while closing reading files!";
		return 1;
	}
	return 0;
}

int main() {
	// create tables based on the data - a table for each characteristics
	// take into account if we ignore or try to predict the missing values
	// apply the normal strategy - fill the tables - learn and test on him
	// reset the model - apply the 10-fold strategy - test on the 10 fold cross
	// test on the training data with the normal strategy

	const std::string TEST_FILE_NAME = "congressional+voting+records/house-votes-84";
	std::vector<Voter*> voters;
	int readFileResult = loadVoteDataFromFile(TEST_FILE_NAME, voters);
	if (readFileResult != 0)
		return readFileResult;

	// 348 total need to stay (213.6 democarts, 134.4 republicans), round them
	// 2 vectors for republicans and democrats
	std::vector<Voter*> republicans;
	std::vector<Voter*> democrats;
	for (size_t i = 0; i < voters.size(); i++)
	{
		Voter* curr = voters[i];
		if (curr->isRepublican())
			republicans.push_back(curr);
		else
			democrats.push_back(curr);
	}

	unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
	std::default_random_engine engine(seed);

	// So that we don't get the same samples each time
	std::shuffle(republicans.begin(), republicans.end(), engine);
	std::shuffle(democrats.begin(), democrats.end(), engine);

	bool fillMissingValues;
	std::cin >> fillMissingValues;
	static const double TRAIN_DATA_SAMPLE_PORTION = 0.8;
	size_t DEMOCRATS_TO_TRAIN_WITH = democrats.size() * TRAIN_DATA_SAMPLE_PORTION;
	size_t REPUBLICANS_TO_TRAIN_WITH = republicans.size() * TRAIN_DATA_SAMPLE_PORTION;
	size_t TOTAL_TRAIN_DATA_COUNT = DEMOCRATS_TO_TRAIN_WITH + REPUBLICANS_TO_TRAIN_WITH;

	// CREATE THE 17 TABLES - class table (name, frequency for yes, frequency for no, probability for yes, probability for no)
	// -> Empty tables on which we increment each value based on our sample
	// -> Skip a value in a char table (or set a default one based on a condition) -> first check if the sample has missing values - if so, add it to the back of the addition list
	// -> After all examples have been read, Apply LAPLACE_SMOOTHING and count the probabilities (logs)
	if (!fillMissingValues) // 0 input
	{ 
		// skip the value when thinking about probabilities
	}
	else
	{

	}

	// do the 10-fold-cross validation

	

	for (auto& voter : voters)
		delete voter;
	return 0;
}