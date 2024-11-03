using _01._Uninformed_search___Frog_Puzzle;
//
using System.Diagnostics;

FrogGame game = BuildStartState();
Stopwatch stopwatch = Stopwatch.StartNew();
string solution = game.PrintStackSolution();
stopwatch.Stop();
Console.WriteLine(solution);
//game = BuildStartState();
//Console.WriteLine(game.PrintRecursiveSolution());

Console.WriteLine($"Elapsed time: {(decimal)stopwatch.ElapsedMilliseconds / 1000} seconds");

// Да разгледам дебъг решим как да махна


//decimal time = 0;
//const int TESTS_TO_RUN = 1000;

//for (int i = 0; i < TESTS_TO_RUN; i++)
//{
//    Stopwatch stopwatch = Stopwatch.StartNew();
//    FrogGame game = new FrogGame(20);
//    game.PrintSolution();
//    stopwatch.Stop();
//    time += stopwatch.ElapsedMilliseconds;
//}
//Console.WriteLine($"Recursion Time: {time / TESTS_TO_RUN}");

//time = 0;
//for (int i = 0; i < TESTS_TO_RUN; i++)
//{
//    Stopwatch stopwatch = Stopwatch.StartNew();
//    FrogGame game = new FrogGame(20);
//    game.PrintStackSolution();
//    stopwatch.Stop();
//    time += stopwatch.ElapsedMilliseconds;
//}
//Console.WriteLine($"Stack Time: {time / TESTS_TO_RUN}");

// Note - the solution should run below 1 second for N = 20.
// 1000 TESTS were run. Recursion DFS avg time is 1.080524 seconds
//                      Stack DFS avg time is 0.986681

static FrogGame BuildStartState()
{
    int frogsCount;
    string? input;
    do
    {
        Console.WriteLine("Enter a number, which is greater than 0!");
        input = Console.ReadLine();
    } while (input is null || !int.TryParse(input, out frogsCount) || frogsCount < 1);
    return new FrogGame(frogsCount);
}

