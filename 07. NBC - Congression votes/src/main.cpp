#include "../headers/helper_functions.h"
#include "../headers/hyperparam_researcher.h"

int main() {
	const std::string TEST_FILE_NAME = "congressional+voting+records/house-votes-84";
	std::vector<Voter*> voters;
	int readFileResult = loadVoteDataFromFile(TEST_FILE_NAME, voters);
	if (readFileResult != 0)
		return readFileResult;

	bool fillMissingValues;
	std::cin >> fillMissingValues; // 0 = skip missing values
	bool skipUncertainValues = !fillMissingValues; // 1 = skip missing values

	std::random_device rd;  // Non-deterministic seed
	std::mt19937 generator(rd()); // Mersenne Twister - a good random engine
	NaiveBayesClassifier nbc(generator, skipUncertainValues);
	investigateLambda(voters, generator, skipUncertainValues);
	//std::vector<Voter*> trainingData;
	//std::vector<Voter*> testingData;

	//splitInitialPopulationIntoClasses(voters, trainingData, testingData, generator);
	//trainModel(nbc, voters); // train with the whole voters, so that we can learn the weights
	//nbc.learnWeights();
	//nbc.resetModel(); // reset the learning process but keep the weights

	//trainModel(nbc, trainingData); // we have learned with 80% of the population

	//
	////nbc.calculateProportions(skipUncertainValues); - We calculate proportion lazily - just before testing!
	//// And only if it is needed (the previous model has changed, a.k.a new samples have been seen)

	//double proportionOfCorrectlyGuessed = testModelOnData(nbc, trainingData);
	//print8020Result(proportionOfCorrectlyGuessed, true);

	//// test with the testing set, since we reset the model afterwards
	//proportionOfCorrectlyGuessed = testModelOnData(nbc, testingData);
	//
	//applyAndShow10FoldCrossValidation(nbc, trainingData);
	//
	//print8020Result(proportionOfCorrectlyGuessed, false);

	for (auto& voter : voters)
		delete voter;
	return 0;
}