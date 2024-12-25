#include "../headers/mutator.h"

void Mutator::calculateDistribution(const std::vector<std::pair<size_t, Path>>& costs, std::map<size_t, double>&distribution, size_t numberOfBestIndividualsToTraverse)
{
	for (size_t i = 0; i < numberOfBestIndividualsToTraverse; i++) // set up the initial count of each value of the costs array
	{
		const auto& pair = costs[i];
		size_t cost = pair.first;
		if (distribution.find(cost) == distribution.end())
			distribution[cost] = 0;
		distribution[cost]++;
	}
	
	for (auto& pair : distribution) // normalize the number of times each value is seen, so we get probabilities (uniform distribution of events)
		pair.second /= numberOfBestIndividualsToTraverse;
}

double Mutator::calculateMomentK(const std::map<size_t, double>&distribution, size_t moment)
{
	double sum = 0;
	for (const auto& pair : distribution)
		sum += std::pow(pair.first, moment) * pair.second;
	return sum;
}

double Mutator::calculateMean(const std::map<size_t, double>& distribution)
{
	return calculateMomentK(distribution, 1);
}

double Mutator::calculateVariance(const std::map<size_t, double>& distribution)
{
	static const size_t POWER_TO_CALCULATE_VARIANCE = 2;
	double mean = calculateMean(distribution);
	return calculateMomentK(distribution, POWER_TO_CALCULATE_VARIANCE) - std::pow(mean, POWER_TO_CALCULATE_VARIANCE);
}

double Mutator::calculateVariance(const std::vector<std::pair<size_t, Path>>& costs, size_t numberOfBestIndividualsToTraverse)
{
	if (numberOfBestIndividualsToTraverse == 0)
		numberOfBestIndividualsToTraverse = costs.size();
	std::map<size_t, double> distribution;
	calculateDistribution(costs, distribution, numberOfBestIndividualsToTraverse);
	return calculateVariance(distribution);
}