#include "../headers/helper_functions.h"

int main() {
	const std::string TEST_FILE_NAME = "congressional+voting+records/house-votes-84";
	std::vector<Voter*> voters;
	int readFileResult = loadVoteDataFromFile(TEST_FILE_NAME, voters);
	if (readFileResult != 0)
		return readFileResult;

	std::vector<Voter*> trainingData;
	std::vector<Voter*> testingData;
	std::random_device rd;  // Non-deterministic seed
	std::mt19937 generator(rd()); // Mersenne Twister - a good random engine
	splitInitialPopulationIntoClasses(voters, trainingData, testingData, generator);
	
	NaiveBayesClassifier nbc(generator);
	trainModel(nbc, trainingData); // we have learned with 80% of the population

	bool fillMissingValues;
	std::cin >> fillMissingValues; // 0 = skip missing values
	bool skipUncertainValues = !fillMissingValues; // 1 = skip missing values
	nbc.calculateProportions(skipUncertainValues);
	
	double proportionOfCorrectlyGuessed = testModelOnData(nbc, trainingData, skipUncertainValues);
	print8020Result(proportionOfCorrectlyGuessed, true);

	// test with the testing set, since we reset the model afterwards
	proportionOfCorrectlyGuessed = testModelOnData(nbc, testingData, skipUncertainValues);
	
	applyAndShow10FoldCrossValidation(nbc, trainingData, skipUncertainValues);
	
	print8020Result(proportionOfCorrectlyGuessed, false);

	for (auto& voter : voters)
		delete voter;
	return 0;
}