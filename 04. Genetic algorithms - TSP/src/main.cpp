#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "../headers/town.h"
#include "../headers/path.h"
#include "../headers/crossover.h"
#include <algorithm>
#include <chrono>
#include "../headers/selections/roulette_selection.h"
#include "../headers/selections/rank_selection.h"
#include "../headers/selections/truncation_selection.h"

static const int MAX_ALLOWED_CITIES = 100;
bool isNumber(std::string input);
int getLinesOfFile(std::ifstream& inputFile);
void convertToLower(std::string& input);
void generateRandomCoordinates(std::string& input, std::vector<Point*>& places, int& pathLen);
int generateTownsFromFile(std::string& input, std::vector<Point*>& places, int& pathLen);
void generatePermutations(std::vector<int>& barePath, int startIndexOfPermutation, std::vector<std::pair<size_t, Path>>& costs);
void generateInitialPopulation(int pathLen, std::vector<std::pair<size_t, Path>>& costs);

void truncatePopulation(std::vector<std::pair<size_t, Path>>& costs, int pathsToRemain)
{
	// will remove the 'size - pathsToRemain' worst elements from the collection
	static const int BAD_HABITANTS_TO_LIVE = 15;
	costs.erase(costs.begin() + pathsToRemain, costs.begin() + costs.size() - 1 - BAD_HABITANTS_TO_LIVE);
}

void mutatePopulation(std::vector<std::pair<size_t, Path>>& costs, int pathLen, int currentTurn)
{
	static const int MUTATION_MAX_PROB_PERC = 40;
	static const int MUTATION_MIN_PROB_PERC = 10;
	// will cycle from 50 to 10
	
	currentTurn %= MUTATION_MAX_PROB_PERC / MUTATION_MIN_PROB_PERC;
	
	int mutationProbability = MUTATION_MAX_PROB_PERC - currentTurn * MUTATION_MIN_PROB_PERC;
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
				

			costs[i].second.mutate(firstMutationIndex, secondMutationIndex); // redefine mutate
			costs[i].first = costs[i].second.eval();
		}
	}
}

void performEvolutionRound(std::vector<std::pair<size_t, Path>>& costs, Selection* selection, int evolutionRound)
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
		std::pair<int, Path> costIndexPair(child.eval(), child);
		costs.push_back(costIndexPair);
	}

	// save the first 5 - try to mutate others
	static const int BEST_PATHS_TO_SAVE = 5;
	std::vector<std::pair<size_t, Path>> bestPaths;
	for (int i = 0; i < BEST_PATHS_TO_SAVE; i++)
		bestPaths.push_back(costs[i]);

	mutatePopulation(costs, costs[0].second.length(), evolutionRound);
	for (int i = 0; i < BEST_PATHS_TO_SAVE; i++)
		costs.push_back(bestPaths[i]);
	std::make_heap(costs.begin(), costs.end()); // sort them in a heap <cost, index of path in the pathsArr>
	std::sort_heap(costs.begin(), costs.end());
	truncatePopulation(costs, costs.size() / 2);
}


int main()
{
	std::string input;
	// could be either a positive integer or a string name of a city
	std::getline(std::cin, input);
	std::vector<Point*> places;
	int pathLen = 0;
	const double MILLISECONDS_IN_SECOND = 1'000;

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
	
	std::vector<std::pair<size_t, Path>> costs; // heap of pairs, ordered by cost, initial index
	generateInitialPopulation(pathLen, costs);
	std::cout << costs[0].first << '\n';
	
	
	//Selection* selection = new RouletteSelection(); // CHANGE SELECTION METHOD HERE
	//Selection* selection = new RankSelection(); // CHANGE SELECTION METHOD HERE
	Selection* selection = new TruncationSelection(50, 20);
	const int POPULATIONS_CYCLES_TO_CREATE = 10;
	int anneallingRange = 0;
	for (int i = 1; i < POPULATIONS_CYCLES_TO_CREATE; i++)
	{
		performEvolutionRound(costs, selection, anneallingRange);
		//std::cout << costs[0].first << costs[0].second.toString();
		std::cout << costs[0].first << '\n';
		anneallingRange++;
	}

	std::cout << '\n';
	std::cout << costs[0].second.toString();
	std::cout << costs[0].first;


	for (int i = 0; i < pathLen; i++)
	{
		delete places[i];
	}
	delete selection;
	
	return 0;
}



