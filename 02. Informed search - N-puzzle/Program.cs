using _02._Informed_search___N_puzzle;
//using System.Diagnostics;

PuzzleSolver solver = new PuzzleSolver(Console.In);
int neededTurns = 0;
//Stopwatch sw = new Stopwatch();
//sw.Start();
string result = solver.SolveBoardWithAStar(ref neededTurns);
//string result = solver.SolveBoardWithIDAStar(ref neededTurns);
//sw.Stop();
if (result != PuzzleSolver.UNSOLVABLE_BOARD)
    Console.WriteLine(neededTurns);
Console.WriteLine(result);
//Console.WriteLine($"Time required for program: {sw.ElapsedMilliseconds} ms");