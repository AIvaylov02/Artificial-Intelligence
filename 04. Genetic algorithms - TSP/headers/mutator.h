#pragma once
#include <unordered_map>
#include <unordered_set>
#include <random>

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
private:
	std::unordered_set<int> alreadyApplied;
	std::unordered_set<int> stillPossible;

	void regeneratePossibleMutations()
	{
		for (int i = 0; i < 5; i++)
			stillPossible.insert(i);
	}
};