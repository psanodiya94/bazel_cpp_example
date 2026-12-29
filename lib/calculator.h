#pragma once

/**
 * @file calculator.h
 * @brief Small library used to show how Bazel targets depend on each other.
 */

/** @brief Basic integer arithmetic. */
class Calculator {
public:
    /** @brief Returns a + b. */
    static int add(int a, int b);
    /** @brief Returns a - b. */
    static int subtract(int a, int b);
    /** @brief Returns a * b. */
    static int multiply(int a, int b);
    /**
     * @brief Returns a / b as a double, keeping the fraction.
     * @throws std::invalid_argument if b is zero.
     */
    static double divide(int a, int b);
};

