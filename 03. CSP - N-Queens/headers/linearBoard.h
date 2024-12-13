#pragma once
#include "../headers/simpleQueen.h"
#include <vector>
#include <string>
#include <algorithm>


class LinearBoard
{
public:
	LinearBoard(int n);
	void solveBoard();
	std::string printBoard(bool forAutomationTests = false) const;

	static bool isBoardSolvable(int n);
	static const char QUEEN = '*';
	static const char EMPTY = '_';
	static const char EMPTY_SPACE = ' ';
private:
	void shiftQueens(int times, bool shiftLeftCollection);
	void swapValuesInRightQueensPart(int firstColumn, int secondColumn);

	void solveBoardWithRemainder2();
	void solveBoardWithRemainder3();
	std::vector<SimpleQueen> leftQueens; // will contain the even queens (the queens on even rows, ordered by column indecies)
	std::vector<SimpleQueen> rightQueens;
	int boardSize;
};