#include "../Headers/Board.h"
#include "../Constants/Constants.h"

int Board::rows; // C++ shenanigans when defining static members, they have to be declared in the .cpp file

Board::Board(int** plainBoard, int emptyTileRow, int emptyTileCol, int boardRows)
{
    this->plainBoard = plainBoard;
    this->emptyTileRow = emptyTileRow;
    this->emptyTileCol = emptyTileCol;
    //prevMove = std::string();
    heuristicValue = NOT_CALCULATED_YET;
    distanceToConfig = 0;
    parentBoard = nullptr;
    rows = boardRows;
    prevMove = Direction::none;
}

//Board::Board(int** plainBoard, int emptyTileRow, int emptyTileCol, int distanceToConfig, std::string moveFromPreviousBoard, Board* parent, int newHeuristic)
//{
//    this->plainBoard = plainBoard;
//    this->emptyTileRow = emptyTileRow;
//    this->emptyTileCol = emptyTileCol;
//    prevMove = moveFromPreviousBoard;
//    heuristicValue = newHeuristic;
//    this->distanceToConfig = distanceToConfig;
//    parentBoard = parent;
//}

Board::Board(int** plainBoard, int emptyTileRow, int emptyTileCol, int distanceToConfig, int moveFromPreviousBoard, Board* parent, int newHeuristic)
{
    this->plainBoard = plainBoard;
    this->emptyTileRow = emptyTileRow;
    this->emptyTileCol = emptyTileCol;
    prevMove = moveFromPreviousBoard;
    heuristicValue = newHeuristic;
    this->distanceToConfig = distanceToConfig;
    parentBoard = parent;
}

Board::~Board()
{
    for (int i = 0; i < rows; i++)
    {
        delete[] plainBoard[i];
    }
    delete[] plainBoard;
}

int Board::CalculateHeuristicValue(int emptyTileGoalRow, int emptyTileGoalCol)
{
    // the heuristic value never changes, so we just have to calculate it once
    if (heuristicValue != NOT_CALCULATED_YET)
        return heuristicValue;

    // We will use Manhattan distance, that means we will measure each point how far it is to the goal state by summing the straight line distances (rows and cols)
    int sum = 0;
    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < rows; col++)
        {
            if (plainBoard[row][col] == EMPTY_TILE_SYMBOL)
                continue;

            sum += CalculatePointHeuristic(plainBoard[row][col], row, col, emptyTileGoalRow, emptyTileGoalCol);
        }
    }

    heuristicValue = sum;
    return sum;
}

Board* Board::MoveEmptyTileLeft(int emptyTileGoalRow, int emptyTileGoalCol)
{
    if (emptyTileCol == 0)
        return nullptr; // impossible board

    if (AreMovesInverse(Direction::right)) // I was left, child will be right
        return nullptr;

    // return the new Board - copy the board, change a tile
    int** newBoard = CopyBoard();
    int a = 1;
    int b = 2;
    std::swap<int>(a, b);
    SwapValues(newBoard, emptyTileRow, emptyTileCol, emptyTileRow, emptyTileCol - 1);

    int oldPointHeuristic = CalculatePointHeuristic(plainBoard[emptyTileRow][emptyTileCol - 1], emptyTileRow, emptyTileCol - 1, emptyTileGoalRow, emptyTileGoalCol);
    int newPointHeuristic = CalculatePointHeuristic(plainBoard[emptyTileRow][emptyTileCol - 1], emptyTileRow, emptyTileCol, emptyTileGoalRow, emptyTileGoalCol);
    int newBoardHeuristic = CalculateHeuristicValue(emptyTileGoalRow, emptyTileGoalCol) - oldPointHeuristic + newPointHeuristic;
    //return new Board(newBoard, emptyTileRow, emptyTileCol - 1, distanceToConfig + 1, MOVE_RIGHT, this, newBoardHeuristic); // since we move the empty tile left, the number goes the opposite!

    return new Board(newBoard, emptyTileRow, emptyTileCol - 1, distanceToConfig + 1, Direction::right, this, newBoardHeuristic); // since we move the empty tile left, the number goes the opposite!
}

