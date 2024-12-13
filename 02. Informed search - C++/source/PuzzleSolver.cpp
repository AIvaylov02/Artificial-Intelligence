#include "../headers/PuzzleSolver.h"
#include <cstdint>
#include <complex>

PuzzleSolver::PuzzleSolver()
{
    int numbers, emptyTileDestination;
    std::cin >> numbers >> emptyTileDestination;
    if (emptyTileDestination == -1)
        emptyTileDestination = numbers;

    rowsCount = (int)std::sqrt(numbers + 1);
    goalEmptyTileRow = emptyTileDestination / rowsCount;
    goalEmptyTileCol = emptyTileDestination % rowsCount;
    board = CreateInitialBoard();
}

PuzzleSolver::~PuzzleSolver()
{
    delete board;
}

std::string PuzzleSolver::SolveBoardWithAStar(int& neededTurns)
{
    if (!board->IsBoardSolvable())
        return UNSOLVABLE_BOARD;

    std::unordered_set<Board*> visited;

    Board* solution = nullptr;

    // The pqueue picks items with priority = path + heuristic
    // each board can sum its heuristic, should each board know about its pathlen to it

    // pqueue syntax in c# is object, Priority_object (integers in our case), a.k.a on what scalar basis we compare
    std::priority_queue<Pair, std::vector<Pair>, Compare> unexpandedNodes;
    Pair originalBoard(board, board->CalculateConfigValue(goalEmptyTileRow, goalEmptyTileCol));
    unexpandedNodes.push(originalBoard);

    while (!unexpandedNodes.empty())
    {
        Pair newNode = unexpandedNodes.top();
        unexpandedNodes.pop();
        // check if current is a solution - if so break
        if (newNode.board->IsGoalAchieved(goalEmptyTileRow, goalEmptyTileCol))
        {
            solution = newNode.board;
            break;
        }

        if (visited.find(newNode.board) == visited.end())
        {
            visited.insert(newNode.board);
            GenerateChildren(*newNode.board, unexpandedNodes);
        }
        else
        {
            // we have already visited the board, so the current one is a copy of an already visited one
            delete newNode.board;
        }
    }

    std::stack<std::string> moves;
    solution->ExtractPathToCurrentBoard(moves);
    // empty the visited
    visited.clear(); // this will invoke each destructor

    neededTurns = moves.size();

    const char NEWLINE = '\n';

    std::string stringifiedSolution = "";
    while (!moves.empty())
    {
        if (moves.size() == 1)
            stringifiedSolution += moves.top();
        else
            stringifiedSolution += moves.top() + NEWLINE;
        moves.pop();
    }

    return stringifiedSolution;
}

// otherwise use move semantics!
Board* PuzzleSolver::CreateInitialBoard()
{
    int** plainBoard = new int* [rowsCount];

    int emptyTileStartRow, emptyTileStartCol;
    emptyTileStartRow = emptyTileStartCol = 0;

    for (int row = 0; row < rowsCount; row++)
    {
        std::cin.ignore(); // to reset the cin
        plainBoard[row] = ReadRow(rowsCount);


        for (int col = 0; col < rowsCount; col++)
        {
            if (plainBoard[row][col] == EMPTY_TILE_SYMBOL)
            {
                emptyTileStartCol = col;
                emptyTileStartRow = row;
            }
        }
    }

    return new Board(plainBoard, emptyTileStartRow, emptyTileStartCol, rowsCount);
}

void PuzzleSolver::AddChildToUnexpandedNodes(Board* child, std::priority_queue<Pair, std::vector<Pair>, Compare>& unexpandedNodes)
{
    if (child != nullptr && !child->IsBoardTheSameAsParentOfParent())
    {
        Pair newNode(child, child->CalculateConfigValue(goalEmptyTileRow, goalEmptyTileCol));
        unexpandedNodes.push(newNode);
    }
}

void PuzzleSolver::GenerateChildren(Board& current, std::priority_queue<Pair, std::vector<Pair>, Compare>& unexpandedNodes)
{
    Board* newBoard = current.MoveEmptyTileDown(goalEmptyTileRow, goalEmptyTileCol);
    AddChildToUnexpandedNodes(newBoard, unexpandedNodes);

    newBoard = current.MoveEmptyTileUp(goalEmptyTileRow, goalEmptyTileCol);
    AddChildToUnexpandedNodes(newBoard, unexpandedNodes);

    newBoard = current.MoveEmptyTileLeft(goalEmptyTileRow, goalEmptyTileCol);
    AddChildToUnexpandedNodes(newBoard, unexpandedNodes);

    newBoard = current.MoveEmptyTileRight(goalEmptyTileRow, goalEmptyTileCol);
    AddChildToUnexpandedNodes(newBoard, unexpandedNodes);
}

std::string PuzzleSolver::SolveBoardWithIDAStar(int& neededTurns)
{
    if (!board->IsBoardSolvable())
        return UNSOLVABLE_BOARD;

    int threshhold = board->CalculateHeuristicValue(goalEmptyTileRow, goalEmptyTileCol);
    std::stack<std::string> moves;

    while (true)
    {
        int nextMinThreshHold = INT32_MAX;
        bool solutionWasFound = SolveBoardWithIDAStarPrivetly(board, nextMinThreshHold, threshhold, moves);
        if (solutionWasFound)
            break;
        else
            threshhold = nextMinThreshHold;
    }

    neededTurns = moves.size();
    const char NEWLINE = '\n';

    std::string stringifiedSolution = "";
    while (!moves.empty())
    {
        if (moves.size() == 1)
            stringifiedSolution += moves.top();
        else
            stringifiedSolution += moves.top() + NEWLINE;
        moves.pop();
    }

    return stringifiedSolution;
}

bool PuzzleSolver::SolveBoardWithIDAStarPrivetly(Board* board, int& nextMinThreshHold, int threshHold, std::stack<std::string>& moves)
{
    if (board == nullptr)
        return false;

    if (board->IsGoalAchieved(goalEmptyTileRow, goalEmptyTileCol))
    {
        board->ExtractPathToCurrentBoard(moves);
        return true;
    }

    if (board->CalculateConfigValue(goalEmptyTileRow, goalEmptyTileCol) > threshHold)
    {
        if (nextMinThreshHold > board->CalculateConfigValue(goalEmptyTileRow, goalEmptyTileCol))
            nextMinThreshHold = board->CalculateConfigValue(goalEmptyTileRow, goalEmptyTileCol);
        return false;
    }

    Board* newBoard = board->MoveEmptyTileDown(goalEmptyTileRow, goalEmptyTileCol);
    bool result = SolveBoardWithIDAStarPrivetly(newBoard, nextMinThreshHold, threshHold, moves);
    if (result)
    {
        delete newBoard;
        return result;
    }


    newBoard = board->MoveEmptyTileUp(goalEmptyTileRow, goalEmptyTileCol);
    result = SolveBoardWithIDAStarPrivetly(newBoard, nextMinThreshHold, threshHold, moves);
    if (result)
    {
        delete newBoard;
        return result;
    }

    newBoard = board->MoveEmptyTileLeft(goalEmptyTileRow, goalEmptyTileCol);
    result = SolveBoardWithIDAStarPrivetly(newBoard, nextMinThreshHold, threshHold, moves);
    if (result)
    {
        delete newBoard;
        return result;
    }

    newBoard = board->MoveEmptyTileRight(goalEmptyTileRow, goalEmptyTileCol);
    result = SolveBoardWithIDAStarPrivetly(newBoard, nextMinThreshHold, threshHold, moves);
    if (result)
    {
        delete newBoard;
    }
    return result;
}