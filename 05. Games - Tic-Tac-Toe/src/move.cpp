#include "../headers/move.h"

Move::Move(bool searchForGreaterMin)
{
	this->searchForGreaterMin = searchForGreaterMin;
	value = searchForGreaterMin ? SHRT_MIN : SHRT_MAX;
}

void Move::considerMove(short value, short row, short col)
{
	if (searchForGreaterMin)
	{
		if (value < this->value)
			return;

		if (value > this->value)
		{
			bestMoves.clear(); // remove all old moves we considered as we have a better one
			this->value = value;
		}
		// better or equal move to ours till now, add it into consideration
		bestMoves.emplace_back(row, col);
	}
	else
	{ // search for minimal max
		if (value > this->value)
			return;

		if (value < this->value)
		{
			bestMoves.clear(); // remove all old moves we considered as we have a better one
			this->value = value;
		}
		// better or equal move to ours till now, add it into consideration
		bestMoves.emplace_back(row, col);
	}
}

void Move::terminateMoveSet(short value)
{
	this->value = value;
}

std::pair <short, short> Move::pickBest()
{
	int index = rand() % bestMoves.size();
	return bestMoves[index];
}

short Move::getValue() const
{
	return value;
}