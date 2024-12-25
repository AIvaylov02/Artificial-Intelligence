#include "../headers/genetic_functions.h"

static const size_t MAX_STORED_PATHS_COUNT = 2048;

void generateInitialSubPopulation(int pathLen, std::vector<std::pair<double, Path>>& costs, int initialStepFromPlacesArray, size_t maxElementsCapForThisPermutation)
{
	std::vector<int> firstPath(pathLen);
	int putIndex = 0;

	for (int i = 0; i < initialStepFromPlacesArray; i++)
	{
		for (int j = i; j < pathLen; j += initialStepFromPlacesArray)
			firstPath[putIndex++] = j;
	}

	if (initialStepFromPlacesArray == 2 || initialStepFromPlacesArray == 5)
	{
		// reverse the 2nd and 4th array
		std::vector<int> copy(firstPath);
		for (int i = 0; i < pathLen; i++)
		{
			firstPath[i] = copy[pathLen - 1 - i];
		}
	}

	// generate permutations on this path
	generatePermutations(firstPath, 0, costs, maxElementsCapForThisPermutation);
}

void generateInitialPopulation(int pathLen, std::vector<std::pair<double, Path>>& costs)
{
	//static const int MAX_PERMUTATIONS = 25'000;
	static const size_t SUBPOPULATION_PERMUTATIONS = MAX_STORED_PATHS_COUNT / 4;

	generateInitialSubPopulation(pathLen, costs, 1, SUBPOPULATION_PERMUTATIONS);
	generateInitialSubPopulation(pathLen, costs, 2, 2 * SUBPOPULATION_PERMUTATIONS);
	generateInitialSubPopulation(pathLen, costs, 3, 3 * SUBPOPULATION_PERMUTATIONS);
	generateInitialSubPopulation(pathLen, costs, 5, 4 * SUBPOPULATION_PERMUTATIONS);

	std::make_heap(costs.begin(), costs.end()); // sort them in a heap <cost, index of path in the pathsArr>
	std::sort_heap(costs.begin(), costs.end());
}


void performEvolutionRound(std::vector<std::pair<double, Path>>& costs, Selection* selection, Mutator& mutator, int evolutionRound)
{
	std::vector<std::pair<int, int>> pairs; // <indexOfParentAInCostArray, indexOfParentBInCostArray>
	selection->chooseIndividuals(costs, pairs);

	// CROSSOVER
	std::vector<Path> children;
	/*if (evolutionRound % 2 == 0)
	{
		for (auto& pair : pairs)
		{
			Crossover::TwoPointCrossover(costs[pair.first].second, costs[pair.second].second, children, evolutionRound);
		}
	}
	else
	{
		for (auto& pair : pairs)
		{
			Crossover::OnePointCrossover(costs[pair.first].second, costs[pair.second].second, children, evolutionRound);
		}
	}*/

	for (auto& pair : pairs)
	{
		Crossover::TwoPointCrossover(costs[pair.first].second, costs[pair.second].second, children, evolutionRound);
	}

	while (!children.empty())
	{
		// add them to the costs and pathsArr
		Path child = children[children.size() - 1];
		children.pop_back();
		std::pair<double, Path> costIndexPair(child.eval(), child);
		costs.push_back(costIndexPair);
	}

	// save the first 5 - try to mutate others
	static const int BEST_PATHS_TO_SAVE = 5;
	std::vector<std::pair<double, Path>> bestPaths;
	for (int i = 0; i < BEST_PATHS_TO_SAVE; i++)
		bestPaths.push_back(costs[i]);

	std::make_heap(costs.begin(), costs.end()); // sort them in a heap <cost, index of path in the pathsArr>
	std::sort_heap(costs.begin(), costs.end());

	mutatePopulation(mutator, costs, costs[0].second.length());

	for (int i = 0; i < BEST_PATHS_TO_SAVE; i++)
		costs.push_back(bestPaths[i]);

	std::make_heap(costs.begin(), costs.end()); // sort them in a heap <cost, index of path in the pathsArr>
	std::sort_heap(costs.begin(), costs.end());
	truncatePopulation(costs);
}

int calculateMutationProbability(int variance)
{
	static int MUTATION_NEEDED_VARIANCE_THRESHHOLD = 2500;
	if (variance >= MUTATION_NEEDED_VARIANCE_THRESHHOLD)
		return 0;

	return 100 - variance * 100 / MUTATION_NEEDED_VARIANCE_THRESHHOLD;
}

void mutatePopulation(Mutator& mutator, std::vector<std::pair<double, Path>>& costs, int pathLen)
{
	int variance = mutator.calculateVariance(costs, MAX_STORED_PATHS_COUNT / 4);
	std::cout << "Variance before mutating " << variance;
	
	int mutationProbability = calculateMutationProbability(variance);
	std::cout << ". Mutation probability " << mutationProbability;

	int mutationStrategy = mutator.chooseNextMutationStrategy();



	for (int i = 0; i < costs.size(); i++)
	{
		// roll to see if a path is to be mutated

		bool willMutate = (rand() % 100) < mutationProbability;
		if (willMutate)
		{
			int firstMutationIndex = rand() % pathLen;
			int secondMutationIndex = rand() % pathLen;
			if (firstMutationIndex == secondMutationIndex)
			{
				secondMutationIndex = (secondMutationIndex + 4) % pathLen;
				if (secondMutationIndex < firstMutationIndex)
					std::swap(firstMutationIndex, secondMutationIndex);
			}

			if (secondMutationIndex - firstMutationIndex == 1)
				costs[i].second.mutateBySwitchingSingleTown(firstMutationIndex, secondMutationIndex);
			else
			{
				// the strategy shouldn't be even numbered between those!
				switch (mutationStrategy)
				{
				case 1:
					costs[i].second.mutateBySwitchingSingleTown(firstMutationIndex, secondMutationIndex);
					break;
				case 2:
					costs[i].second.mutateByPermutatingInnerSpace(firstMutationIndex, secondMutationIndex);
					break;
				case 3:
					costs[i].second.mutateByReversingCenter(firstMutationIndex, secondMutationIndex);
					break;
				case 4:
					costs[i].second.mutateByReversingOtherParts(firstMutationIndex, secondMutationIndex);
				default: // TODO THE OUTER MOOVING
					break;
				}
			}
			costs[i].first = costs[i].second.eval();
		}
	}

	variance = mutator.calculateVariance(costs);
	std::cout << ". Variance after mutating " << variance << '\n';
}

void truncatePopulation(std::vector<std::pair<double, Path>>& costs)
{
	// will remove the 'size - pathsToRemain' worst elements from the collection
	static const int BAD_HABITANTS_TO_LIVE = 15;

	costs.erase(costs.begin() + MAX_STORED_PATHS_COUNT - BAD_HABITANTS_TO_LIVE, costs.begin() + costs.size() - BAD_HABITANTS_TO_LIVE);
}