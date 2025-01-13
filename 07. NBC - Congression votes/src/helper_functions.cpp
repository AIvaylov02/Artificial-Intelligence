#include "../headers/helper_functions.h"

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

	char features[FEATURES_COUNT]{};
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

void splitInitialPopulationIntoClasses(const std::vector<Voter*>& voters, std::vector<Voter*>& republicans, std::vector<Voter*>& democrats, std::mt19937& generator)
{
	for (size_t i = 0; i < voters.size(); i++)
	{
		Voter* curr = voters[i];
		if (curr->isRepublican())
			republicans.push_back(curr);
		else
			democrats.push_back(curr);
	}

	// So that we don't get the same samples to train from each time
	std::shuffle(republicans.begin(), republicans.end(), generator);
	std::shuffle(democrats.begin(), democrats.end(), generator);
}

void trainModel(NaiveBayesClassifier& nbc, const std::vector<Voter*>& republicans, const std::vector<Voter*>& democrats)
{
	size_t DEMOCRATS_TO_TRAIN_WITH = democrats.size() * TRAIN_DATA_SAMPLE_PORTION;
	size_t REPUBLICANS_TO_TRAIN_WITH = republicans.size() * TRAIN_DATA_SAMPLE_PORTION;

	for (size_t i = 0; i < DEMOCRATS_TO_TRAIN_WITH; i++)
	{
		nbc.addVoter(*democrats[i]);
	}
	for (size_t i = 0; i < REPUBLICANS_TO_TRAIN_WITH; i++)
	{
		nbc.addVoter(*republicans[i]);
	}
}

size_t testModelOnDataSubset(const NaiveBayesClassifier& nbc, const std::vector<Voter*>& subsetToTest, size_t startIndexOfSubset, size_t subsetSize, bool skipUncertainVotes)
{
	size_t guessedCorrectCount = 0;
	size_t endIndex = startIndexOfSubset + subsetSize;
	for (size_t i = startIndexOfSubset; i < endIndex; i++)
	{
		Voter voter = *subsetToTest[i];
		CategorizesAs predictedCategory = nbc.classifyVoter(voter, skipUncertainVotes);
		if (voter.isClassifiedCorrectly(predictedCategory))
			guessedCorrectCount++;
	}
	return guessedCorrectCount;
}

double testModelOnTrainingData(const NaiveBayesClassifier& nbc, const std::vector<Voter*>& republicans, const std::vector<Voter*>& democrats, bool skipUncertainVotes)
{
	size_t TRAINING_DEMOCRATS_TO_TEST = democrats.size() * TRAIN_DATA_SAMPLE_PORTION;
	size_t guessedCorrectCount = testModelOnDataSubset(nbc, democrats, 0, TRAINING_DEMOCRATS_TO_TEST, skipUncertainVotes);

	size_t TRAINING_REPUBLICANS_TO_TEST = republicans.size() * TRAIN_DATA_SAMPLE_PORTION;
	guessedCorrectCount += testModelOnDataSubset(nbc, republicans, 0, TRAINING_REPUBLICANS_TO_TEST, skipUncertainVotes);

	double total = TRAINING_DEMOCRATS_TO_TEST + TRAINING_REPUBLICANS_TO_TEST;
	return guessedCorrectCount / total;
}

double testModelOnTestData(const NaiveBayesClassifier& nbc, const std::vector<Voter*>& republicans, const std::vector<Voter*>& democrats, bool skipUncertainVotes)
{
	size_t TESTING_DEMOCRATS_START_INDEX = democrats.size() * TRAIN_DATA_SAMPLE_PORTION;
	size_t TESTING_DEMOCARTS_SUBSET_SIZE = democrats.size() - TESTING_DEMOCRATS_START_INDEX;
	size_t guessedCorrectCount = testModelOnDataSubset(nbc, democrats, TESTING_DEMOCRATS_START_INDEX, TESTING_DEMOCARTS_SUBSET_SIZE, skipUncertainVotes);

	size_t TESTING_REPUBLICANS_START_INDEX = republicans.size() * TRAIN_DATA_SAMPLE_PORTION;
	size_t TESTING_REPUBLICANS_SUBSET_SIZE = republicans.size() - TESTING_REPUBLICANS_START_INDEX;
	guessedCorrectCount += testModelOnDataSubset(nbc, republicans, TESTING_REPUBLICANS_START_INDEX, TESTING_REPUBLICANS_SUBSET_SIZE, skipUncertainVotes);

	double total = TESTING_DEMOCARTS_SUBSET_SIZE + TESTING_REPUBLICANS_SUBSET_SIZE;
	return guessedCorrectCount / total;
}