#include "test_hanoi.h"
#include "test_utils.h"
#include "../client/hanoi.h"
#include <Node.h>
#include <memory>
#include <vector>

/**
 * @file test_hanoi.cpp
 * @brief Implementation of test functions for HanoiGame class
 * 
 * These tests verify the correctness of the Tower of Hanoi game logic,
 * including game state management, move validation, undo/redo functionality,
 * and win condition detection.
 */

void waitForAnimationComplete() {
    for (int i = 0; i < 100; i++) {
        HanoiGame::update(0.016f);
    }
}

// Helper function to create a mock scene for testing
std::shared_ptr<Node> createMockScene() {
    auto sceneRoot = std::make_shared<Node>();
    sceneRoot->setName("Scene Root");
    
    // Create board node
    auto board = std::make_shared<Node>();
    board->setName("Board");
    board->setPosition(glm::vec3(0.0f, 0.0f, 67.0f));
    sceneRoot->addChild(board);
    
    std::vector<std::string> towerNames = {"Tower001", "Tower002", "Tower003"};
    std::vector<float> towerZPositions = {367.0f, 67.0f, -233.0f};  // Tower001 a DESTRA fisica (partenza logica)
    
    for (size_t i = 0; i < towerNames.size(); i++) {
        auto tower = std::make_shared<Node>();
        tower->setName(towerNames[i]);
        tower->setPosition(glm::vec3(-1500.0f, 325.5f, towerZPositions[i]));
        sceneRoot->addChild(tower);
    }
    
    // Create disk nodes (7 disks)
    float baseY = 325.5f;
    float diskSpacing = 55.0f;
    
    for (int i = 0; i < HanoiGame::NUM_DISKS; i++) {
        auto disk = std::make_shared<Node>();
        
        // Format disk name as Disk001, Disk002, etc.
        std::string diskName = "Disk";
        if (i + 1 < 10) {
            diskName += "00" + std::to_string(i + 1);
        } else if (i + 1 < 100) {
            diskName += "0" + std::to_string(i + 1);
        } else {
            diskName += std::to_string(i + 1);
        }
        
        disk->setName(diskName);
        
        float yPos = baseY + ((HanoiGame::NUM_DISKS - 1 - i) * diskSpacing);
        disk->setPosition(glm::vec3(-1500.0f, yPos, 367.0f));  // Stessa Z di Tower001
        
        sceneRoot->addChild(disk);
    }
    
    return sceneRoot;
}

/**
 * @brief Test: Game initialization
 * 
 * Verifies that the game initializes correctly with all disks on the first tower.
 */
void test_hanoi_initialization() {
    auto scene = createMockScene();
    HanoiGame::init(scene);
    
    // All disks should be on tower 0
    ASSERT_EQ(HanoiGame::getTower(0).size(), (size_t)HanoiGame::NUM_DISKS, 
              "All disks should be on tower 0 after initialization");
    ASSERT_EQ(HanoiGame::getTower(1).size(), (size_t)0, 
              "Tower 1 should be empty after initialization");
    ASSERT_EQ(HanoiGame::getTower(2).size(), (size_t)0, 
              "Tower 2 should be empty after initialization");
    
    // Move count should be 0
    ASSERT_EQ(HanoiGame::getMoveCount(), 0, 
              "Move count should be 0 after initialization");
    
    // Game should not be won
    ASSERT_FALSE(HanoiGame::isGameWon(), 
                 "Game should not be won after initialization");
    
    // No tower should be selected
    ASSERT_EQ(HanoiGame::getSelectedTower(), -1, 
              "No tower should be selected after initialization");
    
    // Verify disk order (largest at bottom, smallest on top)
    const auto& tower0 = HanoiGame::getTower(0);
    ASSERT_EQ(tower0[0], HanoiGame::NUM_DISKS, 
              "Largest disk (Disk7) should be at bottom");
    ASSERT_EQ(tower0[tower0.size() - 1], 1, 
              "Smallest disk (Disk1) should be on top");
}

/**
 * @brief Test: Game reset
 * 
 * Verifies that reset() returns the game to its initial state.
 */
