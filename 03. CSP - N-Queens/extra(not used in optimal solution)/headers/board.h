#include <vector>
#include <string>
#include <unordered_set>
#include "queen.h"

class Board
{
public:
	Board(int n);
	void solveBoard();
	std::string printBoard(bool forAutomationTests = false);
	
	static bool isBoardSolvable(int n);
	static const char QUEEN = '*';
	static const char EMPTY = '_';
private:
	static const int MAXIMUM_CONFLICTS_COUNT = 6;
	static const int MAXIMUM_MOVES_PER_QUEENS_MULTIPLIER = 3;

	std::vector<Queen> arr;
	std::unordered_set<Queen*> queensByConflicts[MAXIMUM_CONFLICTS_COUNT]; // array of 6 degrees of conflicts - if a value is not present in either it means that it is a non-conflicting one

	// idea is that arr represents our board, while quuensByConflicts will hold references(pointers) to each conflicting queen - as it is an array of hashsets, the higher the index, the higher the conflicts
	// we will greedily get the firstNon-empty hashset and pick a random queen from it to change its positions

	int generateRowForQueenAtColumn(int columnIndex, std::unordered_set<int>& remainingValues);
	bool isBoardSolved();

	int getFirstNonEmptyPriority();
	void calculateInitialConflictsForQueen(int columnIndex);
	Queen* chooseNextQueen();

	void resetBoard();
};