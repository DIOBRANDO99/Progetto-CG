#include "test_node.h"
#include "test_utils.h"
#include "../engine/node.h"
#include <memory>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

/**
 * @file test_node.cpp
 * @brief Implementation of test functions for Node class
 * 
 * These tests verify the correctness of the Node class operations,
 * including transformations, hierarchy management, and matrix calculations.
 */

/**
 * @brief Test: Node creation
 * 
 * Verifies that a Node can be created with default values.
 */
void test_node_creation() {
    auto node = std::make_shared<Node>();
    
    ASSERT_TRUE(node != nullptr, "Node should be created successfully");
    
    // Check default values
    glm::vec3 pos = node->getPosition();
    ASSERT_VEC3_EQ(pos, glm::vec3(0.0f, 0.0f, 0.0f), 0.001f, 
                   "Default position should be (0,0,0)");
    
    glm::vec3 rot = node->getRotation();
    ASSERT_VEC3_EQ(rot, glm::vec3(0.0f, 0.0f, 0.0f), 0.001f, 
                   "Default rotation should be (0,0,0)");
    
    glm::vec3 scale = node->getScale();
    ASSERT_VEC3_EQ(scale, glm::vec3(1.0f, 1.0f, 1.0f), 0.001f, 
                   "Default scale should be (1,1,1)");
    
    ASSERT_EQ(node->getPriority(), 0, 
              "Default priority should be 0");
}

/**
 * @brief Test: Node position
 * 
 * Verifies that position can be set and retrieved correctly.
 */
void test_node_position() {
    auto node = std::make_shared<Node>();
    
    glm::vec3 testPos(10.0f, 20.0f, 30.0f);
    node->setPosition(testPos);
    
    glm::vec3 retrievedPos = node->getPosition();
    ASSERT_VEC3_EQ(retrievedPos, testPos, 0.001f, 
                   "Retrieved position should match set position");
}

/**
 * @brief Test: Node rotation
 * 
 * Verifies that rotation can be set and retrieved correctly.
 */
void test_node_rotation() {
    auto node = std::make_shared<Node>();
    
    glm::vec3 testRot(45.0f, 90.0f, 180.0f);
    node->setRotation(testRot);
    
    glm::vec3 retrievedRot = node->getRotation();
    ASSERT_VEC3_EQ(retrievedRot, testRot, 0.001f, 
                   "Retrieved rotation should match set rotation");
}

/**
 * @brief Test: Node scale
 * 
 * Verifies that scale can be set and retrieved correctly.
 */
void test_node_scale() {
    auto node = std::make_shared<Node>();
    
    glm::vec3 testScale(2.0f, 3.0f, 4.0f);
    node->setScale(testScale);
    
    glm::vec3 retrievedScale = node->getScale();
    ASSERT_VEC3_EQ(retrievedScale, testScale, 0.001f, 
                   "Retrieved scale should match set scale");
}

/**
 * @brief Test: Local matrix
 * 
 * Verifies that the local transformation matrix is computed correctly.
 */
void test_node_local_matrix() {
    auto node = std::make_shared<Node>();
    
    // Set a simple translation
    node->setPosition(glm::vec3(10.0f, 20.0f, 30.0f));
    
    glm::mat4 localMatrix = node->getLocalMatrix();
    
    // Check that the translation is correct in the matrix
    ASSERT_FLOAT_EQ(localMatrix[3][0], 10.0f, 0.001f, 
                    "Local matrix X translation should be 10");
    ASSERT_FLOAT_EQ(localMatrix[3][1], 20.0f, 0.001f, 
                    "Local matrix Y translation should be 20");
    ASSERT_FLOAT_EQ(localMatrix[3][2], 30.0f, 0.001f, 
                    "Local matrix Z translation should be 30");
}

/**
 * @brief Test: World matrix without parent
 * 
 * Verifies that world matrix equals local matrix when there's no parent.
 */
void test_node_world_matrix() {
    auto node = std::make_shared<Node>();
    node->setPosition(glm::vec3(5.0f, 10.0f, 15.0f));
    
    glm::mat4 identity(1.0f);
    glm::mat4 worldMatrix = node->getWorldMatrix(identity);
    glm::mat4 localMatrix = node->getLocalMatrix();
    
    ASSERT_MAT4_EQ(worldMatrix, localMatrix, 0.001f, 
                   "World matrix should equal local matrix when parent is identity");
}

