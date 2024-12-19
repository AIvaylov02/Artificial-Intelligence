#include "../headers/board.h"

Board::Board(char humanMarking, char machineMarking, bool humanIsFirst)
{
	board.resize(BOARD_SIZE);
	for (size_t row = 0; row < BOARD_SIZE; row++)
	{
		board[row].resize(BOARD_SIZE);
		for (size_t col = 0; col < BOARD_SIZE; col++)
			board[row][col] = EMPTY;
	}

	humanSymbol = humanMarking;
	machineSymbol = machineMarking;
	humanOnTurn = humanIsFirst;
	turn = 0;
	gameState = GameState::ONGOING_GAME;
}

bool Board::playTurn(int row, int col)
{
	if (!isMovePossible(row, col))
		return false;

	if (humanOnTurn)
	{
		board[row][col] = humanSymbol;
		humanOnTurn = false;
	}
	else
	{
		board[row][col] = machineSymbol;
		humanOnTurn = true;
	}
	turn++;
	return true;
}

void Board::playTurn()
{
	if (humanOnTurn)
	{
		// prompt to enter coordinates
		short row, col;
		promptHumanToEnterCoordinates(row, col);
		while (!playTurn(row, col))
		{
			std::cout << "Invalid row, col entered - please specify an empty cell\n";
			promptHumanToEnterCoordinates(row, col);
		}
	}
	else
	{
		Move botMove;
		generateBotTurn(botMove); 
		playTurn(botMove.row, botMove.col);
	}
}

Board::GameState Board::gameHasEnded()
{
	if (gameState != GameState::ONGOING_GAME)
		return gameState; // the game has already ended, no need to check again

	if (turn < MINIMUM_TURNS_NEEDED_FOR_WIN)
		return GameState::ONGOING_GAME;

	if (doesParticipantWin())
		gameState = GameState::PLAYER_WINS;
	else if (doesParticipantWin(false))
		gameState = GameState::BOT_WINS;
	else if (turn == MAXIMUM_GAME_TURNS) // the board is filled, stop the game
		gameState = GameState::DRAW; 
	// else ongoing

	return gameState;
}

bool Board::doesParticipantWin(bool checkForHuman) const
{
	char contestantSymbol = machineSymbol;
	if (checkForHuman)
		contestantSymbol = humanSymbol;

	bool participantWins = doesParticipantWinByRow(contestantSymbol);
	if (participantWins)
		return true;
	participantWins = doesParticipantWinByColumn(contestantSymbol);
	if (participantWins)
		return true;
	return doesParticipantWinByDiagonal(contestantSymbol);
}

bool Board::doesParticipantWinByRow(char contestantSymbol) const
{
	bool participantWins;
	for (short row = 0; row < BOARD_SIZE; row++)
	{
		participantWins = true;
		for (short col = 0; col < BOARD_SIZE; col++)
		{
			if (board[row][col] != contestantSymbol)
			{
				participantWins = false;
				break;
			}
		}

		if (participantWins)
			return true;
	}
	return false;
}

bool Board::doesParticipantWinByColumn(char contestantSymbol) const
{
	bool participantWins;
	for (short col = 0; col < BOARD_SIZE; col++)
	{
		participantWins = true;
		for (short row = 0; row < BOARD_SIZE; row++)
		{
			if (board[row][col] != contestantSymbol)
			{
				participantWins = false;
				break;
			}
		}

		if (participantWins)
			return true;
	}
	return false;
}

bool Board::doesParticipantWinByDiagonal(char contestantSymbol) const
{
	bool participantWins = true;
	// the direct/main diagonal
	for (short row = 0; row < BOARD_SIZE; row++)
	{
		if (board[row][row] != contestantSymbol)
		{
			participantWins = false;
			break;
		}
	}
	if (participantWins)
		return true;

	// secondary diagonal
	participantWins = true;
	for (short col = 0; col < BOARD_SIZE; col++)
	{
		if (board[BOARD_SIZE - 1 - col][col] != contestantSymbol)
		{
			participantWins = false;
			break;
		}
	}
	return participantWins;
}

void Board::printPlainBoard() const
{
	for (short i = 0; i < BOARD_SIZE; i++)
	{
		for (short j = 0; j < BOARD_SIZE - 1; j++)
		{
			std::cout << board[i][j];
		}
		std::cout << board[i][BOARD_SIZE - 1] << '\n';
	}
}

void Board::printEndRow() const
{
	static const short BARS = BOARD_SIZE + 1;
	static const short TOTAL = BOARD_SIZE + BARS;
	static const unsigned char BORDER_ROW_SYMBOL = '-';
	for (short i = 0; i < TOTAL; i++)
	{
		std::cout << BORDER_ROW_SYMBOL;
	}
	std::cout << '\n';
}

void Board::printBoard() const
{
	static const short BARS = BOARD_SIZE + 1;
	static const short TOTAL = BOARD_SIZE + BARS;
	static const unsigned char BORDER_COL_SYMBOL = '|';
	
	printEndRow();
	for (short i = 0; i < BOARD_SIZE; i++)
	{
		std::cout << BORDER_COL_SYMBOL;
		for (short j = 0; j < BOARD_SIZE; j++)
		{
			std::cout << board[i][j] << BORDER_COL_SYMBOL;
		}
		std::cout << '\n';
		printEndRow();
	}
	std::cout << '\n';
}

