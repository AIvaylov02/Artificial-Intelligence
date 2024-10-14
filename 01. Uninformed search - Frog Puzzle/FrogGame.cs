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

        // TODO - Try to think of the linear solution approach

        private void CalculateSolutionUsingStack()
        {
            if (prettySolution != null)
                return; // no need to revisit the whole algorithm

            // WHICH algorithm? 
            // BFS, DFS, DLS, UCS, IDS => UCS is the same as BFS as we have weight = 1 on the edges. DLS is not needed as the solution in the frog program is on the last layer possible,
            // so a maximum number of moves are needed (shrinking space would just eliminate solutions). Therefore there is no point in IDS as the searches on the top layers seems pointless.

            // BFS or DFS
            // BFS takes extra space, but DFS usually is slower as it tends to explore in a path until it ends. We know that solutions are on the last layers, so no point in optimality of the BFS (the side branches are generally shorter than solution branch).
            // => CLEAR WINNER IN DFS (we will use Stack to implement it as B. Velichkov (Bobi) said that it is faster than using recusion

            Stack<GameState> traversal = new Stack<GameState>();
            traversal.Push(initialState);

            while (traversal.Count != 0)
            {
                // if the current top element is solution, we are done with the problem
                if (traversal.Peek().IsGoalAchieved())
                    break;

                GameState? nextMove = traversal.Peek().GenerateNextMove(); // will return the first valid child state (null if none exist)
                if (nextMove is null)
                    traversal.Pop();
                else
                    traversal.Push(nextMove);
            }

            prettySolution = String.Join(Environment.NewLine, traversal.Reverse());    
        }

        public string PrintRecursiveSolution()
        {
            CalculateSolution();
            return prettySolution!;
        }

        public string PrintStackSolution()
        {
            CalculateSolutionUsingStack();
            return prettySolution!;
        }

        GameState initialState;
        string? prettySolution;
    }
}
