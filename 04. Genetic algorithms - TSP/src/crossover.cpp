#include "../headers/crossover.h"

void Crossover::OnePointCrossover(const Path& first, const Path& second, std::vector<Path>& children)
{
	// three crosspoints - 1/4, half, 3/4
	static const int INTERVAL_SKIP = 4;
	int crossPoint = first.length() / INTERVAL_SKIP;
	first.performOnePointCrossover(second, crossPoint, children);

	crossPoint = first.length() * 2 / INTERVAL_SKIP;
	first.performOnePointCrossover(second, crossPoint, children);

	crossPoint = first.length() * 3 / INTERVAL_SKIP;
	first.performOnePointCrossover(second, crossPoint, children);
}