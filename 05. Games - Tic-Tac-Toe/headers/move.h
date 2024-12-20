#pragma once
#include <vector>
#include <limits.h>
#include "board.h"

class Board;

class Move
{
public:
	Move(bool searchForGreaterMin);

	// takes a move and compares it with the current best - first by pessimistic (perfect oponent) value, then by optimistic (most naive opponent) - if new is better, updates old
	void considerMove(short value, short row, short col, const Board& boardAfterMove);
	// updates the game value when a game terminates / finishes
	void terminateMoveSet(short value);

	// Randomly choose the next move from all best possible ones (lowest guaranteed loss and potentially maximum possible win)
	std::pair <short, short> pickBest();
	short getValue() const;

private:
	short value;
	short futureBotWinPotential; // tie breaker between moves with the same maximin value - will prioritise ones, which by making human mistakes may capitulize
	bool searchForGreaterMin;
	std::vector<std::pair<short, short>> bestMoves;

	void updateCurrentBestMove(short value, short row, short col, const Board& boardAfterMove);
	void considerMoveByFutureWinningsAfterValueTie(short row, short col, const Board& boardAfterMove);
};