#pragma once
#include <unordered_set>
#include "path.h"

static class Crossover
{
public:
	static void OnePointCrossover(const Path& first, const Path& second, std::vector<Path>& children, int crossOverTurn);
	static void TwoPointCrossover(const Path& first, const Path& second, std::vector<Path>& children, int crossOverTurn);
};