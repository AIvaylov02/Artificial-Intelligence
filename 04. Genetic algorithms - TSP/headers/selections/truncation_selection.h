#pragma once
#include "selection.h"

class TruncationSelection : public Selection
{
public:
	TruncationSelection(int numberOfBestPathsToTake, int numberOfWorstPathsToTake);
	virtual void chooseIndividualsStrategy(const std::vector<std::pair<double, Path>>& costs, std::vector<std::pair<int, int>>& chosen) const override;
private:
	int bestPathsToTake;
	int worstPathsToTake;
};