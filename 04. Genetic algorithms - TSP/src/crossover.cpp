#include "../headers/crossover.h"

void Crossover::OnePointCrossover(const Path& first, const Path& second, std::vector<Path>& children, int crossOverTurn)
{
	//static const int INTERVAL_SKIP = 4;

	/*int crossPoint = first.length() / INTERVAL_SKIP; 
	first.performOnePointCrossover(second, crossPoint, children);
	second.performOnePointCrossover(first, crossPoint, children);*/

	// we start taking genes from other at crosspoint onwards inclusive

	static const int TAKE_HALF = 2;
	int crossPoint = (first.length() / TAKE_HALF + crossOverTurn / 2) % first.length();
	first.performOnePointCrossover(second, crossPoint, children);
	second.performOnePointCrossover(first, crossPoint, children);

	// we have succumbed to the local extremum with this strategy

	/*crossPoint = first.length() * 3 / INTERVAL_SKIP;
	first.performOnePointCrossover(second, crossPoint, children);
	second.performOnePointCrossover(first, crossPoint, children);*/
}

void Crossover::TwoPointCrossover(const Path& first, const Path& second, std::vector<Path>& children, int crossOverTurn)
{
	static const int GET_MID = 2;
	int middle = first.length() / GET_MID;
	int firstCrossPoint = middle - crossOverTurn / 2;
	int secondCrossPoint = (middle + crossOverTurn / 2) + 1; // each population cycle, two new genes will get fixed
	if (crossOverTurn % 2 == 0)
		secondCrossPoint++;
	else
		firstCrossPoint--;

	if (secondCrossPoint >= first.length())
		secondCrossPoint = first.length() - 1;
	if (firstCrossPoint < 0)
		firstCrossPoint = 0;
	if (secondCrossPoint == first.length() - 1 && firstCrossPoint == 0)
	{
		crossOverTurn = 2;
		firstCrossPoint = middle - crossOverTurn / 2;
		secondCrossPoint = (middle + crossOverTurn / 2) + 1;
	}

	first.performTwoPointCrossover(second, firstCrossPoint, secondCrossPoint, children);
	second.performTwoPointCrossover(first, firstCrossPoint, secondCrossPoint, children);
}