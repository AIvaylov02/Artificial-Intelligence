#pragma once
#include <vector>
#include <fstream>
#include <string>
#include <iostream>
#include "../headers/town.h"
#include "../headers/path.h"

bool isNumber(std::string input);
int getLinesOfFile(std::ifstream& inputFile);
void convertToLower(std::string& input);
void generateRandomCoordinates(std::string& input, std::vector<Point*>& places, int& pathLen);
int generateTownsFromFile(std::string& input, std::vector<Point*>& places, int& pathLen);
void generatePermutations(std::vector<int>& barePath, size_t startIndexOfPermutation, std::vector<std::pair<double, Path>>& costs, size_t permutationsCreated);