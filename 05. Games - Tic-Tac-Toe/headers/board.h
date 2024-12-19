#pragma once
#include <vector>
#include <iostream>
#include <limits.h>
#include "move.h"

class Board
{
public:
	Board(char humanMarking, char machineSymbol, bool humanIsFirst);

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
	
	// cycles between player (prompts for input row,col) and bot (minimax)
	void playTurn();
	
	GameState gameHasEnded();

	void printBoard() const;
	void printPlainBoard() const;
	void printGameResult() const;

private:
	std::vector<std::vector<char>> board;
	char humanSymbol;
	char machineSymbol;
	bool humanOnTurn;
	unsigned short turn;
	GameState gameState;

	bool isMovePossible(int row, int col) const;
	bool playTurn(int row, int col);
	

	bool doesParticipantWin(bool checkForHuman = true) const;
	bool doesParticipantWinByRow(char contestantSymbol) const;
	bool doesParticipantWinByColumn(char contestantSymbol) const;
	bool doesParticipantWinByDiagonal(char contestantSymbol) const;

	void printEndRow() const;
	void promptHumanToEnterCoordinates(short& row, short& col) const;
	
	void updateFinishedGameMoveHeuristic(Move& bestMove) const;
	// MINIMAX invoking function
	void generateBotTurn(Move& generatedMove);

	short maximize(Move& bestMove, bool simulateHumanTurn = false);
	void updateBestMoveWithMaximalChild(short row, short col, char symbolToPlace, Move& bestMove, bool simulateHumanTurn);

	short minimize(Move& bestMove, bool simulateHumanTurn = false);
	void updateBestMoveWithMinimalChild(short row, short col, char symbolToPlace, Move& bestMove, bool simulateHumanTurn);
};