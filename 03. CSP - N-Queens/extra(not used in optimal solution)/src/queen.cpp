#include "../headers/queen.h"
#include <unordered_map>

int Queen::getRow() const
{
	return row;
}

void Queen::appendANewAttackingQueenForCurrent(Queen* const attackedBy, bool isFirst)
{
	attackedByQueens.insert(attackedBy);
	if (isFirst)
	{
		attackedBy->appendANewAttackingQueenForCurrent(this, false);
	}
}

void Queen::removeAnAttackingQueenFromCurrent(Queen* const attackedBy, bool isFirst)
{
	attackedByQueens.erase(attackedBy);
	if (isFirst)
	{
		attackedBy->removeAnAttackingQueenFromCurrent(this, false);
	}
}

int Queen::getConflictsCount() const
{
	return attackedByQueens.size();
}


bool Queen::isTopLeftDiagonalConflictPresent(int newRow, const std::vector<Queen>& board, std::vector<const Queen*>& newConflictsArray) const
{
	int upMovements = std::min(column, newRow);

	for (int secondQueenColumnOffsetToFirst = 1; secondQueenColumnOffsetToFirst <= upMovements; secondQueenColumnOffsetToFirst++)
	{
		if (newRow == board[column - secondQueenColumnOffsetToFirst].getRow() + secondQueenColumnOffsetToFirst)
		{
			newConflictsArray.push_back(&board[column - secondQueenColumnOffsetToFirst]);
			return true;
		}
			
	}
	return false;
}

bool Queen::isLeftConflictPresent(int newRow, const std::vector<Queen>& board, std::vector<const Queen*>& newConflictsArray) const
{
	for (int i = column - 1; i >= 0; i--)
	{
		if (board[i].getRow() == newRow)
		{
			newConflictsArray.push_back(&board[i]);
			return true;
		}
	}
	return false;
}

bool Queen::isBottomLeftDiagonalConflictPresent(int newRow, const std::vector<Queen>& board, int size, std::vector<const Queen*>& newConflictsArray) const
{
	int tilesToLowerBorderInclusive = size - newRow - 1;
	int downMovements = std::min(column, tilesToLowerBorderInclusive);

	for (int secondQueenColumnOffsetToFirst = 1; secondQueenColumnOffsetToFirst <= downMovements; secondQueenColumnOffsetToFirst++)
	{
		if (newRow == board[column - secondQueenColumnOffsetToFirst].getRow() - secondQueenColumnOffsetToFirst)
		{
			newConflictsArray.push_back(&board[column - secondQueenColumnOffsetToFirst]);
			return true;
		}
	}
	return false;
}


bool Queen::isTopRightDiagonalConflictPresent(int newRow, const std::vector<Queen>& board, int size, std::vector<const Queen*>& newConflictsArray) const
{
	int tilesToTheRightBorderInclusive = size - column - 1;
	int upMovements = std::min(tilesToTheRightBorderInclusive, newRow);

	for (int secondQueenColumnOffsetToFirst = 1; secondQueenColumnOffsetToFirst <= upMovements; secondQueenColumnOffsetToFirst++)
	{
		if (newRow == board[column + secondQueenColumnOffsetToFirst].getRow() + secondQueenColumnOffsetToFirst) // very similar to the setup initial function
		{
			newConflictsArray.push_back(&board[column + secondQueenColumnOffsetToFirst]);
			return true;
		}
	}
	return false;
}

bool Queen::isRightConflictPresent(int newRow, const std::vector<Queen>& board, int size, std::vector<const Queen*>& newConflictsArray) const
{
	for (int i = column + 1; i < size; i++)
	{
		if (board[i].getRow() == newRow)
		{
			newConflictsArray.push_back(&board[i]);
			return true;
		}
	}
	return false;
}

bool Queen::isBottomRightDiagonalConflictPresent(int newRow, const std::vector<Queen>& board, int size, std::vector<const Queen*>& newConflictsArray) const
{
	int tilesToTheRightBorderInclusive = size - column - 1;
	int tilesToLowerBorderInclusive = size - newRow - 1;
	int downMovements = std::min(tilesToTheRightBorderInclusive, tilesToLowerBorderInclusive);

	for (int secondQueenColumnOffsetToFirst = 1; secondQueenColumnOffsetToFirst <= downMovements; secondQueenColumnOffsetToFirst++)
	{
		if (newRow == board[column + secondQueenColumnOffsetToFirst].getRow() - secondQueenColumnOffsetToFirst)
		{
			newConflictsArray.push_back(&board[column + secondQueenColumnOffsetToFirst]);
			return true;
		}
	}
	return false;
}

void Queen::extractConflictsAtNewRow(int newRow, const std::vector<Queen>& board, std::vector<const Queen*>& newConflictsArray)
{
	isTopLeftDiagonalConflictPresent(newRow, board, newConflictsArray);
	isLeftConflictPresent(newRow, board, newConflictsArray);

	int size = board.size(); // each method can get the size, but it will be faster if we just pass it
	isBottomLeftDiagonalConflictPresent(newRow, board, size, newConflictsArray);
	isTopRightDiagonalConflictPresent(newRow, board, size, newConflictsArray);
	isRightConflictPresent(newRow, board, size, newConflictsArray);
	isBottomRightDiagonalConflictPresent(newRow, board, size, newConflictsArray);
}

