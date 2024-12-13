#pragma once
#include <string>
#include <stack>
#include "HelperFuncs.h"

class Board 
{
	public:
        Board(int** plainBoard, int emptyTileRow, int emptyTileCol, int boardRows); // constructor for the first board, no other board should use it - it sets the static rows! - should it be a singleton?
        //Board(int** plainBoard, int emptyTileRow, int emptyTileCol, int distanceToConfig, std::string moveFromPreviousBoard, Board* parent, int newHeuristic);
        Board(int** plainBoard, int emptyTileRow, int emptyTileCol, int distanceToConfig, int moveFromPreviousBoard, Board* parent, int newHeuristic);
        ~Board();

        int CalculateHeuristicValue(int emptyTileGoalRow, int emptyTileGoalCol);
        Board(Board& other) = delete;
        Board& operator=(const Board& other) = delete;
        
        Board* MoveEmptyTileLeft(int emptyTileGoalRow, int emptyTileGoalCol);
        Board* MoveEmptyTileRight(int emptyTileGoalRow, int emptyTileGoalCol);
        Board* MoveEmptyTileDown(int emptyTileGoalRow, int emptyTileGoalCol);
        Board* MoveEmptyTileUp(int emptyTileGoalRow, int emptyTileGoalCol);
        
        void ExtractPathToCurrentBoard(std::stack<std::string>& moves) const;
        
        bool IsBoardSolvable() const;
        bool IsGoalAchieved(int emptyTileGoalRow, int emptyTileGoalCol);

        int GetDistanceToConfig() const;
        int CalculateConfigValue(int emptyTileGoalRow, int emptyTileGoalCol);

        Board* getParent();
        bool IsBoardTheSameAsParentOfParent() const;

    private:
        int** plainBoard;
        int emptyTileRow;
        int emptyTileCol;
        int heuristicValue;
        int distanceToConfig;

        int prevMove;
        Board* parentBoard;
        static int rows;

        int CalculatePointHeuristic(int num, int numCurrentRow, int numCurrentCol, int emptyTileGoalRow, int emptyTileGoalCol);
        int** CopyBoard() const;
        int CountInversions() const;
        bool TwoBoardsAreEqual(Board other) const;
        bool AreMovesInverse(int other) const;

        static std::string GetLexicalMoveFromNumerical(int move);
};