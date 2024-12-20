#pragma once
#include <vector>
#include <iostream>
#include "move.h"

class Move;

class Board
{
public:
	Board(char humanMarking, char machineSymbol, bool humanIsFirst);
	Board(const Board& other, short row, short col, short symbolToPlace);

	static const short BOARD_SIZE = 3;
	static const short MINIMUM_TURNS_NEEDED_FOR_WIN = 5;
	static const short MAXIMUM_GAME_TURNS = 9;
	static const char EMPTY = ' ';

	static const enum GameState
	{
		BOT_WINS = -1,
		DRAW,
		PLAYER_WINS,
		ONGOING_GAME
	};
	
	bool isMovePossible(int row, int col) const;
	// cycles between player (prompts for input row,col) and bot (minimax)
	void playTurn();

	GameState gameHasEnded();

	void printBoard() const;
	void printPlainBoard() const;
	void printGameResult() const;

	char getHumanSymbol() const;
	char getMachineSymbol() const;
	short getTurn() const;
	bool playTurn(int row, int col); // REMOVE FROM HERE

private:

	std::vector<std::vector<char>> board;
	GameState gameState;

	char humanSymbol;
	char machineSymbol;

	bool humanOnTurn;
	unsigned short turn;

	//bool playTurn(int row, int col);

	bool doesParticipantWin(bool checkForHuman = true) const;
	bool doesParticipantWinByRow(char contestantSymbol) const;
	bool doesParticipantWinByColumn(char contestantSymbol) const;
	bool doesParticipantWinByDiagonal(char contestantSymbol) const;

	void printEndRow() const;
	void promptHumanToEnterCoordinates(short& row, short& col) const;

	// delegates the AI work to BOT class
	std::pair<short, short> generateBotTurn();
};



static class Bot
{
public:

	// Invokes MiniMax algorithm
	static std::pair<short, short> generateBotTurn(Board& board);

	// Gets the best possible move for the bot made by human on the current board (Evaluates human's worst possible move - used in tiebrakers between equal bot moves)
	static short reverseMiniMax(const Board& board);

private:
	static void updateFinishedGameMoveHeuristic(Move& bestMove, Board::GameState gameState, short turn);


	static short maximize(Board& board, Move& bestMove, short alpha, short beta, bool useAlphaBeta, bool simulateHumanTurn = false);
	// pass alpha and beta by reference in order to update all alpha beta siblings - we pass alpha beta by value in minimize/maximize in order not to indulge in other branches
	static bool updateBestMoveWithMinimalChild(Board& board, short row, short col, char symbolToPlace, Move& bestMove, short& alpha, short& beta, bool useAlphaBeta, bool simulateHumanTurn);
	
	static short minimize(Board& board, Move& bestMove, short alpha, short beta, bool useAlphaBeta, bool simulateHumanTurn = false);
	// boolean in order to tell alpha-beta pruning if pruning has been made and to stop traversing children of this branch
	static bool updateBestMoveWithMaximalChild(Board& board, short row, short col, char symbolToPlace, Move& bestMove, short& alpha, short& beta, bool useAlphaBeta, bool simulateHumanTurn);
};