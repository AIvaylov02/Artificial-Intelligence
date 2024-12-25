#pragma once
#include <unordered_map>
#include <map>
#include <unordered_set>
#include <random>
#include "path.h"

class Mutator
{
public:
	Mutator()
	{
		regeneratePossibleMutations();
	}
	int chooseNextMutationStrategy()
	{
		if (stillPossible.empty())
			regeneratePossibleMutations();
		int mutation = *(stillPossible.begin());
		stillPossible.erase(mutation);
		return mutation;
	}

	static void calculateDistribution(const std::vector<std::pair<double, Path>>& costs, std::map<size_t, double>& distribution, size_t numberOfBestIndividualsToTraverse);
	static double calculateMean(const std::map<size_t, double>& distribution);
	static double calculateVariance(const std::map<size_t, double>& distribution);

	static double calculateVariance(const std::vector<std::pair<double, Path>>& costs, size_t numberOfBestIndividualsToTraverse = 0);
private:
	std::unordered_set<int> alreadyApplied;
	std::unordered_set<int> stillPossible;

	static double calculateMomentK(const std::map<size_t, double>& distribution, size_t moment);

	void regeneratePossibleMutations()
	{
		for (int i = 0; i < 5; i++)
			stillPossible.insert(i);
	}
};