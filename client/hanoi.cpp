#include "hanoi.h"
#include <Node.h>
#include <iostream>
#include <algorithm>
#include <functional>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include <string>  
#include <cctype>  
#include <sstream> 
#include <iomanip>

glm::vec3 extractPosition(const glm::mat4& matrix) {
    return glm::vec3(matrix[3][0], matrix[3][1], matrix[3][2]);
}

glm::mat4 createTranslationMatrix(const glm::vec3& pos) {
    return glm::translate(glm::mat4(1.0f), pos);
}

glm::mat4 setMatrixPosition(const glm::mat4& originalMatrix, const glm::vec3& newPos) {
    glm::mat4 result = originalMatrix;
    result[3][0] = newPos.x;
    result[3][1] = newPos.y;
    result[3][2] = newPos.z;
    return result;
}


// Static variable initialization
std::vector<int> HanoiGame::towers[NUM_TOWERS];
int HanoiGame::selectedTower = -1;
int HanoiGame::moveCount = 0;
bool HanoiGame::gameWon = false;
std::shared_ptr<Node> HanoiGame::diskNodes[NUM_DISKS];
glm::mat4 HanoiGame::diskOriginalMatrices[NUM_DISKS];
std::shared_ptr<Node> HanoiGame::boardNode = nullptr;
bool HanoiGame::initialized = false;
HanoiGame::Animation HanoiGame::currentAnimation;
std::vector<HanoiGame::Move> HanoiGame::moveHistory;
std::vector<HanoiGame::Move> HanoiGame::redoHistory;

float HanoiGame::BOARD_Y = 325.5f;        // Base height of disks
float HanoiGame::DISK_SPACING = 55.0f;     // Vertical distance between disks
float HanoiGame::LIFT_HEIGHT = 200.0f;     // Animation lift height (increased for better visibility)


glm::vec3 HanoiGame::TOWER_POSITIONS[NUM_TOWERS] = {
    glm::vec3(-1500.0f, 0.0f, 400.0f),    // Tower 0 (A - start) - Physical RIGHT = LEFT in game
    glm::vec3(-1500.0f, 0.0f, 0.0f),      // Tower 1 (B - center)
    glm::vec3(-1500.0f, 0.0f, -400.0f)    // Tower 2 (C - goal) - Physical LEFT = RIGHT in game
};


// Recursive search for a node by name
std::shared_ptr<Node> HanoiGame::findNodeByName(std::shared_ptr<Node> root, const std::string& name) {
    if (!root) return nullptr;
    if (root->getName() == name) return root;
    
    for (auto& child : root->getChildren()) {
        auto found = findNodeByName(child, name);
        if (found) return found;
    }
    return nullptr;
}



