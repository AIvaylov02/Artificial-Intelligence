#include "../headers/board.h"

std::pair<short, short> Bot::generateBotTurn(Board& board)
{
	// Since the game is zero sum (my loss = your gain), by effectively playing defensively (minimizing losses) we gain obscure tactical advantages
	// This is why only on turn 1 we would play greedily - the next times we will defend proactively (if a win is in the grasp of the same turn, we take it instead of defence)

	if (board.getTurn() == 0)
	{
		// BOT is maximizer as it may choose greedily the best move as there are no consequenses for the first move
		//maximize(generatedMove);

		// Since the best move is always to take center, we take it without using minimax algo
		/*Move generatedMove(true);
		generatedMove.considerMove(0, 1, 1);*/

		return std::pair<short, short>(1, 1);
	}
	else
	{
		Move generatedMove(false);
		// The BOT is a minimizer, because by proactively defending it may create openings
		minimize(board, generatedMove);
		return generatedMove.pickBest();
	}
}

void Bot::updateFinishedGameMoveHeuristic(Move& bestMove, Board::GameState gameState, short turn)
{
	short terminalValue = 0; // we are guaranteed to enter here once a game is finished
	switch (gameState)
	{
	case Board::BOT_WINS:
		terminalValue = -1 * (Board::BOARD_SIZE * Board::BOARD_SIZE + 1 - turn);
		break;
	case Board::DRAW:
		terminalValue = 0;
		break;
	case Board::PLAYER_WINS:
		terminalValue = Board::BOARD_SIZE * Board::BOARD_SIZE + 1 - turn;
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
		bestMove.considerMove(minimalRating, row, col);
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
		bestMove.considerMove(maximalRating, row, col); // of the greatest min, pick the leastMax
	}
}