Board* Board::MoveEmptyTileRight(int emptyTileGoalRow, int emptyTileGoalCol)
{
    if (emptyTileCol == rows - 1)
        return nullptr;

    if (AreMovesInverse(Direction::left))
        return nullptr;

    int** newBoard = CopyBoard();
    SwapValues(newBoard, emptyTileRow, emptyTileCol, emptyTileRow, emptyTileCol + 1);

    int oldPointHeuristic = CalculatePointHeuristic(plainBoard[emptyTileRow][emptyTileCol + 1], emptyTileRow, emptyTileCol + 1, emptyTileGoalRow, emptyTileGoalCol);
    int newPointHeuristic = CalculatePointHeuristic(plainBoard[emptyTileRow][emptyTileCol + 1], emptyTileRow, emptyTileCol, emptyTileGoalRow, emptyTileGoalCol);
    int newBoardHeuristic = CalculateHeuristicValue(emptyTileGoalRow, emptyTileGoalCol) - oldPointHeuristic + newPointHeuristic;
    //return new Board(newBoard, emptyTileRow, emptyTileCol + 1, distanceToConfig + 1, MOVE_LEFT, this, newBoardHeuristic);
    return new Board(newBoard, emptyTileRow, emptyTileCol + 1, distanceToConfig + 1, Direction::left, this, newBoardHeuristic);
}

Board* Board::MoveEmptyTileDown(int emptyTileGoalRow, int emptyTileGoalCol)
{
    if (emptyTileRow == rows - 1)
        return nullptr;

    if (AreMovesInverse(Direction::up))
        return nullptr;

    int** newBoard = CopyBoard();
    SwapValues(newBoard, emptyTileRow, emptyTileCol, emptyTileRow + 1, emptyTileCol);

    int oldPointHeuristic = CalculatePointHeuristic(plainBoard[emptyTileRow + 1][emptyTileCol], emptyTileRow + 1, emptyTileCol, emptyTileGoalRow, emptyTileGoalCol);
    int newPointHeuristic = CalculatePointHeuristic(plainBoard[emptyTileRow + 1][emptyTileCol], emptyTileRow, emptyTileCol, emptyTileGoalRow, emptyTileGoalCol);
    int newBoardHeuristic = CalculateHeuristicValue(emptyTileGoalRow, emptyTileGoalCol) - oldPointHeuristic + newPointHeuristic;
    //return new Board(newBoard, emptyTileRow + 1, emptyTileCol, distanceToConfig + 1, MOVE_UP, this, newBoardHeuristic);
    return new Board(newBoard, emptyTileRow + 1, emptyTileCol, distanceToConfig + 1, Direction::up, this, newBoardHeuristic);
}

Board* Board::MoveEmptyTileUp(int emptyTileGoalRow, int emptyTileGoalCol)
{
    if (emptyTileRow == 0)
        return nullptr;

    if (AreMovesInverse(Direction::down))
        return nullptr;

    int** newBoard = CopyBoard();
    SwapValues(newBoard, emptyTileRow, emptyTileCol, emptyTileRow - 1, emptyTileCol);

    int oldPointHeuristic = CalculatePointHeuristic(plainBoard[emptyTileRow - 1][emptyTileCol], emptyTileRow - 1, emptyTileCol, emptyTileGoalRow, emptyTileGoalCol);
    int newPointHeuristic = CalculatePointHeuristic(plainBoard[emptyTileRow - 1][emptyTileCol], emptyTileRow, emptyTileCol, emptyTileGoalRow, emptyTileGoalCol);
    int newBoardHeuristic = CalculateHeuristicValue(emptyTileGoalRow, emptyTileGoalCol) - oldPointHeuristic + newPointHeuristic;
    //return new Board(newBoard, emptyTileRow - 1, emptyTileCol, distanceToConfig + 1, MOVE_DOWN, this, newBoardHeuristic);
    return new Board(newBoard, emptyTileRow - 1, emptyTileCol, distanceToConfig + 1, Direction::down, this, newBoardHeuristic);
}

void Board::ExtractPathToCurrentBoard(std::stack<std::string>& moves) const
{
    if (prevMove != Direction::none)
    {
        moves.push(GetLexicalMoveFromNumerical(prevMove));
        parentBoard->ExtractPathToCurrentBoard(moves);
    }
}

std::string Board::GetLexicalMoveFromNumerical(int move)
{
    switch (move)
    {
    case Direction::left:
        return "left";
    case Direction::right:
        return "right";
    case Direction::up:
        return "up";
    case Direction::down:
        return "down";
    default:
        return ""; // will never be reached as Direction::none is unaccesible
    }
}