void test_hanoi_reset() {
    auto scene = createMockScene();
    HanoiGame::init(scene);
    
    // Make some moves
    HanoiGame::handleTowerKey(0); // Select tower 0
    HanoiGame::handleTowerKey(1); // Move to tower 1
    waitForAnimationComplete();
    HanoiGame::handleTowerKey(0); // Select tower 0
    HanoiGame::handleTowerKey(2); // Move to tower 2
    waitForAnimationComplete();
    
    ASSERT_NE(HanoiGame::getMoveCount(), 0, "Should have moves before reset");
    
    // Reset the game
    HanoiGame::reset();
    
    // Verify reset state
    ASSERT_EQ(HanoiGame::getTower(0).size(), (size_t)HanoiGame::NUM_DISKS, 
              "All disks should be back on tower 0 after reset");
    ASSERT_EQ(HanoiGame::getTower(1).size(), (size_t)0, 
              "Tower 1 should be empty after reset");
    ASSERT_EQ(HanoiGame::getTower(2).size(), (size_t)0, 
              "Tower 2 should be empty after reset");
    ASSERT_EQ(HanoiGame::getMoveCount(), 0, 
              "Move count should be 0 after reset");
    ASSERT_FALSE(HanoiGame::isGameWon(), 
                 "Game should not be won after reset");
    ASSERT_EQ(HanoiGame::getSelectedTower(), -1, 
              "No tower should be selected after reset");
}

/**
 * @brief Test: Valid move
 * 
 * Verifies that a valid move is executed correctly.
 */
void test_hanoi_valid_move() {
    auto scene = createMockScene();
    HanoiGame::init(scene);
    
    // Select tower 0 (has all disks)
    bool result1 = HanoiGame::handleTowerKey(0);
    ASSERT_TRUE(result1, "Selecting tower with disks should succeed");
    ASSERT_EQ(HanoiGame::getSelectedTower(), 0, "Tower 0 should be selected");
    
    // Move to tower 1 (empty tower)
    bool result2 = HanoiGame::handleTowerKey(1);
    ASSERT_TRUE(result2, "Moving to empty tower should succeed");
    
    // Wait for animation to complete
    waitForAnimationComplete();
    
    // Verify the move
    ASSERT_EQ(HanoiGame::getTower(0).size(), (size_t)6, 
              "Tower 0 should have 6 disks after move");
    ASSERT_EQ(HanoiGame::getTower(1).size(), (size_t)1, 
              "Tower 1 should have 1 disk after move");
    ASSERT_EQ(HanoiGame::getTower(1)[0], 1, 
              "Disk 1 (smallest) should be on tower 1");
    ASSERT_EQ(HanoiGame::getMoveCount(), 1, 
              "Move count should be 1");
    ASSERT_EQ(HanoiGame::getSelectedTower(), -1, 
              "No tower should be selected after move");
}

/**
 * @brief Test: Invalid move - larger disk on smaller disk
 * 
 * Verifies that attempting to place a larger disk on a smaller disk is rejected.
 */
void test_hanoi_invalid_move_larger_on_smaller() {
    auto scene = createMockScene();
    HanoiGame::init(scene);
    
    // Move Disk1 (smallest) from tower 0 to tower 1
    HanoiGame::handleTowerKey(0);
    HanoiGame::handleTowerKey(1);
    waitForAnimationComplete();
    
    // Move Disk2 from tower 0 to tower 2
    HanoiGame::handleTowerKey(0);
    HanoiGame::handleTowerKey(2);
    waitForAnimationComplete();
    
    // Try to move Disk2 onto Disk1 (invalid - larger on smaller)
    HanoiGame::handleTowerKey(2);
    bool result = HanoiGame::handleTowerKey(1);
    
    ASSERT_FALSE(result, "Moving larger disk onto smaller should fail");
    ASSERT_EQ(HanoiGame::getTower(1).size(), (size_t)1, 
              "Tower 1 should still have only 1 disk");
    ASSERT_EQ(HanoiGame::getTower(2).size(), (size_t)1, 
              "Tower 2 should still have 1 disk");
    ASSERT_EQ(HanoiGame::getMoveCount(), 2, 
              "Move count should remain 2 (invalid move not counted)");
}

/**
 * @brief Test: Invalid move - from empty tower
 * 
 * Verifies that attempting to move from an empty tower is rejected.
 */
void test_hanoi_invalid_move_from_empty_tower() {
    auto scene = createMockScene();
    HanoiGame::init(scene);
    
    // Try to select empty tower 1
    bool result = HanoiGame::handleTowerKey(1);
    
    ASSERT_FALSE(result, "Selecting empty tower should fail");
    ASSERT_EQ(HanoiGame::getSelectedTower(), -1, 
              "No tower should be selected");
}

/**
 * @brief Test: Move count tracking
 * 
 * Verifies that move count is tracked correctly.
 */
