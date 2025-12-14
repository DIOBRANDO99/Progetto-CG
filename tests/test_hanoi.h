#pragma once

/**
 * @file test_hanoi.h
 * @brief Test suite for HanoiGame class
 * 
 * This file contains all test functions for testing the Tower of Hanoi game logic,
 * including initialization, move validation, undo/redo, and win conditions.
 */

// Test function declarations
void test_hanoi_initialization();
void test_hanoi_reset();
void test_hanoi_valid_move();
void test_hanoi_invalid_move_larger_on_smaller();
void test_hanoi_invalid_move_from_empty_tower();
void test_hanoi_move_count();
void test_hanoi_tower_selection();
void test_hanoi_deselection();
void test_hanoi_win_condition();
void test_hanoi_min_moves_calculation();
void test_hanoi_undo_single_move();
void test_hanoi_undo_multiple_moves();
void test_hanoi_redo_single_move();
void test_hanoi_redo_after_new_move();
void test_hanoi_undo_empty_history();
void test_hanoi_complex_game_sequence();
void test_hanoi_get_tower();
void test_hanoi_get_status();
void test_hanoi_boundary_conditions();

// Run all Hanoi tests
void runAllHanoiTests();

