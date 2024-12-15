#pragma once
#include <vector>
#include "point.h"
#include <unordered_set>

class Path
{
public:
	static std::vector<Point*> places;
	Path(const std::vector<int>& path);

	size_t eval() const;
	int length() const;
	bool isReverse(const Path& other) const;
	int compareToPath(const Path& other) const;
	bool operator<(const Path& rhs) const noexcept;

	std::string toString() const;

	// Saves the first genes (between 0 and crossPoint-1) from this and copies the genes of other
	void performOnePointCrossover(const Path& other, int crossPoint, std::vector<Path>& children) const;
	void performTwoPointCrossover(const Path& other, int savedGenesStartPoint, int secondMoveableGenesStartPoint, std::vector<Path>& children) const;

	void mutate(int firstPointForSwap, int secondPointForSwap);
private:
	std::vector<int> townIndexes;
};