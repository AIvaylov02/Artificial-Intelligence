#include "../headers/board.h"

#include <iostream>
#include <limits>
#include <cassert>

/*
std::array<std::array<char, BOARD_SIZE>, BOARD_SIZE> board;
	mutable GameState gameState; // Since the state won't be calculated after each action, but before each next player turn!

	char humanSymbol;
	char machineSymbol;

	bool humanOnTurn;
	unsigned short turn;
*/

Board::Board(char humanMarking, char machineMarking, bool humanIsFirst) noexcept :
	gameState(GameState::ONGOING_GAME),
	humanSymbol(humanMarking),
	machineSymbol(machineMarking),
	humanOnTurn(humanIsFirst),
	turn(0)
{
	for (size_t row = 0; row < BOARD_SIZE; row++)
		for (size_t col = 0; col < BOARD_SIZE; col++)
			board[row][col] = EMPTY;
}

Board::Board(const Board& other, short row, short col, char symbolToPlace) noexcept :
	board(other.board),
	gameState(other.gameState),
	humanSymbol(other.humanSymbol),
	machineSymbol(other.machineSymbol),
	humanOnTurn(!other.humanOnTurn),
	turn(other.turn + 1)
{
	assert(row >= 0 && row < 3 && col >= 0 && col < 3);

	board[row][col] = symbolToPlace;

	// The value was first initialized from the prior board (no value initialized = garbage value). Now recalculate it to see if the game has finished!
	getGameState();
}

bool Board::isMovePossible(int row, int col) const noexcept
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

			// Key point - if invalid input is provided by user, the cin state will get set to garbage value. Reset the state and skip the invalid elements!
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

			promptHumanToEnterCoordinates(row, col);
		}
	}
	else
	{
		std::pair<short, short> bestMove = generateBotTurn();
		playTurn(bestMove.first, bestMove.second);
	}
}

GameState Board::getGameState() const noexcept
{
	// It has already ended, 100%
	if (gameState != GameState::ONGOING_GAME)
		return gameState;

	// It may not be calculated still!

	if (turn < MINIMUM_TURNS_NEEDED_FOR_WIN)
		return GameState::ONGOING_GAME;

	if (doesParticipantWin())
		gameState = GameState::PLAYER_WINS;
	else if (doesParticipantWin(false))
		gameState = GameState::BOT_WINS;
	else if (turn == MAXIMUM_GAME_TURNS) // the board is filled at all positions, stop the game
		gameState = GameState::DRAW;
	else
		gameState = GameState::ONGOING_GAME;
	return gameState;
}

void Board::printBoard() const noexcept
{
	constexpr unsigned char BORDER_COL_SYMBOL = '|';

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

void Board::printPlainBoard() const noexcept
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

void Board::printGameResult() const noexcept
{
	switch (gameState)
	{
	case GameState::DRAW:
		std::cout << "The game concluded with a draw between contestants!\n";
		break;
	case GameState::PLAYER_WINS:
		std::cout << "The player has won within " << turn << " turns. Congratulations!\n";
		break;
	case GameState::BOT_WINS:
		std::cout << "The BOT has won within " << turn << " turns. Better luck next time!\n";
		break;
	default:
		break;
	}
}

bool Board::playTurn(int row, int col) noexcept
{
	if (!isMovePossible(row, col))
		return false;

	board[row][col] = humanOnTurn ? humanSymbol : machineSymbol;
	humanOnTurn = !humanOnTurn;
	turn++;
	return true;
}

bool Board::doesParticipantWin(bool checkForHuman) const noexcept
{
	char contestantSymbol = checkForHuman ? humanSymbol : machineSymbol;

	if (doesParticipantWinByRow(contestantSymbol))
		return true;
	if (doesParticipantWinByColumn(contestantSymbol))
		return true;
	return doesParticipantWinByDiagonal(contestantSymbol);
}

bool Board::doesParticipantWinByRow(char contestantSymbol) const noexcept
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

bool Board::doesParticipantWinByColumn(char contestantSymbol) const noexcept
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

bool Board::doesParticipantWinByDiagonal(char contestantSymbol) const noexcept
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

void Board::printEndRow() const noexcept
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

void Board::promptHumanToEnterCoordinates(short& row, short& col) const noexcept
{
	std::cout << "Enter row number    - {1, 2, 3} : ";
	std::cin >> row;
	row--; // normalize to count from 0

	std::cout << "Enter column number - {1, 2, 3} : ";
	std::cin >> col;
	col--;
}

// TODO: Since the cyclic dependency is not yet handled, the below function cannot be inlined in the header :(
std::pair<short, short> Board::generateBotTurn()
{
	return Bot::generateBotTurn(*this);
}