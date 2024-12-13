#pragma once
#include <string>
#include "point.h"

class Town : public Point
{
public:
	Town(const std::string& name, double x, double y);
	virtual std::string toString() const override;
private:
	std::string name;
};