void generatePermutations(std::vector<int>& barePath, int startIndexOfPermutation, std::vector<std::pair<size_t, Path>>& costs) {
	static const int MAX_PERMUTATIONS = 25'000;
	if (costs.size() == MAX_PERMUTATIONS) // check for adding itself is too much
		return;

	int size = barePath.size();
	if (startIndexOfPermutation == size) {
		Path path(barePath);
		size_t cost = path.eval();
		std::pair<int, Path> toAdd(cost, path);
		costs.push_back(toAdd);
		return;
	}

	for (int i = startIndexOfPermutation; i < size; i++) {
		if (costs.size() == MAX_PERMUTATIONS) // check for adding children is too much
			break;

		std::swap(barePath[startIndexOfPermutation], barePath[i]);  // Swap
		generatePermutations(barePath, startIndexOfPermutation + 1, costs);
		std::swap(barePath[startIndexOfPermutation], barePath[i]);  // Backtrack
	}
}


bool isNumber(std::string input)
{
	auto iter = input.begin();
	while (iter != input.end() && std::isdigit(*iter))
		++iter;
	return !input.empty() && iter == input.end();
}

int getLinesOfFile(std::ifstream& inputFile)
{
	size_t positionBeforeSeeking = inputFile.tellg();
	inputFile.clear(); // resets the error messages of a stream
	inputFile.seekg(0, inputFile.beg);

	int lines = 0;
	std::string str;
	while (std::getline(inputFile, str))
		lines++;

	inputFile.clear();
	inputFile.seekg(positionBeforeSeeking, inputFile.beg);
	return lines;
}

void convertToLower(std::string& input)
{
	static const int DIFFERENCE_BETWEEN_UPPER_AND_LOWER = 'a' - 'A';
	for (auto& ch : input)
	{
		if (ch >= 'A' && ch <= 'Z')
		{
			ch += DIFFERENCE_BETWEEN_UPPER_AND_LOWER;
		}
	}
}

void generateRandomCoordinates(std::string& input, std::vector<Point*>& places, int& pathLen)
{
	int n = std::stoi(input); // stoi would throw away trailing non-numbers, but that is not searched within the description of the problem
	if (n > MAX_ALLOWED_CITIES)
		n = MAX_ALLOWED_CITIES;
	pathLen = n;

	srand((unsigned int)time(nullptr)); // will set a unique seed for the rand() function to draw random numbers from


	places.resize(n);
	double x, y;
	for (int i = 0; i < n; i++)
	{
		x = Point::generateRandomCoordinate();
		y = Point::generateRandomCoordinate();
		places[i] = new Point(x, y);
	}
}
int generateTownsFromFile(std::string& input, std::vector<Point*>& places, int& pathLen)
{
	// Note that current path is "C:\\Users\\LEGION\\source\\repos\\Artificial Intelligence\\04. Genetic algorithms - TSP" and main is in
		// C:\\Users\\LEGION\\source\\repos\\Artificial Intelligence\\04. Genetic algorithms - TSP\src, but we have to count from TSP, so only /test_data

	static const std::string PATH_TO_TEST_FOLDER = "./test_data/";
	static const std::string NAMES_FILE_EXTENSION = "_name.csv";
	static const std::string COORDINATES_FILE_EXTENSION = "_xy.csv";
	convertToLower(input);

	std::string nameOfInputFileTownNames(PATH_TO_TEST_FOLDER + input + NAMES_FILE_EXTENSION);
	std::ifstream inputFileTowns(nameOfInputFileTownNames);
	if (!inputFileTowns.is_open()) {
		std::cout << "Error while opening file " << nameOfInputFileTownNames << '\n';
		return 1;
	}

	std::string nameOfInputFileCoordinates(PATH_TO_TEST_FOLDER + input + COORDINATES_FILE_EXTENSION);
	std::ifstream inputFileCoordinates(nameOfInputFileCoordinates);
	if (!inputFileCoordinates.is_open()) {
		std::cout << "Error while opening file " << nameOfInputFileCoordinates << '\n';
		return 1;
	}

	int inputFileTownsSize = getLinesOfFile(inputFileTowns);
	pathLen = inputFileTownsSize;
	if (inputFileTownsSize != getLinesOfFile(inputFileCoordinates))
	{
		std::cout << "Missmatch of lines between files!";
		return 1;
	}

	places.resize(inputFileTownsSize);

	std::string townName;
	std::string basicInput;
	double x, y;
	int townIndex = 0;
	while (std::getline(inputFileTowns, townName))
	{
		std::getline(inputFileCoordinates, basicInput, ',');
		x = std::stod(basicInput);
		std::getline(inputFileCoordinates, basicInput);
		y = std::stod(basicInput);
		places[townIndex++] = new Town(townName, x, y);
	}
	inputFileTowns.close();
	inputFileCoordinates.close();
	if (inputFileTowns.is_open() || inputFileCoordinates.is_open())
	{
		std::cout << "Error while closing reading files!";
	}
	return 0;
}

