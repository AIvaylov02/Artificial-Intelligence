#include "../headers/board.h"

#include <iostream>
#include <stdlib.h> // srand
#include <time.h> // time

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

	Board board(humanMarking, machineMarking, humanIsFirst);

	std::cout << "You will play Tic-Tac-Toe vs 'advanced' AI. On each of your turns you will be prompted to enter 2 numbers - row and col.\nGood luck!\n\n";

	board.printBoard();
	while (!board.hasGameEnded())
	{
		board.playTurn();
		board.printBoard();
	}
	board.printGameResult();
	return 0;
}