#include <iostream>
#include <vector>
#include <algorithm>
#include "lib/calculator.h"

int main() {
    std::cout << "Hello from Bazel C++ Example!" << std::endl;
    
    // Demonstrate calculator library
    int a = 10, b = 5;
    std::cout << "Calculator operations:" << std::endl;
    std::cout << a << " + " << b << " = " << Calculator::add(a, b) << std::endl;
    std::cout << a << " - " << b << " = " << Calculator::subtract(a, b) << std::endl;
    std::cout << a << " * " << b << " = " << Calculator::multiply(a, b) << std::endl;
    std::cout << a << " / " << b << " = " << Calculator::divide(a, b) << std::endl;
    
    // Demonstrate some C++17 features
    std::vector<int> numbers = {5, 2, 8, 1, 9, 3};
    
    std::sort(numbers.begin(), numbers.end());
    
    std::cout << "\nSorted numbers: ";
    for (const auto& num : numbers) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    
    return 0;
}

