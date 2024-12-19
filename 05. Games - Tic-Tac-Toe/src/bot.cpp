#include "../headers/board.h"

std::pair<short, short> Bot::generateBotTurn(Board& board)
{
	// Since the game is zero sum (my loss = your gain), by effectively playing defensively (minimizing losses) we gain obscure tactical advantages
	// This is why only on turn 1 we would play greedily - the next times we will defend proactively (if a win is in the grasp of the same turn, we take it instead of defence)

	// if the center is free, take it (may happen on only our first turn) as it gives us the most possible victory paths
	if (board.isMovePossible(1, 1))
		return std::pair<short, short>(1, 1);

	Move generatedMove(false);
	// The BOT is a minimizer, because by proactively defending it may create openings
	minimize(board, generatedMove);
	return generatedMove.pickBest();
}

short Bot::reverseMiniMax(const Board& board)
{
	// Function to be used as best-case heuristic within tie-brakers of turns with the same miniMax value (Suppose 2 draws, but one of them could lead to a win if player makes a mistake)

	Move worstMoveHumanCouldPlay(false);
	Board& boardWithoutConst = const_cast<Board&>(board);
	maximize(boardWithoutConst, worstMoveHumanCouldPlay, true);
	return worstMoveHumanCouldPlay.getValue();
}

void Bot::updateFinishedGameMoveHeuristic(Move& bestMove, Board::GameState gameState, short turn)
{
	// Least score = most desirable move for bot, since he aims at smallest numbers

	short terminalValue = 0; // we are guaranteed to enter here once a game is finished
	switch (gameState)
	{
	case Board::BOT_WINS:
		terminalValue = -1 * (Board::BOARD_SIZE * Board::BOARD_SIZE + 1 - turn);
		break;
	case Board::DRAW:
		terminalValue = 0; // later draws are more favourable than earlier as the player could make a mistake at some point - ranges from [-9, 0] in whole numbers
		break;
	case Board::PLAYER_WINS:
		terminalValue = Board::BOARD_SIZE * Board::BOARD_SIZE + 1 - turn; // [1, 9] but realistically from [1,5] as the first 4 moves are unwinnable
	}

	bestMove.terminateMoveSet(terminalValue);
}

short Bot::maximize(Board& board, Move& bestMove, bool simulateHumanTurn)
{
	Board::GameState state = board.gameHasEnded();
	if (state != Board::GameState::ONGOING_GAME)
	{
		updateFinishedGameMoveHeuristic(bestMove, state, board.getTurn());
		return bestMove.getValue();
	}

	char symbolToPlace = simulateHumanTurn ? board.getHumanSymbol() : board.getMachineSymbol();

	for (short row = 0; row < Board::BOARD_SIZE; row++)
	{
		for (short col = 0; col < Board::BOARD_SIZE; col++)
		{
			updateBestMoveWithMinimalChild(board, row, col, symbolToPlace, bestMove, simulateHumanTurn);
		}
	}

	return bestMove.getValue();
}

void Bot::updateBestMoveWithMinimalChild(Board& board, short row, short col, char symbolToPlace, Move& bestMove, bool simulateHumanTurn)
{
	if (board.isMovePossible(row, col)) // can a turn be played on this row and col
	{
		// create the valid child board
		Board boardAfterMove(board, row, col, symbolToPlace);

		// play all of its children and get the best one
		Move childMove(false); // search for leastMaximum
		short minimalRating = minimize(boardAfterMove, childMove, !simulateHumanTurn);
		bestMove.considerMove(minimalRating, row, col, boardAfterMove);
	}
}

short Bot::minimize(Board& board, Move& bestMove, bool simulateHumanTurn)
{
	Board::GameState state = board.gameHasEnded();
	if (state != Board::GameState::ONGOING_GAME)
	{
		updateFinishedGameMoveHeuristic(bestMove, state, board.getTurn());
		return bestMove.getValue();
	}

	char symbolToPlace = simulateHumanTurn ? board.getHumanSymbol() : board.getMachineSymbol();

	for (short row = 0; row < Board::BOARD_SIZE; row++)
	{
		for (short col = 0; col < Board::BOARD_SIZE; col++)
		{
			updateBestMoveWithMaximalChild(board, row, col, symbolToPlace, bestMove, simulateHumanTurn);
		}
	}

	return bestMove.getValue();
}

void Bot::updateBestMoveWithMaximalChild(Board& board, short row, short col, char symbolToPlace, Move& bestMove, bool simulateHumanTurn)
{
	if (board.isMovePossible(row, col)) // can a turn be played on this row and col
	{
		// create the valid child board
		Board boardAfterMove(board, row, col, symbolToPlace);

		// play all of its children and get the best one
		Move childMove(true); // search for greatestMinimum
		short maximalRating = maximize(boardAfterMove, childMove, !simulateHumanTurn);
		bestMove.considerMove(maximalRating, row, col, boardAfterMove); // of the greatest min, pick the leastMax
	}
}
