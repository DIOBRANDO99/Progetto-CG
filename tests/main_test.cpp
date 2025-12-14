/**
 * @file main_test.cpp
 * @brief Main test runner for the Hanoi Tower project
 * 
 * This file runs all test suites and provides a comprehensive test report.
 * Tests are organized by component (Hanoi, List, Node) and use assert-based
 * testing without external frameworks like Google Test.
 * 
 * Usage:
 *   Run all tests: ./run_tests
 *   The program will output colored test results and a summary at the end.
 * 
 * Exit codes:
 *   0 - All tests passed
 *   1 - Some tests failed
 */

#include <iostream>
#include <cstdlib>
#include "test_utils.h"
#include "test_hanoi.h"
#include "test_list.h"
#include "test_node.h"
#include "test_material.h"

// Function to print welcome message
void printWelcome() {
    std::cout << std::endl;
    std::cout << COLOR_BLUE << "====================================================" << COLOR_RESET << std::endl;
    std::cout << COLOR_BLUE << "=                                                  =" << COLOR_RESET << std::endl;
    std::cout << COLOR_BLUE << "=        HANOI TOWER - COMPREHENSIVE TEST SUITE    =" << COLOR_RESET << std::endl;
    std::cout << COLOR_BLUE << "=                                                  =" << COLOR_RESET << std::endl;
    std::cout << COLOR_BLUE << "====================================================" << COLOR_RESET << std::endl;
    std::cout << std::endl;
    std::cout << "This test suite validates the correctness of:" << std::endl;
    std::cout << "  • HanoiGame: Game logic, moves, undo/redo" << std::endl;
    std::cout << "  • List: Scene graph traversal and rendering" << std::endl;
    std::cout << "  • Node: Transformations and hierarchy management" << std::endl;
    std::cout << "  • Material: Color and texture management" << std::endl;
    std::cout << std::endl;
}

// Function to print test categories
void printTestCategories() {
    std::cout << COLOR_YELLOW << "Test Categories:" << COLOR_RESET << std::endl;
    std::cout << "  1. Node Class Tests (Transformations & Hierarchy)" << std::endl;
    std::cout << "  2. Material Class Tests (Colors & Textures)" << std::endl;
    std::cout << "  3. List Class Tests (Scene Graph & Rendering)" << std::endl;
    std::cout << "  4. Hanoi Game Tests (Game Logic & State Management)" << std::endl;
    std::cout << std::endl;
}

/**
 * @brief Main test entry point
 * 
 * Runs all test suites and reports results.
 */
int main(int argc, char* argv[]) {
    // Print welcome message
    printWelcome();
    printTestCategories();
    
    // Reset test counters
    g_testsRun = 0;
    g_testsPassed = 0;
    g_testsFailed = 0;
    
    try {
        
        runAllNodeTests();
  
        runAllMaterialTests();
        
        runAllListTests();
        
        runAllHanoiTests();
        
    } catch (const std::exception& e) {
        std::cerr << COLOR_RED << "\n✗ CRITICAL ERROR: " << COLOR_RESET 
                  << "Test suite crashed!" << std::endl;
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    printTestSummary();
    
    if (g_testsFailed > 0) {
        return 1;
    }
    
    return 0;
}

