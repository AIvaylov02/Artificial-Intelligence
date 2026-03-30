#pragma once

#ifndef BOARD_H
#define BOARD_H

#include "game_state.h"
#include "move.h"
#include "bot.h"

#include <array>

class Move;
class Bot; // TODO - refactor the design, so that Board doesn't know about Bot

class Board
{
public:
	// The constructor and nextBoard ctor are noexcept, since std::array for no-throwable types is noexcept

	Board(char humanMarking, char machineSymbol, bool humanIsFirst) noexcept;
	Board(const Board& other, short row, short col, char symbolToPlace) noexcept;

	// No reason to allow copying of boards or copy assignment!
	Board(const Board& other) = delete;
	Board& operator=(const Board& other) = delete;

	static constexpr short BOARD_SIZE = 3;
	static constexpr short MINIMUM_TURNS_NEEDED_FOR_WIN = 5;
	static constexpr short MAXIMUM_GAME_TURNS = 9;
	static constexpr char EMPTY = ' ';

	bool isMovePossible(int row, int col) const noexcept;
	// Cycles between player (prompts for input row,col) and bot (minimax)
	void playTurn();

	inline bool hasGameEnded() const noexcept;
	GameState getGameState() const noexcept; // GameState is enum so return copy is cheap!

	void printBoard() const noexcept;
	void printPlainBoard() const noexcept;
	void printGameResult() const noexcept;

	inline char getHumanSymbol() const noexcept;
	inline char getMachineSymbol() const noexcept;
	inline short getTurn() const noexcept;

private:
	std::array<std::array<char, BOARD_SIZE>, BOARD_SIZE> board;
	mutable GameState gameState; // Since the state won't be calculated after each action, but before each next player turn!

	char humanSymbol;
	char machineSymbol;

	bool humanOnTurn;
	unsigned short turn;

	bool playTurn(int row, int col) noexcept;

	bool doesParticipantWin(bool checkForHuman = true) const noexcept;
	bool doesParticipantWinByRow(char contestantSymbol) const noexcept;
	bool doesParticipantWinByColumn(char contestantSymbol) const noexcept;
	bool doesParticipantWinByDiagonal(char contestantSymbol) const noexcept;

	void printEndRow() const noexcept;
	void promptHumanToEnterCoordinates(short& row, short& col) const noexcept;

	// delegates the AI work to BOT class
	inline std::pair<short, short> generateBotTurn();
};

inline bool Board::hasGameEnded() const noexcept
{
	return getGameState() != GameState::ONGOING_GAME;
}

inline char Board::getHumanSymbol() const noexcept
{
	return humanSymbol;
}

inline char Board::getMachineSymbol() const noexcept
{
	return machineSymbol;
}

inline short Board::getTurn() const noexcept
{
	return turn;
}

#endif