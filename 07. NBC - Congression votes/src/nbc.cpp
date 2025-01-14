#include "../headers/nbc.h"

NaiveBayesClassifier::NaiveBayesClassifier(std::mt19937& generatorToUse, bool skipUncertainVotes)
{
	generator = &generatorToUse; // reference it so that we don't copy it each time and still reuse it!
	
	// set up the default smoothing lambda for both the general probability table and all conditional probability tables
	classProbabilityTable.LAPLACE_SMOOTHING_LAMBDA = LAPLACE_SMOOTHING_GENERAL_LAMBDA;
	featuresConditionalProbabilitiesTables[0][0].LAPLACE_SMOOTHING_LAMBDA = LAPLACE_SMOOTHING_GENERAL_LAMBDA;
	
	// Pass the generator and the skipUncertainVotes to all ConditionalProbabilityTables
	featuresConditionalProbabilitiesTables[0][0].GENERATOR = &generatorToUse;
	featuresConditionalProbabilitiesTables[0][0].SKIP_UNCERTAIN_VOTES = skipUncertainVotes;
	
	static const double DEFAULT_WEIGHT = 1;
	for (size_t i = 0; i < FEATURES_COUNT; i++)
		featureWeights[i] = DEFAULT_WEIGHT;
	// resetModel(); - it is not needed since the default constructors of each composed object does invoke it on themselves
}

void NaiveBayesClassifier::addVoter(const Voter& voter)
{
	classProbabilityTable.addVoter(voter);
	bool isRepublican = voter.isRepublican();
	int voterRow = !isRepublican; // Republicans on row 0, democrats on row 1

	// Will add the features of the voter to the corresponding conditional table
	for (size_t featureIndex = 0; featureIndex < FEATURES_COUNT; featureIndex++)
	{
		featuresConditionalProbabilitiesTables[voterRow][featureIndex].addVoter(voter, featureIndex);
	}
}

//void NaiveBayesClassifier::calculateProportions()
//{
//	classProbabilityTable.calculateProportions();
//	for (size_t voterClassIndex = 0; voterClassIndex < DIFFERENT_CLASSES_COUNT; voterClassIndex++)
//	{
//		for (size_t featureIndex = 0; featureIndex < FEATURES_COUNT; featureIndex++)
//		{
//			featuresConditionalProbabilitiesTables[voterClassIndex][featureIndex].calculateProportions(skipUncertainVotes, *generator);
//		}
//	}
//}

CategorizesAs NaiveBayesClassifier::classifyVoter(const Voter& voter)
{
	double probabilityVoterRepresentsEachClass[DIFFERENT_CLASSES_COUNT]{};

	for (size_t classIndex = 0; classIndex < DIFFERENT_CLASSES_COUNT; classIndex++)
	{
		bool toBeRepublican = !classIndex; // in order for first row to be able to match the toBeRepublican
		double classProbability = std::log(classProbabilityTable.probabilityForVoterToBe(toBeRepublican));
		probabilityVoterRepresentsEachClass[classIndex] = classProbability + 
			calculateSumOfConditionalProbabiliesLogarithmsOfClass(voter, classIndex);
	}

	return classifyVoterBasedOnProbability(probabilityVoterRepresentsEachClass);
}

double NaiveBayesClassifier::calculateSumOfConditionalProbabiliesLogarithmsOfClass(const Voter& voter, size_t classIndex)
{
	double probabilitiesSum = 0;
	// We can try and refactor the function, but it may introduce new bugs down the line, this one suffices
	bool skipUncertainVotes = featuresConditionalProbabilitiesTables[0][0].SKIP_UNCERTAIN_VOTES;

	for (size_t featureIndex = 0; featureIndex < FEATURES_COUNT; featureIndex++)
	{
		char featureValue = voter.getFeatureAtIndex(featureIndex);
		bool isApprover = featureValue == 'y';

		
		if (featureValue == MISSING_VALUE)
		{
			if (skipUncertainVotes)
				continue;
			else
			{
				// try to predict the value of the testing sample, based on conditional probabilities and a Bernoulli trial
				isApprover = featuresConditionalProbabilitiesTables[classIndex][featureIndex]
					.guessIfVoterIsApproverOfFeature(voter);
			}
		}
		

		static const double MINIMUM_VIABLE_FEATURE_IMPORTANCE_THRESHHOLD = 0.1;
		// will take into account the feature only if its weight (importance) is above the minimum threshhold
		// This cancels out noise
		if (featureWeights[featureIndex] > MINIMUM_VIABLE_FEATURE_IMPORTANCE_THRESHHOLD)
		{
			double featureProbability = featuresConditionalProbabilitiesTables[classIndex][featureIndex]
				.probabilityForVoterToBe(isApprover);

			static const double WEIGHT_ADJUSTER = 0.8;
			probabilitiesSum += WEIGHT_ADJUSTER * featureWeights[featureIndex] * std::log(featureProbability);
		}

		
	}
	return probabilitiesSum;
}

