#pragma once

/**
 * @file test_node.h
 * @brief Test suite for Node class
 * 
 * This file contains test functions for testing the Node class functionality,
 * including transformations, hierarchy management, and matrix operations.
 */

// Test function declarations
void test_node_creation();
void test_node_position();
void test_node_rotation();
void test_node_scale();
void test_node_local_matrix();
void test_node_world_matrix();
void test_node_hierarchy_simple();
void test_node_hierarchy_complex();
void test_node_add_child();
void test_node_remove_all_children();
void test_node_priority();
void test_node_base_matrix();
void test_node_world_matrix_with_parent();
void test_node_multiple_children();
void test_node_transformation_composition();

// Run all Node tests
void runAllNodeTests();

