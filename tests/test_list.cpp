#include "test_list.h"
#include "test_utils.h"
#include "../engine/list.h"
#include "../engine/node.h"
#include "../engine/mesh.h"
#include "../engine/camera.h"
#include <memory>
#include <glm/glm.hpp>

/**
 * @file test_list.cpp
 * @brief Implementation of test functions for List class
 * 
 * These tests verify the correctness of the List class operations,
 * including scene graph traversal, matrix transformations, and priority sorting.
 */

/**
 * @brief Test: List initialization
 * 
 * Verifies that a List can be created and initialized properly.
 */
void test_list_initialization() {
    List list;
    
    auto& renderList = list.getListRendering();
    ASSERT_EQ(renderList.size(), (size_t)0, 
              "Newly created list should be empty");
}

/**
 * @brief Test: Get and set rendering list
 * 
 * Verifies that the rendering list can be set and retrieved.
 */
void test_list_get_set_rendering() {
    List list;
    
    // Create a simple list with one node
    auto node = std::make_shared<Node>();
    glm::mat4 identity(1.0f);
    
    std::vector<std::pair<std::shared_ptr<Node>, glm::mat4>> testList;
    testList.push_back(std::make_pair(node, identity));
    
    // Set the list
    list.setListRendering(testList);
    
    // Get and verify
    auto& retrievedList = list.getListRendering();
    ASSERT_EQ(retrievedList.size(), (size_t)1, 
              "Retrieved list should have 1 element");
    ASSERT_EQ(retrievedList[0].first, node, 
              "Retrieved node should match original");
    ASSERT_MAT4_EQ(retrievedList[0].second, identity, 0.001f, 
                   "Retrieved matrix should be identity");
}

/**
 * @brief Test: Pass function with single node
 * 
 * Verifies that List::pass() works correctly with a single node.
 */
void test_list_pass_single_node() {
    auto root = std::make_shared<Node>();
    root->setPosition(glm::vec3(1.0f, 2.0f, 3.0f));
    
    glm::mat4 parentMatrix(1.0f); // Identity
    
    auto result = List::pass(root, parentMatrix);
    
    ASSERT_EQ(result.size(), (size_t)1, 
              "Pass should return 1 element for single node");
    ASSERT_EQ(result[0].first, root, 
              "Returned node should be the root");
    
    // The world matrix should be parentMatrix * localMatrix
    glm::mat4 expectedMatrix = parentMatrix * root->getLocalMatrix();
    ASSERT_MAT4_EQ(result[0].second, expectedMatrix, 0.001f, 
                   "World matrix should be correct");
}

/**
 * @brief Test: Pass function with children
 * 
 * Verifies that List::pass() correctly traverses a node hierarchy.
 */
void test_list_pass_with_children() {
    // Create parent node
    auto parent = std::make_shared<Node>();
    parent->setPosition(glm::vec3(10.0f, 0.0f, 0.0f));
    
    // Create child nodes
    auto child1 = std::make_shared<Node>();
    child1->setPosition(glm::vec3(5.0f, 0.0f, 0.0f));
    
    auto child2 = std::make_shared<Node>();
    child2->setPosition(glm::vec3(0.0f, 5.0f, 0.0f));
    
    // Build hierarchy
    parent->addChild(child1);
    parent->addChild(child2);
    
    glm::mat4 parentMatrix(1.0f); // Identity
    
    auto result = List::pass(parent, parentMatrix);
    
    ASSERT_EQ(result.size(), (size_t)3, 
              "Pass should return 3 elements (parent + 2 children)");
    
    // Verify parent
    ASSERT_EQ(result[0].first, parent, 
              "First element should be parent");
    
    // Verify children are in the list
    bool foundChild1 = false;
    bool foundChild2 = false;
    
    for (const auto& pair : result) {
        if (pair.first == child1) foundChild1 = true;
        if (pair.first == child2) foundChild2 = true;
    }
    
    ASSERT_TRUE(foundChild1, "Child1 should be in result list");
    ASSERT_TRUE(foundChild2, "Child2 should be in result list");
}

/**
 * @brief Test: Pass function with complex hierarchy
 * 
 * Verifies that List::pass() works with a deeper hierarchy.
 */
