#include <iostream>
#include <iomanip>
#include <vector>
#include "../headers/board.h"
#include <chrono>

int main() {
	using std::cin, std::cout, std::vector; // C++ 17 declaration
	const int MAX_PRINTABLE_QUEENS = 100;
	const bool ARE_AUTOMATION_TESTS_GOING_TO_BE_RUN = true;
	const double MILLISECONDS_IN_SECOND = 1'000;
	const int DIGITS_AFTER_DECIMAL_DELIMETER = 2;

	int n;
	cin >> n;
	if (!LinearBoard::isBoardSolvable(n))
		cout << "-1";
	else
	{
		srand(time(nullptr)); for the other board // will set a unique seed for the rand() function to draw random numbers from
		auto start = std::chrono::high_resolution_clock::now();
		board b(n); // creates the initial board
		b.solveboard();
		auto stop = std::chrono::high_resolution_clock::now();
		auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);

		if (n < max_printable_queens)
		{
			std::string result = b.printboard(are_automation_tests_going_to_be_run);
			std::cout << result;
		}
		else
		{
			cout << std::setprecision(digits_after_decimal_delimeter) << std::fixed << duration.count() / milliseconds_in_second;
		//	//std::cout << "elapsed time in seconds: " << duration.count() / milliseconds_in_second << '\n';
		}
	}
	return 0;
}