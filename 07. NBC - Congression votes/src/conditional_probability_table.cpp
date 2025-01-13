#include "../headers/conditional_probability_table.h"

ConditionalProbabilityTable::ConditionalProbabilityTable()
{
	uncertainCount = approvers = disapprovers = 0;
	approversProportion = disapproversProportion = PROBABILITY_NOT_YET_CALCULATED;
}

void ConditionalProbabilityTable::addVoter(Voter voter, size_t characteristicsIndex)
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

double ConditionalProbabilityTable::probabilityForVoterToBe(bool toBeApprover) const
{
	if (approversProportion == PROBABILITY_NOT_YET_CALCULATED)
		return -1; // proportions need to be calculatedFirst

	return toBeApprover ? approversProportion : disapproversProportion;
}

void ConditionalProbabilityTable::calculateProportions(bool skipUncertainVotes)
{
	// The probabilities have already been calculated and are ready to be used
	if (approversProportion != PROBABILITY_NOT_YET_CALCULATED)
		return;

	if (approvers == disapprovers == 0)
	{
		// No samples have been added yet, probabilities of the 2 groups are zero

		// We cannot build a distribution for the uncertain events since we have no certain events in the first place
		approversProportion = disapproversProportion = 0; 
	}

	if (skipUncertainVotes)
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
		
		// Prepare random engine and distribution
		std::random_device rd;  // Non-deterministic seed
		std::mt19937 gen(rd()); // Mersenne Twister
		std::bernoulli_distribution bernoulliDistribution(willBeApproverProbability);

		// simulate N Bernoulli trials for each uncertain vote
		for (size_t i = 0; i < uncertainCount; i++)
		{
			// simulate Bernoulli trial with probability of being an approver == approversProportion
			bool isApprover = bernoulliDistribution(gen);
			if (isApprover)
				uncertainApprovers++;
		}

		int uncertainDisapprovers = uncertainCount - uncertainApprovers;
		calculateProportionsOnCertainAnswers(approvers + uncertainApprovers, disapprovers + uncertainDisapprovers);
	}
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