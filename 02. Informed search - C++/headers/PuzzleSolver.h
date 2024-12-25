#pragma once
#include <string>
#include <iostream>
#include "Board.h"
#include <queue>
#include <unordered_set>
#include <sstream>
#include <iterator>
#include "../Constants/Constants.h"

struct Pair
{
    Pair(Board* b, int configValue)
    {
        board = b;
        this->configValue = configValue;
    }

    Board* board;
    int configValue;
};

class Compare {
public:
    bool operator()(Pair a, Pair b) {
        return a.configValue > b.configValue;
    }
};



class PuzzleSolver 
{
public:
    const std::string UNSOLVABLE_BOARD = "-1";

    PuzzleSolver();
    ~PuzzleSolver();

    std::string SolveBoardWithAStar(int& neededTurns);
    std::string SolveBoardWithIDAStar(int& neededTurns);

private:
    int goalEmptyTileRow;
    int goalEmptyTileCol;
    int rowsCount;
    Board* board;

    // otherwise use move semantics!
    Board* CreateInitialBoard();

    void AddChildToUnexpandedNodes(Board* child, std::priority_queue<Pair, std::vector<Pair>, Compare>& unexpandedNodes);

    void GenerateChildren(Board& current, std::priority_queue<Pair, std::vector<Pair>, Compare>& unexpandedNodes);

    bool SolveBoardWithIDAStarPrivately(Board* board, int& nextMinThreshHold, int threshHold, std::stack<std::string>& moves);
};