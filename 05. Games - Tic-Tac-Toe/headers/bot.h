#pragma once

#ifndef BOT_H
#define BOT_H

#include "game_state.h"
#include "board.h"
#include "move.h"

#include <utility>
#include <functional>

// handle the cyclic dependancies - TODO - refactor the design, so that Bot plays on board
class Board;
class Move;

class Bot
{
public:

	// Invokes MiniMax algorithm
	static std::pair<short, short> generateBotTurn(Board& board);

	// Gets the best possible move for the bot made by human on the current board (Evaluates human's worst possible move - used in tiebreakers between equal bot moves)
	static short reverseMiniMax(const Board& board);

private:
	static void updateFinishedGameMoveHeuristic(Move& bestMove, GameState gameState, short turn) noexcept;

	using PickerFn = std::function<bool(
		Board& board,
		short row,
		short col,
		char symbolToPlace,
		Move& bestMove,
		short& alpha,
		short& beta,
		bool useAlphaBeta,
		bool simulateHumanTurn
	)>;

	static inline short maximize(Board& board, Move& bestMove, short alpha, short beta, bool useAlphaBeta, bool simulateHumanTurn = false);
	static inline short minimize(Board& board, Move& bestMove, short alpha, short beta, bool useAlphaBeta, bool simulateHumanTurn = false);
	static short pickAmongExtremumValues(const PickerFn& pickerForOptimalNextState, Board& board, Move& bestMove, short alpha, short beta, bool useAlphaBeta, bool simulateHumanTurn = false);

	/* Pass alpha and beta by reference in order to update all alpha beta siblings (as to not explore further already expensive nodes in minimize/maximize).
		Boolean in order to inform alpha-beta algorithm if pruning has been made as to stop traversing children of this branch
	*/
	inline static bool updateBestMoveWithMinimalChild(Board& board, short row, short col, char symbolToPlace, Move& bestMove, short& alpha, short& beta, bool useAlphaBeta, bool simulateHumanTurn);
	inline static bool updateBestMoveWithMaximalChild(Board& board, short row, short col, char symbolToPlace, Move& bestMove, short& alpha, short& beta, bool useAlphaBeta, bool simulateHumanTurn);
	static bool updateBestMoveWithOptimalChild(bool searchForGreaterMin, Board& board, short row, short col, char symbolToPlace, Move& bestMove, short& alpha, short& beta, bool useAlphaBeta, bool simulateHumanTurn);
};

inline short Bot::maximize(Board& board, Move& bestMove, short alpha, short beta, bool useAlphaBeta, bool simulateHumanTurn)
{
	return pickAmongExtremumValues(updateBestMoveWithMinimalChild, board, bestMove, alpha, beta, useAlphaBeta, simulateHumanTurn);
}

inline short Bot::minimize(Board& board, Move& bestMove, short alpha, short beta, bool useAlphaBeta, bool simulateHumanTurn)
{
	return pickAmongExtremumValues(updateBestMoveWithMaximalChild, board, bestMove, alpha, beta, useAlphaBeta, simulateHumanTurn);
}

inline bool Bot::updateBestMoveWithMinimalChild(Board& board, short row, short col, char symbolToPlace, Move& bestMove, short& alpha, short& beta, bool useAlphaBeta, bool simulateHumanTurn)
{
	static constexpr bool WILL_SEARCH_FOR_GREATER_CHILD = false;
	return updateBestMoveWithOptimalChild(WILL_SEARCH_FOR_GREATER_CHILD, board, row, col, symbolToPlace, bestMove, alpha, beta, useAlphaBeta, simulateHumanTurn);
}

inline bool Bot::updateBestMoveWithMaximalChild(Board& board, short row, short col, char symbolToPlace, Move& bestMove, short& alpha, short& beta, bool useAlphaBeta, bool simulateHumanTurn)
{
	static constexpr bool WILL_SEARCH_FOR_GREATER_CHILD = true;
	return updateBestMoveWithOptimalChild(WILL_SEARCH_FOR_GREATER_CHILD, board, row, col, symbolToPlace, bestMove, alpha, beta, useAlphaBeta, simulateHumanTurn);
}

#endif