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

Board::Board(const Board& other, short row, short col, short symbolToPlace)
{
	board = other.board;
	// row and col are presumed inside borders
	board[row][col] = symbolToPlace;
	humanSymbol = other.humanSymbol;
	machineSymbol = other.machineSymbol;

	humanOnTurn = !other.humanOnTurn;
	turn = other.turn + 1;
	gameState = GameState::ONGOING_GAME; // otherwise we get returned if no default value specified
	gameState = gameHasEnded(); // let the state figure itself
}

short Board::calculateFutureWinningPotential(const Board& boardAfterMove)
{
	short possibleWinScenarios = 0 + calculateFutureWinningPotentialByRows(boardAfterMove);
	possibleWinScenarios += calculateFutureWinningPotentialByColumns(boardAfterMove);
	possibleWinScenarios += calculateFutureWinningPotentialByDiagonals(boardAfterMove);
	return possibleWinScenarios;
}

bool Board::isMovePossible(int row, int col) const
{
	if (row >= BOARD_SIZE || row < 0 || col >= BOARD_SIZE || col < 0) // outside of borders
		return false;
	return board[row][col] == EMPTY; // a play has not been made there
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
		std::pair<short, short> bestMove = generateBotTurn();
		playTurn(bestMove.first, bestMove.second);
	}
}

Board::GameState Board::gameHasEnded()
{
	if (gameState != ONGOING_GAME)
		return gameState; // the game has already ended, no need to check again

	if (turn < MINIMUM_TURNS_NEEDED_FOR_WIN)
		return ONGOING_GAME;

	if (doesParticipantWin())
		gameState = PLAYER_WINS;
	else if (doesParticipantWin(false))
		gameState = BOT_WINS;
	else if (turn == MAXIMUM_GAME_TURNS) // the board is filled, stop the game
		gameState = DRAW;
	// else ongoing

	return gameState;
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

void Board::printGameResult() const
{
	switch (gameState)
	{
	case DRAW:
		std::cout << "The game concluded with a draw between contestants!\n";
		break;
	case PLAYER_WINS:
		std::cout << "The player has won within " << turn << " turns. Congratulations!\n";
		break;
	case BOT_WINS:
		std::cout << "The BOT has won within " << turn << " turns. Better luck next time!\n";
		break;
	default:
		break;
	}
}

char Board::getHumanSymbol() const
{
	return humanSymbol;
}

char Board::getMachineSymbol() const
{
	return machineSymbol;
}

short Board::getTurn() const
{
	return turn;
}



short Board::calculateFutureWinningPotentialByRows(const Board& boardAfterMove)
{
	char symbolToEvade = boardAfterMove.humanSymbol;
	short possibleWins = 0;

	for (short row = 0; row < BOARD_SIZE; row++)
	{
		for (short col = 0; col < BOARD_SIZE; col++)
		{
			if (boardAfterMove.board[row][col] == symbolToEvade) // if a symbol on the row is the human symbol, skip row
				break;
			if (col == BOARD_SIZE - 1) // if none human symbols have been seen, then this row is potentially winnable
				possibleWins++; // this is an admissable heuristic since most of the time if the places are even, then it is not winnable, it is drawable
		}
	}
	return possibleWins;
}

short Board::calculateFutureWinningPotentialByColumns(const Board& boardAfterMove)
{
	char symbolToEvade = boardAfterMove.humanSymbol;
	short possibleWins = 0;

	for (short col = 0; col < BOARD_SIZE; col++)
	{
		for (short row = 0; row < BOARD_SIZE; row++)
		{
			if (boardAfterMove.board[row][col] == symbolToEvade)
				break;
			if (row == BOARD_SIZE - 1)
				possibleWins++;
		}
	}
	return possibleWins;
}

short Board::calculateFutureWinningPotentialByDiagonals(const Board& boardAfterMove)
{
	char symbolToEvade = boardAfterMove.humanSymbol;
	short possibleWins = 0;
	for (short row = 0; row < BOARD_SIZE; row++)
	{
		if (boardAfterMove.board[row][row] == symbolToEvade)
			break;
		if (row == Board::BOARD_SIZE - 1)
			possibleWins++;
	}

	for (short col = 0; col < BOARD_SIZE; col++)
	{
		if (boardAfterMove.board[BOARD_SIZE - 1 - col][col] == symbolToEvade)
			break;
		if (col == Board::BOARD_SIZE - 1)
			possibleWins++;
	}

	return possibleWins;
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

void Board::promptHumanToEnterCoordinates(short& row, short& col) const
{
	std::cout << "Enter row number    - {1, 2, 3} : ";
	std::cin >> row;
	row--; // normalize to count from 0

	std::cout << "Enter column number - {1, 2, 3} : ";
	std::cin >> col;
	col--;
}


std::pair<short, short> Board::generateBotTurn()
{
	return Bot::generateBotTurn(*this);
}