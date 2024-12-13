//#include <vector>
#pragma once
#include <unordered_set>

class Queen
{
public:
	Queen(int row, int col)
	{
		this->row = row;
		column = col;
		// NB - dont set their attack arrays during placing as a middle queen could be placed later that will disable the conflicts
	}

	int getRow() const;
	
	// Accepts a queen, which will set up a bi-directional link between attackedBy and current
	void appendANewAttackingQueenForCurrent(Queen* const attackedBy, bool isFirst = true);
	// Accepts a queen, which will remove the bi-directional link between attackedBy and current
	void removeAnAttackingQueenFromCurrent(Queen* const attackedBy, bool isFirst = true);

	int getConflictsCount() const;
	void moveQueen(int newRow, const std::vector<Queen>& board, std::unordered_set<Queen*> queensByConflicts[]);

	// find the next move - traverse the whole col of the move queen
	int getNextBestRow(const std::vector<Queen>& board, std::vector<const Queen*>& possibleBestMoveCollidingQueens);
	
private:
	int row;
	int column;
	std::unordered_set<Queen*> attackedByQueens; // maybe a vector for collection

	// will tell if a conflict appears when given a possible newRow
	bool isTopLeftDiagonalConflictPresent(int newRow, const std::vector<Queen>& board, std::vector<const Queen*>& newConflictsArray) const;
	bool isLeftConflictPresent(int newRow, const std::vector<Queen>& board, std::vector<const Queen*>& newConflictsArray) const;
	bool isBottomLeftDiagonalConflictPresent(int newRow, const std::vector<Queen>& aboardrr, int size, std::vector<const Queen*>& newConflictsArray) const;

	bool isTopRightDiagonalConflictPresent(int newRow, const std::vector<Queen>& board, int size, std::vector<const Queen*>& newConflictsArray) const;
	bool isRightConflictPresent(int newRow, const std::vector<Queen>& board, int size, std::vector<const Queen*>& newConflictsArray) const;
	bool isBottomRightDiagonalConflictPresent(int newRow, const std::vector<Queen>& board, int size, std::vector<const Queen*>& newConflictsArray) const;

	void appendAttackingQueenForCurrentAtOneSide(const Queen* attackedBy);
	void updateAttackedBy(const std::vector<Queen>& board); // Clears the whole list and refills it one-directionally
	void extractConflictsAtNewRow(int newRow, const std::vector<Queen>& board, std::vector<const Queen*>& newConflictsArray);
};