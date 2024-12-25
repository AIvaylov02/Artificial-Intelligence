#include "../headers/path.h"
#include <iostream>

std::vector<Point*> Path::places; // If not defined will break - cpp static in class means it will use a static member, but doesn't allocate memory

Path::Path(const std::vector<int>& path)
{
	townIndexes = path;
	townIndexes.shrink_to_fit();
}

size_t Path::eval() const
{
	// Will traverse the whole path by going over the indexes and referring to the towns array, which has the coordinates
	int size = townIndexes.size();
	double cost = 0;
	for (int i = 0; i < size - 1; i++) {
		int firstTownIndex = townIndexes[i];
		int secondTownIndex = townIndexes[i + 1];
		cost += places[firstTownIndex]->getDistanceToOther(*places[secondTownIndex]);
	}
	return (size_t)cost;
}

int Path::length() const
{
	return townIndexes.size();
}

bool Path::isReverse(const Path& other) const
{
	int size = townIndexes.size();
	int otherSize = other.townIndexes.size();

	for (int i = 0; i < size; i++) {
		if (townIndexes[i] != other.townIndexes[otherSize - i - 1])
			return false;
	}
	return true;
}

int Path::compareToPath(const Path& other) const
{
	// Will compare them by the order of the cities (they are of equal length AND cost - this is a last resort tie braker)
	int size = length();
	for (int i = 0; i < size; i++)
	{
		if (townIndexes[i] > other.townIndexes[i])
			return 1;
		else if (townIndexes[i] < other.townIndexes[i])
			return -1;
	}
	return 0;
}

bool Path::operator<(const Path& other) const noexcept
{
	return compareToPath(other) == -1;
}

std::string Path::toIndexes() const
{
	std::string result = "";
	int size = townIndexes.size();
	for (int i = 0; i < size - 1; i++)
	{
		
		result += std::to_string(townIndexes[i]) + " -> ";
	}
	result += std::to_string(townIndexes[size - 1]) + "\n";
	return result;
}

std::string Path::toString() const
{
	std::string result = "";
	int size = townIndexes.size();
	for (int i = 0; i < size - 1; i++)
	{
		result += places[townIndexes[i]]->toString() + " -> ";
	}
	result += places[townIndexes[size - 1]]->toString() + "\n";
	return result;
}

void Path::performOnePointCrossover(const Path& other, int crossPoint, std::vector<Path>& children) const
{
	// onePoint crossover is a two-point with fixed first point - the start of the genes array
	performTwoPointCrossover(other, 0, crossPoint, children);
}

void Path::performTwoPointCrossover(const Path& other, int savedGenesStartPoint, int secondMoveableGenesStartPoint, std::vector<Path>& children) const
{
	Path child(*this);
	// hash_set of contained for the firstChild
	int pathLen = child.length();
	std::unordered_set<int> containedGenesInChild(pathLen);

	int putIndex = savedGenesStartPoint;
	while (putIndex < secondMoveableGenesStartPoint) // crosspoint is offset with index 1 because we count from 0 and not from 1
	{
		containedGenesInChild.insert(child.townIndexes[putIndex]);
		putIndex++;
	}

	int getIndex = secondMoveableGenesStartPoint; // since we count from 0, it isn't crosspoint + 1
	while (putIndex != savedGenesStartPoint)
	{
		if (getIndex == pathLen)
			getIndex = 0;
		if (containedGenesInChild.find(other.townIndexes[getIndex]) == containedGenesInChild.end()) // the number of the secondGene is not present in the first
		{
			child.townIndexes[putIndex] = other.townIndexes[getIndex];
			containedGenesInChild.insert(other.townIndexes[getIndex]);
			putIndex = (putIndex + 1) % pathLen; // will increment putIndex and return it back to the start if it goes to the end
		}
		getIndex++;
	}
	children.push_back(child);
}

void Path::mutateBySwitchingSingleTown(int firstPointForSwap, int secondPointForSwap)
{
	std::swap(townIndexes[firstPointForSwap], townIndexes[secondPointForSwap]);
}

void Path::mutateByPermutatingInnerSpace(int intervalStartPoint, int pointAfterIntervalEnd)
{
	if (pointAfterIntervalEnd < intervalStartPoint)
		std::swap(pointAfterIntervalEnd, intervalStartPoint);

	int intervalLen = pointAfterIntervalEnd - intervalStartPoint;
	std::vector<int> indexesToPermutate(intervalLen);
	for (int i = 0; intervalStartPoint + i < pointAfterIntervalEnd; i++)
		indexesToPermutate[i] = townIndexes[intervalStartPoint + i];
	int putIndex = intervalStartPoint;
	for (int i = 0; i < intervalLen; i += 2) // scramble them by evens and odd indexes
	{
		townIndexes[putIndex++] = indexesToPermutate[i];
	}
	for (int i = 1; i < intervalLen; i += 2) // scramble them by evens and odd indexes
	{
		townIndexes[putIndex++] = indexesToPermutate[i];
	}

}
void Path::mutateByReversingOtherParts(int firstPointOfIntervalForKeeping, int afterSecondPointOfIntervalForKeeping)
{
	mutateByReversingCenter(0, firstPointOfIntervalForKeeping);
	mutateByReversingCenter(afterSecondPointOfIntervalForKeeping, townIndexes.size());
}

void Path::mutateByReversingCenter(int firstPointOfIntervalForMovement, int afterSecondPointOfIntervalForMovement)
{
	int diff = afterSecondPointOfIntervalForMovement - firstPointOfIntervalForMovement;
	for (int i = 0; i < diff / 2; i++)
	{
		std::swap(townIndexes[i + firstPointOfIntervalForMovement], townIndexes[afterSecondPointOfIntervalForMovement - 1 - i]);
	}
}
void Path::mutateBySwappingOtherParts(int firstPointOfIntervalForKeeping, int afterSecondPointOfIntervalForKeeping)
{

}