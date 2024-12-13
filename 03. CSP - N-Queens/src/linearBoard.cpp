#include "../headers/linearBoard.h"

LinearBoard::LinearBoard(int n)
{
	int columnIndex = 0;
	int halfBoard = n / 2;
	leftQueens.reserve(halfBoard);
	for (int row = n - 2; row >= 0; row -= 2)
	{
		leftQueens.emplace_back(row, columnIndex);
		columnIndex++;
	}
		 // note we count from N-1 to 0 as we want an upclimbing staircases

	int rightBoardSize = halfBoard;
	if (n % 2 != 0)
		rightBoardSize++; // since it holds the odd numbers and we start with an odd number it may have an additional number
	for (int row = n - 1; row >= 0; row -= 2)
	{
		rightQueens.emplace_back(row, columnIndex);
		columnIndex++;
	}
	// At the end we will have 2 staircases of length n/2 or n/2+1 respectively, which will go in the shape of the knight movement
	// The only collisions now are between the 2 arrays as no figure from the left or right is attacking another in the same array
	boardSize = n;
}

std::string LinearBoard::printBoard(bool forAutomationTests) const
{ 
	int leftSize = (int)leftQueens.size();
	int rightSize = (int)rightQueens.size();
	// Note that the two arrays are ordered by columnIndexes

	if (forAutomationTests)
	{
		// only the array elements, joined with commas
		std::string result = "[";

		
		for (int i = 0; i < leftSize; i++)
		{
			result += std::to_string(leftQueens[i].row) + ", ";
		}

		
		for (int i = 0; i < rightSize; i++)
		{
			result += std::to_string(rightQueens[i].row);
			if (i != rightSize - 1)
				result += ", ";
		}

		result += "]";
		return result;
	}
	else
	{
		std::vector<SimpleQueen> combinedBoard(leftQueens);
		combinedBoard.insert(combinedBoard.end(), rightQueens.begin(), rightQueens.end());
		std::sort(combinedBoard.begin(), combinedBoard.end(), SimpleQueen::compareSimpleQueensByRow);

		// pretty board ->  _ and * each on new line
		

		char* DEFAULT_ROW = new char[boardSize * 2 + 1]; // single template row containing empty spaces which we will adjust according to the queen given
		for (int i = 0; i < boardSize * 2; i++) {
			if (i % 2 == 0)
				DEFAULT_ROW[i] = EMPTY;
			else
				DEFAULT_ROW[i] = EMPTY_SPACE;
		}
		DEFAULT_ROW[boardSize * 2] = '\0'; // c++ acts weird if terminating null is omitted


		std::string result = "";
		for (int i = 0; i < boardSize; i++)
		{
			std::string row(DEFAULT_ROW);
			SimpleQueen& queen = combinedBoard[i];
			row[queen.column * 2] = QUEEN;

			if (i == boardSize - 1)
				result += row;
			else
				result += row + '\n';
		}

		delete[] DEFAULT_ROW;
		return result;
	}
}

bool LinearBoard::isBoardSolvable(int n)
{
	return n == 1 || n > 3;
}

void LinearBoard::solveBoard()
{
	static const int CLASS_EQUILISER = 6;

	// the N-Queens solutions are dependant of the size of the board
	// 3 equivaliency classes are considered - normal, divisable by 3 and divisable by 2, which are not independant from one another
	// 
	// The task boils down to shifting all queens depending the result of % 6 - if it is %2, then we have to shift the right queens 2 tiles each - onto the next free even odd tile
	// If %3 we have to shift the right tiles twice and the left tiles once
	// 
	
	int boardCase = boardSize % CLASS_EQUILISER;
	if (boardCase == 2)
	{
		solveBoardWithRemainder2();
	}
	else if (boardCase == 3)
	{
		solveBoardWithRemainder3();
	}
}

void LinearBoard::shiftQueens(int times, bool shiftLeftCollection)
{
	static const int GET_NEXT_ROW_IN_ODD_OR_EVEN_COLLECTION = 2;
	// they are ordered by columns, just traverse the array and rearange the indexes

	std::vector<SimpleQueen>* collectionToManipulateQueensFrom = &rightQueens; // it is essential to use ptr instead of reference, since we overwrite the object the other way
	int startingOffsetFromBoardSize = 1;
	if (shiftLeftCollection)
	{
		collectionToManipulateQueensFrom = &leftQueens;
		startingOffsetFromBoardSize = 2;
	}

	int collectionSize = (int)collectionToManipulateQueensFrom->size();
	while (times > 0)
	{
		for (int i = 0; i < collectionSize; i++)
		{
			(*collectionToManipulateQueensFrom)[i].row -= GET_NEXT_ROW_IN_ODD_OR_EVEN_COLLECTION;
			if ((*collectionToManipulateQueensFrom)[i].row < 0)
				(*collectionToManipulateQueensFrom)[i].row = boardSize - startingOffsetFromBoardSize;
		}
		times--;
	}
}

void LinearBoard::solveBoardWithRemainder2()
{
	shiftQueens(1, false); // so that the majority of the conflicts are resolved.
	// However bottom right diagonal is in conflict with a value of the left board
	// We have to swap the value(queen) with another queen of the right board part so that no conflicts can be made
	// By examining the board we see a pattern - each 3 columns offer a possible swap, 2 of which are invalid (one because of leftboard, one because of diagonal of rightboard after shift)

	// So the solution in wikipedia was to swap this tile with the one which is currently on rightColumn 2, so rightQueens[1] swap with rightQueens[last]
	// But in my case another viable one is to swap it with the tile which is only a move away -> rightQueens[last] swap with rightQueens[last - 2]
	// This works everytime and I will stick to it - Note that when N=8, rightQueens[1] == rightQueens[last(3) - 2]
	
	// Update - it is not viable - check for N=50, which will show that a collision in the upperDiagonal has appeared - one could use the minConflicts algorithm here
	// for choosing between viable queens, but the second one (index 1) is guaranteed always to be correct
	
	//swapValuesInRightQueensPart(rightQueens.size() - 1, rightQueens.size() - 1 - 2); -> Will fail with N=50
	swapValuesInRightQueensPart((int)rightQueens.size() - 1, 1); // this is consta
}

void LinearBoard::solveBoardWithRemainder3()
{
	// The idea is that we have to shift the right one first as we have many conflicting in the right collection
	// After the first shift, we have only one collision in the left one, so we can shift the left one
	// After that we have two more collisions with the right, so the idea is to shift the right one more time

	shiftQueens(2, false); // will switch context less times if done in a single go
	shiftQueens(1, true);
}

void LinearBoard::swapValuesInRightQueensPart(int firstColumn, int secondColumn)
{
	int tempRow = rightQueens[firstColumn].row;
	rightQueens[firstColumn].row = rightQueens[secondColumn].row;
	rightQueens[secondColumn].row = tempRow;
}