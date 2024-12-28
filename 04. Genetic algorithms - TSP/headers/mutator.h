#pragma once
#include <map>
#include <queue>
#include "path.h"

using MutationStrategy = void(Path::*)(int, int); // syntax for member function pointers - pointers to func with return type int and this pointer, which intake int,int

class Mutator
{
public:
	Mutator(); // creates a set of predetermined good mutations

	MutationStrategy chooseNextMutationStrategy();

	static void calculateDistribution(const std::vector<std::pair<double, Path>>& costs, std::map<size_t, double>& distribution, size_t numberOfBestIndividualsToTraverse);
	static double calculateMean(const std::map<size_t, double>& distribution);
	static double calculateVariance(const std::map<size_t, double>& distribution);

	static double calculateVariance(const std::vector<std::pair<double, Path>>& costs, size_t numberOfBestIndividualsToTraverse = 0);

private:
	std::queue<MutationStrategy> operationsStillPossible;
	static double calculateMomentK(const std::map<size_t, double>& distribution, size_t moment);
};