void test_list_pass_complex_hierarchy() {
    // Create a 3-level hierarchy
    auto root = std::make_shared<Node>();
    root->setPosition(glm::vec3(1.0f, 0.0f, 0.0f));
    
    auto level1_child1 = std::make_shared<Node>();
    level1_child1->setPosition(glm::vec3(2.0f, 0.0f, 0.0f));
    
    auto level1_child2 = std::make_shared<Node>();
    level1_child2->setPosition(glm::vec3(3.0f, 0.0f, 0.0f));
    
    auto level2_child = std::make_shared<Node>();
    level2_child->setPosition(glm::vec3(4.0f, 0.0f, 0.0f));
    
    // Build hierarchy
    root->addChild(level1_child1);
    root->addChild(level1_child2);
    level1_child1->addChild(level2_child);
    
    glm::mat4 parentMatrix(1.0f);
    
    auto result = List::pass(root, parentMatrix);
    
    ASSERT_EQ(result.size(), (size_t)4, 
              "Pass should return 4 elements (root + 2 children + 1 grandchild)");
    
    // Verify all nodes are present
    int nodeCount = 0;
    for (const auto& pair : result) {
        if (pair.first == root) nodeCount++;
        if (pair.first == level1_child1) nodeCount++;
        if (pair.first == level1_child2) nodeCount++;
        if (pair.first == level2_child) nodeCount++;
    }
    
    ASSERT_EQ(nodeCount, 4, 
              "All 4 nodes should be in the result");
}

/**
 * @brief Test: Sorting by priority
 * 
 * Verifies that sortListRendering() correctly sorts nodes by priority.
 */
void test_list_sorting_by_priority() {
    List list;
    
    auto meshNode = std::make_shared<Mesh>();
    meshNode->setPriority(0);
    
    auto node1 = std::make_shared<Node>();
    node1->setPriority(50);
    
    auto node2 = std::make_shared<Node>();
    node2->setPriority(100);
    
    glm::mat4 identity(1.0f);
    
    // Add nodes in random order
    std::vector<std::pair<std::shared_ptr<Node>, glm::mat4>> testList;
    testList.push_back(std::make_pair(meshNode, identity));      // priority 0
    testList.push_back(std::make_pair(node2, identity));         // priority 100
    testList.push_back(std::make_pair(node1, identity));         // priority 50
    
    list.setListRendering(testList);
    
    // Sort the list
    list.sortListRendering();
    
    auto& sortedList = list.getListRendering();
    
    // After sorting, highest priority should be first
    ASSERT_EQ(sortedList[0].first->getPriority(), 100, 
              "First element should have priority 100");
    ASSERT_EQ(sortedList[1].first->getPriority(), 50, 
              "Second element should have priority 50");
    ASSERT_EQ(sortedList[2].first->getPriority(), 0, 
              "Third element should have priority 0");
}

/**
 * @brief Test: Empty list operations
 * 
 * Verifies that operations on empty lists work correctly.
 */
void test_list_empty_list() {
    List list;
    
    // Sort empty list (should not crash)
    list.sortListRendering();
    
    auto& renderList = list.getListRendering();
    ASSERT_EQ(renderList.size(), (size_t)0, 
              "List should still be empty after sorting");
    
    // Get list from empty list (should not crash)
    auto emptyVec = list.getListRendering();
    ASSERT_EQ(emptyVec.size(), (size_t)0, 
              "Retrieved list should be empty");
}

/**
 * @brief Test: Matrix multiplication in pass
 * 
 * Verifies that transformation matrices are correctly multiplied in the hierarchy.
 */
void test_list_matrix_multiplication() {
    // Create parent with translation
    auto parent = std::make_shared<Node>();
    parent->setPosition(glm::vec3(10.0f, 0.0f, 0.0f));
    
    // Create child with translation
    auto child = std::make_shared<Node>();
    child->setPosition(glm::vec3(5.0f, 0.0f, 0.0f));
    
    parent->addChild(child);
    
    // Parent matrix with translation
    glm::mat4 parentWorldMatrix(1.0f);
    parentWorldMatrix[3][0] = 20.0f; // Translate by 20 in X
    
    auto result = List::pass(parent, parentWorldMatrix);
    
    ASSERT_EQ(result.size(), (size_t)2, 
              "Should have 2 nodes in result");
    
    glm::mat4 expectedParentWorld = parentWorldMatrix * parent->getLocalMatrix();
    ASSERT_MAT4_EQ(result[0].second, expectedParentWorld, 0.001f, 
                   "Parent world matrix should be correct");
    
    glm::mat4 expectedChildWorld = parentWorldMatrix * parent->getLocalMatrix() * child->getLocalMatrix();
    ASSERT_MAT4_EQ(result[1].second, expectedChildWorld, 0.001f, 
                   "Child world matrix should accumulate transformations");
}

/**
 * @brief Run all List test functions
 */
void runAllListTests() {
    printTestSection("LIST CLASS TESTS");
    
    RUN_TEST(test_list_initialization);
    RUN_TEST(test_list_get_set_rendering);
    RUN_TEST(test_list_pass_single_node);
    RUN_TEST(test_list_pass_with_children);
    RUN_TEST(test_list_pass_complex_hierarchy);
    RUN_TEST(test_list_sorting_by_priority);
    RUN_TEST(test_list_empty_list);
    RUN_TEST(test_list_matrix_multiplication);
}

