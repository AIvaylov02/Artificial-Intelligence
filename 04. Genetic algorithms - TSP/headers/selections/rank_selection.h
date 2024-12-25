#pragma once
#include "selection.h"
#include <random>
#include <set>

class RankSelection : public Selection
{
	virtual void chooseIndividualsStrategy(const std::vector<std::pair<double, Path>>& costs, std::vector<std::pair<int, int>>& chosen) const override;
};