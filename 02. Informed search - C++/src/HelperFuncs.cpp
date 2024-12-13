#include "../headers/HelperFuncs.h"
#include <vector>

void SwapValues(int** board, int emptyTileRow, int emptyTileCol, int numberRow, int numberCol)
{
    int temp = board[numberRow][numberCol];
    board[numberRow][numberCol] = board[emptyTileRow][emptyTileCol];
    board[emptyTileRow][emptyTileCol] = temp;
}

int* ReadRow(int cellsCount)
{
	int* arr = new int[cellsCount];
	const int ASCII_ZERO = '0';

	std::string input;
	int index = 0;
	do {
		std::cin >> arr[index++];
	} while (index < cellsCount);

	return arr;
}