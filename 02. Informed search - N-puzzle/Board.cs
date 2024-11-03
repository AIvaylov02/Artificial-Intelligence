
namespace _02._Informed_search___N_puzzle
{
    public class Board //: IComparable<Board>
    {
        public const int EMPTY_TILE_SYMBOL = 0;
        private const int NOT_CALCULATED_YET = -1;
        public const string MOVE_LEFT = "left";
        public const string MOVE_RIGHT = "right";
        public const string MOVE_UP = "up";
        public const string MOVE_DOWN = "down";
        

        public Board(int[,] plainBoard, int emptyTileRow, int emptyTileCol, int distanceToConfig = 0, string? moveFromPreviousBoard = null, Board? parent = null, int? newHeuristic = null)
        {
            this.plainBoard = plainBoard;
            this.emptyTileRow = emptyTileRow;
            this.emptyTileCol = emptyTileCol;
            prevMove = moveFromPreviousBoard;
            heuristicValue = NOT_CALCULATED_YET;
            this.distanceToConfig = distanceToConfig;
            this.parentBoard = parent;

            if (newHeuristic is not null)
                heuristicValue = (int)newHeuristic; // this is a possible optimization
        }

        public Board? MoveEmptyTileLeft(int emptyTileGoalRow, int emptyTileGoalCol)
        {
            if (emptyTileCol == 0)
                return null; // impossible board

            // return the new Board - copy the board, change a tile
            int[,] newBoard = CopyBoard();
            SwapValues(newBoard, emptyTileRow, emptyTileCol, emptyTileRow, emptyTileCol - 1);

            int oldPointHeuristic = CalculatePointHeuristic(plainBoard[emptyTileRow, emptyTileCol - 1], emptyTileRow, emptyTileCol - 1, emptyTileGoalRow, emptyTileGoalCol);
            int newPointHeuristic = CalculatePointHeuristic(plainBoard[emptyTileRow, emptyTileCol - 1], emptyTileRow, emptyTileCol, emptyTileGoalRow, emptyTileGoalCol);
            int newBoardHeuristic = CalculateHeuristicValue(emptyTileGoalRow, emptyTileGoalCol) - oldPointHeuristic + newPointHeuristic;
            return new Board(newBoard, emptyTileRow, emptyTileCol - 1, distanceToConfig + 1, MOVE_RIGHT, this, newBoardHeuristic); // since we move the empty tile left, the number goes the opposite!
        }

        public Board? MoveEmptyTileRight(int emptyTileGoalRow, int emptyTileGoalCol)
        {
            if (emptyTileCol == plainBoard.GetLength(1) - 1)
                return null;

            int[,] newBoard = CopyBoard();
            SwapValues(newBoard, emptyTileRow, emptyTileCol, emptyTileRow, emptyTileCol + 1);

            int oldPointHeuristic = CalculatePointHeuristic(plainBoard[emptyTileRow, emptyTileCol + 1], emptyTileRow, emptyTileCol + 1, emptyTileGoalRow, emptyTileGoalCol);
            int newPointHeuristic = CalculatePointHeuristic(plainBoard[emptyTileRow, emptyTileCol + 1], emptyTileRow, emptyTileCol, emptyTileGoalRow, emptyTileGoalCol);
            int newBoardHeuristic = CalculateHeuristicValue(emptyTileGoalRow, emptyTileGoalCol) - oldPointHeuristic + newPointHeuristic;
            return new Board(newBoard, emptyTileRow, emptyTileCol + 1, distanceToConfig + 1, MOVE_LEFT, this, newBoardHeuristic);
        }

        public Board? MoveEmptyTileDown(int emptyTileGoalRow, int emptyTileGoalCol)
        {
            if (emptyTileRow == plainBoard.GetLength(0) - 1)
                return null;

            int[,] newBoard = CopyBoard();
            SwapValues(newBoard, emptyTileRow, emptyTileCol, emptyTileRow + 1, emptyTileCol);

            int oldPointHeuristic = CalculatePointHeuristic(plainBoard[emptyTileRow + 1, emptyTileCol], emptyTileRow + 1, emptyTileCol, emptyTileGoalRow, emptyTileGoalCol);
            int newPointHeuristic = CalculatePointHeuristic(plainBoard[emptyTileRow + 1, emptyTileCol], emptyTileRow, emptyTileCol, emptyTileGoalRow, emptyTileGoalCol);
            int newBoardHeuristic = CalculateHeuristicValue(emptyTileGoalRow, emptyTileGoalCol) - oldPointHeuristic + newPointHeuristic;
            return new Board(newBoard, emptyTileRow + 1, emptyTileCol, distanceToConfig + 1, MOVE_UP, this, newBoardHeuristic);
        }

        public Board? MoveEmptyTileUp(int emptyTileGoalRow, int emptyTileGoalCol)
        {
            if (emptyTileRow == 0)
                return null;

            int[,] newBoard = CopyBoard();
            SwapValues(newBoard, emptyTileRow, emptyTileCol, emptyTileRow - 1, emptyTileCol);

            int oldPointHeuristic = CalculatePointHeuristic(plainBoard[emptyTileRow - 1, emptyTileCol], emptyTileRow - 1, emptyTileCol, emptyTileGoalRow, emptyTileGoalCol);
            int newPointHeuristic = CalculatePointHeuristic(plainBoard[emptyTileRow - 1, emptyTileCol], emptyTileRow, emptyTileCol, emptyTileGoalRow, emptyTileGoalCol);
            int newBoardHeuristic = CalculateHeuristicValue(emptyTileGoalRow, emptyTileGoalCol) - oldPointHeuristic + newPointHeuristic;
            return new Board(newBoard, emptyTileRow - 1, emptyTileCol, distanceToConfig + 1, MOVE_DOWN, this, newBoardHeuristic);
        }

