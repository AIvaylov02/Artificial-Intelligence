#pragma once
#include <vector>
#include "point.h"
#include <unordered_set>

class Path
{
public:
	static std::vector<Point*> places;
	Path(const std::vector<int>& path);

	double eval() const;
	int length() const;
	bool isReverse(const Path& other) const;
	int compareToPath(const Path& other) const;
	bool operator<(const Path& rhs) const noexcept;

	std::string toString() const;

	void performOnePointCrossover(const Path& other, int crossPoint, std::vector<Path>& children) const;


private:
	std::vector<int> townIndexes;
	void copyAndFillRemainderFromOtherPath(const Path& other, int crossPoint, std::vector<Path>& children) const;
};