void Board::printGameResult() const
{
	switch (gameState)
	{
	case Board::DRAW:
		std::cout << "The game concluded with a draw between contestants!\n";
		break;
	case Board::PLAYER_WINS:
		std::cout << "The player has won within " << turn << " turns. Congratulations!\n";
		break;
	case Board::BOT_WINS:
		std::cout << "The BOT has won within " << turn << " turns. Better luck next time!\n";
		break;
	default:
		break;
	}
}

void Board::promptHumanToEnterCoordinates(short& row, short& col) const
{
	std::cout << "Enter row number    - {1, 2, 3} : ";
	std::cin >> row;
	row--; // normalize to count from 0

	std::cout << "Enter column number - {1, 2, 3} : ";
	std::cin >> col;
	col--;
}


void Board::generateBotTurn(Move& generatedMove)
{
	// Since the game is zero sum (my loss = your gain), by effectively playing defensively (minimizing losses) we gain obscure tactical advantages
	// This is why only on turn 1 we would play greedily - the next times we will defend proactively (if a win is in the grasp of the same turn, we take it instead of defence)

	if (turn == 0)
	{
		// BOT is maximizer as it may choose greedily the best move as there are no consequenses for the first move
		//maximize(generatedMove);

		// Since the best move is always to take center, we take it without using minimax algo
		generatedMove.col = 1;
		generatedMove.row = 1;

	}
	else
	{
		// The BOT is a minimizer, because by proactively defending it may create openings
		minimize(generatedMove);
	}
}

short Board::maximize(Move& bestMove, bool simulateHumanTurn)
{
	// has a current board, create next board and calculate them
	if (gameHasEnded() != GameState::ONGOING_GAME)
	{
		updateFinishedGameMoveHeuristic(bestMove);
		return bestMove.value;
	}
	bestMove.value = SHRT_MIN;

	char symbolToPlace = humanSymbol;
	if (!simulateHumanTurn)
		symbolToPlace = machineSymbol;

	for (short row = 0; row < BOARD_SIZE; row++)
	{
		for (short col = 0; col < BOARD_SIZE; col++)
		{
			updateBestMoveWithMinimalChild(row, col, symbolToPlace, bestMove, simulateHumanTurn);
		}
	}

	return bestMove.value;
}

void Board::updateBestMoveWithMinimalChild(short row, short col, char symbolToPlace, Move& bestMove, bool simulateHumanTurn)
{
	if (isMovePossible(row, col)) // can a turn be played on this row and col
	{
		// create the valid child board
		Board newBoard(*this);
		newBoard.turn++;
		newBoard.board[row][col] = symbolToPlace;

		// play all of its childs and get the best one
		Move childMove;
		short minimalRating = newBoard.minimize(childMove, !simulateHumanTurn);
		if (minimalRating > bestMove.value)
		{
			bestMove.value = minimalRating;
			bestMove.row = row;
			bestMove.col = col;
		}
	}
}

void Board::updateFinishedGameMoveHeuristic(Move& bestMove) const
{
	// Eval the current board (if a game is finished, get the value of the moves)
	switch (gameState)
	{
	case Board::BOT_WINS:
		bestMove.value =  -1 * (BOARD_SIZE * BOARD_SIZE + 1 - turn);
		break;
	case Board::DRAW:
		bestMove.value = 0;
		break;
	case Board::PLAYER_WINS:
		bestMove.value =  BOARD_SIZE * BOARD_SIZE + 1 - turn;
	}
}

short Board::minimize(Move& bestMove, bool simulateHumanTurn)
{
	if (gameHasEnded() != GameState::ONGOING_GAME)
	{
		updateFinishedGameMoveHeuristic(bestMove);
		return bestMove.value;
	}
	bestMove.value = SHRT_MAX;

	char symbolToPlace = humanSymbol;
	if (!simulateHumanTurn)
		symbolToPlace = machineSymbol;

	for (short row = 0; row < BOARD_SIZE; row++)
	{
		for (short col = 0; col < BOARD_SIZE; col++)
		{
			updateBestMoveWithMaximalChild(row, col, symbolToPlace, bestMove, simulateHumanTurn);
		}
	}

	return bestMove.value;
}

void Board::updateBestMoveWithMaximalChild(short row, short col, char symbolToPlace, Move& bestMove, bool simulateHumanTurn)
{
	if (isMovePossible(row, col)) // can a turn be played on this row and col
	{
		// create the valid child board
		Board newBoard(*this);
		newBoard.turn++;
		newBoard.board[row][col] = symbolToPlace;

		// play all of its children and get the best one
		Move childMove;
		short maximalRating = newBoard.maximize(childMove, !simulateHumanTurn);
		/*if (turn == 8)
		{
			std::cout << turn;
			std::cout << " Move row: ";
			std::cout << row;
			std::cout << " move col: ";
			std::cout << col;
			std::cout << " with value ";
			std::cout << maximalRating;
			std::cout << '\n';
		}*/
		
		if (maximalRating < bestMove.value)
		{
			bestMove.value = maximalRating;
			bestMove.row = row;
			bestMove.col = col;
		}
	}
}

bool Board::isMovePossible(int row, int col) const
{
	if (row >= BOARD_SIZE || row < 0 || col >= BOARD_SIZE || col < 0) // outside of borders
		return false;
	return board[row][col] == EMPTY; // a play has not been made there
}