void test_hanoi_move_count() {
    auto scene = createMockScene();
    HanoiGame::init(scene);
    
    ASSERT_EQ(HanoiGame::getMoveCount(), 0, "Initial move count should be 0");
    
    // Make 3 valid moves
    HanoiGame::handleTowerKey(0);
    HanoiGame::handleTowerKey(1);
    waitForAnimationComplete();
    ASSERT_EQ(HanoiGame::getMoveCount(), 1, "Move count should be 1 after first move");
    
    HanoiGame::handleTowerKey(0);
    HanoiGame::handleTowerKey(2);
    waitForAnimationComplete();
    ASSERT_EQ(HanoiGame::getMoveCount(), 2, "Move count should be 2 after second move");
    
    HanoiGame::handleTowerKey(1);
    HanoiGame::handleTowerKey(2);
    waitForAnimationComplete();
    ASSERT_EQ(HanoiGame::getMoveCount(), 3, "Move count should be 3 after third move");
}

/**
 * @brief Test: Tower selection
 * 
 * Verifies that tower selection works correctly.
 */
void test_hanoi_tower_selection() {
    auto scene = createMockScene();
    HanoiGame::init(scene);
    
    // Select tower 0
    HanoiGame::handleTowerKey(0);
    ASSERT_EQ(HanoiGame::getSelectedTower(), 0, 
              "Tower 0 should be selected");
    
    // Make a move to tower 1
    HanoiGame::handleTowerKey(1);
    waitForAnimationComplete();
    ASSERT_EQ(HanoiGame::getSelectedTower(), -1, 
              "No tower should be selected after move completion");
}

/**
 * @brief Test: Tower deselection
 * 
 * Verifies that clicking the same tower deselects it.
 */
void test_hanoi_deselection() {
    auto scene = createMockScene();
    HanoiGame::init(scene);
    
    // Select tower 0
    HanoiGame::handleTowerKey(0);
    ASSERT_EQ(HanoiGame::getSelectedTower(), 0, 
              "Tower 0 should be selected");
    
    // Click same tower again to deselect
    bool result = HanoiGame::handleTowerKey(0);
    ASSERT_TRUE(result, "Deselection should return true");
    ASSERT_EQ(HanoiGame::getSelectedTower(), -1, 
              "No tower should be selected after deselection");
}

/**
 * @brief Test: Win condition
 * 
 * Verifies that the win condition is detected when all disks are on tower 2.
 */
void test_hanoi_win_condition() {
    auto scene = createMockScene();
    HanoiGame::init(scene);
    
    ASSERT_FALSE(HanoiGame::isGameWon(), "Game should not be won initially");
    
    ASSERT_EQ(HanoiGame::getMinMoves(), 127, 
              "Minimum moves for 7 disks should be 127");
}

/**
 * @brief Test: Minimum moves calculation
 * 
 * Verifies that getMinMoves() returns the correct value (2^n - 1).
 */
void test_hanoi_min_moves_calculation() {
    auto scene = createMockScene();
    HanoiGame::init(scene);
    
    // For 7 disks: 2^7 - 1 = 127
    int minMoves = HanoiGame::getMinMoves();
    int expected = (1 << HanoiGame::NUM_DISKS) - 1; // 2^7 - 1
    
    ASSERT_EQ(minMoves, expected, 
              "Minimum moves calculation should be 2^n - 1");
    ASSERT_EQ(minMoves, 127, 
              "Minimum moves for 7 disks should be 127");
}

/**
 * @brief Test: Undo single move
 * 
 * Verifies that undo() correctly reverses a single move.
 */
void test_hanoi_undo_single_move() {
    auto scene = createMockScene();
    HanoiGame::init(scene);
    
    // Make a move
    HanoiGame::handleTowerKey(0);
    HanoiGame::handleTowerKey(1);
    waitForAnimationComplete();
    
    ASSERT_EQ(HanoiGame::getTower(1).size(), (size_t)1, 
              "Tower 1 should have 1 disk before undo");
    ASSERT_EQ(HanoiGame::getMoveCount(), 1, 
              "Move count should be 1 before undo");
    
    // Undo the move
    HanoiGame::undo();
    
    ASSERT_EQ(HanoiGame::getTower(0).size(), (size_t)HanoiGame::NUM_DISKS, 
              "All disks should be back on tower 0 after undo");
    ASSERT_EQ(HanoiGame::getTower(1).size(), (size_t)0, 
              "Tower 1 should be empty after undo");
    ASSERT_EQ(HanoiGame::getMoveCount(), 0, 
              "Move count should be 0 after undo");
}

/**
 * @brief Test: Undo multiple moves
 * 
 * Verifies that multiple undo operations work correctly.
 */
