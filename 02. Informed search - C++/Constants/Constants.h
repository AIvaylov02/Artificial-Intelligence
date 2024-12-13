#pragma once
#include <string>
static const int EMPTY_TILE_SYMBOL = 0;
static const int NOT_CALCULATED_YET = -1;
static const std::string MOVE_LEFT = "left";
static const std::string MOVE_RIGHT = "right";
static const std::string MOVE_UP = "up";
static const std::string MOVE_DOWN = "down";

enum Direction 
{
	none,
	left = 2,
	right,
	up = 5, // if the abs difference is == 1, then we have an inverse operation
	down
};