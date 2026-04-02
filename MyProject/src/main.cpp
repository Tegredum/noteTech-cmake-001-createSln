#include <iostream>
#include "calculator.h"

int main() {
	std::cout << "===== Calculator Demo =====" << std::endl;
	std::cout << "10 + 3 = " << Calculator::add(10, 3)      << std::endl;
	std::cout << "10 - 3 = " << Calculator::subtract(10, 3) << std::endl;
	std::cout << "10 * 3 = " << Calculator::multiply(10, 3) << std::endl;
	std::cout << "10 / 3 = " << Calculator::divide(10, 3)   << std::endl;
	return 0;
}