        public int DistanceToConfig
        {
            get => distanceToConfig;
            set => distanceToConfig = value;
        }

        private int CountInversions(int rowsCount)
        {
            // The idea is to count the number of inversions from this point onward, so that no duplicate counting will be made
            int[] singleDimArray = new int[rowsCount * rowsCount - 1]; // this will make counting easier as we don't have to consider where to start on each row
            int index = 0;
            for (int i = 0; i < rowsCount; i++)
            {
                for (int j = 0; j < rowsCount; j++)
                {
                    if (plainBoard[i,j] != EMPTY_TILE_SYMBOL)
                    {
                        singleDimArray[index] = plainBoard[i, j];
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
            return inversions;
        }

        public bool IsBoardSolvable(int rowsCount)
        {
            int inversions = CountInversions(rowsCount);
            // Key idea is that inversions don't increase by the left and right movements of the empty tile but they do when going up and down.
            // Each of this movements increases/decreases the inversion count by n-1 as we skip n-1 numbers by going on the previous/next row. By permutating we could narrow it to 2!

            if (rowsCount % 2 == 0)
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

        public int CalculateConfigValue(int emptyTileGoalRow, int emptyTileGoalCol)
        {
            return distanceToConfig + CalculateHeuristicValue(emptyTileGoalRow, emptyTileGoalCol);
        }

        public int CalculateHeuristicValue(int emptyTileGoalRow, int emptyTileGoalCol)
        {
            // the heuristic value never changes, so we just have to calculate it once
            if (heuristicValue != NOT_CALCULATED_YET)
                return heuristicValue;

            // We will use Manhattan distance, that means we will measure each point how far it is to the goal state by summing the straight line distances (rows and cols)
            int sum = 0;
            for (int row = 0; row < plainBoard.GetLength(0); row++)
            {
                for (int col = 0; col < plainBoard.GetLength(1); col++)
                {
                    if (plainBoard[row, col] == EMPTY_TILE_SYMBOL)
                        continue;

                    sum += CalculatePointHeuristic(plainBoard[row, col], row, col, emptyTileGoalRow, emptyTileGoalCol);
                }
            }

            heuristicValue = sum;
            return sum;
        }

        public bool IsGoalAchieved(int emptyTileGoalRow, int emptyTileGoalCol)
        {
            // fast check instead of calculating the heuristic
            if (emptyTileRow != emptyTileGoalRow || emptyTileCol != emptyTileGoalCol)
                return false;

            return CalculateHeuristicValue(emptyTileGoalRow, emptyTileGoalCol) == 0;
        }

        public void ExtractPathToCurrentBoard(Stack<string> moves)
        {
            if (prevMove is not null)
            {
                moves.Push(prevMove);
                parentBoard.ExtractPathToCurrentBoard(moves);
            }
        }

        private int CalculatePointHeuristic(int num, int numCurrentRow, int numCurrentCol, int emptyTileGoalRow, int emptyTileGoalCol)
        {
            // if empty tile should be after current, then we don't need to offset anything
            int goalRow = (num - 1) / plainBoard.GetLength(0);
            int goalCol = (num - 1) % plainBoard.GetLength(1);

            // if the empty tile is before current, offset it by one position to the right
            if (goalRow > emptyTileGoalRow || (goalRow == emptyTileGoalRow && goalCol >= emptyTileGoalCol))
            {
                goalCol++;
                if (goalCol == plainBoard.GetLength(1))
                {
                    goalRow++;
                    goalCol = 0;
                }
            }

            return Math.Abs(goalRow - numCurrentRow) + Math.Abs(goalCol - numCurrentCol);
        }


        private int[,] CopyBoard()
        {
            int rows = plainBoard.GetLength(0);
            int[,] copy = new int[rows, rows];
            for (int row = 0; row < rows; row++)
            {
                for (int col = 0; col < rows; col++)
                    copy[row, col] = plainBoard[row, col];
            }
            return copy;
        }

        private bool TwoBoardsAreEqual(Board other)
        {
            int rows = plainBoard.GetLength(0);
            if (other.plainBoard.GetLength(0) != rows)
                return false;
            for (int row = 0; row < rows; row++)
            {
                for (int col = 0; col < rows; col++)
                    if (plainBoard[row, col] != other.plainBoard[row, col])
                        return false;
            }
            return true;
        }

        static private void SwapValues(int[,] board, int emptyTileRow, int emptyTileCol, int numberRow, int numberCol)
        {
            int temp = board[numberRow, numberCol];
            board[numberRow, numberCol] = board[emptyTileRow, emptyTileCol];
            board[emptyTileRow, emptyTileCol] = temp;
        }

        public override bool Equals(object? obj)
        {
            if (obj is null || obj is not Board)
                return false; // this cannot be null as we invoke the method from it
            return TwoBoardsAreEqual((Board)obj);
        }

        public int[,] plainBoard;
        int emptyTileRow;
        int emptyTileCol;
        int heuristicValue;
        int distanceToConfig;
        string? prevMove;
        Board? parentBoard;
    }
}
