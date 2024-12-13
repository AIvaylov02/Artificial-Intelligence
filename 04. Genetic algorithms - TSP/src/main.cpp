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
//#include <filesystem>

static const int MAX_ALLOWED_CITIES = 100;
bool isNumber(std::string input);
int getLinesOfFile(std::ifstream& inputFile);
void convertToLower(std::string& input);
void generateRandomCoordinates(std::string& input, std::vector<Point*>& places, int& pathLen);
int generateTownsFromFile(std::string& input, std::vector<Point*>& places, int& pathLen);
void generatePermutations(std::vector<int>& barePath, int startIndexOfPermutation, std::vector<std::pair<double, Path>>& costs);
void generateInitialPopulation(int pathLen, std::vector<std::pair<double, Path>>& costs);

void truncatePopulation(std::vector<std::pair<double, Path>>& costs, int pathsToRemain)
{
	// will remove the 'size - pathsToRemain' worst elements from the collection
	costs.erase(costs.begin() + pathsToRemain, costs.begin() + costs.size() - 1);
}
void performEvolutionRound(std::vector<std::pair<double, Path>>& costs, Selection* selection)
{
	std::vector<std::pair<int, int>> pairs; // <indexOfParentAInCostArray, indexOfParentBInCostArray>
	selection->chooseIndividuals(costs, pairs);

	// CROSSOVER
	std::vector<Path> children;
	for (auto& pair : pairs)
	{
		// create the children
		Crossover::OnePointCrossover(costs[pair.first].second, costs[pair.second].second, children);
	}
	while (!children.empty())
	{
		// add them to the costs and pathsArr
		Path child = children[children.size() - 1];
		children.pop_back();
		std::pair<double, Path> costIndexPair(child.eval(), child);
		costs.push_back(costIndexPair);
	}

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
	
	std::vector<std::pair<double, Path>> costs; // heap of pairs, ordered by cost, initial index
	generateInitialPopulation(pathLen, costs);
	std::cout << costs[0].first << '\n';
	
	
	Selection* selection = new RouletteSelection(); // CHANGE SELECTION METHOD HERE
	const int TOTAL_POPULATIONS = 10;
	for (int i = 1; i < TOTAL_POPULATIONS; i++)
	{
		performEvolutionRound(costs, selection);
		std::cout << costs[0].first << '\n';
	}

	std::cout << '\n';
	std::cout << costs[0].second.toString();
	std::cout << costs[0].first;


	//stop = std::chrono::high_resolution_clock::now();
	//duration = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);

	//std::cout << "Sorted in" << duration.count() / MILLISECONDS_IN_SECOND << "seconds\n";

	/*for (int i = 0; i < 10; i++)
	{
		std::cout << costs[i].first << ' ' << pathsArr[costs[i].second].toString() << '\n';
	}
	int index = 0;
	std::cout << '\n';
	for (auto& x : costs)
	{
		std::cout << x.first << ' ' << pathsArr[x.second].toString() << '\n';
		if (++index == 10)
			break;
	}*/

	for (int i = 0; i < pathLen; i++)
	{
		delete places[i];
	}
	delete selection;
	
	return 0;
}



void generatePermutations(std::vector<int>& barePath, int startIndexOfPermutation, std::vector<std::pair<double, Path>>& costs) {
	static const int MAX_PERMUTATIONS = 200'000;
	if (costs.size() == MAX_PERMUTATIONS) // check for adding itself is too much
		return;

	int size = barePath.size();
	if (startIndexOfPermutation == size) {
		Path path(barePath);
		double cost = path.eval();
		std::pair<double, Path> toAdd(cost, path);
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

void generateInitialPopulation(int pathLen, std::vector<std::pair<double, Path>>& costs)
{
	std::vector<int> firstPath(pathLen);
	for (int i = 0; i < pathLen; i++)
		firstPath[i] = i;
	// generate permutations on this path
	generatePermutations(firstPath, 0, costs);
	std::make_heap(costs.begin(), costs.end()); // sort them in a heap <cost, index of path in the pathsArr>
	std::sort_heap(costs.begin(), costs.end());
}