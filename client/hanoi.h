#pragma once

#include <vector>
#include <memory>
#include <string>
#include <glm/glm.hpp>

// Forward declaration
class Node;

/**
 * @class HanoiGame
 * @brief Manages the logic and state of the Tower of Hanoi puzzle game.
 * 
 * This class handles a classic Tower of Hanoi puzzle with 7 disks (Disk1 is the smallest,
 * Disk7 is the largest) and 3 towers. The game allows players to move disks between towers
 * following the rule that a larger disk cannot be placed on top of a smaller one.
 * 
 * The game features:
 * - Animated disk movements with smooth transitions
 * - Undo/Redo functionality for move history
 * - Win condition detection
 * - Real-time position updates and animations
 * 
 * Controls:
 * - Press keys 1, 2, 3 to select a tower
 * - First selection: picks the top disk from the selected tower
 * - Second selection: moves the selected disk to the target tower
 * 
 * @note The game requires initialization with scene nodes before use.
 */
class HanoiGame {
public:
    static const int NUM_DISKS = 7;   ///< Total number of disks in the game.
    static const int NUM_TOWERS = 3;  ///< Total number of towers in the game.
    
    /**
     * @brief Initializes the game with scene nodes.
     * 
     * This method searches for disk nodes in the scene, configures their initial positions,
     * and sets up the game state with all disks on the first tower.
     * 
     * @param sceneRoot The root node of the scene containing disk and board nodes.
     */
    static void init(std::shared_ptr<Node> sceneRoot);
    
    /**
     * @brief Resets the game to its initial state.
     * 
     * Clears all moves, resets the move counter, and places all disks back on the first tower.
     * Also clears the undo/redo history.
     */
    static void reset();
    
    /**
     * @brief Undoes the last move.
     * 
     * Reverses the most recent disk movement and restores the previous game state.
     * The undone move is added to the redo history.
     */
    static void undo();
    
    /**
     * @brief Redoes the last undone move.
     * 
     * Reapplies the most recently undone move and updates the game state accordingly.
     */
    static void redo();
    
    /**
     * @brief Handles tower selection via keyboard input.
     * 
     * This method processes tower selection (keys 1, 2, 3). On first selection, it picks
     * the top disk from the selected tower. On second selection, it attempts to move
     * the selected disk to the target tower.
     * 
     * @param towerIndex The index of the tower (0-2) corresponding to keys 1, 2, 3.
     * @return `true` if the game state changed, `false` otherwise.
     */
    static bool handleTowerKey(int towerIndex);
    
    /**
     * @brief Updates disk positions and animations.
     * 
     * This method should be called every frame to update ongoing disk animations
     * and ensure smooth movement transitions.
     * 
     * @param deltaTime The time elapsed since the last update (in seconds).
     */
    static void update(float deltaTime);
    
    /**
     * @brief Checks if the game has been won.
     * @return `true` if all disks are on the third tower, `false` otherwise.
     */
    static bool isGameWon();
    
    /**
     * @brief Gets the current number of moves made.
     * @return The total number of moves performed since the game started or was reset.
     */
    static int getMoveCount();
    
    /**
     * @brief Gets the minimum number of moves required to solve the puzzle.
     * @return The theoretical minimum number of moves (2^NUM_DISKS - 1 = 127).
     */
    static int getMinMoves();
    
    /**
     * @brief Gets the currently selected tower index.
     * @return The index of the selected tower (0-2), or -1 if no tower is selected.
     */
    static int getSelectedTower();
    
    /**
     * @brief Gets a formatted status string describing the current game state.
     * @return A string containing move count, win status, and selected tower information.
     */
    static std::string getStatus();
    
    /**
     * @brief Gets the disks on a specific tower.
     * @param index The tower index (0-2).
     * @return A const reference to the vector of disk numbers on the specified tower.
     */
    static const std::vector<int>& getTower(int index);
    
    /**
     * @brief Prints the current game state to the console.
     * 
     * Outputs the contents of each tower, move count, and win status.
     */
    static void printState();
    
    /**
     * @brief Prints the 3D positions of all disks to the console (debug function).
     */
    static void printAllDiskPositions(); 
    
private:
    /**
     * @struct Move
     * @brief Represents a single disk move in the game.
     */
    struct Move {
        int diskNum;      ///< The disk number being moved (1-7).
        int fromTower;    ///< The source tower index (0-2).
        int toTower;      ///< The destination tower index (0-2).
    };
    
