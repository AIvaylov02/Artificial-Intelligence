#pragma once
#include <unordered_set>
#include "path.h"

static class Crossover
{
public:
	static void OnePointCrossover(const Path& first, const Path& second, std::vector<Path>& children);
	//static void OnePointCrossover()
};