void HanoiGame::findSceneNodes(std::shared_ptr<Node> root) {
    
    auto sceneRoot = findNodeByName(root, "Scene Root");
    std::shared_ptr<Node> searchRoot = sceneRoot ? sceneRoot : root;
    
    boardNode = findNodeByName(searchRoot, "Board");
    glm::vec3 boardPos(0.0f);
    if (boardNode) {
        boardPos = extractPosition(boardNode->getLocalMatrix());
    }
    
    std::vector<glm::vec3> towerReferencePositions;
    std::vector<std::string> towerNames = {"Tower001", "Tower002", "Tower003"};
    
    for (const auto& name : towerNames) {
        auto tower = findNodeByName(searchRoot, name);
        if (tower) {
            glm::vec3 pos = extractPosition(tower->getLocalMatrix());
            towerReferencePositions.push_back(pos);
        }
    }
    
    
    std::vector<std::string> pioliNames = {"Piolo1", "Piolo2", "Piolo3", "Pin1", "Pin2", "Pin3", 
                                            "Tower1", "Tower2", "Tower3", "Peg1", "Peg2", "Peg3",
                                            "Pole1", "Pole2", "Pole3", "Rod1", "Rod2", "Rod3",
                                            "Asta1", "Asta2", "Asta3", "Palo1", "Palo2", "Palo3",
                                            "Cylinder001", "Cylinder002", "Cylinder003",
                                            "Cyl001", "Cyl002", "Cyl003"};
    std::vector<glm::vec3> foundPioliPositions;
    for (const auto& name : pioliNames) {
        auto piolo = findNodeByName(searchRoot, name);
        if (piolo) {
            glm::vec3 pos = extractPosition(piolo->getLocalMatrix());
            foundPioliPositions.push_back(pos);
        }
    }
    
    int found = 0;
    float minY = 99999.0f, maxY = -99999.0f;
    float minX = 99999.0f, maxX = -99999.0f;
    float minZ = 99999.0f, maxZ = -99999.0f;
    
    std::vector<glm::vec3> diskPositions;
    
    for (int i = 0; i < NUM_DISKS; i++) {
        std::stringstream ss;
        ss << "Disk" << std::setfill('0') << std::setw(3) << (i + 1);
        std::string diskName = ss.str();
        diskNodes[i] = findNodeByName(searchRoot, diskName);
        
        if (!diskNodes[i]) {
            diskName = "Disk" + std::to_string(i + 1);
            diskNodes[i] = findNodeByName(searchRoot, diskName);
        }
        
        if (diskNodes[i]) {
            glm::mat4 localMat = diskNodes[i]->getLocalMatrix();
            glm::vec3 pos = extractPosition(localMat);
            
            diskOriginalMatrices[i] = localMat;
            diskPositions.push_back(pos);
            
            minX = std::min(minX, pos.x);
            maxX = std::max(maxX, pos.x);
            minY = std::min(minY, pos.y);
            maxY = std::max(maxY, pos.y);
            minZ = std::min(minZ, pos.z);
            maxZ = std::max(maxZ, pos.z);
            
            found++;
        }
    }
    
    if (found > 0) {
        
        // Create a map disk -> Z
        struct DiskInfo {
            int diskNum;
            glm::vec3 pos;
        };
        std::vector<DiskInfo> diskInfos;
        for (int i = 0; i < NUM_DISKS; i++) {
            if (diskNodes[i]) {
                diskInfos.push_back({i + 1, extractPosition(diskNodes[i]->getLocalMatrix())});
            }
        }
        
        // Sort by Z
        std::sort(diskInfos.begin(), diskInfos.end(), 
            [](const DiskInfo& a, const DiskInfo& b) { return a.pos.z < b.pos.z; });
        
        // Group by similar Z (tolerance 10 units)
        std::vector<std::vector<DiskInfo>> towers(3);
        float tolerance = 15.0f;
        
        for (const auto& info : diskInfos) {
            bool assigned = false;
            // Try to assign to an existing tower
            for (auto& tower : towers) {
                if (!tower.empty()) {
                    float avgZ = 0.0f;
                    for (const auto& d : tower) avgZ += d.pos.z;
                    avgZ /= tower.size();
                    
                    if (std::abs(info.pos.z - avgZ) < tolerance) {
                        tower.push_back(info);
                        assigned = true;
                        break;
                    }
                }
            }
            
            // Assign to an empty tower
            if (!assigned) {
                for (auto& tower : towers) {
                    if (tower.empty()) {
                        tower.push_back(info);
                        break;
                    }
                }
            }
        }
        
        // Calculate tower positions
        std::vector<float> towerZPositions;
        for (size_t t = 0; t < towers.size(); t++) {
            if (!towers[t].empty()) {
                float avgZ = 0.0f;
                for (const auto& d : towers[t]) avgZ += d.pos.z;
                avgZ /= towers[t].size();
                towerZPositions.push_back(avgZ);
            }
        }
        
        
        // Use found positions to automatically configure
        if (diskPositions.size() >= 2) {
            float spacing = (maxY - minY) / (found - 1);
            BOARD_Y = minY;
            DISK_SPACING = spacing;
            
            // Calculate average X and Z
            float avgX = 0.0f;
            float avgZ = 0.0f;
            for (const auto& pos : diskPositions) {
                avgX += pos.x;
                avgZ += pos.z;
            }
            avgX /= diskPositions.size();
            avgZ /= diskPositions.size();
            
            if (towerReferencePositions.size() == 3) {
                
                std::sort(towerReferencePositions.begin(), towerReferencePositions.end(),
                    [](const glm::vec3& a, const glm::vec3& b) { return a.z > b.z; });
                
                float towerBaseY = towerReferencePositions[0].y;
                
                bool sameY = true;
                for (const auto& towerPos : towerReferencePositions) {
                    if (std::abs(towerPos.y - towerBaseY) > 1.0f) {
                        sameY = false;
                        break;
                    }
                }
                
                if (sameY) {
                    BOARD_Y = towerBaseY;
                }
                
                float boardZ = boardPos.z;
                int towersNearBoard = 0;
                for (const auto& towerPos : towerReferencePositions) {
                    if (std::abs(towerPos.z - boardZ) < 50.0f) {
                        towersNearBoard++;
                    }
                }
            
                float diskAvgZ = avgZ;
                bool disksNearTower = false;
                for (const auto& towerPos : towerReferencePositions) {
                    if (std::abs(towerPos.z - diskAvgZ) < 5.0f) {
                        disksNearTower = true;
                        break;
                    }
                }
                
                if (disksNearTower || towersNearBoard >= 2) {
                    float towerAvgX = (towerReferencePositions[0].x + towerReferencePositions[1].x + towerReferencePositions[2].x) / 3.0f;
                    
                    TOWER_POSITIONS[0] = glm::vec3(towerAvgX, 0.0f, towerReferencePositions[0].z);
                    TOWER_POSITIONS[1] = glm::vec3(towerAvgX, 0.0f, towerReferencePositions[1].z);
                    TOWER_POSITIONS[2] = glm::vec3(towerAvgX, 0.0f, towerReferencePositions[2].z);
                    
                } else {
                    float towerAvgX = (towerReferencePositions[0].x + towerReferencePositions[1].x + towerReferencePositions[2].x) / 3.0f;
                    float pioloSpacing = 65.0f;
                    
                    TOWER_POSITIONS[0] = glm::vec3(towerAvgX, 0.0f, boardZ + pioloSpacing);  // Physical right = logical left
                    TOWER_POSITIONS[1] = glm::vec3(towerAvgX, 0.0f, boardZ);                 // Center
                    TOWER_POSITIONS[2] = glm::vec3(towerAvgX, 0.0f, boardZ - pioloSpacing);  // Physical left = logical right
                }
            } else if (towerZPositions.size() >= 3) {
                
                std::sort(towerZPositions.begin(), towerZPositions.end(), std::greater<float>());
                
                TOWER_POSITIONS[0] = glm::vec3(avgX, 0.0f, towerZPositions[0]);
                TOWER_POSITIONS[1] = glm::vec3(avgX, 0.0f, towerZPositions[1]);
                TOWER_POSITIONS[2] = glm::vec3(avgX, 0.0f, towerZPositions[2]);
                
            } else if (foundPioliPositions.size() >= 3) {
                
                std::sort(foundPioliPositions.begin(), foundPioliPositions.end(),
                    [](const glm::vec3& a, const glm::vec3& b) { return a.z > b.z; });
                
                TOWER_POSITIONS[0] = glm::vec3(avgX, 0.0f, foundPioliPositions[0].z);
                TOWER_POSITIONS[1] = glm::vec3(avgX, 0.0f, foundPioliPositions[1].z);
                TOWER_POSITIONS[2] = glm::vec3(avgX, 0.0f, foundPioliPositions[2].z);
                
            } else {
                float boardZ = boardPos.z;
                float towerSpacing = 70.0f;
                
                TOWER_POSITIONS[0] = glm::vec3(avgX, 0.0f, boardZ + towerSpacing);  // Physical right = logical left
                TOWER_POSITIONS[1] = glm::vec3(avgX, 0.0f, boardZ);                 // Center
                TOWER_POSITIONS[2] = glm::vec3(avgX, 0.0f, boardZ - towerSpacing);  // Physical left = logical right
            }
        }
    }
}


