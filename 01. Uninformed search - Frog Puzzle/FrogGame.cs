
namespace _01._Uninformed_search___Frog_Puzzle
{
    public class FrogGame
    {
        public FrogGame(int frogsCount)
        {
            int totalPlayingFields = frogsCount * 2 + 1;
            char[] frogs = new char[totalPlayingFields];
            for (long i = 0; i < frogsCount; i++)
                frogs[i] = GameState.FROG_TRAVELLING_RIGHT;
            frogs[frogsCount] = GameState.EMPTY_LEAF;
            for (long i = frogsCount + 1; i < totalPlayingFields; i++)
                frogs[i] = GameState.FROG_TRAVELLING_LEFT;

            initialState = new GameState(String.Join("", frogs), frogsCount, totalPlayingFields);
            prettySolution = null;
        }

        private void CalculateSolution()
        {
            if (prettySolution is null)
                prettySolution = CalculateSolution(initialState);
        }

        private static string CalculateSolution(GameState? state)
        {
            if (state is null)
                return string.Empty;

            if (state.IsGoalAchieved())
                return state.ToString();

            
            for (byte i = 0; i < GameState.MAX_MOVES_ALLOWED; i++)
            {
                GameState? nextMove = state.GenerateNextMove();
                string result = CalculateSolution(nextMove);
                if (result != string.Empty)
                    return state.ToString() + Environment.NewLine + result;
            }

            return string.Empty; // no solution was found in this tree branch
        }

        // TODO 2 - Try to think of the linear solution approach

        // Note my try on unrecursive, so iterative DFS was a failure :(

        //private void CalculateSolution()
        //{
        //    if (solutionFound)
        //        return; // no need to revisit the whole algorithm

        //    // WHICH algorithm? 
        //    // BFS, DFS, DLS, UCS, IDS => UCS is the same as BFS as we have weight = 1 on the edges. DLS is not needed as the solution in the frog program is on the last layer possible,
        //    // so a maximum number of moves are needed (shrinking space would just eliminate solutions). Therefore there is no point in IDS as the searches on the top layers seems pointless.

        //    // BFS or DFS
        //    // BFS takes extra space, but DFS usually is slower as it tends to explore in a path until it ends. We know that solutions are on the last layers, so no point in optimality of the BFS (the side branches are generally shorter than solution branch).
        //    // => CLEAR WINNER IN DFS (we will use Stack to implement it as B. Velichkov (Bobi) said that it is faster than using recusion

        //    Stack<GameState> traversal = new Stack<GameState>();
        //    traversal.Push(initialState);

        //    while (traversal.Count != 0)
        //    {
        //        GameState current = traversal.Pop();
        //        int currentTraversalCount = traversal.Count;
        //        solution.Push(current);

        //        if (current.IsGoalAchieved())
        //            break;

        //        // For clarity, think of the leaf movement as moving the frogs onto it 2>, 1>, 1<, 2<, so because it is stack, put them in reverse order // 0, 1 -> 3 [2]



        //        GameState? nextMove = current.MoveEmptyLeafTwoSpacesToTheRight(); 
        //        if (nextMove is not null)
        //            traversal.Push(nextMove);
        //        nextMove = current.MoveEmptyLeafOneSpaceToTheRight(); 
        //        if (nextMove is not null)
        //            traversal.Push(nextMove);
        //        nextMove = current.MoveEmptyLeafOneSpaceToTheLeft();
        //        if (nextMove is not null)
        //            traversal.Push(nextMove);
        //        nextMove = current.MoveEmptyLeafTwoSpacesToTheLeft();
        //        if (nextMove is not null)
        //            traversal.Push(nextMove);

        //        // This needs to be revisited!  - when do we remove a node from the solution! (if it is a leaf and not a solution or it has only leaves without a solution)
        //        if (traversal.Count == currentTraversalCount) // the current Node hasn't added any meaningful solutions
        //            solution.Pop();
        //    }
        //    solutionFound = true;
        //}

        public string PrintSolution()
        {
            CalculateSolution();
            return prettySolution!;
        }

        GameState initialState;
        string? prettySolution;
    }
}
