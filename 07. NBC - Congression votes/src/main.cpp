#include "../headers/helper_functions.h"
#include <iomanip>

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
	std::random_device rd;  // Non-deterministic seed
	std::mt19937 generator(rd()); // Mersenne Twister - a good random engine
	splitInitialPopulationIntoClasses(voters, republicans, democrats, generator);
	
	NaiveBayesClassifier nbc(generator);
	trainModel(nbc, republicans, democrats); // we have learned with 80% of the population

	bool fillMissingValues;
	std::cin >> fillMissingValues; // 0 = skip missing values

	bool skipUncertainValues = !fillMissingValues; // 1 = skip missing values
	nbc.calculateProportions(skipUncertainValues);
	
	// test with the training set
	double proportionOfCorrectlyGuessed = testModelOnTrainingData(nbc, republicans, democrats, skipUncertainValues);
	std::cout << "1. Train Set Accuracy:\n   Accuracy: ";
	std::cout << std::setprecision(DIGITS_TO_SHOW_AFTER_DECIMAL_DELIMETER) << std::fixed << proportionOfCorrectlyGuessed * 100;
	std::cout << "%\n\n";

	// test with the testing set, since we reset the model afterwards
	proportionOfCorrectlyGuessed = testModelOnTestData(nbc, republicans, democrats, skipUncertainValues);
	
	// do the 10-fold-cross validation
	

	const size_t PARTITIONS = 10;
	// MIX AND SHUFFLE THE TRAINING DATA INTO A SINGLE MODEL
	
	//const size_t SINGLE_PARTITION_SIZE;
	for (size_t i = 0; i < PARTITIONS; i++)
	{
		nbc.resetModel();
		// apply a 10-fold cross validation
		// test data is partition i
		// others is learning data
	}
	
	
	std::cout << "2. Test Set Accuracy:\n   Accuracy: ";
	std::cout << std::setprecision(DIGITS_TO_SHOW_AFTER_DECIMAL_DELIMETER) << std::fixed << proportionOfCorrectlyGuessed * 100;
	std::cout << "%\n";


	for (auto& voter : voters)
		delete voter;
	return 0;
}