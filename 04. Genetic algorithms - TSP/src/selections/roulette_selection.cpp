#include "../../headers/selections/roulette_selection.h"

void RouletteSelection::chooseIndividualsStrategy(const std::vector<std::pair<double, Path>>& costs, std::vector<std::pair<int,int>>& chosen) const
{
	int size = costs.size();
	size_t totalSum = 0;
	for (int i = 0; i < size; i++) 
		totalSum += costs[i].first;

	std::vector<double> probabilities(size); // probabilities for each parent
	for (int i = 0; i < size; i++)
		probabilities[i] = (double)costs[i].first / totalSum;

	std::vector<double> cdf(size); // probabilities set in the intervals manner
	cdf[0] = probabilities[0];
	for (int i = 1; i < size; i++)
		cdf[i] = cdf[i - 1] + probabilities[i];

	std::random_device rd; // Seed
	std::mt19937 gen(rd()); // Random number engine - ChatGPT helped with stl
	std::uniform_real_distribution<> distribution(0.0, 1.0); // Uniform distribution in [0, 1)

	std::set<std::pair<int, int>> uniquePairs;
	for (int pairNumber = 0; pairNumber < size / 2; pairNumber++)
	{
		double randomNumberA = distribution(gen);
		auto itA = std::lower_bound(cdf.begin(), cdf.end(), randomNumberA);
		int indexA = std::distance(cdf.begin(), itA);

		double randomNumberB = distribution(gen);
		auto itB = std::lower_bound(cdf.begin(), cdf.end(), randomNumberB);
		int indexB = std::distance(cdf.begin(), itB);

		std::pair<int, int> createdMatch(indexA, indexB);
		if (uniquePairs.find(createdMatch) == uniquePairs.end()) // not contained
			uniquePairs.insert(createdMatch);
		else
			pairNumber--; // roll another one, they have to be unique
	}

	chosen.assign(uniquePairs.begin(), uniquePairs.end()); // keep it as a set?
}