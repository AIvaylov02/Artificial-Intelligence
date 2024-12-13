#include <iostream>
#include <iomanip>
#include "../headers/linearBoard.h"
#include <chrono>

int main() {
	using std::cin, std::cout; // C++ 17 declaration
	const int MAX_PRINTABLE_QUEENS = 100;
	const bool ARE_AUTOMATION_TESTS_GOING_TO_BE_RUN = false;
	const double MILLISECONDS_IN_SECOND = 1'000;
	const int DIGITS_AFTER_DECIMAL_DELIMETER = 2;

	int n;
	cin >> n;
	if (!LinearBoard::isBoardSolvable(n))
		cout << "-1";
	else
	{

		auto start = std::chrono::high_resolution_clock::now();
		LinearBoard linearBoard(n); // creates the initial board
		linearBoard.solveBoard();
		auto stop = std::chrono::high_resolution_clock::now();
		auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);

		if (n <= MAX_PRINTABLE_QUEENS)
		{
			std::string result = linearBoard.printBoard(ARE_AUTOMATION_TESTS_GOING_TO_BE_RUN);
			std::cout << result;
		}
		else
		{
			cout << std::setprecision(DIGITS_AFTER_DECIMAL_DELIMETER) << std::fixed << duration.count() / MILLISECONDS_IN_SECOND;
			//std::cout << "Elapsed time in seconds: " << duration.count() / MILLISECONDS_IN_SECOND << '\n';
		}
	}
	return 0;
}