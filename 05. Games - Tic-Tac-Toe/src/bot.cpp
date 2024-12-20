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
	minimize(board, generatedMove, SHRT_MIN, SHRT_MAX, true); // initiante a minimax with alpha beta pruning
	return generatedMove.pickBest();
}

short Bot::reverseMiniMax(const Board& board)
{
	// Function to be used as best-case heuristic within tie-brakers of turns with the same miniMax value (Suppose 2 draws, but one of them could lead to a win if player makes a mistake)
	Move worstMoveHumanCouldPlay(false);
	Board& boardWithoutConst = const_cast<Board&>(board);
	// Only the initial value is missplaced so to allow the best possible outcome for BOT
	
	// Minimax WITHOUT alpha beta pruning as they are not alligned within the reverse optimal situation - alpha beta doesn't work with imperfect minimax (unconsistent heuristic for it)
	maximize(boardWithoutConst, worstMoveHumanCouldPlay, SHRT_MIN, SHRT_MAX, false, true); 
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

short Bot::maximize(Board& board, Move& bestMove, short alpha, short beta, bool useAlphaBeta, bool simulateHumanTurn)
{
	Board::GameState state = board.gameHasEnded();
	if (state != Board::GameState::ONGOING_GAME)
	{
		updateFinishedGameMoveHeuristic(bestMove, state, board.getTurn());
		return bestMove.getValue();
	}

	char symbolToPlace = simulateHumanTurn ? board.getHumanSymbol() : board.getMachineSymbol();

	// NB - center is guaranteed already taken, we don't traverse it
	// Guaranteed - out turn if not taken, we take it before even MiniMax. If opponent has taken it, we invoke minimax
	static const std::vector<int> positionsByPreference = { 0, 2, 6, 8, 1, 3, 5, 7 }; // since these positions are generally better without constraints, traverse them like this
	short row, col;
	for (const auto& rawPosition : positionsByPreference)
	{
		row = rawPosition / Board::BOARD_SIZE;
		col = rawPosition % Board::BOARD_SIZE;
		
		if (board.isMovePossible(row, col)) // can a turn be played on this row and col
		{
			// if by updating we get to prune, stop searching children of this branch
			if (updateBestMoveWithMinimalChild(board, row, col, symbolToPlace, bestMove, alpha, beta, useAlphaBeta, simulateHumanTurn))
				break;
		}
	}

	return bestMove.getValue();
}

bool Bot::updateBestMoveWithMinimalChild(Board& board, short row, short col, char symbolToPlace, Move& bestMove, short& alpha, short& beta, bool useAlphaBeta, bool simulateHumanTurn)
{
	// create the valid child board
	Board boardAfterMove(board, row, col, symbolToPlace);
	
	Move childMove(false); // search for leastMaximum (best descendant move)
	short minimalRating = minimize(boardAfterMove, childMove, alpha, beta, useAlphaBeta, !simulateHumanTurn); // does the min(value, s) of the slides
	bestMove.considerMove(minimalRating, row, col, boardAfterMove); // of the least max (previos row), pick the greatestMin (maximize it)
	// it is still optimal since when getting equal values we don't prune (the bottom line doesn't affect it) so we have to get the current best one by second criteria


	if (useAlphaBeta)
	{
		// alpha (value) > beta check - no strict equalities because of second heuristic check for equal boards
		short bestMoveValue = bestMove.getValue();
		if (bestMoveValue > beta)
			return true; // break prematurely, we get to prune
		alpha = std::max(alpha, bestMoveValue);
	}
	return false; // no pruning done, continue searching
}

short Bot::minimize(Board& board, Move& bestMove, short alpha, short beta, bool useAlphaBeta, bool simulateHumanTurn)
{
	Board::GameState state = board.gameHasEnded();
	if (state != Board::GameState::ONGOING_GAME)
	{
		updateFinishedGameMoveHeuristic(bestMove, state, board.getTurn());
		return bestMove.getValue();
	}

	char symbolToPlace = simulateHumanTurn ? board.getHumanSymbol() : board.getMachineSymbol();

	// NB - center is guaranteed already taken, we don't traverse it
	// Guaranteed - out turn if not taken, we take it before even MiniMax. If opponent has taken it, we invoke minimax
	static const std::vector<int> positionsByPreference = { 0, 2, 6, 8, 1, 3, 5, 7 }; // since these positions are generally better without constraints, traverse them like this
	short row, col;
	for (const auto& rawPosition : positionsByPreference)
	{
		row = rawPosition / Board::BOARD_SIZE;
		col = rawPosition % Board::BOARD_SIZE;
		if (board.isMovePossible(row, col)) // a turn on this row and col is possible
		{
			// if by updating we get to prune, stop searching children of this branch
			if (updateBestMoveWithMaximalChild(board, row, col, symbolToPlace, bestMove, alpha, beta, useAlphaBeta, simulateHumanTurn))
				break;
		}
	}

	return bestMove.getValue();
}

bool Bot::updateBestMoveWithMaximalChild(Board& board, short row, short col, char symbolToPlace, Move& bestMove, short& alpha, short& beta, bool useAlphaBeta, bool simulateHumanTurn)
{
	Board boardAfterMove(board, row, col, symbolToPlace);
	
	Move childMove(true); // search for greatestMinimum (best descendant move)
	short maximalRating = maximize(boardAfterMove, childMove, alpha, beta, useAlphaBeta, !simulateHumanTurn); // does the max(value, s) of the slides
	bestMove.considerMove(maximalRating, row, col, boardAfterMove); // of the greatest min (previos row), pick the leastMax (minimize it)
	// it is still optimal since when getting equal values we don't prune (the bottom line doesn't affect it) so we have to get the current best one by second criteria

	if (useAlphaBeta)
	{
		// alpha > beta(value) check
		short bestMoveValue = bestMove.getValue();
		if (bestMoveValue < alpha)
			return true; // break prematurely, we get to prune
		beta = std::min(beta, bestMoveValue);
	}
	return false; // no pruning done, continue searching
}
