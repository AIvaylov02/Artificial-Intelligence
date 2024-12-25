#include "../headers/helper_functions.h"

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
	static const int MAX_ALLOWED_CITIES = 100;

	int n = std::stoi(input); // stoi would throw away trailing non-numbers, but that is not searched within the description of the problem
	if (n > MAX_ALLOWED_CITIES)
		n = MAX_ALLOWED_CITIES;
	pathLen = n;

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

void generatePermutations(std::vector<int>& barePath, size_t startIndexOfPermutation, std::vector<std::pair<double, Path>>& costs, size_t maxElementsCapForThisPermutation)
{
	if (costs.size() == maxElementsCapForThisPermutation) // check for adding itself is too much
		return;

	size_t size = barePath.size();
	if (startIndexOfPermutation == size) {
		Path path(barePath);
		double cost = path.eval();
		std::pair<double, Path> toAdd(cost, path);
		costs.push_back(toAdd);
		return;
	}

	for (size_t i = startIndexOfPermutation; i < size; i++) {
		if (costs.size() == maxElementsCapForThisPermutation) // check for adding children is too much
			break;

		std::swap(barePath[startIndexOfPermutation], barePath[i]);  // Swap
		generatePermutations(barePath, startIndexOfPermutation + 1, costs, maxElementsCapForThisPermutation);
		std::swap(barePath[startIndexOfPermutation], barePath[i]);  // Backtrack
	}
}