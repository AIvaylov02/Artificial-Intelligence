#include "../headers/bot.h"

#include <limits.h>
#include <cassert>
#include <array>

std::pair<short, short> Bot::generateBotTurn(Board& board)
{
	/* Since the game is zero sum (my loss = your gain), by effectively playing defensively (minimizing losses) we gain obscure tactical advantages.
		This is why only on turn 1 we would play greedily - the next times we will defend proactively (if a win is in the grasp of the same turn, we take it instead of defense)
	*/

	constexpr int CENTER_ROW = 1, CENTER_COL = 1;
	// If the center is free, take it (may happen on only our first turn) as it gives us the most possible victory paths (2 diagonals and 2 lines)
	if (board.isMovePossible(CENTER_ROW, CENTER_COL))
		return std::pair<short, short>(CENTER_ROW, CENTER_COL);

	Move generatedMove(false);
	// The BOT is a minimizer, because by proactively defending it may create openings
	minimize(board, generatedMove, SHRT_MIN, SHRT_MAX, true);
	return generatedMove.pickBest();
}

short Bot::reverseMiniMax(const Board& board)
{
	// Function to be used as best-case heuristic within tie-breakers of turns with the same miniMax value (Suppose 2 plays, but one of them could lead to a win if player makes a mistake)

	Move worstMoveHumanCouldPlay(false);
	Board& boardWithoutConst = const_cast<Board&>(board); // TODO - see how the const cast can be skipped
	// Only the initial value is misplaced so to allow the best possible outcome for BOT

	// Minimax WITHOUT alpha beta pruning as they are not aligned within the reverse optimal situation - alpha beta doesn't work with imperfect minimax (inconsistent heuristic for it)
	maximize(boardWithoutConst, worstMoveHumanCouldPlay, SHRT_MIN, SHRT_MAX, false, true);
	return worstMoveHumanCouldPlay.getValue();
}

void Bot::updateFinishedGameMoveHeuristic(Move& bestMove, GameState gameState, short turn) noexcept
{
	assert(gameState != GameState::ONGOING_GAME);

	const short SCORE_FOR_A_WIN_IN_CURRENT_TURN = Board::BOARD_SIZE * Board::BOARD_SIZE + 1 - turn;

	// Least score = most desirable move for bot, since he aims at smallest numbers
	short terminalValue = 0;
	switch (gameState)
	{
	case GameState::DRAW:
		terminalValue = 0; // later draws are more favorable than earlier as the player could make a mistake at some point - ranges from [-9, 0] in whole numbers
		break;
	case GameState::PLAYER_WINS:
		terminalValue = SCORE_FOR_A_WIN_IN_CURRENT_TURN; // [1, 9] but realistically from [1,5] as the first 4 moves are unwinnable
		break;
	case GameState::BOT_WINS:
		constexpr short BOT_WINNING_STATE_MULTIPLIER = -1;
		terminalValue = BOT_WINNING_STATE_MULTIPLIER * SCORE_FOR_A_WIN_IN_CURRENT_TURN;
	}

	bestMove.terminateMoveSet(terminalValue);
}

short Bot::pickAmongExtremumValues(const PickerFn& pickerForOptimalNextState, Board& board, Move& bestMove, short alpha, short beta, bool useAlphaBeta, bool simulateHumanTurn)
{
	GameState state = board.getGameState();
	if (state != GameState::ONGOING_GAME)
	{
		updateFinishedGameMoveHeuristic(bestMove, state, board.getTurn());
		return bestMove.getValue();
	}

	char symbolToPlace = simulateHumanTurn ? board.getHumanSymbol() : board.getMachineSymbol();

	/* NB - center is guaranteed already taken, we don't traverse it.
		It is that way, since human has taken it, or bot has taken it - if not, minimax wouldn't be called!
		It is that way since if not taken, we take it before even MiniMax. If opponent has taken it, we invoke minimax
	*/
	assert(!board.isMovePossible(1, 1));

	constexpr unsigned short CENTER_PIECE = 1;
	constexpr unsigned short PREFERENCES_LIST_SIZE = Board::BOARD_SIZE * Board::BOARD_SIZE - CENTER_PIECE;

	/* Static constexpr because function is called about 7! times.
	Since these positions are generally better without constraints, traverse them in following order:
	*/
	static constexpr std::array<short, PREFERENCES_LIST_SIZE> positionsByPreference = { 0, 2, 6, 8, 1, 3, 5, 7 };

	short row, col;
	for (short rawPosition : positionsByPreference)
	{
		row = rawPosition / Board::BOARD_SIZE;
		col = rawPosition % Board::BOARD_SIZE;

		if (board.isMovePossible(row, col)) // can a turn be played on this row and col
		{
			// if by updating we get to prune, stop searching children of this branch
			if (pickerForOptimalNextState(board, row, col, symbolToPlace, bestMove, alpha, beta, useAlphaBeta, simulateHumanTurn))
				break;
		}
	}

	return bestMove.getValue();
}

// Can throw, since Move has an inner std::vector, which can throw
bool Bot::updateBestMoveWithOptimalChild(bool searchForGreaterMin, Board& board, short row, short col, char symbolToPlace, Move& bestMove, short& alpha, short& beta, bool useAlphaBeta, bool simulateHumanTurn)
{
	Board boardAfterMove(board, row, col, symbolToPlace);

	// Search for best descendant move - either greatestMinimum (searchForGreaterMin) or leastMaximum (!searchForGreaterMin)
	Move childMove(searchForGreaterMin);
	std::function<short (Board&, Move&, short, short, bool, bool)> optimizer =  searchForGreaterMin ? maximize : minimize;
	short optimalRating = optimizer(boardAfterMove, childMove, alpha, beta, useAlphaBeta, !simulateHumanTurn);

	 // of the least max (previous row), pick the greatestMin (maximize it)
	bestMove.considerMove(optimalRating, row, col, boardAfterMove); // of the greatest min (previous row), pick the leastMax (minimize it)

	// it is still optimal since when getting equal values we don't prune (the bottom line doesn't affect it) so we have to get the current best one by second criteria

	if (!useAlphaBeta)
		return false;

	short bestMoveValue = bestMove.getValue();

	/* Best move comparisons are unstrict since second heuristic check is present later for equal boards.
		Core idea - pruning is done when alpha > beta. In that case, we are evaluating a node, which will never be chosen by a perfect opponent, since he has already found a better solution.
		Alpha starts from -infinity and seeks to maximize, while beta starts at -inf and seeks to minimize.
	*/
	if (searchForGreaterMin)
	{
		// We have updated the beta (value) and we are a maximizer. bestMoveValue is the maximal for all the descendant nodes. However we have already found a prior path (different tree) with greater value!
		if (bestMoveValue < alpha)
			return true; // break prematurely, we get to prune
		beta = std::min(beta, bestMoveValue);
	}
	else // leastMax (minimizing out of maximums)
	{
		// We have updated the alpha (value) and we are a minimizer. bestMoveValue is the minimal for all the descendant nodes. However we have already found a prior path (different tree) with lesser value!
		if (bestMoveValue > beta)
			return true; // break prematurely, we get to prune
		alpha = std::max(alpha, bestMoveValue);
	}

	return false; // No pruning done, continue searching
}