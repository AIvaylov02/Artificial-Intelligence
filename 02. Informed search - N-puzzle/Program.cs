using _02._Informed_search___N_puzzle;

PuzzleSolver solver = new PuzzleSolver(Console.In);
int neededTurns = 0;
string result = solver.SolveBoard(ref neededTurns);
if (result != PuzzleSolver.UNSOLVABLE_BOARD)
    Console.WriteLine(neededTurns);
Console.WriteLine(result);


//Console.WriteLine(b1.CalculateHeuristicValue(goalEmptyTileRow, goalEmptyTileCol));


//Board? b2 = b1.MoveEmptyTileDown();
//Board? b3 = b1.MoveEmptyTileLeft();
//Board? b4 = b1.MoveEmptyTileRight();
//if (b4 is not null)
//{
//    Board? b5 = b4.MoveEmptyTileRight();
//    Console.WriteLine(b5.IsGoalAchieved(goalEmptyTileRow, goalEmptyTileCol));
//}

//PriorityQueue<Board, >

//Console.WriteLine("");