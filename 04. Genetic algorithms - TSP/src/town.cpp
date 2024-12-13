#include "../headers/town.h"

Town::Town(const std::string& name, double x, double y) : Point(x, y)
{
	this->name = name;
}

std::string Town::toString() const
{
	return name;
}