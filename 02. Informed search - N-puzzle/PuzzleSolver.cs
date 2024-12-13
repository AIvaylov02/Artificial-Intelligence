

namespace _02._Informed_search___N_puzzle
{
    public class PuzzleSolver
    {
        public const string UNSOLVABLE_BOARD = "-1";
        // will accept a starting board and will try to solve it
        public PuzzleSolver(TextReader reader)
        {
            int numbers = int.Parse(reader.ReadLine());
            int emptyTileDestination = int.Parse(reader.ReadLine());
            if (emptyTileDestination == -1)
                emptyTileDestination = numbers;

            rowsCount = (int)Math.Sqrt(numbers + 1);
            goalEmptyTileRow = emptyTileDestination / rowsCount;
            goalEmptyTileCol = emptyTileDestination % rowsCount;
            board = CreateInitialBoard(reader);
        }

        private Board CreateInitialBoard(TextReader reader)
        {
            int[,] plainBoard = new int[rowsCount, rowsCount];

            int emptyTileStartRow, emptyTileStartCol;
            emptyTileStartRow = emptyTileStartCol = 0;

            for (int row = 0; row < rowsCount; row++)
            {
                int[] arr = reader.ReadLine()
                    .Split(" ", StringSplitOptions.RemoveEmptyEntries)
                    .Select(int.Parse)
                    .ToArray();

                for (int col = 0; col < rowsCount; col++)
                {
                    if (arr[col] == Board.EMPTY_TILE_SYMBOL)
                    {
                        emptyTileStartCol = col;
                        emptyTileStartRow = row;
                    }
                    plainBoard[row, col] = arr[col];
                }
            }

            return new Board(plainBoard, emptyTileStartRow, emptyTileStartCol);
        }

        public string SolveBoardWithIDAStar(ref int neededTurns)
        {
            if (!board.IsBoardSolvable(rowsCount))
                return UNSOLVABLE_BOARD;

            int threshhold = board.CalculateHeuristicValue(goalEmptyTileRow, goalEmptyTileCol);
            Stack<string> moves = new Stack<string>();

            while (true)
            {
                int nextMinThreshHold = int.MaxValue;
                bool solutionWasFound = SolveBoardWithIDAStarPrivetly(board, ref nextMinThreshHold, threshhold, moves);
                if (solutionWasFound)
                    break;
                else
                    threshhold = nextMinThreshHold;
            }

            neededTurns = moves.Count;
            return string.Join(Environment.NewLine, moves);
        }

        private bool SolveBoardWithIDAStarPrivetly(Board board, ref int nextMinThreshHold, int threshHold, Stack<string> moves)
        {
            if (board is null)
                return false;

            if (board.IsGoalAchieved(goalEmptyTileRow, goalEmptyTileCol))
            {
                board.ExtractPathToCurrentBoard(moves);
                return true;
            }

            if (board.CalculateConfigValue(goalEmptyTileRow, goalEmptyTileCol) > threshHold)
            {
                if (nextMinThreshHold > board.CalculateConfigValue(goalEmptyTileRow, goalEmptyTileCol))
                    nextMinThreshHold = board.CalculateConfigValue(goalEmptyTileRow, goalEmptyTileCol);
                return false;
            }

            Board? newBoard = board.MoveEmptyTileDown(goalEmptyTileRow, goalEmptyTileCol);
            bool result = SolveBoardWithIDAStarPrivetly(newBoard, ref nextMinThreshHold, threshHold, moves);
            if (result)
                return result;

            newBoard = board.MoveEmptyTileUp(goalEmptyTileRow, goalEmptyTileCol);
            result = SolveBoardWithIDAStarPrivetly(newBoard, ref nextMinThreshHold, threshHold, moves);
            if (result)
                return result;

            newBoard = board.MoveEmptyTileLeft(goalEmptyTileRow, goalEmptyTileCol);
            result = SolveBoardWithIDAStarPrivetly(newBoard, ref nextMinThreshHold, threshHold, moves);
            if (result)
                return result;

            newBoard = board.MoveEmptyTileRight(goalEmptyTileRow, goalEmptyTileCol);
            result = SolveBoardWithIDAStarPrivetly(newBoard, ref nextMinThreshHold, threshHold, moves);
            return result;
        }

        public string SolveBoardWithAStar(ref int neededTurns)
        {
            if (!board.IsBoardSolvable(rowsCount))
                return UNSOLVABLE_BOARD;

            HashSet<Board> visited = new HashSet<Board>();

            Board? solution = null;

            // The pqueue picks items with priority = path + heuristic
            // each board can sum its heuristic, should each board know about its pathlen to it

            // pqueue syntax in c# is object, Priority_object (integers in our case), a.k.a on what scalar basis we compare
            PriorityQueue<Board, int> unexpandedNodes = new PriorityQueue<Board, int>();
            unexpandedNodes.Enqueue(board, 0);
            while (unexpandedNodes.Count > 0)
            {
                Board current = unexpandedNodes.Dequeue();
                // check if current is a solution - if so break
                if (current.IsGoalAchieved(goalEmptyTileRow, goalEmptyTileCol))
                {
                    solution = current;
                    break;
                }

                if (!visited.Contains(current))
                {
                    visited.Add(current);
                    GenerateChildren(current, unexpandedNodes);
                }  
            }

            Stack<string> moves = new Stack<string>();
            solution.ExtractPathToCurrentBoard(moves);
            neededTurns = moves.Count;
            return String.Join(Environment.NewLine, moves);
        }

        private void GenerateChildren(Board current, PriorityQueue<Board, int> unexpandedNodes)
        {
            Board? newBoard = current.MoveEmptyTileDown(goalEmptyTileRow, goalEmptyTileCol);
            AddChildToUnexpandedNodes(newBoard, unexpandedNodes);

            newBoard = current.MoveEmptyTileUp(goalEmptyTileRow, goalEmptyTileCol);
            AddChildToUnexpandedNodes(newBoard, unexpandedNodes);

            newBoard = current.MoveEmptyTileLeft(goalEmptyTileRow, goalEmptyTileCol);
            AddChildToUnexpandedNodes(newBoard, unexpandedNodes);

            newBoard = current.MoveEmptyTileRight(goalEmptyTileRow, goalEmptyTileCol);
            AddChildToUnexpandedNodes(newBoard, unexpandedNodes);
        }

        private void AddChildToUnexpandedNodes(Board? child, PriorityQueue<Board, int> unexpandedNodes)
        {
            if (child is not null)
            {
                int pathlenPlusHeuristicValue = child.CalculateConfigValue(goalEmptyTileRow, goalEmptyTileCol);
                unexpandedNodes.Enqueue(child, pathlenPlusHeuristicValue);
            }
        }

        int goalEmptyTileRow;
        int goalEmptyTileCol;
        int rowsCount;
        Board board;
    }
}