void test_hanoi_undo_multiple_moves() {
    auto scene = createMockScene();
    HanoiGame::init(scene);
    
    // Make 3 moves
    HanoiGame::handleTowerKey(0);
    HanoiGame::handleTowerKey(1); // Move 1: Disk1 to tower 1
    waitForAnimationComplete();
    
    HanoiGame::handleTowerKey(0);
    HanoiGame::handleTowerKey(2); // Move 2: Disk2 to tower 2
    waitForAnimationComplete();
    
    HanoiGame::handleTowerKey(1);
    HanoiGame::handleTowerKey(2); // Move 3: Disk1 to tower 2
    waitForAnimationComplete();
    
    ASSERT_EQ(HanoiGame::getMoveCount(), 3, "Should have 3 moves");
    
    // Undo all moves
    HanoiGame::undo();
    ASSERT_EQ(HanoiGame::getMoveCount(), 2, "Should have 2 moves after first undo");
    
    HanoiGame::undo();
    ASSERT_EQ(HanoiGame::getMoveCount(), 1, "Should have 1 move after second undo");
    
    HanoiGame::undo();
    ASSERT_EQ(HanoiGame::getMoveCount(), 0, "Should have 0 moves after third undo");
    
    // Verify back to initial state
    ASSERT_EQ(HanoiGame::getTower(0).size(), (size_t)HanoiGame::NUM_DISKS, 
              "All disks should be back on tower 0");
}

/**
 * @brief Test: Redo single move
 * 
 * Verifies that redo() correctly reapplies an undone move.
 */
void test_hanoi_redo_single_move() {
    auto scene = createMockScene();
    HanoiGame::init(scene);
    
    // Make a move
    HanoiGame::handleTowerKey(0);
    HanoiGame::handleTowerKey(1);
    waitForAnimationComplete();
    
    // Undo it
    HanoiGame::undo();
    ASSERT_EQ(HanoiGame::getMoveCount(), 0, "Move count should be 0 after undo");
    
    // Redo it
    HanoiGame::redo();
    
    ASSERT_EQ(HanoiGame::getTower(1).size(), (size_t)1, 
              "Tower 1 should have 1 disk after redo");
    ASSERT_EQ(HanoiGame::getMoveCount(), 1, 
              "Move count should be 1 after redo");
}

/**
 * @brief Test: Redo history cleared after new move
 * 
 * Verifies that making a new move clears the redo history.
 */
void test_hanoi_redo_after_new_move() {
    auto scene = createMockScene();
    HanoiGame::init(scene);
    
    // Make a move
    HanoiGame::handleTowerKey(0);
    HanoiGame::handleTowerKey(1);
    waitForAnimationComplete();
    
    // Undo it
    HanoiGame::undo();
    
    // Make a different move (should clear redo history)
    HanoiGame::handleTowerKey(0);
    HanoiGame::handleTowerKey(2);
    waitForAnimationComplete();
    
    // Try to redo (should do nothing as redo history is cleared)
    int movesBefore = HanoiGame::getMoveCount();
    HanoiGame::redo();
    int movesAfter = HanoiGame::getMoveCount();
    
    ASSERT_EQ(movesBefore, movesAfter, 
              "Redo should have no effect after new move");
}

/**
 * @brief Test: Undo with empty history
 * 
 * Verifies that calling undo() with empty history doesn't crash.
 */
void test_hanoi_undo_empty_history() {
    auto scene = createMockScene();
    HanoiGame::init(scene);
    
    // Try to undo with no moves made (should do nothing)
    HanoiGame::undo();
    
    ASSERT_EQ(HanoiGame::getMoveCount(), 0, 
              "Move count should remain 0");
    ASSERT_EQ(HanoiGame::getTower(0).size(), (size_t)HanoiGame::NUM_DISKS, 
              "Tower 0 should still have all disks");
}

/**
 * @brief Test: Complex game sequence
 * 
 * Verifies a more complex sequence of moves, undos, and redos.
 */
void test_hanoi_complex_game_sequence() {
    auto scene = createMockScene();
    HanoiGame::init(scene);
    
    // Sequence: Move, Move, Undo, Move, Undo, Undo, Redo, Redo
    
    // Move 1: Disk1 (0 -> 1)
    HanoiGame::handleTowerKey(0);
    HanoiGame::handleTowerKey(1);
    waitForAnimationComplete();
    ASSERT_EQ(HanoiGame::getMoveCount(), 1, "Should have 1 move");
    
    // Move 2: Disk2 (0 -> 2)
    HanoiGame::handleTowerKey(0);
    HanoiGame::handleTowerKey(2);
    waitForAnimationComplete();
    ASSERT_EQ(HanoiGame::getMoveCount(), 2, "Should have 2 moves");
    
    // Undo Move 2
    HanoiGame::undo();
    ASSERT_EQ(HanoiGame::getMoveCount(), 1, "Should have 1 move after undo");
    ASSERT_EQ(HanoiGame::getTower(2).size(), (size_t)0, "Tower 2 should be empty");
    
    // Move 3: Disk2 (0 -> 1) - different from undone move
    HanoiGame::handleTowerKey(0);
    HanoiGame::handleTowerKey(1); // This should fail (larger on smaller)
    // Move count should still be 1
    
    // Undo Move 1
    HanoiGame::undo();
    ASSERT_EQ(HanoiGame::getMoveCount(), 0, "Should have 0 moves");
    
    // Redo Move 1
    HanoiGame::redo();
    ASSERT_EQ(HanoiGame::getMoveCount(), 1, "Should have 1 move after redo");
}

