using _01._Uninformed_search___Frog_Puzzle;
using System.Diagnostics;

//FrogGame game = BuildStartState();
//Stopwatch stopwatch = Stopwatch.StartNew();
//Console.WriteLine(game.PrintSolution());
//stopwatch.Stop();
//Console.WriteLine(stopwatch.ElapsedMilliseconds);

decimal time = 0;
const int TESTS_TO_RUN = 100;

for (int i = 0; i < TESTS_TO_RUN; i++)
{
    Stopwatch stopwatch = Stopwatch.StartNew();
    FrogGame game = new FrogGame(20);
    game.PrintSolution();
    stopwatch.Stop();
    time += stopwatch.ElapsedMilliseconds;
}
Console.WriteLine(time / TESTS_TO_RUN); // this should be optimised more!

// Note - the solution should run below 1 second for N = 20 - currently it is ~1.251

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

