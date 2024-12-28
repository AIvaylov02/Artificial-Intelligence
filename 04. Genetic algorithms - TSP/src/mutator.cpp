#include "../headers/mutator.h"

Mutator::Mutator()
{
	// make center straight (put 3, 11, 7, 4 in it) and by fixating the other groups - close towns in final group go to similar place
	operationsStillPossible.push(&Path::mutateByAligningCenter);

	// reverse a random interval (when its time comes 2k of the population have the same good initial config so 1 - (65/66)^2000 is the probibility we get at least one good swap
	operationsStillPossible.push(&Path::mutateByReversingInterval);

	// swap 2 random towns - guaranteed good as the first path is dominant - we need about 2 swaps to fix the right part and the Edin after Glasgow places
	operationsStillPossible.push(&Path::mutateBySwitchingSingleTown);
}

MutationStrategy Mutator::chooseNextMutationStrategy()
{
	MutationStrategy mutation = operationsStillPossible.front();
	if (operationsStillPossible.size() != 1)
		operationsStillPossible.pop(); // keep the reverse single town in the list
	return mutation;
}

void Mutator::calculateDistribution(const std::vector<std::pair<double, Path>>& costs, std::map<size_t, double>&distribution, size_t numberOfBestIndividualsToTraverse)
{
	for (size_t i = 0; i < numberOfBestIndividualsToTraverse; i++) // set up the initial count of each value of the costs array
	{
		double cost = costs[i].first;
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

double Mutator::calculateVariance(const std::vector<std::pair<double, Path>>& costs, size_t numberOfBestIndividualsToTraverse)
{
	if (numberOfBestIndividualsToTraverse == 0)
		numberOfBestIndividualsToTraverse = costs.size();
	std::map<size_t, double> distribution;
	calculateDistribution(costs, distribution, numberOfBestIndividualsToTraverse);
	return calculateVariance(distribution);
}