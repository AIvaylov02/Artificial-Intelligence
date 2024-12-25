#pragma once
#include "selection.h"
#include <random>
#include <set>

class RouletteSelection : public Selection
{
	virtual void chooseIndividualsStrategy(const std::vector<std::pair<double, Path>>& costs, std::vector<std::pair<int, int>>& chosen) const override;
};