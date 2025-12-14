#pragma once

#include <iostream>
#include <string>
#include <cmath>
#include <glm/glm.hpp>

/**
 * @file test_utils.h
 * @brief Utility functions and macros for testing
 * 
 * This file provides helper functions and macros to facilitate testing
 * with assert-based testing approach.
 */

// ANSI color codes for terminal output
#define COLOR_RESET   "\033[0m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_RED     "\033[31m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_BLUE    "\033[34m"
#define COLOR_CYAN    "\033[36m"

// Global test counters
extern int g_testsRun;
extern int g_testsPassed;
extern int g_testsFailed;

/**
 * @brief Custom assert macro with detailed error reporting
 * 
 * @param condition The condition to test
 * @param message Error message to display if assertion fails
 */
#define ASSERT(condition, message) \
    do { \
        if (!(condition)) { \
            std::cerr << COLOR_RED << "✗ ASSERTION FAILED: " << COLOR_RESET \
                      << message << std::endl \
                      << "  File: " << __FILE__ << std::endl \
                      << "  Line: " << __LINE__ << std::endl \
                      << "  Expression: " << #condition << std::endl; \
            throw std::runtime_error(message); \
        } \
    } while (0)

/**
 * @brief Assert that two values are equal
 */
#define ASSERT_EQ(actual, expected, message) \
    do { \
        if ((actual) != (expected)) { \
            std::cerr << COLOR_RED << "✗ ASSERTION FAILED: " << COLOR_RESET \
                      << message << std::endl \
                      << "  Expected: " << (expected) << std::endl \
                      << "  Actual: " << (actual) << std::endl \
                      << "  File: " << __FILE__ << std::endl \
                      << "  Line: " << __LINE__ << std::endl; \
            throw std::runtime_error(message); \
        } \
    } while (0)

/**
 * @brief Assert that two values are not equal
 */
#define ASSERT_NE(actual, expected, message) \
    do { \
        if ((actual) == (expected)) { \
            std::cerr << COLOR_RED << "✗ ASSERTION FAILED: " << COLOR_RESET \
                      << message << std::endl \
                      << "  Expected NOT equal to: " << (expected) << std::endl \
                      << "  Actual: " << (actual) << std::endl \
                      << "  File: " << __FILE__ << std::endl \
                      << "  Line: " << __LINE__ << std::endl; \
            throw std::runtime_error(message); \
        } \
    } while (0)

/**
 * @brief Assert that a value is true
 */
#define ASSERT_TRUE(condition, message) \
    ASSERT((condition) == true, message)

/**
 * @brief Assert that a value is false
 */
#define ASSERT_FALSE(condition, message) \
    ASSERT((condition) == false, message)

/**
 * @brief Assert that two floating point values are approximately equal
 * 
 * @param actual The actual value
 * @param expected The expected value
 * @param epsilon The maximum allowed difference
 * @param message Error message
 */
#define ASSERT_FLOAT_EQ(actual, expected, epsilon, message) \
    do { \
        float diff = std::abs((actual) - (expected)); \
        if (diff > (epsilon)) { \
            std::cerr << COLOR_RED << "✗ ASSERTION FAILED: " << COLOR_RESET \
                      << message << std::endl \
                      << "  Expected: " << (expected) << " (±" << (epsilon) << ")" << std::endl \
                      << "  Actual: " << (actual) << std::endl \
                      << "  Difference: " << diff << std::endl \
                      << "  File: " << __FILE__ << std::endl \
                      << "  Line: " << __LINE__ << std::endl; \
            throw std::runtime_error(message); \
        } \
    } while (0)

/**
 * @brief Macro to run a test function
 */
#define RUN_TEST(test_func) \
    do { \
        std::cout << COLOR_CYAN << "Running: " << COLOR_RESET << #test_func << "..." << std::endl; \
        g_testsRun++; \
        try { \
            test_func(); \
            g_testsPassed++; \
            std::cout << COLOR_GREEN << "✓ PASSED: " << COLOR_RESET << #test_func << std::endl << std::endl; \
        } catch (const std::exception& e) { \
            g_testsFailed++; \
            std::cerr << COLOR_RED << "✗ FAILED: " << COLOR_RESET << #test_func << std::endl \
                      << "  Error: " << e.what() << std::endl << std::endl; \
        } \
    } while (0)

