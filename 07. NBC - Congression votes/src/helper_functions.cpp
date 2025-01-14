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

void addClassToTrainingAndTestingData(const std::vector<Voter*> classRepresentatives, std::vector<Voter*>& trainingData, std::vector<Voter*>& testingData)
{
	size_t TOTAL = classRepresentatives.size();
	size_t EXEMPLARS_TO_TRAIN_WITH = TOTAL * TRAIN_DATA_SAMPLE_PORTION;
	for (size_t i = 0; i < TOTAL; i++)
	{
		if (i < EXEMPLARS_TO_TRAIN_WITH)
			trainingData.push_back(classRepresentatives[i]);
		else
			testingData.push_back(classRepresentatives[i]);
	}
}

void splitInitialPopulationIntoClasses(const std::vector<Voter*>& voters, std::vector<Voter*>& trainingData, std::vector<Voter*>& testingData, std::mt19937& generator)
{
	// 348 total need to stay (213.6 democarts, 134.4 republicans), round them down (-+ 1 exemplar doesn't make that much difference)
	// 2 vectors for republicans and democrats
	std::vector<Voter*> republicans;
	std::vector<Voter*> democrats;

	// We want to keep the proportion between democrats and republicans in the training and testing data sets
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
	// We have shuffled republicans and democrats - split them 80:20 and combine the sets

	addClassToTrainingAndTestingData(republicans, trainingData, testingData);
	addClassToTrainingAndTestingData(democrats, trainingData, testingData);
}

void trainModel(NaiveBayesClassifier& nbc, const std::vector<Voter*>& trainingData)
{
	for (const auto& voter : trainingData)
		nbc.addVoter(*voter);
}

double testModelOnData(NaiveBayesClassifier& nbc, const std::vector<Voter*>& data)
{
	size_t guessedCorrectCount = 0;

	for (const auto& voterPtr : data)
	{
		Voter voter = *voterPtr;
		CategorizesAs predictedCategory = nbc.classifyVoter(voter);
		if (voter.isClassifiedCorrectly(predictedCategory))
			guessedCorrectCount++;
	}

	double total = data.size();
	return guessedCorrectCount / total;
}

void print8020Result(double proportionOfCorrectlyGuessed, bool isTrainingSet)
{
	std::string setName = isTrainingSet ? "1. Train" : "2. Test";
	std::cout << setName + " Set Accuracy: \n   Accuracy: ";
	std::cout << std::setprecision(DIGITS_TO_SHOW_AFTER_DECIMAL_DELIMETER) << std::fixed << proportionOfCorrectlyGuessed * 100;
	std::cout << "%\n\n";
}

double calculateMean(const double accuracyPercentages[], int partitions)
{
	double average = 0;
	for (size_t singleAccuracyIndex = 0; singleAccuracyIndex < partitions; singleAccuracyIndex++)
		average += accuracyPercentages[singleAccuracyIndex];
	return average / partitions;
}

double calculateStandardDeviation(const double accuracyPercentages[], int partitions, double mean)
{
	double variance = 0;
	for (size_t singleAccuracyIndex = 0; singleAccuracyIndex < partitions; singleAccuracyIndex++)
	{
		double offset = accuracyPercentages[singleAccuracyIndex] - mean;
		variance += offset * offset;
	}
	variance /= partitions;
	return sqrt(variance);
}

void apply10FoldCrossValidation(NaiveBayesClassifier& nbc, const std::vector<Voter*>& data, size_t partitionsCount, double accuracyPercentages[], double& average, double& standardDeviation)
{
	/* One could try to get partition size and try to fixate each partition stop and end - this however leads to
	    unfair situation that the last partition intakes all the remainders with uneven division. My approach is to cycle 1:10
		on each number and see if it is in the same class (as they have been randomized(shuffled) it is still the same if they are subsequent or have a jump of 10)
	*/

	std::vector<Voter*> testingSamples;

	for (size_t testingPartitionIndex = 0; testingPartitionIndex < partitionsCount; testingPartitionIndex++)
	{
		// Reset the model (learning data) and the testingSample (testing data)
		nbc.resetModel();
		testingSamples.clear();

		for (size_t voterIndex = 0; voterIndex < data.size(); voterIndex++)
		{
			if (voterIndex % partitionsCount == testingPartitionIndex)
				testingSamples.push_back(data[voterIndex]);
			else
				nbc.addVoter(*data[voterIndex]);
		}

		accuracyPercentages[testingPartitionIndex] = testModelOnData(nbc, testingSamples);
	}

	average = calculateMean(accuracyPercentages, partitionsCount);
	standardDeviation = calculateStandardDeviation(accuracyPercentages, partitionsCount, average);
}

void applyAndShow10FoldCrossValidation(NaiveBayesClassifier& nbc, const std::vector<Voter*>& data)
{
	std::cout << "10-Fold Cross-Validation Results:\n";

	
	double average, standardDeviation;
	average = standardDeviation = 0;
	static const size_t PARTITIONS = 10;
	double accuracyPercentages[PARTITIONS]{};
	apply10FoldCrossValidation(nbc, data, PARTITIONS, accuracyPercentages, average, standardDeviation);
	
	for (size_t testingPartitionIndex = 0; testingPartitionIndex < PARTITIONS; testingPartitionIndex++)
	{
		std::cout << "   Accuracy Fold " << testingPartitionIndex + 1 << ": " << std::setprecision(DIGITS_TO_SHOW_AFTER_DECIMAL_DELIMETER) << std::fixed << accuracyPercentages[testingPartitionIndex] * 100 << "%\n";
	}

	std::cout << "\n   Average Accuracy: " << std::setprecision(DIGITS_TO_SHOW_AFTER_DECIMAL_DELIMETER) << std::fixed << average * 100 << "%";
	std::cout << "\n   Standard Deviation: " << std::setprecision(DIGITS_TO_SHOW_AFTER_DECIMAL_DELIMETER) << std::fixed << standardDeviation * 100 << "%\n\n";
}

