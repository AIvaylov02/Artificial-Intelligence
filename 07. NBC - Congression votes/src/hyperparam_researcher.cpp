#include "../headers/hyperparam_researcher.h"

LambdaStruct::

LambdaStruct::LambdaStruct(double lambda, double learnMean, double learnSD, double tenFoldMean, double tenFoldSD, double testMean, double testSD)
{
	this->lambda = lambda;
	this->learnMean = learnMean;
	this->learnSD = learnSD;
	this->tenFoldMean = tenFoldMean;
	this->tenFoldSD = tenFoldSD;
	this->testMean = testMean;
	this->testSD = testSD;
}

bool operator<(const LambdaStruct& left, const LambdaStruct& right)
{
	if (left.tenFoldMean < right.tenFoldMean)
		return false;
	if (left.tenFoldSD < right.tenFoldSD)
		return false;
	if (left.testMean < right.testMean)
		return false;
	if (left.testSD < right.testSD)
		return false;
	if (left.learnMean < right.learnMean)
		return false;
	if (left.learnSD < right.learnSD)
		return false;
	return left.lambda < right.lambda;
}

void investigateLambda(const std::vector<Voter*>& voters, std::mt19937& generator, bool skipUncertainValues)
{
	static const size_t DIFFERENT_SAMPLES = 500;
	static const size_t K_FOLD_PARTITIONS_COUNT = 10;
	//std::vector<double> lambdaValues = { 0.01, 0.02, 0.03, 0.04, 0.05, 0.06, 0.07, 0.08, 0.09, 0.1, 0.11, 0.12, 0.13, 0.14, 0.15};
	//std::vector<double> lambdaValues = {0, 0.05, 0.06, 0.07, 0.08, 0.09, 0.1, 0.11, 0.12, 0.13, 0.14, 0.15, 0.16, 0.17, 0.18, 0.19, 0.2};
	std::vector<double> lambdaValues = { 0, 0.01, 0.02, 0.05, 0.1, 0.15, 0.25, 0.30, 0.35, 0.40, 0.5, 0.55, 0.60, 0.65, 0.70, 0.75, 0.80, 0.85, 0.90, 0.95, 1 };
	std::vector<std::vector<std::vector<double>>> resultsSet(lambdaValues.size());

	for (size_t sampleIndex = 0; sampleIndex < DIFFERENT_SAMPLES; sampleIndex++)
	{
		std::vector<Voter*> trainingData;
		std::vector<Voter*> testingData;
		splitInitialPopulationIntoClasses(voters, trainingData, testingData, generator);

		NaiveBayesClassifier nbc(generator, skipUncertainValues);
		trainModel(nbc, trainingData);
		trainModel(nbc, testingData);
		nbc.learnWeights(); 

		for (size_t lambdaIndex = 0; lambdaIndex < lambdaValues.size(); lambdaIndex++)
		{
			nbc.resetModel();
			nbc.changeLambda(lambdaValues[lambdaIndex]);

			trainModel(nbc, trainingData);
			double proportionOfCorrectlyGuessedLearnData = testModelOnData(nbc, trainingData);

			double tenFoldMean, tenFoldSD;
			tenFoldMean = tenFoldSD = 0;
			double differentTenFoldProbs[K_FOLD_PARTITIONS_COUNT]{};
			apply10FoldCrossValidation(nbc, trainingData, K_FOLD_PARTITIONS_COUNT, differentTenFoldProbs, tenFoldMean, tenFoldSD);

			double proportionOfCorrectlyGuessedTestData = testModelOnData(nbc, testingData);

			std::vector<double> measurement(4);
			measurement[0] = proportionOfCorrectlyGuessedLearnData;
			measurement[1] = proportionOfCorrectlyGuessedTestData;
			measurement[2] = tenFoldMean;
			measurement[3] = tenFoldSD;

			resultsSet[lambdaIndex].push_back(measurement);
		}
	}

	// We have generated samples, time to extract the summed up information
	std::vector<LambdaStruct> lambdaMeasures;
	for (size_t lambdaIndex = 0; lambdaIndex < lambdaValues.size(); lambdaIndex++)
	{
		std::vector<std::vector<double>>& singleLambdaValueResults = resultsSet[lambdaIndex];
		double learnMeans[DIFFERENT_SAMPLES];
		double testMeans[DIFFERENT_SAMPLES];
		double kFoldMeans[DIFFERENT_SAMPLES];
		double kFoldSDs[DIFFERENT_SAMPLES];

		for (size_t i = 0; i < DIFFERENT_SAMPLES; i++)
		{
			std::vector<double>& singleMeasurementMeans = singleLambdaValueResults[i];
			learnMeans[i] = singleMeasurementMeans[0];
			testMeans[i] = singleMeasurementMeans[1];
			kFoldMeans[i] = singleMeasurementMeans[2];
			kFoldSDs[i] = singleMeasurementMeans[3];
		}

		double learnMeansAverage = calculateMean(learnMeans, DIFFERENT_SAMPLES);
		double learnMeansSD = calculateStandardDeviation(learnMeans, DIFFERENT_SAMPLES, learnMeansAverage);

		double testMeansAverage = calculateMean(testMeans, DIFFERENT_SAMPLES);
		double testMeansSD = calculateStandardDeviation(testMeans, DIFFERENT_SAMPLES, testMeansAverage);

		double kFoldMeansAverage = calculateMean(kFoldMeans, DIFFERENT_SAMPLES);
		double kFoldSDsAverage = calculateMean(kFoldSDs, DIFFERENT_SAMPLES);

		LambdaStruct measurement(lambdaValues[lambdaIndex], learnMeansAverage, learnMeansSD, kFoldMeansAverage, kFoldSDsAverage, testMeansAverage, testMeansSD);
		lambdaMeasures.push_back(measurement);
	}

	std::sort(lambdaMeasures.begin(), lambdaMeasures.end());
	for (const auto& measure : lambdaMeasures)
	{
		std::cout << "Lambda value: " << measure.lambda << "\n";
		std::cout << "\tlearnMean: " << std::setprecision(DIGITS_TO_SHOW_AFTER_DECIMAL_DELIMETER) << std::fixed << measure.learnMean * 100 << "%" <<
			" and learnSD " << measure.learnSD * 100 << "%\n";
		std::cout << "\tkFoldMean: " << std::setprecision(DIGITS_TO_SHOW_AFTER_DECIMAL_DELIMETER) << std::fixed << measure.tenFoldMean * 100 << "%" <<
			" and kFoldSD " << measure.tenFoldSD * 100 << "%\n";
		std::cout << "\ttestMean: " << std::setprecision(DIGITS_TO_SHOW_AFTER_DECIMAL_DELIMETER) << std::fixed << measure.testMean * 100 << "%" <<
			" and testSD " << measure.testSD * 100 << "%\n\n";
	}
}