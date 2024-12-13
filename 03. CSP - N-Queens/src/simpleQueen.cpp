#include "../headers/simpleQueen.h"

SimpleQueen::SimpleQueen(int row, int col)
{
	this->row = row;
	column = col;
}

int SimpleQueen::compareSimpleQueensByRow(SimpleQueen a, SimpleQueen b)
{
	return a.row < b.row;
}