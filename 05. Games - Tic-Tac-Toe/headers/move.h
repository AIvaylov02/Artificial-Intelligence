#pragma once
#include <vector>
#include <limits.h>

class Move
{
public:
	Move(bool searchForGreaterMin);

	void considerMove(short value, short row, short col);
	void terminateMoveSet(short value);

	std::pair <short, short> pickBest();
	short getValue() const;

private:
	short value;
	bool searchForGreaterMin;
	std::vector<std::pair<short, short>> bestMoves;
};