void HanoiGame::init(std::shared_ptr<Node> sceneRoot) {
    
    // Search for nodes in the scene
    findSceneNodes(sceneRoot);
    
    // Reset state
    selectedTower = -1;
    moveCount = 0;
    gameWon = false;
    currentAnimation.active = false;
    
    // Clear towers
    for (int i = 0; i < NUM_TOWERS; i++) {
        towers[i].clear();
    }
    
    for (int i = NUM_DISKS; i >= 1; i--) {
        towers[0].push_back(i);
    }
    
    initialized = true;
    
    // Position disks (moves them all to Tower 1)
    updateDiskPositions();
    
    printState();
}


void HanoiGame::reset() {
    selectedTower = -1;
    moveCount = 0;
    gameWon = false;
    currentAnimation.active = false;
    
    // Clear undo/redo history
    moveHistory.clear();
    redoHistory.clear();
    
    // Clear towers
    for (int i = 0; i < NUM_TOWERS; i++) {
        towers[i].clear();
    }
    
    // Put all disks back on tower 1
    for (int i = NUM_DISKS; i >= 1; i--) {
        towers[0].push_back(i);
    }
    
    updateDiskPositions();
    printState();
}


void HanoiGame::undo() {
    if (moveHistory.empty()) {
        return;
    }
    
    if (currentAnimation.active) {
        return;
    }
    
    // Get the last move
    Move lastMove = moveHistory.back();
    moveHistory.pop_back();
    
    // Reverse the move (toTower -> fromTower)
    int diskNum = lastMove.diskNum;
    towers[lastMove.toTower].pop_back();
    towers[lastMove.fromTower].push_back(diskNum);
    
    // Save to redo history
    redoHistory.push_back(lastMove);
    
    // Update move counter
    moveCount--;
    if (moveCount < 0) moveCount = 0;
    
    // Reset victory if undoing the last move
    gameWon = false;
    
    updateDiskPositions();
    printState();
}