void generateInitialSubPopulation(int pathLen, std::vector<std::pair<size_t, Path>>& costs, int initialStepFromPlacesArray)
{
	std::vector<int> firstPath(pathLen);
	if (initialStepFromPlacesArray == 1)
	{
		for (int i = 0; i < pathLen; i += initialStepFromPlacesArray)
			firstPath[i] = i;
	}
	else
	{
		if (initialStepFromPlacesArray == 2) 
		{
			int placeToStartEvenGroup = (pathLen + initialStepFromPlacesArray - 1) / initialStepFromPlacesArray;
			for (int i = 0; i < pathLen; i++)
			{
				// idea is to get to know the placement index of each of the numbers - they are in 1..N and are guaranteed without gaps, so we either have
				// equal odds or evens or odd = even + 1

				// to get the placement index of the even, we have to (getSize + 1) / 2 - size 5 + 1 / 6 tells us index 3 is the firstEvenIndex

				if ((i + 1) % 2 == 1) // if it is odd, directly place it
					firstPath[i / initialStepFromPlacesArray] = i;
				else
					firstPath[placeToStartEvenGroup + i / initialStepFromPlacesArray] = i; // place the even after the midpoint and takeinto account the shrinking needed as they should be condensed

			}
			std::vector<int> copy(firstPath); // reverse the odds/evens
			for (int i = 0; i < pathLen; i++)
				firstPath[i] = copy[pathLen - i - 1];

		}
		else if (initialStepFromPlacesArray == 3)
		{
			int remainderOneGroupStart = (pathLen + initialStepFromPlacesArray - 1) / initialStepFromPlacesArray;
			int remainderTwoGroupStart = (2 * pathLen + initialStepFromPlacesArray - 1) / initialStepFromPlacesArray;
			// another idea is to use a put index and just 3 for cycles

			for (int i = 0; i < pathLen; i++)
			{
				switch ((i + 1) % 3)
				{
				case 1:
					firstPath[i / initialStepFromPlacesArray] = i;
					break;
				case 2:
					firstPath[remainderOneGroupStart + i / initialStepFromPlacesArray] = i;
					break;
				default:
					firstPath[remainderTwoGroupStart + i / initialStepFromPlacesArray] = i;
					break;
				}
			}
		}
		else
		{
			// initialStepFromPlacesArray == 5

			int remainderOneGroupStart = (pathLen + initialStepFromPlacesArray - 1) / initialStepFromPlacesArray;
			int remainderTwoGroupStart = (2 * pathLen + initialStepFromPlacesArray - 1) / initialStepFromPlacesArray;
			int remainderThreeGroupStart = (3 * pathLen + initialStepFromPlacesArray - 1) / initialStepFromPlacesArray;
			int remainderFourGroupStart = (4 * pathLen + initialStepFromPlacesArray - 1) / initialStepFromPlacesArray;
			// the formula could be generalized maybe


			for (int i = 0; i < pathLen; i++)
			{
				switch ((i + 1) % 5)
				{
				case 1:
					firstPath[i / initialStepFromPlacesArray] = i;
					break;
				case 2:
					firstPath[remainderOneGroupStart + i / initialStepFromPlacesArray] = i;
					break;
				case 3:
					firstPath[remainderTwoGroupStart + i / initialStepFromPlacesArray] = i;
					break;
				case 4:
					firstPath[remainderThreeGroupStart + i / initialStepFromPlacesArray] = i;
					break;
				default:
					firstPath[remainderFourGroupStart + i / initialStepFromPlacesArray] = i;
					break;
				}
			}

			std::vector<int> copy(firstPath); // reverse the 5ths
			for (int i = 0; i < pathLen; i++)
				firstPath[i] = copy[pathLen - i - 1];
		}
	}
	
	// generate permutations on this path
	generatePermutations(firstPath, 0, costs);
	
}

void generateInitialPopulation(int pathLen, std::vector<std::pair<size_t, Path>>& costs)
{
	generateInitialSubPopulation(pathLen, costs, 1);
	generateInitialSubPopulation(pathLen, costs, 2);
	generateInitialSubPopulation(pathLen, costs, 3);
	generateInitialSubPopulation(pathLen, costs, 5);
	std::make_heap(costs.begin(), costs.end()); // sort them in a heap <cost, index of path in the pathsArr>
	std::sort_heap(costs.begin(), costs.end());
}