#pragma once
#include "selection.h"
#include <random>
#include <set>

class TruncationSelection : public Selection
{
public:
	TruncationSelection(int numberOfBestPathsToTake, int numberOfWorstPathsToTake);
	virtual void chooseIndividualsStrategy(const std::vector<std::pair<size_t, Path>>& costs, std::vector<std::pair<int, int>>& chosen) const override;
private:
	int bestPathsToTake;
	int worstPathsToTake;
};