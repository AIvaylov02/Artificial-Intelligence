#include "../headers/genetic_functions.h"

int main()
{
	std::string input;
	// could be either a positive integer or a string name of a city
	std::getline(std::cin, input);
	std::vector<Point*> places;
	int pathLen = 0;
	const double MILLISECONDS_IN_SECOND = 1'000;
	srand((unsigned int)time(nullptr)); // will set a unique seed for the rand() function to draw random numbers from

	if (isNumber(input))
	{
		generateRandomCoordinates(input, places, pathLen);
	}
	else
	{
		int errorCode = generateTownsFromFile(input, places, pathLen);
		if (errorCode != 0)
			return errorCode;
	}
	Path::places = places; // link the path indexes to the points arr

	std::vector<std::pair<double, Path>> costs; // heap of pairs, ordered by cost, then by initial index
	generateInitialPopulation(pathLen, costs);

	/* If heaps is of size_t, then the most optimal path will not be selected as Edin - Glasgow is only 1 int step back,
	   but as double calcuation there are only 0.2 points, rounded down, we get an equal path */
	std::cout << (size_t)costs[0].first << '\n';

	Selection* selection = new TruncationSelection(50, 20);
	Mutator mutator;

	const int POPULATIONS_CYCLES_TO_CREATE = 10;
	int anneallingRange = 0;
	for (int i = 1; i < POPULATIONS_CYCLES_TO_CREATE; i++)
	{
		performEvolutionRound(costs, selection, mutator, anneallingRange);
		// std::cout << (size_t)costs[0].first << ' ' << costs[0].second.toIndexes(); // UNCOMMENT to see the actual path also
		std::cout << (size_t)costs[0].first << '\n';
		anneallingRange++;
	}

	std::cout << '\n';
	std::cout << costs[0].second.toString();
	std::cout << (size_t)costs[0].first;

	for (int i = 0; i < pathLen; i++)
	{
		delete places[i];
	}
	delete selection;
	
	return 0;
}