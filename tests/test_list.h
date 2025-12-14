#pragma once

/**
 * @file test_list.h
 * @brief Test suite for List class
 * 
 * This file contains test functions for testing the List class functionality,
 * including list management, sorting, and the recursive pass function.
 */

// Test function declarations
void test_list_initialization();
void test_list_get_set_rendering();
void test_list_pass_single_node();
void test_list_pass_with_children();
void test_list_pass_complex_hierarchy();
void test_list_sorting_by_priority();
void test_list_empty_list();
void test_list_matrix_multiplication();

// Run all List tests
void runAllListTests();