    static std::vector<int> towers[NUM_TOWERS];  ///< Array of vectors, each containing disk numbers (1-7) on that tower.
    static int selectedTower;       ///< Currently selected tower index (-1 if none).
    static int moveCount;           ///< Total number of moves made.
    static bool gameWon;            ///< Flag indicating if the game has been won.
    
    static std::vector<Move> moveHistory;     ///< History of all moves made (for undo functionality).
    static std::vector<Move> redoHistory;     ///< History of undone moves (for redo functionality).
    
    static std::shared_ptr<Node> diskNodes[NUM_DISKS];  ///< References to disk nodes in the scene.
    static glm::mat4 diskOriginalMatrices[NUM_DISKS];  ///< Original transformation matrices for disks (preserves scale/rotation).
    static std::shared_ptr<Node> boardNode;  ///< Reference to the board node in the scene.
    static bool initialized;  ///< Flag indicating if the game has been initialized.
    
    /**
     * @struct Animation
     * @brief Represents an ongoing disk animation.
     */
    struct Animation {
        bool active = false;  ///< Whether an animation is currently active.
        int diskIndex = -1;   ///< Index of the disk being animated.
        glm::vec3 startPos;   ///< Starting position of the animation.
        glm::vec3 endPos;     ///< Target position of the animation.
        glm::vec3 midPoint1;  ///< First intermediate point (lift position).
        glm::vec3 midPoint2;  ///< Second intermediate point (horizontal movement).
        float progress = 0.0f;  ///< Animation progress (0.0 to 1.0).
        float duration = 0.6f;  ///< Total duration of the animation in seconds.
    };
    static Animation currentAnimation;  ///< Current active animation, if any.
    
    static float BOARD_Y;           ///< Y coordinate of the board surface (base height for disks).
    static float DISK_SPACING;      ///< Vertical spacing between stacked disks.
    static float LIFT_HEIGHT;       ///< Height to lift disks during animation.
    static glm::vec3 TOWER_POSITIONS[NUM_TOWERS];  ///< 3D positions (X, Y, Z) of the three towers.
    
    /**
     * @brief Searches the scene for disk and board nodes.
     * 
     * Automatically detects disk nodes (Disk001-Disk007) and board nodes in the scene,
     * and configures tower positions based on the scene geometry.
     * 
     * @param root The root node of the scene to search.
     */
    static void findSceneNodes(std::shared_ptr<Node> root);
    
    /**
     * @brief Recursively searches for a node by name.
     * @param root The root node to start searching from.
     * @param name The name of the node to find.
     * @return A shared pointer to the found node, or nullptr if not found.
     */
    static std::shared_ptr<Node> findNodeByName(std::shared_ptr<Node> root, const std::string& name);
    
    /**
     * @brief Attempts to move a disk from one tower to another.
     * 
     * Validates the move according to game rules (larger disks cannot be placed on smaller ones)
     * and executes it if valid, triggering an animation.
     * 
     * @param fromTower The source tower index (0-2).
     * @param toTower The destination tower index (0-2).
     * @return `true` if the move was valid and executed, `false` otherwise.
     */
    static bool tryMove(int fromTower, int toTower);
    
    /**
     * @brief Updates the 3D positions of all disks based on the current game state.
     * 
     * Calculates and applies the correct positions for all disks on their respective towers.
     */
    static void updateDiskPositions();
    
    /**
     * @brief Starts an animation for moving a disk.
     * 
     * Creates a smooth arc animation from the starting position to the target position,
     * with intermediate points for lifting and horizontal movement.
     * 
     * @param diskIndex The index of the disk to animate (0-6).
     * @param from The starting position of the disk.
     * @param to The target position of the disk.
     */
    static void startAnimation(int diskIndex, const glm::vec3& from, const glm::vec3& to);
    
    /**
     * @brief Calculates the 3D position for a disk on a specific tower and stack position.
     * 
     * @param towerIndex The tower index (0-2).
     * @param stackPosition The vertical position in the stack (0 = bottom).
     * @return The calculated 3D position for the disk.
     */
    static glm::vec3 calculateDiskPosition(int towerIndex, int stackPosition);
    
    /**
     * @brief Smooth interpolation function for animations.
     * 
     * Provides smooth easing for animation transitions using a smoothstep curve.
     * 
     * @param t The interpolation parameter (0.0 to 1.0).
     * @return The smoothed interpolation value.
     */
    static float smoothstep(float t);
    
    /**
     * @brief Checks if the win condition has been met.
     * 
     * The game is won when all disks are on the third tower (index 2).
     */
    static void checkWin();
};
