#pragma once
#include <string>

class Point
{
public:
	Point(double x, double y);
	virtual ~Point() = default;
	static double generateRandomCoordinate();

	double getX() const;
	double getY() const;

	double getDistanceToOther(const Point& other) const;
	virtual std::string toString() const;

private:
	double x, y;
};