CategorizesAs NaiveBayesClassifier::classifyVoterBasedOnProbability(const double const probabilityVoterRepresentsEachClass[DIFFERENT_CLASSES_COUNT]) const
{
	static const size_t DEFAULT_MAX_INDEX = 0;
	size_t maxIndex = DEFAULT_MAX_INDEX;
	double maxProbabilityValue = probabilityVoterRepresentsEachClass[DEFAULT_MAX_INDEX];

	for (size_t classIndex = 1; classIndex < DIFFERENT_CLASSES_COUNT; classIndex++)
	{
		double currentValue = probabilityVoterRepresentsEachClass[classIndex];
		if (currentValue > maxProbabilityValue)
		{
			maxIndex = classIndex;
			maxProbabilityValue = currentValue;
		}
	}

	return (CategorizesAs)maxIndex;
}

void NaiveBayesClassifier::resetModel()
{
	classProbabilityTable.resetTable();
	for (size_t classIndex = 0; classIndex < DIFFERENT_CLASSES_COUNT; classIndex++)
	{
		for (size_t featureIndex = 0; featureIndex < FEATURES_COUNT; featureIndex++)
		{
			featuresConditionalProbabilitiesTables[classIndex][featureIndex].resetTable();
		}
	}
}

double safeLogarithm(double value)
{
	static const double VERY_SMALL_PROB = 0.00001;
	if (value <= 0)
		return std::log(VERY_SMALL_PROB);
	return std::log(value);
}

double handleClass(double probToBeOfFeatureClass, double probToBeOfFeatureRepublican, double republicanProb, double probToBeOfFeatureDemocrat, double democratProb)
{
	double mutualInformation = 0.0;

	if (probToBeOfFeatureClass > 0) {
		double jointProbRepublican = probToBeOfFeatureRepublican * republicanProb;
		if (jointProbRepublican > 0)
			mutualInformation += jointProbRepublican *
			safeLogarithm(jointProbRepublican / (probToBeOfFeatureClass * republicanProb));

		double jointProbDemocrat = probToBeOfFeatureDemocrat * democratProb;
		if (jointProbDemocrat > 0)
			mutualInformation += jointProbDemocrat *
			safeLogarithm(jointProbDemocrat / (probToBeOfFeatureClass * democratProb));
	}

	return mutualInformation;
}

double NaiveBayesClassifier::computeMutualDependanceInformation(size_t featureIndex)
{
	// Republican probabilities
	double probToBeRepublican = classProbabilityTable.probabilityForVoterToBe(false);
	double probToBePositiveRepublican = featuresConditionalProbabilitiesTables[0][featureIndex].probabilityForVoterToBe(true);
	double probToBeNegativeRepublican = featuresConditionalProbabilitiesTables[0][featureIndex].probabilityForVoterToBe(false);

	// Democrat probabilities
	double probToBeDemocrat = classProbabilityTable.probabilityForVoterToBe(true);
	double probToBePositiveDemocrat = featuresConditionalProbabilitiesTables[1][featureIndex].probabilityForVoterToBe(true);
	double probToBeNegativeDemocrat = featuresConditionalProbabilitiesTables[1][featureIndex].probabilityForVoterToBe(false);

	// Marginal probabilities depending on yes/no answer to feature
	double probToBePositiveAnswerer = probToBePositiveRepublican * probToBeRepublican + probToBePositiveDemocrat * probToBeDemocrat;
	double probToBeNegativeAnswerer = probToBeNegativeRepublican * probToBeRepublican + probToBeNegativeDemocrat * probToBeDemocrat;

	// Calculate the P(feature_i = yes,Class) = P(class=k) * P(feature_i = yes | class = k) * ln( P(feature_i = yes | class = k) / P(feature_i=yes) )
	double mutualInformation = handleClass(probToBePositiveAnswerer, probToBePositiveRepublican, 
		probToBeRepublican, probToBePositiveDemocrat, probToBeDemocrat);

	// Same as above but for no
	mutualInformation += handleClass(probToBeNegativeAnswerer, probToBeNegativeRepublican,
		probToBeRepublican, probToBeNegativeDemocrat, probToBeDemocrat);

	return mutualInformation;
}

void NaiveBayesClassifier::learnWeights()
{
	// For each feature, calculate weight
	for (size_t featureIndex = 0; featureIndex < FEATURES_COUNT; featureIndex++) {
		// calculate feature using Mutual Information: Calculate the mutual dependence ->
		// How much knowing a feature would remove uncertainty to the exemplar being of a given class

		double mutualInfo = computeMutualDependanceInformation(featureIndex);
		featureWeights[featureIndex] = mutualInfo;
	}

	// Normalize weights
	// When summing small numbers, the relative error is huge due to doubles representations in PC memory
	// A better strategy would be to use the len(interval) = max - min to normalize each value = len(value-min)
	double minWeight = std::numeric_limits<double>::max();
	double maxWeight = std::numeric_limits<double>::min();

	//
	for (size_t i = 1; i < FEATURES_COUNT; i++)
	{
		if (featureWeights[i] > maxWeight)
			maxWeight = featureWeights[i];
		if (featureWeights[i] < minWeight)
			minWeight = featureWeights[i];
	}

	double normalizer = maxWeight - minWeight;
	for (size_t i = 0; i < FEATURES_COUNT; i++)
		featureWeights[i] = (featureWeights[i] - minWeight) / normalizer;
}

void NaiveBayesClassifier::changeLambda(double newLambda)
{
	classProbabilityTable.LAPLACE_SMOOTHING_LAMBDA = newLambda;
	featuresConditionalProbabilitiesTables[0][0].LAPLACE_SMOOTHING_LAMBDA = newLambda;
}