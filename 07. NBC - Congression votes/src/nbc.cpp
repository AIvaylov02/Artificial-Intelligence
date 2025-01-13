#include "../headers/nbc.h"

NaiveBayesClassifier::NaiveBayesClassifier(std::mt19937& generatorToUse)
{
	generator = &generatorToUse; // reference it so that we don't copy it each time and still reuse it!
	// set up the default smoothing lambda for both the general probability table and all conditional probability tables
	classProbabilityTable.LAPLACE_SMOOTHING_LAMBDA = LAPLACE_SMOOTHING_GENERAL_LAMBDA;
	featuresConditionalProbabilitiesTables[0][0].LAPLACE_SMOOTHING_LAMBDA = LAPLACE_SMOOTHING_GENERAL_LAMBDA;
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

void NaiveBayesClassifier::calculateProportions(bool skipUncertainVotes)
{
	classProbabilityTable.calculateProportions();
	for (size_t voterClassIndex = 0; voterClassIndex < DIFFERENT_CLASSES_COUNT; voterClassIndex++)
	{
		for (size_t featureIndex = 0; featureIndex < FEATURES_COUNT; featureIndex++)
		{
			featuresConditionalProbabilitiesTables[voterClassIndex][featureIndex].calculateProportions(skipUncertainVotes, *generator);
		}
	}
}

CategorizesAs NaiveBayesClassifier::classifyVoter(const Voter& voter, bool skipUncertainVotes) const
{
	double probabilityVoterRepresentsEachClass[DIFFERENT_CLASSES_COUNT]{};

	for (size_t classIndex = 0; classIndex < DIFFERENT_CLASSES_COUNT; classIndex++)
	{
		bool toBeRepublican = !classIndex; // in order for first row to be able to match the toBeRepublican
		double classProbability = std::log(classProbabilityTable.probabilityForVoterToBe(toBeRepublican));
		probabilityVoterRepresentsEachClass[classIndex] = classProbability + 
			calculateSumOfConditionalProbabiliesLogarithmsOfClass(voter, skipUncertainVotes, classIndex);
	}

	return classifyVoterBasedOnProbability(probabilityVoterRepresentsEachClass);
}

double NaiveBayesClassifier::calculateSumOfConditionalProbabiliesLogarithmsOfClass(const Voter& voter, bool skipUncertainVotes, size_t classIndex) const
{
	double probabilitiesSum = 0;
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
					.guessIfVoterIsApproverOfFeature(voter, *generator);
			}
		}
		
		double featureProbability = featuresConditionalProbabilitiesTables[classIndex][featureIndex]
			.probabilityForVoterToBe(isApprover);

		probabilitiesSum += std::log(featureProbability);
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