#include "../headers/board.h"
#include <iostream>


bool Board::isBoardSolvable(int n)
{
	// if n == 2 or == 3 there will be conflicts in every possible configuration as the queens spread too much
	return n == 1 || n > 3;
}

Board::Board(int n)
{
	arr.reserve(n); // reserve will just allocate the memory, resize gives the ints default values (0)

	std::unordered_set<int> remainingValues;
	remainingValues.reserve(n);
	for (int i = 0; i < n; i++)
		remainingValues.insert(i);


	for (int col = 0; col < n; col++)
	{
		int rowForQueenAtColumnI = generateRowForQueenAtColumn(col, remainingValues);
		arr.emplace_back(rowForQueenAtColumnI, col); // push_back inserts an already created element - if we pass an object it will use copy constructor - emplace back creates in the vector function
	}

	// The whole board of queens is set, time to calculate conflicts
	for (int col = 0; col < n; col++)
	{
		calculateInitialConflictsForQueen(col); // will calculate the right, up right diagonal and down right diagonal conflicts for each queen (this will also take into account the left conflicts)
	}

	// fill the initial conflictsArray
	for (int col = 0; col < n; col++)
	{
		int conflictsCount = arr[col].getConflictsCount();
		if (conflictsCount != 0)
		{
			queensByConflicts[conflictsCount - 1].insert(&arr[col]);
		}
	}
}

int Board::generateRowForQueenAtColumn(int columnIndex, std::unordered_set<int>& remainingValues)
{
	// Picking an index is linear time for each column
	// n * n-1 * n-2 in worst case so for n numbers we have to do n^2 cycles

	int size = remainingValues.size();
	int pickedIndex = rand() % size; // randomly selects which from the remaining rows should be chosen for the current index - note that  X % 1 == 0 always
	auto iter = remainingValues.begin();
	while (pickedIndex > 0) 
	{
		iter++; // will move the iterator forward to the desired location
		pickedIndex--;
	}
	
	int row = *iter;
	remainingValues.erase(row);
	return row;
}

bool Board::isBoardSolved()
{
	// it is a constant check with total of 6 operations
	for (int priority = 0; priority < MAXIMUM_CONFLICTS_COUNT; priority++)
	{
		if (queensByConflicts[priority].size() != 0)
			return false;
	}
	return true;
}


void Board::calculateInitialConflictsForQueen(int columnIndex)
{
	int size = arr.size();

	// arr[currQueenIndex] gives us the row of the queen of the column == index, counted for index 0 to N-1
	int tilesToTheRightBorderInclusive = size - columnIndex - 1; // is the below <= ? or just <

	for (int secondQueenColumnOffsetToFirst = 1; secondQueenColumnOffsetToFirst <= tilesToTheRightBorderInclusive; secondQueenColumnOffsetToFirst++)
	{
		if (arr[columnIndex].getRow() == arr[columnIndex + secondQueenColumnOffsetToFirst].getRow()) // arr[currQueenIndex + secondQueenOffsetToFirst] = the element of secondQueenOffsetToFirst is equal (same row) to the one we have
		{
			arr[columnIndex].appendANewAttackingQueenForCurrent(&arr[columnIndex + secondQueenColumnOffsetToFirst]);
			break;
		}
	}

	int tilesToUpperBorderInclusive = arr[columnIndex].getRow();
	int upMovements = std::min(tilesToTheRightBorderInclusive, tilesToUpperBorderInclusive);

	for (int secondQueenColumnOffsetToFirst = 1; secondQueenColumnOffsetToFirst <= upMovements; secondQueenColumnOffsetToFirst++)
	{
		// offset is used also to calculate the diagonal as it is supposed to even out the difference, by taking into account the needed difference for the two rows, to be an acceptable column
		// arr[0] (for example 2) is on same diagonal as arr[2] if arr[2] + 2 (difference between columns) == arr[0] - we add to the right hand side as it is higher (meaning lesser num for row)

		if (arr[columnIndex].getRow() == arr[columnIndex + secondQueenColumnOffsetToFirst].getRow() + secondQueenColumnOffsetToFirst) //  = the element of secondQueenOffsetToFirst - offset is equal to the one we have (same upper diagonal)
		{
			arr[columnIndex].appendANewAttackingQueenForCurrent(&arr[columnIndex + secondQueenColumnOffsetToFirst]);
			break;
		}
	}

	int tilesToLowerBorderInclusive = size - arr[columnIndex].getRow() - 1; // since size is from 1 to N, and index is from 0 to N-1, we offset it
	int downMovements = std::min(tilesToTheRightBorderInclusive, tilesToLowerBorderInclusive);

	for (int secondQueenColumnOffsetToFirst = 1; secondQueenColumnOffsetToFirst <= downMovements; secondQueenColumnOffsetToFirst++)
	{
		if (arr[columnIndex].getRow() == arr[columnIndex + secondQueenColumnOffsetToFirst].getRow() - secondQueenColumnOffsetToFirst)
		{
			arr[columnIndex].appendANewAttackingQueenForCurrent(&arr[columnIndex + secondQueenColumnOffsetToFirst]);
			break;
		}
	}
}

