#include "../headers/point.h"
Point::Point(double x, double y)
{
	this->x = x;
	this->y = y;
}

double Point::getX() const
{
	return x;
}

double Point::getY() const
{
	return y;
}

std::string Point::toString() const
{
	
	return "(" + std::to_string(x) + ", " + std::to_string(y) + ")";
}

double Point::getDistanceToOther(const Point& other) const
{
	// Pythagorean between 2 points
	double xDiff = x - other.x;
	double yDiff = y - other.y; // no abs neeeded since we take pow(2)
	return sqrt(xDiff * xDiff + yDiff * yDiff);
}

double Point::generateRandomCoordinate()
{
	double firstNumber = rand();
	double secondNumber = rand();
	if (secondNumber == 0)
		secondNumber += 0.5;

	return firstNumber + firstNumber / secondNumber;
}