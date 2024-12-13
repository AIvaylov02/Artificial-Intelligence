#pragma once
struct SimpleQueen
{
	static int compareSimpleQueensByRow(SimpleQueen a, SimpleQueen b);
	SimpleQueen(int row, int col);
	int row;
	int column;
};