void Board::solveBoard()
{
	int movesRemaining = arr.size() * MAXIMUM_MOVES_PER_QUEENS_MULTIPLIER;

	while (!isBoardSolved())
	{
		Queen* conflictingQueen = chooseNextQueen(); // maybe save a ptr with the last drawn queen so that they have to be different??
		std::vector<const Queen*> collidingQueensWhenBestMoveIsPerformed;
		int moveTo = conflictingQueen->getNextBestRow(arr, collidingQueensWhenBestMoveIsPerformed);
		if (moveTo != -1)
		{
			conflictingQueen->moveQueen(moveTo, arr, queensByConflicts);
		}

		movesRemaining--;
		if (movesRemaining == 0)
		{
			// Restarting the game is crucial since a good start is faster than repairing a bad start, so its cheaper to start over
			movesRemaining = arr.size() * MAXIMUM_MOVES_PER_QUEENS_MULTIPLIER;
			resetBoard();
		}
	}
}

int Board::getFirstNonEmptyPriority()
{
	for (int i = MAXIMUM_CONFLICTS_COUNT - 1; i >= 0; i--)
	{
		if (queensByConflicts[i].size() != 0)
			return i;
	}
	return -1;
}


Queen* drawQueenFromUnorderedSetWithoutRemovingHer(const std::unordered_set<Queen*>& collection)
{
	int size = collection.size();
	int pickedIndex = rand() % size; // randomly selects an index inside the collection
	auto iter = collection.begin();
	while (pickedIndex > 0)
	{
		iter++; // will move the iterator forward to the desired location
		pickedIndex--;
	}

	return *iter;
}

Queen* Board::chooseNextQueen()
{
	int conflictsIndex = getFirstNonEmptyPriority();
	std::unordered_set<Queen*>& queensToChooseFrom = queensByConflicts[conflictsIndex];
	return drawQueenFromUnorderedSetWithoutRemovingHer(queensToChooseFrom);
}

std::string Board::printBoard(bool forAutomationTests)
{
	int size = arr.size();
	if (forAutomationTests)
	{
		// only the array elements, joined with commas
		std::string result = "[";

		for (int i = 0; i < size; i++)
		{
			result += std::to_string(arr[i].getRow());
			if (i != size - 1)
				result += ", ";
		}
		result += "]";
		return result;
	}
	else
	{
		// pretty board ->  _ and * each on new line
		std::string result = "";
		char* DEFAULT_ROW = new char[size + 1];
		for (int i = 0; i < size; i++) {
			DEFAULT_ROW[i] = EMPTY;
		}
		DEFAULT_ROW[size] = '\0'; // c++ acts weird if terminating null is omitted

		for (int i = 0; i < size; i++)
		{
			std::string row(DEFAULT_ROW);
			row[i] = QUEEN;
			if (i == size - 1)
				result += row;
			else
				result += row + '\n';
		}
		
		delete[] DEFAULT_ROW;
		return result;
	}
}

void Board::resetBoard()
{
	int boardSize = arr.size();
	arr.clear();
	for (int i = 0; i < MAXIMUM_CONFLICTS_COUNT; i++)
		queensByConflicts[i].clear();

	arr.reserve(boardSize); // reserve will just allocate the memory, resize gives the ints default values (0)

	std::unordered_set<int> remainingValues;
	remainingValues.reserve(boardSize);
	for (int i = 0; i < boardSize; i++)
		remainingValues.insert(i);


	for (int col = 0; col < boardSize; col++)
	{
		int rowForQueenAtColumnI = generateRowForQueenAtColumn(col, remainingValues);
		arr.emplace_back(rowForQueenAtColumnI, col); // push_back inserts an already created element - if we pass an object it will use copy constructor - emplace back creates in the vector function
	}

	// The whole board of queens is set, time to calculate conflicts
	for (int col = 0; col < boardSize; col++)
	{
		calculateInitialConflictsForQueen(col); // will calculate the right, up right diagonal and down right diagonal conflicts for each queen (this will also take into account the left conflicts)
	}

	// fill the initial conflictsArray
	for (int col = 0; col < boardSize; col++)
	{
		int conflictsCount = arr[col].getConflictsCount();
		if (conflictsCount != 0)
		{
			queensByConflicts[conflictsCount - 1].insert(&arr[col]);
		}
	}
}