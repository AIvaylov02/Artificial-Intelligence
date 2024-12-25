#include "../../headers/selections/rank_selection.h"

void RankSelection::chooseIndividualsStrategy(const std::vector<std::pair<double, Path>>& costs, std::vector<std::pair<int, int>>& chosen) const
{
	int size = costs.size();
	if (size == 0)
		return;

	
	static const double BEST_CANDIDATE_START_VALUE = 0.5;
	static const int MAX_CANDIDATES_BEFORE_DOUBLE_SUM_REACHING_FULL_PROB = 54;
	int individualsToGenerate = std::min(size, MAX_CANDIDATES_BEFORE_DOUBLE_SUM_REACHING_FULL_PROB);
	std::vector<double> probabilities(individualsToGenerate); // probabilities for selecting each parent
	probabilities[0] = BEST_CANDIDATE_START_VALUE;
	for (int i = 1; i < individualsToGenerate; i++) // will create a geometric progression with q = 1/2 and starting from 1, so 1/2, 1/4, 1/8 (chastno?) 1/2
		probabilities[i] = probabilities[i - 1] * BEST_CANDIDATE_START_VALUE;

	std::vector<double> cdf(individualsToGenerate); // probabilities set in the intervals manner
	cdf[0] = probabilities[0];
	for (int i = 1; i < individualsToGenerate; i++)
		cdf[i] = cdf[i - 1] + probabilities[i];

	std::random_device rd; // Seed
	std::mt19937 gen(rd()); // Random number engine - ChatGPT helped with stl
	std::uniform_real_distribution<> distribution(0.0, 1.0); // Uniform distribution in [0, 1)

	std::set<std::pair<int, int>> uniquePairs;
	for (int pairNumber = 0; pairNumber < individualsToGenerate / 2; pairNumber++)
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