/**
 * @brief Test: Simple hierarchy
 * 
 * Verifies that parent-child relationship works correctly.
 */
void test_node_hierarchy_simple() {
    auto parent = std::make_shared<Node>();
    auto child = std::make_shared<Node>();
    
    parent->addChild(child);
    
    // Check that child was added
    auto& children = parent->getChildren();
    ASSERT_EQ(children.size(), (size_t)1, 
              "Parent should have 1 child");
    ASSERT_EQ(children[0], child, 
              "Child should be the added node");
    
    // Check that parent reference is set
    auto childParent = child->getParent();
    ASSERT_EQ(childParent, parent, 
              "Child's parent should be set correctly");
}

/**
 * @brief Test: Complex hierarchy
 * 
 * Verifies that multi-level hierarchy works correctly.
 */
void test_node_hierarchy_complex() {
    auto root = std::make_shared<Node>();
    auto child1 = std::make_shared<Node>();
    auto child2 = std::make_shared<Node>();
    auto grandchild = std::make_shared<Node>();
    
    root->addChild(child1);
    root->addChild(child2);
    child1->addChild(grandchild);
    
    // Verify root's children
    auto& rootChildren = root->getChildren();
    ASSERT_EQ(rootChildren.size(), (size_t)2, 
              "Root should have 2 children");
    
    // Verify child1's children
    auto& child1Children = child1->getChildren();
    ASSERT_EQ(child1Children.size(), (size_t)1, 
              "Child1 should have 1 child");
    ASSERT_EQ(child1Children[0], grandchild, 
              "Grandchild should be child of child1");
    
    // Verify child2 has no children
    auto& child2Children = child2->getChildren();
    ASSERT_EQ(child2Children.size(), (size_t)0, 
              "Child2 should have no children");
}

/**
 * @brief Test: Add multiple children
 * 
 * Verifies that multiple children can be added to a node.
 */
void test_node_add_child() {
    auto parent = std::make_shared<Node>();
    
    auto child1 = std::make_shared<Node>();
    auto child2 = std::make_shared<Node>();
    auto child3 = std::make_shared<Node>();
    
    parent->addChild(child1);
    parent->addChild(child2);
    parent->addChild(child3);
    
    auto& children = parent->getChildren();
    ASSERT_EQ(children.size(), (size_t)3, 
              "Parent should have 3 children");
    
    // Verify all children are present
    ASSERT_EQ(children[0], child1, "First child should be child1");
    ASSERT_EQ(children[1], child2, "Second child should be child2");
    ASSERT_EQ(children[2], child3, "Third child should be child3");
}

/**
 * @brief Test: Remove all children
 * 
 * Verifies that removeAllChildren() works correctly.
 */
void test_node_remove_all_children() {
    auto parent = std::make_shared<Node>();
    
    auto child1 = std::make_shared<Node>();
    auto child2 = std::make_shared<Node>();
    
    parent->addChild(child1);
    parent->addChild(child2);
    
    ASSERT_EQ(parent->getChildren().size(), (size_t)2, 
              "Should have 2 children before removal");
    
    parent->removeAllChildren();
    
    ASSERT_EQ(parent->getChildren().size(), (size_t)0, 
              "Should have 0 children after removal");
    
}

/**
 * @brief Test: Node priority
 * 
 * Verifies that priority can be set and retrieved.
 */
void test_node_priority() {
    auto node = std::make_shared<Node>();
    
    ASSERT_EQ(node->getPriority(), 0, 
              "Default priority should be 0");
    
    node->setPriority(100);
    ASSERT_EQ(node->getPriority(), 100, 
              "Priority should be 100 after setting");
    
    node->setPriority(-50);
    ASSERT_EQ(node->getPriority(), -50, 
              "Priority can be negative");
}

/**
 * @brief Test: Base matrix
 * 
 * Verifies that setBaseMatrix() and getLocalMatrix() work together.
 */
void test_node_base_matrix() {
    auto node = std::make_shared<Node>();
    
    // Create a custom transformation matrix
    glm::mat4 customMatrix(1.0f);
    customMatrix[3][0] = 100.0f; // X translation
    customMatrix[3][1] = 200.0f; // Y translation
    customMatrix[3][2] = 300.0f; // Z translation
    
    node->setBaseMatrix(customMatrix);
    
    glm::mat4 retrievedMatrix = node->getLocalMatrix();
    
    ASSERT_MAT4_EQ(retrievedMatrix, customMatrix, 0.001f, 
                   "Retrieved matrix should match set base matrix");
}

