#include "../headers/path.h"

std::vector<Point*> Path::places; // If not defined will break - cpp static in class means it will use a static member, but doesn't allocate memory

Path::Path(const std::vector<int>& path)
{
	townIndexes = path;
	townIndexes.shrink_to_fit();
}

double Path::eval() const
{
	// Will traverse the whole path by going over the indexes and referring to the towns array, which has the coordinates
	int size = townIndexes.size();
	double cost = 0;
	for (int i = 0; i < size - 1; i++) {
		int firstTownIndex = townIndexes[i];
		int secondTownIndex = townIndexes[i + 1];
		cost += places[firstTownIndex]->getDistanceToOther(*places[secondTownIndex]);
	}
	return cost;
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

void Path::copyAndFillRemainderFromOtherPath(const Path& other, int crossPoint, std::vector<Path>& children) const
{
	Path child(*this);
	// hash_set of contained for the firstChild
	int pathLen = child.length();
	std::unordered_set<int> containedGenesInChild(pathLen);

	int putIndex = 0;
	while (putIndex <= crossPoint)
	{
		containedGenesInChild.insert(child.townIndexes[putIndex]);
		putIndex++;
	}

	int getIndex = crossPoint + 1;
	while (putIndex != pathLen)
	{
		if (getIndex == pathLen)
			getIndex = 0;
		if (containedGenesInChild.find(other.townIndexes[getIndex]) != containedGenesInChild.end()) // the number of the secondGene is not present in the first
		{
			child.townIndexes[putIndex++] = other.townIndexes[getIndex];
			containedGenesInChild.insert(other.townIndexes[getIndex]);
		}
		getIndex++;
	}
	children.push_back(child);
}

void Path::performOnePointCrossover(const Path& other, int crossPoint, std::vector<Path>& children) const
{
	copyAndFillRemainderFromOtherPath(other, crossPoint, children);
	Path otherInvokableCopy(other); // otherwise bad encapsulation
	otherInvokableCopy.copyAndFillRemainderFromOtherPath(*this, crossPoint, children);
}