#pragma once
#include <vector>
#include <limits.h>
#include "board.h"

class Board;

class Move
{
public:
	Move(bool searchForGreaterMin);

	void considerMove(short value, short row, short col, const Board& boardAfterMove);
	void terminateMoveSet(short value);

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