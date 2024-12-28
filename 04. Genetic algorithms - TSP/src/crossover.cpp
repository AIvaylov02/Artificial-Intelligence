#include "../headers/crossover.h"

void Crossover::OnePointCrossover(const Path& first, const Path& second, std::vector<Path>& children, int crossOverTurn)
{
	// we start taking genes from other at crosspoint onwards inclusive

	static const int TAKE_HALF = 2;
	int crossPoint = (first.length() / TAKE_HALF + crossOverTurn / 2) % first.length();
	first.performOnePointCrossover(second, crossPoint, children);
	second.performOnePointCrossover(first, crossPoint, children);
}

void Crossover::TwoPointCrossover(const Path& first, const Path& second, std::vector<Path>& children, int crossOverTurn)
{
	static const int GET_MID = 2;
	int middle = first.length() / GET_MID;
	crossOverTurn %= first.length();
	int firstCrossPoint = middle - crossOverTurn / 2;
	int secondCrossPoint = middle + crossOverTurn / 2; // each population cycle, two new genes will get fixed (only on the second try we will unbound the first)
	if (crossOverTurn % 2 == 0)
		secondCrossPoint++;
	else
		firstCrossPoint--;

	if (secondCrossPoint >= first.length())
		secondCrossPoint = first.length() - 1;
	if (firstCrossPoint < 0)
		firstCrossPoint = 0;

	first.performTwoPointCrossover(second, firstCrossPoint, secondCrossPoint, children);
	second.performTwoPointCrossover(first, firstCrossPoint, secondCrossPoint, children);
}