void HanoiGame::redo() {
    if (redoHistory.empty()) {
        return;
    }
    
    if (currentAnimation.active) {
        return;
    }
    
    // Get the move to restore
    Move moveToRedo = redoHistory.back();
    redoHistory.pop_back();
    
    // Re-execute the move
    int diskNum = moveToRedo.diskNum;
    towers[moveToRedo.fromTower].pop_back();
    towers[moveToRedo.toTower].push_back(diskNum);
    
    // Add back to normal history
    moveHistory.push_back(moveToRedo);
    
    // Update move counter
    moveCount++;
    
    updateDiskPositions();
    checkWin();
    printState();
}


bool HanoiGame::handleTowerKey(int towerIndex) {
    if (towerIndex < 0 || towerIndex >= NUM_TOWERS) return false;
    if (gameWon) {
        return false;
    }
    if (currentAnimation.active) return false;
    
    if (selectedTower == -1) {
        // First selection: pick disk from tower
        if (towers[towerIndex].empty()) {
            return false;
        }
        
        selectedTower = towerIndex;
        return true;
    }
    else if (selectedTower == towerIndex) {
        // Same tower: deselect
        selectedTower = -1;
        return true;
    }
    else {
        // Second selection: try to move
        return tryMove(selectedTower, towerIndex);
    }
}


bool HanoiGame::tryMove(int fromTower, int toTower) {
    if (towers[fromTower].empty()) {
        selectedTower = -1;
        return false;
    }
    
    int diskToMove = towers[fromTower].back();
    
    // Check if move is valid
    if (!towers[toTower].empty() && towers[toTower].back() < diskToMove) {
        selectedTower = -1;
        return false;
    }
    
    // Calculate positions for animation
    int fromStackPos = (int)towers[fromTower].size() - 1;
    int toStackPos = (int)towers[toTower].size();
    
    int diskIndex = diskToMove - 1;
    glm::vec3 currentPos = extractPosition(diskNodes[diskIndex]->getLocalMatrix());
    glm::vec3 endPos = calculateDiskPosition(toTower, toStackPos);
    
    towers[fromTower].pop_back();
    towers[toTower].push_back(diskToMove);
    moveCount++;
    
    // Save move to history for undo/redo
    Move move;
    move.diskNum = diskToMove;
    move.fromTower = fromTower;
    move.toTower = toTower;
    moveHistory.push_back(move);
    
    // A new move invalidates redo history
    redoHistory.clear();
    
    // Start animation
    startAnimation(diskToMove - 1, currentPos, endPos);
    
    selectedTower = -1;
    
    checkWin();
    printState();
    
    return true;
}


void HanoiGame::startAnimation(int diskIndex, const glm::vec3& from, const glm::vec3& to) {
    if (diskIndex < 0 || diskIndex >= NUM_DISKS || !diskNodes[diskIndex]) return;
    
    currentAnimation.active = true;
    currentAnimation.diskIndex = diskIndex;
    currentAnimation.startPos = from;
    currentAnimation.endPos = to;
    currentAnimation.progress = 0.0f;
    
    float maxDiskHeight = BOARD_Y + ((NUM_DISKS - 1) * DISK_SPACING);
    float liftY = maxDiskHeight + LIFT_HEIGHT;
    currentAnimation.midPoint1 = glm::vec3(from.x, liftY, from.z);
    currentAnimation.midPoint2 = glm::vec3(to.x, liftY, to.z);
}