int Board::GetDistanceToConfig() const
{
    return distanceToConfig; // possibly a setter?
}

int Board::CalculateConfigValue(int emptyTileGoalRow, int emptyTileGoalCol)
{
    return distanceToConfig + CalculateHeuristicValue(emptyTileGoalRow, emptyTileGoalCol);
}

Board* Board::getParent()
{
    return parentBoard;
}

bool Board::IsBoardSolvable() const
{
    int inversions = CountInversions();
    // Key idea is that inversions don't increase by the left and right movements of the empty tile but they do when going up and down.
    // Each of this movements increases/decreases the inversion count by n-1 as we skip n-1 numbers by going on the previous/next row. By permutating we could narrow it to 2!

    if (rows % 2 == 0)
    {
        // the idea is that the inversions + emptyTileRow need to be an odd number if 

        // Geeks for geeks hint for the equality - it is the same as princeton
        if (emptyTileRow % 2 == 0)
            return inversions % 2 == 1 || inversions == 0; // if the inversions are equal to zero, that means we just have to cycle the numbers
        else
            return inversions % 2 == 0;

        //return (inversions + emptyTileRow) % 2 == 1; - princeton
    }
    else
    {
        return inversions % 2 == 0;
    }
}

bool Board::IsGoalAchieved(int emptyTileGoalRow, int emptyTileGoalCol)
{
    // fast check instead of calculating the heuristic
    if (emptyTileRow != emptyTileGoalRow || emptyTileCol != emptyTileGoalCol)
        return false;

    return CalculateHeuristicValue(emptyTileGoalRow, emptyTileGoalCol) == 0;
}

int Board::CalculatePointHeuristic( int num, int numCurrentRow, int numCurrentCol, int emptyTileGoalRow, int emptyTileGoalCol)
{
    // if empty tile should be after current, then we don't need to offset anything
    int goalRow = (num - 1) / rows;
    int goalCol = (num - 1) % rows;

    // if the empty tile is before current, offset it by one position to the right
    if (goalRow > emptyTileGoalRow || (goalRow == emptyTileGoalRow && goalCol >= emptyTileGoalCol))
    {
        goalCol++;
        if (goalCol == rows)
        {
            goalRow++;
            goalCol = 0;
        }
    }

    return std::abs(goalRow - numCurrentRow) + std::abs(goalCol - numCurrentCol);
}

int** Board::CopyBoard() const
{
    int** copy = new int*[rows];
    for (int row = 0; row < rows; row++)
    {
        copy[row] = new int[rows];
        for (int col = 0; col < rows; col++)
            copy[row][col] = plainBoard[row][col];
    }
    return copy;
}

int Board::CountInversions() const
{
    // The idea is to count the number of inversions from this point onward, so that no duplicate counting will be made
    int* singleDimArray = new int[rows * rows - 1]; // this will make counting easier as we don't have to consider where to start on each row
    int index = 0;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < rows; j++)
        {
            if (plainBoard[i][j] != EMPTY_TILE_SYMBOL)
            {
                singleDimArray[index] = plainBoard[i][j];
                index++;
            }
        }
    }

    int inversions = 0;
    for (int firstNumberIndex = 0; firstNumberIndex < index - 1; firstNumberIndex++)
    {
        for (int secondNumberIndex = firstNumberIndex; secondNumberIndex < index; secondNumberIndex++)
        {
            // 0 was skipped in the single dimension array
            if (singleDimArray[firstNumberIndex] > singleDimArray[secondNumberIndex])
                inversions++;
        }
    }

    delete[] singleDimArray;
    return inversions;
}

bool Board::TwoBoardsAreEqual(Board other) const
{
    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < rows; col++)
            if (plainBoard[row][col] != other.plainBoard[row][col])
                return false;
    }
    return true;
}

bool Board::IsBoardTheSameAsParentOfParent() const
{
    if (parentBoard == nullptr || parentBoard->getParent() == nullptr)
        return false;

    // we have a grandparent (otherwise no need to check as only 1 move has been made), time to check if parent is inverse of child
    return AreMovesInverse(parentBoard->prevMove);
}

bool Board::AreMovesInverse(int other) const
{
    return std::abs(prevMove - other) == 1;
}