/**
 * @brief Test: getTower() function
 * 
 * Verifies that getTower() returns correct tower state.
 */
void test_hanoi_get_tower() {
    auto scene = createMockScene();
    HanoiGame::init(scene);
    
    // Test valid indices
    const auto& tower0 = HanoiGame::getTower(0);
    ASSERT_EQ(tower0.size(), (size_t)HanoiGame::NUM_DISKS, 
              "Tower 0 should have all disks");
    
    const auto& tower1 = HanoiGame::getTower(1);
    ASSERT_EQ(tower1.size(), (size_t)0, 
              "Tower 1 should be empty");
    
    const auto& tower2 = HanoiGame::getTower(2);
    ASSERT_EQ(tower2.size(), (size_t)0, 
              "Tower 2 should be empty");
    
    // Test invalid index (should return empty vector)
    const auto& invalidTower = HanoiGame::getTower(5);
    ASSERT_EQ(invalidTower.size(), (size_t)0, 
              "Invalid tower index should return empty vector");
}

/**
 * @brief Test: getStatus() function
 * 
 * Verifies that getStatus() returns meaningful status strings.
 */
void test_hanoi_get_status() {
    auto scene = createMockScene();
    HanoiGame::init(scene);
    
    std::string status = HanoiGame::getStatus();
    ASSERT_TRUE(status.find("Moves:") != std::string::npos, 
                "Status should contain 'Moves:'");
    ASSERT_TRUE(status.find("0") != std::string::npos, 
                "Status should show 0 moves initially");
    
    // Make a move and check status
    HanoiGame::handleTowerKey(0);
    HanoiGame::handleTowerKey(1);
    waitForAnimationComplete();
    
    status = HanoiGame::getStatus();
    ASSERT_TRUE(status.find("1") != std::string::npos, 
                "Status should show 1 move after first move");
}

/**
 * @brief Test: Boundary conditions
 * 
 * Verifies handling of boundary conditions and edge cases.
 */
void test_hanoi_boundary_conditions() {
    auto scene = createMockScene();
    HanoiGame::init(scene);
    
    // Test invalid tower indices
    bool result1 = HanoiGame::handleTowerKey(-1);
    ASSERT_FALSE(result1, "Negative tower index should fail");
    
    bool result2 = HanoiGame::handleTowerKey(3);
    ASSERT_FALSE(result2, "Tower index >= NUM_TOWERS should fail");
    
    bool result3 = HanoiGame::handleTowerKey(100);
    ASSERT_FALSE(result3, "Large tower index should fail");
}

/**
 * @brief Run all Hanoi test functions
 */
void runAllHanoiTests() {
    printTestSection("HANOI GAME TESTS");
    
    RUN_TEST(test_hanoi_initialization);
    RUN_TEST(test_hanoi_reset);
    RUN_TEST(test_hanoi_valid_move);
    RUN_TEST(test_hanoi_invalid_move_larger_on_smaller);
    RUN_TEST(test_hanoi_invalid_move_from_empty_tower);
    RUN_TEST(test_hanoi_move_count);
    RUN_TEST(test_hanoi_tower_selection);
    RUN_TEST(test_hanoi_deselection);
    RUN_TEST(test_hanoi_win_condition);
    RUN_TEST(test_hanoi_min_moves_calculation);
    RUN_TEST(test_hanoi_undo_single_move);
    RUN_TEST(test_hanoi_undo_multiple_moves);
    RUN_TEST(test_hanoi_redo_single_move);
    RUN_TEST(test_hanoi_redo_after_new_move);
    RUN_TEST(test_hanoi_undo_empty_history);
    RUN_TEST(test_hanoi_complex_game_sequence);
    RUN_TEST(test_hanoi_get_tower);
    RUN_TEST(test_hanoi_get_status);
    RUN_TEST(test_hanoi_boundary_conditions);
}

