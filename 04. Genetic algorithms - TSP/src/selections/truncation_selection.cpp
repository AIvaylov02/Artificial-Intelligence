#include "../../headers/selections/truncation_selection.h"

TruncationSelection::TruncationSelection(int numberOfBestPathsToTake, int numberOfWorstPathsToTake)
{
	bestPathsToTake = numberOfBestPathsToTake;
	worstPathsToTake = numberOfWorstPathsToTake;
}
void TruncationSelection::chooseIndividualsStrategy(const std::vector<std::pair<double, Path>>& costs, std::vector<std::pair<int, int>>& chosen) const
{
	// create cartesian products of each
	int totalLeftSideParticipants = bestPathsToTake + worstPathsToTake;
	size_t worstParticipantsStartIndex = costs.size() - worstPathsToTake - 1;

	size_t uniquePairsCount = totalLeftSideParticipants * (totalLeftSideParticipants - 1) / 2;

	chosen.reserve(uniquePairsCount); // N x (N-1) possibilities
	int secondIndex;
	for (int i = 0; i < totalLeftSideParticipants - 1; i++)
	{
		for (int j = i + 1; j < totalLeftSideParticipants; j++)
		{
			if (j >= 50)
				secondIndex = j + worstParticipantsStartIndex - bestPathsToTake;
			else
				secondIndex = j;
			chosen.emplace_back(i, secondIndex);
		}
	}
}