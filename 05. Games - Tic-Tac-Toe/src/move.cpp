#include "../headers/move.h"
#include <iostream>

Move::Move(bool searchForGreaterMin)
{
	this->searchForGreaterMin = searchForGreaterMin;
	value = searchForGreaterMin ? SHRT_MIN : SHRT_MAX;
	futureBotWinPotential = SHRT_MAX;
}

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

void Move::terminateMoveSet(short value)
{
	this->value = value;
}

std::pair <short, short> Move::pickBest()
{
	// Uncomment section to see the best possible moves the bot choose from

	std::cout << "Total of ";
	std::cout << bestMoves.size();
	std::cout << " moves to choose from with heuristic value ";
	std::cout << value << '\n';
	std::cout << "and potentialToWin" << futureBotWinPotential << '\n';
	for (auto& i : bestMoves)
	{
		std::cout << "Row: ";
		std::cout << i.first;
		std::cout << " col: ";
		std::cout << i.second;
		std::cout << '\n';
	}

	int index = rand() % bestMoves.size();
	return bestMoves[index];
}

short Move::getValue() const
{
	return value;
}

void Move::updateCurrentBestMove(short value, short row, short col, const Board& boardAfterMove)
{
	bestMoves.clear(); // remove all old moves we considered as we have a better one
	this->value = value;
	this->futureBotWinPotential = Bot::reverseMiniMax(boardAfterMove);
	bestMoves.emplace_back(row, col);
}

void Move::considerMoveByFutureWinningsAfterValueTie(short row, short col, const Board& boardAfterMove)
{
	short newMovePotentialForFutureBotWin = Bot::reverseMiniMax(boardAfterMove);
	if (newMovePotentialForFutureBotWin > this->futureBotWinPotential)
		return; // we have a guaranteed worse draw than the currently added ones
		

	// the current draw is better than the other ones, remove the others
	if (newMovePotentialForFutureBotWin < this->futureBotWinPotential)
	{
		bestMoves.clear();
		this->futureBotWinPotential = newMovePotentialForFutureBotWin;
	}
	bestMoves.emplace_back(row, col);
}