#pragma once
#include <vector>
#include "../path.h"

class Selection
{
public:
	void chooseIndividuals(const std::vector<std::pair<double, Path>>& costs, std::vector<std::pair<int, int>>& chosen) const;
protected:
	virtual void chooseIndividualsStrategy(const std::vector<std::pair<double, Path>>& costs, std::vector<std::pair<int, int>>& chosen) const = 0;
private:
	void chooseBestWorstCouples(const std::vector<std::pair<double, Path>>& costs, std::vector<std::pair<int, int>>& chosen) const;
};