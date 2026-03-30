#pragma once

#ifndef MOVE_H
#define MOVE_H

#include "board.h"

#include <utility>
#include <vector>

class Board; // TODO - think about if Move can forget about Board and board to just delegate work onto it

class Move
{
public:
	Move(bool searchForGreaterMin);

	// takes a move and compares it with the current best - first by pessimistic (perfect opponent) value, then by optimistic (most naive opponent) - if new is better, updates old
	void considerMove(short value, short row, short col, const Board& boardAfterMove);
	// updates the game value when a game terminates / finishes
	inline void terminateMoveSet(short value) noexcept;

	// Randomly choose the next move from all best possible ones (lowest guaranteed loss and potentially maximum possible win)
	std::pair <short, short> pickBest() noexcept;
	inline short getValue() const noexcept;

private:
	short value;
	// Tie breaker between moves with the same maximin value. Bot will prioritize ones, which allow the biggest payoff if human makes a mistake on next turn
	short futureBotWinPotential;
	bool searchForGreaterMin;
	std::vector<std::pair<short, short>> bestMoves;

	static constexpr unsigned short TURN_AFTER_WHICH_OPTIMISTIC_MINIMAX_IS_REASONABLE = 2;

	void updateCurrentBestMove(short value, short row, short col, const Board& boardAfterMove);
	void considerMoveByFutureWinningsAfterValueTie(short row, short col, const Board& boardAfterMove);
};


inline void Move::terminateMoveSet(short value) noexcept
{
	this->value = value;
}

inline short Move::getValue() const noexcept
{
	return value;
}

#endif