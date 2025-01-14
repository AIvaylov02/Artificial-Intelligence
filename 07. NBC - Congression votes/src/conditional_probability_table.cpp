#include "../headers/conditional_probability_table.h"

double ConditionalProbabilityTable::LAPLACE_SMOOTHING_LAMBDA;
bool ConditionalProbabilityTable::SKIP_UNCERTAIN_VOTES;
std::mt19937* ConditionalProbabilityTable::GENERATOR;

ConditionalProbabilityTable::ConditionalProbabilityTable()
{
	resetTable();
}

void ConditionalProbabilityTable::addVoter(const Voter& voter, size_t characteristicsIndex)
{
	approversProportion = disapproversProportion = PROBABILITY_NOT_YET_CALCULATED;
	char featureValue = voter.getFeatureAtIndex(characteristicsIndex);
	switch (featureValue)
	{
	case 'y':
		approvers++;
		break;
	case 'n':
		disapprovers++;
		break;
	default: // '?'
		uncertainCount++;
		break;
	}
}

double ConditionalProbabilityTable::probabilityForVoterToBe(bool toBeApprover)
{
	if (approversProportion == PROBABILITY_NOT_YET_CALCULATED)
		calculateProportions();

	return toBeApprover ? approversProportion : disapproversProportion;
}

bool ConditionalProbabilityTable::guessIfVoterIsApproverOfFeature(const Voter& uncertainVoter)
{
	// We cannot guess, since the probabilityModel has not been built yet - built it
	if (approversProportion == PROBABILITY_NOT_YET_CALCULATED)
		calculateProportions();

	double willBeApproverProbability = approversProportion;
	std::bernoulli_distribution bernoulliDistribution(willBeApproverProbability);
	return bernoulliDistribution(*GENERATOR);
}

void ConditionalProbabilityTable::calculateProportions()
{
	// The probabilities have already been calculated and are ready to be used
	if (approversProportion != PROBABILITY_NOT_YET_CALCULATED)
		return;

	if (approvers + disapprovers == 0)
	{
		// No samples have been added yet, probabilities of the 2 groups are zero

		// We cannot build a distribution for the uncertain events since we have no certain events in the first place
		approversProportion = disapproversProportion = 0; 
	}

	if (SKIP_UNCERTAIN_VOTES)
	{
		// ignore the uncertain votes, only work with the certain information
		calculateProportionsOnCertainAnswers(approvers, disapprovers);
	}
	else
	{
		calculateProportionsOnCertainAnswers(approvers, disapprovers);
		// Given the current distribution of the ('y', 'n') 
		double willBeApproverProbability = approversProportion;
		approversProportion = disapproversProportion = PROBABILITY_NOT_YET_CALCULATED;

		// Try to predict the N missing values' answers
		int uncertainApprovers = 0;
		std::bernoulli_distribution bernoulliDistribution(willBeApproverProbability);

		// simulate N Bernoulli trials for each uncertain vote
		for (size_t i = 0; i < uncertainCount; i++)
		{
			// simulate Bernoulli trial with probability of being an approver == approversProportion
			bool isApprover = bernoulliDistribution(*GENERATOR);
			if (isApprover)
				uncertainApprovers++;
		}

		int uncertainDisapprovers = uncertainCount - uncertainApprovers;
		calculateProportionsOnCertainAnswers(approvers + uncertainApprovers, disapprovers + uncertainDisapprovers);
	}
}

void ConditionalProbabilityTable::resetTable()
{
	uncertainCount = approvers = disapprovers = 0;
	approversProportion = disapproversProportion = PROBABILITY_NOT_YET_CALCULATED;
}

void ConditionalProbabilityTable::calculateProportionsOnCertainAnswers(int approximatedApprovers, int approximatedDisapprovers)
{
	if (approximatedApprovers == 0 || approximatedDisapprovers == 0)
	{
		// apply LaplaceSmoothing since only one of the 2 groups has a probability of 0
		// If we don't apply it, the whole classifier would always return 0 probability for one of the classes

		double total = approximatedApprovers + approximatedDisapprovers + DIFFERENT_POSSIBLE_ANSWERS_COUNT * LAPLACE_SMOOTHING_LAMBDA;
		approversProportion = (approximatedApprovers + LAPLACE_SMOOTHING_LAMBDA) / total;
		disapproversProportion = (approximatedDisapprovers + LAPLACE_SMOOTHING_LAMBDA) / total;
	}
	else
	{
		double total = approximatedApprovers + approximatedDisapprovers;
		approversProportion = approximatedApprovers / total;
		disapproversProportion = approximatedDisapprovers / total;
	}
}