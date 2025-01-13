#include "../headers/class_probability_table.h"

double ClassProbabilityTable::LAPLACE_SMOOTHING_LAMBDA;

ClassProbabilityTable::ClassProbabilityTable()
{
	resetTable();
}

void ClassProbabilityTable::addVoter(const Voter& voter)
{
	// reset the proportions as we will have to recalculate them
	republicansProportion = democratsProportion = PROBABILITY_NOT_YET_CALCULATED;
	voter.isRepublican() ? republicans++ : democrats++;
}

void ClassProbabilityTable::calculateProportions()
{
	// The probabilities have already been calculated and are ready to be used
	if (republicansProportion != PROBABILITY_NOT_YET_CALCULATED)
		return;

	if (republicans + democrats == 0)
	{
		// No samples have been added yet, probabilities of the 2 groups are zero
		republicansProportion = democratsProportion = 0;
	}
	else if (republicans == 0 || democrats == 0)
	{
		// apply LaplaceSmoothing since only one of the 2 groups has a probability of 0
		// If we don't apply it, the whole classifier would always return 0 probability for one of the classes

		double total = republicans + democrats + DIFFERENT_CLASSES_COUNT * LAPLACE_SMOOTHING_LAMBDA;
		republicansProportion = (republicans + LAPLACE_SMOOTHING_LAMBDA) / total;
		democratsProportion = (democrats + LAPLACE_SMOOTHING_LAMBDA) / total;
	}
	else
	{
		double total = republicans + democrats;
		republicansProportion = republicans / total;
		democratsProportion = democrats / total;
	}
}

double ClassProbabilityTable::probabilityForVoterToBe(bool toBeRepublican) const
{
	if (republicansProportion == PROBABILITY_NOT_YET_CALCULATED)
		return -1; // proportions need to be calculatedFirst

	return toBeRepublican ? republicansProportion : democratsProportion;
}

void ClassProbabilityTable::resetTable()
{
	republicans = democrats = 0;
	republicansProportion = democratsProportion = PROBABILITY_NOT_YET_CALCULATED;
}