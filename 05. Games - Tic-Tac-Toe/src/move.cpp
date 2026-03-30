#include "../headers/move.h"

#include <limits.h>
#include <cstdlib> // rand

#ifndef NDEBUG
#include <iostream>
#endif

/*
short value;
	// Tie breaker between moves with the same maximin value. Bot will prioritize ones, which allow the biggest payoff if human makes a mistake on next turn
	short futureBotWinPotential;
	bool searchForGreaterMin;
	std::vector<std::pair<short, short>> bestMoves;
*/

Move::Move(bool searchForGreaterMin) :
	value(searchForGreaterMin ? SHRT_MIN : SHRT_MAX),
	futureBotWinPotential(SHRT_MAX),
	searchForGreaterMin(searchForGreaterMin)
	// default vector initializer
{}

void Move::considerMove(short value, short row, short col, const Board& boardAfterMove)
{
	if (searchForGreaterMin)
	{
		if (value < this->value)
			return;

		if (value > this->value) // minimax comparison - guaranteed at least that winnings
			updateCurrentBestMove(value, row, col, boardAfterMove);
		else // The optimal game would conclude to a draw. Let's see if it may be better than other draw configs, as we allow the human to make more mistakes
			considerMoveByFutureWinningsAfterValueTie(row, col, boardAfterMove);
	}
	else
	{ // search for minimal max
		if (value > this->value)
			return;

		if (value < this->value)
			updateCurrentBestMove(value, row, col, boardAfterMove);
		else
			considerMoveByFutureWinningsAfterValueTie(row, col, boardAfterMove);
	}
}

std::pair <short, short> Move::pickBest() noexcept
{
	#ifndef NDEBUG
	// From what best possible moves can the BOT choose from
	std::cout << "Total of " << bestMoves.size() << " moves to choose from with:\n"
	<<"\theuristic value (optimal opponent) =  " << value << '\n'
	<< "\tpotentialToWin (suboptimal / trolling opponent) = " << futureBotWinPotential << "\n\n";

	for (const auto& [row, col] : bestMoves)
		std::cout << "\tRow: " << row << " col: " << col << '\n';
	#endif

	size_t index = rand() % bestMoves.size();
	return bestMoves[index];
}

void Move::updateCurrentBestMove(short value, short row, short col, const Board& boardAfterMove)
{
	// Remove all old moves we considered, as we have a better one
	bestMoves.clear();
	this->value = value;

	/* MINIMAX IS STILL EXPENSIVE ON TURNS 1,2 but the reverse doesn't give any valuable information during either of them.
	So on turn 1 we play center, on turn 2 one of the alpha beta pruned turns (they are equally viable if a second heuristic was played on them, but that would be computationally heavy!)
	Only starting from turn 3 can a potential win be seen, so evaluate with miniMax starting from turn 3 for the optimistic heuristic
	*/
	if (boardAfterMove.getTurn() > TURN_AFTER_WHICH_OPTIMISTIC_MINIMAX_IS_REASONABLE)
		this->futureBotWinPotential = Bot::reverseMiniMax(boardAfterMove);

	bestMoves.emplace_back(row, col);
}

void Move::considerMoveByFutureWinningsAfterValueTie(short row, short col, const Board& boardAfterMove)
{
	// Only starting from turn 3 can a potential win be seen, so evaluate with miniMax starting from turn 3 for the optimistic heuristic
	if (boardAfterMove.getTurn() > TURN_AFTER_WHICH_OPTIMISTIC_MINIMAX_IS_REASONABLE)
	{
		short newMovePotentialForFutureBotWin = Bot::reverseMiniMax(boardAfterMove);
		if (newMovePotentialForFutureBotWin > this->futureBotWinPotential)
			return; // Guaranteed worse play than current one

		// The current play is better than the previous ones, remove the others
		if (newMovePotentialForFutureBotWin < this->futureBotWinPotential)
		{
			bestMoves.clear();
			this->futureBotWinPotential = newMovePotentialForFutureBotWin;
		}
	}

	bestMoves.emplace_back(row, col);
}