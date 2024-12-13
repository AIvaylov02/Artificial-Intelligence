#include <iostream>
#include <string>
#include "headers/PuzzleSolver.h"
#include <chrono>

int main() 
{
	const bool IS_FOR_AUTOMATED_TESTS = false;

	PuzzleSolver solver;
	int neededTurns = 0;

	//std::string solution = solver.SolveBoardWithAStar(neededTurns);
	auto start = std::chrono::high_resolution_clock::now();
	std::string solution = solver.SolveBoardWithIDAStar(neededTurns);
	auto stop = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);
	if (!IS_FOR_AUTOMATED_TESTS)
		std::cout << "Required time in milliseconds: " << duration.count() << '\n';

	if (solution == solver.UNSOLVABLE_BOARD)
		std::cout << "-1";
	else 
	{
		std::cout << neededTurns << '\n';
		std::cout << solution;
	}
}

