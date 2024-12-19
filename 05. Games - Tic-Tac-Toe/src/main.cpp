#include "../headers/board.h"

int main()
{
	srand((unsigned int)time(nullptr)); // will set a unique seed for the rand() function, to enable randomization on equal boards

	bool humanIsFirst = true;
	std::cout << "Choose if you want to play [f]irst or [s]econd. First is set by default.\n";
	char playerInput;
	std::cin >> playerInput;
	if (playerInput == 's' || playerInput == 'S')
		humanIsFirst = false;

	char humanMarking = 'X';
	char machineMarking = 'O';
	std::cout << "Choose your marking: X or O. X by default.\n";
	std::cin >> playerInput;
	if (playerInput == 'o' || playerInput == 'O' || playerInput == '0')
	{
		humanMarking = 'O';
		machineMarking = 'X';
	}

	//Board board(humanMarking, machineMarking, humanIsFirst);
	//board.playTurn(1, 1); // O		X__
	//board.playTurn(0, 0); // X		OOX
	//board.playTurn(1, 0); // O		X_O
	//board.playTurn(1, 2); // X
	//board.playTurn(2, 2); // O
	//board.playTurn(2, 0); // X

	////// TODO CHECK THE HEURISTIC
	//board.printBoard();
	//board.playTurn();
	//board.printBoard();
	//return 0;

	//board.printBoard();
	//board.playTurn();
	//board.printBoard();
	//return 0;
	////board.playTurn(2, 0); // X
	//board.gameHasEnded();
	//board.updateFinishedGameMoveHeuristic(bestMove);
	//std::cout << bestMove.value; // -13108

	Board board(humanMarking, machineMarking, humanIsFirst);
	std::cout << "You will play Tic-Tac-Toe vs 'advanced' AI. On each of your turns you will be prompted to enter 2 numbers - row and col, ranging from [0,2].\nGood luck!\n\n";
	
	board.printBoard();
	while (board.gameHasEnded() == Board::GameState::ONGOING_GAME)
	{
		board.playTurn();
		board.printBoard();
	}
	board.printGameResult();
	return 0;
}