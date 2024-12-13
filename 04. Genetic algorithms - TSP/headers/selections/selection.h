#pragma once
#include <vector>
#include "../path.h"

class Selection
{
public:
	virtual void chooseIndividuals(const std::vector<std::pair<double, Path>>& costs, std::vector<std::pair<int, int>>& chosen) const = 0;
};