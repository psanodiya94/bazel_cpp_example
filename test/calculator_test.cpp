#include "../lib/calculator.h"
#include <cassert>
#include <iostream>
#include <stdexcept>

void test_add() {
    assert(Calculator::add(2, 3) == 5);
    assert(Calculator::add(-1, 1) == 0);
    assert(Calculator::add(0, 0) == 0);
    std::cout << "✓ Add tests passed" << std::endl;
}

void test_subtract() {
    assert(Calculator::subtract(5, 3) == 2);
    assert(Calculator::subtract(1, 1) == 0);
    assert(Calculator::subtract(0, 5) == -5);
    std::cout << "✓ Subtract tests passed" << std::endl;
}

void test_multiply() {
    assert(Calculator::multiply(3, 4) == 12);
    assert(Calculator::multiply(-2, 3) == -6);
    assert(Calculator::multiply(0, 100) == 0);
    std::cout << "✓ Multiply tests passed" << std::endl;
}

void test_divide() {
    assert(Calculator::divide(10, 2) == 5.0);
    assert(Calculator::divide(7, 2) == 3.5);
    
    // Test division by zero throws exception
    try {
        Calculator::divide(5, 0);
        assert(false); // Should not reach here
    } catch (const std::invalid_argument&) {
        // Expected exception
    }
    
    std::cout << "✓ Divide tests passed" << std::endl;
}

int main() {
    std::cout << "Running Calculator tests..." << std::endl;
    
    test_add();
    test_subtract();
    test_multiply();
    test_divide();
    
    std::cout << "All tests passed! ✅" << std::endl;
    return 0;
}

