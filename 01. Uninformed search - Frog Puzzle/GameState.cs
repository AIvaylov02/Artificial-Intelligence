
using System.Text;

namespace _01._Uninformed_search___Frog_Puzzle
{
    public class GameState
    {
        public const char FROG_TRAVELLING_RIGHT = '>';
        public const char FROG_TRAVELLING_LEFT = '<';
        public const char EMPTY_LEAF = '_';
        public const byte MAX_MOVES_ALLOWED = 4;

        public GameState(string state, int emptyLeafIndex, int totalPlayingFields)
        {
            State = state;
            EmptyLeafIndex = emptyLeafIndex;
            this.totalPlayingFields = totalPlayingFields;
            movesGenerated = 0;
        }

        public string State 
        { 
            get => state;
            private set => state = value; 
        }

        public int EmptyLeafIndex
        {
            get => emptyLeafIndex;
            private set => emptyLeafIndex = value;
        }

        public override string ToString()
        {
            return state;
        }

        // Each GameStates knows which children states it has generated as to so as to know if it can be of any more use to the program! (If no descendant finds a solution, than current state is useless)
        public GameState? GenerateNextMove()
        {
            GameState? nextState = null;

            while (movesGenerated < MAX_MOVES_ALLOWED)
            {
                switch (movesGenerated)
                {
                    case 0:
                        //nextState = MoveEmptyLeafTwoSpacesToTheRight();
                        nextState = MoveEmptyLeaf(false, 2);
                        break;
                    case 1:
                        //nextState = MoveEmptyLeafOneSpaceToTheRight();
                        nextState = MoveEmptyLeaf(false, 1);
                        break;
                    case 2:
                        //nextState = MoveEmptyLeafOneSpaceToTheLeft();
                        nextState = MoveEmptyLeaf(true, 1);
                        break;
                    case 3:
                        //nextState = MoveEmptyLeafTwoSpacesToTheLeft();
                        nextState = MoveEmptyLeaf(true, 2);
                        break;
                }

                movesGenerated++;
                if (nextState is not null)
                    break;
            }

            return nextState;
        }

        public GameState? MoveEmptyLeafOneSpaceToTheLeft()
        {
            return MoveEmptyLeaf(true, 1);
        }

        public GameState? MoveEmptyLeafTwoSpacesToTheLeft()
        {
            return MoveEmptyLeaf(true, 2);
        }

        public GameState? MoveEmptyLeafOneSpaceToTheRight()
        {
            return MoveEmptyLeaf(false, 1);
        }

        public GameState? MoveEmptyLeafTwoSpacesToTheRight()
        {
            return MoveEmptyLeaf(false, 2);
        }

        public bool IsGoalAchieved()
        {
            // A function to check if the state is a goal state - meaning the center is an empty_leaft, the left frogs are left travelling and the right frogs are right travelling
            int frogsCount = (totalPlayingFields - 1) / 2;
            if (state[frogsCount] != EMPTY_LEAF)
                return false;
            // An idea is to perform the checks from the middle and not from the edges of the board as ('_' in the middle is 0(1) always) and during mid-states no same frogs can be adjacent to one another! 
            for (int i = frogsCount - 1; i >= 0; i--)
            {
                if (state[i] != FROG_TRAVELLING_LEFT)
                    return false;
            }
            for (int i = frogsCount + 1; i < totalPlayingFields; i++)
            {
                if (state[i] != FROG_TRAVELLING_RIGHT)
                    return false;
            }
            return true;
        }


        private GameState? MoveEmptyLeaf(bool moveLeft, byte spacesToMove)
        {
            if (moveLeft)
            {
                // Move the leaf to the left, so a left frog should have made a right jump (valid configs are >?_, ?>_)
                // Obviously we should check if we are at the game's border or the moving frog isn't in the right direction
                if (emptyLeafIndex < spacesToMove || state[emptyLeafIndex - spacesToMove] == FROG_TRAVELLING_LEFT)
                    return null;
                else
                {
                    StringBuilder newState = new StringBuilder(state);
                    newState[emptyLeafIndex] = FROG_TRAVELLING_RIGHT;
                    newState[emptyLeafIndex - spacesToMove] = EMPTY_LEAF;
                    return new GameState(newState.ToString(), emptyLeafIndex - spacesToMove, totalPlayingFields);
                }
            }
            else
            {
                // 5 spaces [0-4], emptyLeafIndex max 2, when move is 2 spaces
                if (emptyLeafIndex > totalPlayingFields - spacesToMove - 1 || state[emptyLeafIndex + spacesToMove] == FROG_TRAVELLING_RIGHT)
                    return null;
                else
                {
                    StringBuilder newState = new StringBuilder(state);
                    newState[emptyLeafIndex] = FROG_TRAVELLING_LEFT;
                    newState[emptyLeafIndex + spacesToMove] = EMPTY_LEAF;
                    return new GameState(newState.ToString(), emptyLeafIndex + spacesToMove, totalPlayingFields);
                }
            }
        }

        // The idea is that we will track the emptyLeafIndex and will change it according to the game plan (that way we can easily manipulate the whole state with constant time)
        string state;
        int emptyLeafIndex; // TODO - check for long and not string, but instead an array?
        int totalPlayingFields;
        byte movesGenerated; // it will hold which of the moves have already been generated, which is a necessity for DFS
    }
}