void HanoiGame::update(float deltaTime) {
    if (!currentAnimation.active) return;
    
    currentAnimation.progress += deltaTime / currentAnimation.duration;
    
    glm::vec3 pos;
    
    if (currentAnimation.progress >= 1.0f) {
        pos = currentAnimation.endPos;
        if (diskNodes[currentAnimation.diskIndex]) {
            glm::mat4 newMatrix = setMatrixPosition(diskOriginalMatrices[currentAnimation.diskIndex], pos);
            diskNodes[currentAnimation.diskIndex]->setBaseMatrix(newMatrix);
        }
        currentAnimation.active = false;
        return;
    }
    
    float t;
    if (currentAnimation.progress < 0.3f) {
        t = smoothstep(currentAnimation.progress / 0.3f);
        pos = glm::mix(currentAnimation.startPos, currentAnimation.midPoint1, t);
    }
    else if (currentAnimation.progress < 0.7f) {
        t = smoothstep((currentAnimation.progress - 0.3f) / 0.4f);
        pos = glm::mix(currentAnimation.midPoint1, currentAnimation.midPoint2, t);
    }
    else {
        t = smoothstep((currentAnimation.progress - 0.7f) / 0.3f);
        pos = glm::mix(currentAnimation.midPoint2, currentAnimation.endPos, t);
    }
    
    if (diskNodes[currentAnimation.diskIndex]) {
        glm::mat4 newMatrix = setMatrixPosition(diskOriginalMatrices[currentAnimation.diskIndex], pos);
        diskNodes[currentAnimation.diskIndex]->setBaseMatrix(newMatrix);
    }
}


glm::vec3 HanoiGame::calculateDiskPosition(int towerIndex, int stackPosition) {
    glm::vec3 base = TOWER_POSITIONS[towerIndex];
    float y = BOARD_Y + (stackPosition * DISK_SPACING);
    return glm::vec3(base.x, y, base.z);
}


void HanoiGame::updateDiskPositions() {
    for (int t = 0; t < NUM_TOWERS; t++) {
        for (int s = 0; s < (int)towers[t].size(); s++) {
            int diskNum = towers[t][s];
            int diskIndex = diskNum - 1;
            
            if (diskIndex >= 0 && diskIndex < NUM_DISKS && diskNodes[diskIndex]) {
                glm::vec3 pos = calculateDiskPosition(t, s);
                glm::mat4 newMatrix = setMatrixPosition(diskOriginalMatrices[diskIndex], pos);
                diskNodes[diskIndex]->setBaseMatrix(newMatrix);
            }
        }
    }
}


float HanoiGame::smoothstep(float t) {
    t = std::max(0.0f, std::min(1.0f, t));
    return t * t * (3.0f - 2.0f * t);
}


void HanoiGame::checkWin() {
    if (towers[2].size() == NUM_DISKS) {
        gameWon = true;
    }
}


void HanoiGame::printAllDiskPositions() {
    std::cout << "\n=== DISK POSITIONS ===" << std::endl;
    for (int i = 0; i < NUM_DISKS; i++) {
        if (diskNodes[i]) {
            glm::vec3 pos = extractPosition(diskNodes[i]->getLocalMatrix());
            std::cout << "Disk" << (i + 1) << ": X=" << pos.x << " Y=" << pos.y << " Z=" << pos.z << std::endl;
        }
    }
    std::cout << "======================\n" << std::endl;
}


void HanoiGame::printState() {
    std::cout << "\n=== TOWER STATE ===" << std::endl;
    for (int t = 0; t < NUM_TOWERS; t++) {
        char name = 'A' + t;
        std::cout << "Tower " << (t + 1) << " (" << name << "): [";
        for (size_t s = 0; s < towers[t].size(); s++) {
            std::cout << towers[t][s];
            if (s < towers[t].size() - 1) std::cout << ", ";
        }
        std::cout << "]";
        if (t == selectedTower) std::cout << " <-- SELECTED";
        std::cout << std::endl;
    }
    std::cout << "Moves: " << moveCount << " | Minimum: " << getMinMoves() << std::endl;
    if (gameWon) std::cout << "*** YOU WON! ***" << std::endl;
    std::cout << "==================\n" << std::endl;
}


// Getters
bool HanoiGame::isGameWon() { return gameWon; }
int HanoiGame::getMoveCount() { return moveCount; }
int HanoiGame::getMinMoves() { return (1 << NUM_DISKS) - 1; }  // 2^7 - 1 = 127
int HanoiGame::getSelectedTower() { return selectedTower; }


const std::vector<int>& HanoiGame::getTower(int index) {
    static std::vector<int> empty;
    if (index < 0 || index >= NUM_TOWERS) return empty;
    return towers[index];
}


std::string HanoiGame::getStatus() {
    if (gameWon) {
        std::string status = "*** YOU WON! *** Moves: " + std::to_string(moveCount) + "/" + std::to_string(getMinMoves());
        if (moveCount == getMinMoves()) {
            status += " (PERFECT!)";
        }
        return status;
    }
    
    std::string status = "Moves: " + std::to_string(moveCount) + " / Min: " + std::to_string(getMinMoves());
    if (selectedTower >= 0) {
        status += " | Tower " + std::string(1, 'A' + selectedTower) + " selected";
    }
    return status;
}