/**
 * @brief Prints a test section header
 */
inline void printTestSection(const std::string& sectionName) {
    std::cout << std::endl << COLOR_BLUE << "========================================================" << COLOR_RESET << std::endl;
    std::cout << COLOR_BLUE << "  " << sectionName << COLOR_RESET << std::endl;
    std::cout << COLOR_BLUE << "===============================================" << COLOR_RESET << std::endl << std::endl;
}

/**
 * @brief Prints the final test summary
 */
inline void printTestSummary() {
    std::cout << std::endl << COLOR_YELLOW << "========================================================" << COLOR_RESET << std::endl;
    std::cout << COLOR_YELLOW << "  TEST SUMMARY" << COLOR_RESET << std::endl;
    std::cout << COLOR_YELLOW << "========================================================" << COLOR_RESET << std::endl;
    std::cout << "  Total tests run: " << g_testsRun << std::endl;
    std::cout << COLOR_GREEN << "  Passed: " << g_testsPassed << COLOR_RESET << std::endl;
    
    if (g_testsFailed > 0) {
        std::cout << COLOR_RED << "  Failed: " << g_testsFailed << COLOR_RESET << std::endl;
    } else {
        std::cout << "  Failed: " << g_testsFailed << std::endl;
    }
    
    if (g_testsFailed == 0) {
        std::cout << COLOR_GREEN << "\n   ALL TESTS PASSED! " << COLOR_RESET << std::endl;
    } else {
        std::cout << COLOR_RED << "\n    SOME TESTS FAILED " << COLOR_RESET << std::endl;
    }
    std::cout << COLOR_YELLOW << "=======================================================" << COLOR_RESET << std::endl;
}

/**
 * @brief Helper function to compare two vec3 vectors with tolerance
 */
inline bool vec3Equals(const glm::vec3& a, const glm::vec3& b, float epsilon = 0.001f) {
    return std::abs(a.x - b.x) < epsilon &&
           std::abs(a.y - b.y) < epsilon &&
           std::abs(a.z - b.z) < epsilon;
}

/**
 * @brief Helper function to compare two mat4 matrices with tolerance
 */
inline bool mat4Equals(const glm::mat4& a, const glm::mat4& b, float epsilon = 0.001f) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (std::abs(a[i][j] - b[i][j]) > epsilon) {
                return false;
            }
        }
    }
    return true;
}

/**
 * @brief Assert that two vec3 are approximately equal
 */
#define ASSERT_VEC3_EQ(actual, expected, epsilon, message) \
    do { \
        if (!vec3Equals((actual), (expected), (epsilon))) { \
            std::cerr << COLOR_RED << "✗ ASSERTION FAILED: " << COLOR_RESET \
                      << message << std::endl \
                      << "  Expected: (" << (expected).x << ", " << (expected).y << ", " << (expected).z << ")" << std::endl \
                      << "  Actual: (" << (actual).x << ", " << (actual).y << ", " << (actual).z << ")" << std::endl \
                      << "  File: " << __FILE__ << std::endl \
                      << "  Line: " << __LINE__ << std::endl; \
            throw std::runtime_error(message); \
        } \
    } while (0)

/**
 * @brief Assert that two mat4 are approximately equal
 */
#define ASSERT_MAT4_EQ(actual, expected, epsilon, message) \
    do { \
        if (!mat4Equals((actual), (expected), (epsilon))) { \
            std::cerr << COLOR_RED << "✗ ASSERTION FAILED: " << COLOR_RESET \
                      << message << std::endl \
                      << "  Matrices are not equal" << std::endl \
                      << "  File: " << __FILE__ << std::endl \
                      << "  Line: " << __LINE__ << std::endl; \
            throw std::runtime_error(message); \
        } \
    } while (0)

