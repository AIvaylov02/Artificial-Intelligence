#include <chrono>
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

	auto start = std::chrono::high_resolution_clock::now();
	
	// Edin - 2, Glas-4, Nottin-9, London-7
	/*int firstPath = places[9]->getDistanceToOther(*places[4]);
	firstPath += places[2]->getDistanceToOther(*places[7]);

	int secondPath = places[9]->getDistanceToOther(*places[2]);
	secondPath += places[4]->getDistanceToOther(*places[7]);
	std::cout << firstPath << " " << secondPath;*/

	std::vector<std::pair<size_t, Path>> costs; // heap of pairs, ordered by cost, then by initial index
	generateInitialPopulation(pathLen, costs);
	std::cout << costs[0].first << '\n';
	
	Selection* selection = new TruncationSelection(50, 20);
	Mutator mutator;
	const int POPULATIONS_CYCLES_TO_CREATE = 10;
	int anneallingRange = 0;
	for (int i = 1; i < POPULATIONS_CYCLES_TO_CREATE; i++)
	{
		performEvolutionRound(costs, selection, mutator, anneallingRange);
		std::cout << costs[0].first << '\n';
		//std::cout << costs[0].first << costs[0].second.toString();
		anneallingRange++;
	}

	std::cout << '\n';
	std::cout << costs[0].second.toString();
	Path inverse(costs[0].second);
	inverse.mutateBySwitchingSingleTown(3, 4);
	std::cout << inverse.eval();
	std::cout << costs[0].second.eval();
	std::cout << costs[0].first;


	for (int i = 0; i < pathLen; i++)
	{
		delete places[i];
	}
	delete selection;
	
	return 0;
}