int Queen::getNextBestRow(const std::vector<Queen>& board, std::vector<const Queen*>& possibleBestMoveCollidingQueens)
{
	int minConflicts = getConflictsCount();
	int rowsCount = board.size();

	std::unordered_map<int, std::vector<const Queen*>> possibleBestMoves; // map of <int newRow, vector<CollidingNewQueens>>

	// try out all the other positions of the queen in order to get a collection of only the best remaining rows
	for (int newRow = 0; newRow < rowsCount; newRow++)
	{
		if (newRow != row)
		{
			std::vector<const Queen*> collidingQueens;
			extractConflictsAtNewRow(newRow, board, collidingQueens);
			int conflictsWithSwitchedPosition = collidingQueens.size();
			if (conflictsWithSwitchedPosition < minConflicts)
			{
				minConflicts = conflictsWithSwitchedPosition;
				possibleBestMoves.clear();
				possibleBestMoves[newRow] = collidingQueens;
			}
			else if (conflictsWithSwitchedPosition == minConflicts)
			{
				possibleBestMoves[newRow] = collidingQueens;
			}
		}
	}

	// out of all the best positions pick 1 new move
	if (possibleBestMoves.empty())
		return -1; // a move here will only worsen the board
	else
	{
		int randomBestMoveIndex = rand() % possibleBestMoves.size();
		// I get an index for a hash table

		auto iter = possibleBestMoves.begin();
		while (randomBestMoveIndex > 0)
		{
			iter++; // will move the iterator forward to the desired location, so we get the random element
			randomBestMoveIndex--;
		}

		auto keyValuePair = *iter;
		possibleBestMoveCollidingQueens = keyValuePair.second;
		return keyValuePair.first;
	}
}

void Queen::moveQueen(int newRow, const std::vector<Queen>& board, std::unordered_set<Queen*> queensByConflicts[])
{
	int oldConflictsCount = getConflictsCount();
	row = newRow;
	// current priority queue check
	
	// take the current reffered
	std::unordered_set<Queen*> previousEncounters = attackedByQueens;
	updateAttackedBy(board); // will update my list of attacakbles
	std::unordered_set<Queen*> nextEncounters = attackedByQueens;

	// empty the queensByConflicts before updating so we have fast search to update them
	for (Queen* prevRefferedQueen : previousEncounters)
	{
		int prevConflicts = prevRefferedQueen->getConflictsCount();
		queensByConflicts[prevConflicts - 1].erase(prevRefferedQueen); // no need to check if queen was present in queensByConflicts as it was reffered by the currently moved queen


		prevRefferedQueen->updateAttackedBy(board);
		int newConflictsCount = prevRefferedQueen->getConflictsCount();
		if (newConflictsCount != 0) // add it back with the updated value 
		{
			queensByConflicts[newConflictsCount - 1].insert(prevRefferedQueen);
		}
	}

	for (Queen* nextRefferedQueen : nextEncounters)
	{
		int prevConflicts = nextRefferedQueen->getConflictsCount();
		if (prevConflicts != 0) // remove it from the queensByConflicts
		{
			queensByConflicts[prevConflicts - 1].erase(nextRefferedQueen);
		}

		nextRefferedQueen->updateAttackedBy(board);
		int newConflictsCount = nextRefferedQueen->getConflictsCount();
		if (newConflictsCount != 0) // add it back with the updated value 
		{
			queensByConflicts[newConflictsCount - 1].insert(nextRefferedQueen);
		}
	}

	// if (oldConflictsCount == 0) is impossible, since the game should be over by that time
	queensByConflicts[oldConflictsCount - 1].erase(this);
	int newConflictsCount = getConflictsCount();
	if (newConflictsCount != 0)
	{
		queensByConflicts[newConflictsCount - 1].insert(this);
	}
}

void Queen::updateAttackedBy(const std::vector<Queen>& board)
{
	// clear the whole list
	attackedByQueens.clear();
	std::vector<const Queen*> newConflictsArray;
	extractConflictsAtNewRow(row, board, newConflictsArray);
	// NB - we don't want to use the bidirectional createLink as it will include nodes, which haven't changed
	// it is our responsibility to call for every node required

	for (int i = 0; i < newConflictsArray.size(); i++)
	{
		appendAttackingQueenForCurrentAtOneSide(newConflictsArray[i]);
	}
}

void Queen::appendAttackingQueenForCurrentAtOneSide(const Queen* attackedBy)
{
	Queen* unboundQueen = const_cast<Queen*>(attackedBy); // otherwise too much refactoring, which might even be bad, because the constantness is lost only in the above function
	attackedByQueens.insert(unboundQueen);
}