/**
 * @brief Test: World matrix with parent transformation
 * 
 * Verifies that world matrix correctly combines parent and local transformations.
 */
void test_node_world_matrix_with_parent() {
    auto parent = std::make_shared<Node>();
    auto child = std::make_shared<Node>();
    
    // Set transformations
    parent->setPosition(glm::vec3(10.0f, 0.0f, 0.0f));
    child->setPosition(glm::vec3(5.0f, 0.0f, 0.0f));
    
    parent->addChild(child);
    
    // Calculate child's world matrix
    glm::mat4 parentWorld = parent->getWorldMatrix(glm::mat4(1.0f));
    glm::mat4 childWorld = child->getWorldMatrix(parentWorld);
    
    // Child's world position should be (15, 0, 0) = parent(10) + child(5)
    float worldX = childWorld[3][0];
    ASSERT_FLOAT_EQ(worldX, 15.0f, 0.001f, 
                    "Child's world X position should be 15 (parent 10 + local 5)");
}

/**
 * @brief Test: Multiple children transformations
 * 
 * Verifies that multiple children have independent transformations.
 */
void test_node_multiple_children() {
    auto parent = std::make_shared<Node>();
    parent->setPosition(glm::vec3(10.0f, 0.0f, 0.0f));
    
    auto child1 = std::make_shared<Node>();
    child1->setPosition(glm::vec3(5.0f, 0.0f, 0.0f));
    
    auto child2 = std::make_shared<Node>();
    child2->setPosition(glm::vec3(0.0f, 5.0f, 0.0f));
    
    parent->addChild(child1);
    parent->addChild(child2);
    
    // Each child should have independent transformations
    glm::vec3 child1Pos = child1->getPosition();
    glm::vec3 child2Pos = child2->getPosition();
    
    ASSERT_VEC3_EQ(child1Pos, glm::vec3(5.0f, 0.0f, 0.0f), 0.001f, 
                   "Child1 position should be independent");
    ASSERT_VEC3_EQ(child2Pos, glm::vec3(0.0f, 5.0f, 0.0f), 0.001f, 
                   "Child2 position should be independent");
}

/**
 * @brief Test: Transformation composition
 * 
 * Verifies that position, rotation, and scale compose correctly.
 */
void test_node_transformation_composition() {
    auto node = std::make_shared<Node>();
    
    // Set all transformation components
    node->setPosition(glm::vec3(10.0f, 20.0f, 30.0f));
    node->setRotation(glm::vec3(0.0f, 90.0f, 0.0f)); // 90 degrees around Y
    node->setScale(glm::vec3(2.0f, 2.0f, 2.0f));
    
    glm::mat4 localMatrix = node->getLocalMatrix();
    
    // Verify translation component
    ASSERT_FLOAT_EQ(localMatrix[3][0], 10.0f, 0.001f, 
                    "X translation should be 10");
    ASSERT_FLOAT_EQ(localMatrix[3][1], 20.0f, 0.001f, 
                    "Y translation should be 20");
    ASSERT_FLOAT_EQ(localMatrix[3][2], 30.0f, 0.001f, 
                    "Z translation should be 30");
    
    // The matrix should not be identity
    glm::mat4 identity(1.0f);
    ASSERT_FALSE(mat4Equals(localMatrix, identity, 0.001f), 
                 "Transformed matrix should not be identity");
}

/**
 * @brief Run all Node test functions
 */
void runAllNodeTests() {
    printTestSection("NODE CLASS TESTS");
    
    RUN_TEST(test_node_creation);
    RUN_TEST(test_node_position);
    RUN_TEST(test_node_rotation);
    RUN_TEST(test_node_scale);
    RUN_TEST(test_node_local_matrix);
    RUN_TEST(test_node_world_matrix);
    RUN_TEST(test_node_hierarchy_simple);
    RUN_TEST(test_node_hierarchy_complex);
    RUN_TEST(test_node_add_child);
    RUN_TEST(test_node_remove_all_children);
    RUN_TEST(test_node_priority);
    RUN_TEST(test_node_base_matrix);
    RUN_TEST(test_node_world_matrix_with_parent);
    RUN_TEST(test_node_multiple_children);
    RUN_TEST(test_node_transformation_composition);
}

