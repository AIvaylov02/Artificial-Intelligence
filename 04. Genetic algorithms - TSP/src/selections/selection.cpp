#include "../../headers/selections/selection.h"

void Selection::chooseIndividuals(const std::vector<std::pair<size_t, Path>>& costs, std::vector<std::pair<int, int>>& chosen) const
{
	// Will use it as a template method - choose individuals, but also add best-worst pairs
	chooseIndividualsStrategy(costs, chosen);
	chooseBestWorstCouples(costs, chosen);
}

void Selection::chooseBestWorstCouples(const std::vector<std::pair<size_t, Path>>& costs, std::vector<std::pair<int, int>>& chosen) const
{
	static const int EXEMPLARS_TO_TAKE = 5;
	size_t populationSize = costs.size();
	chosen.reserve(chosen.size() + EXEMPLARS_TO_TAKE * EXEMPLARS_TO_TAKE); // emplace_back is faster than push_back when reserving

	if (populationSize < 2 * EXEMPLARS_TO_TAKE)
		return; // no point since the population is too little and we are guarantted to take them
	for (int bestIndex = 0; bestIndex < EXEMPLARS_TO_TAKE; bestIndex++)
	{
		for (int worstIndexOffset = 0; worstIndexOffset < EXEMPLARS_TO_TAKE; worstIndexOffset++)
		{
			std::pair<int, int> couple();
			chosen.emplace_back(bestIndex, populationSize - 1 - worstIndexOffset);
		}
	}
}