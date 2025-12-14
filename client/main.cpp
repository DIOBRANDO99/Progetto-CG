#include <iostream>
#include <memory>
#include <windows.h>
#include <engine.h>
#include <Node.h>
#include <PerspectiveCamera.h>
#include <OvoParser.h>
#include <PointLight.h>
#include <SpotLight.h>
#include <Material.h>
#include <Mesh.h>
#include <algorithm>
#include "hanoi.h"

/**
 * @namespace Constants
 * @brief Constants for input handling (mouse buttons and keyboard keys).
 */
namespace Constants {
    constexpr inline int MOUSE_LEFT_BUTTON = 0;  ///< Left mouse button constant
    constexpr inline int MOUSE_DOWN = 0;         ///< Mouse button down state
    constexpr inline int KEYBOARD_KEY_UP = 101;  ///< Up arrow key code
    constexpr inline int KEYBOARD_KEY_DOWN = 103;  ///< Down arrow key code
    constexpr inline int KEYBOARD_KEY_LEFT = 100;  ///< Left arrow key code
    constexpr inline int KEYBOARD_KEY_RIGHT = 102;  ///< Right arrow key code
    constexpr inline int KEYBOARD_KEY_ENTER = 13;  ///< Enter key code
}

// Camera references
std::shared_ptr<PerspectiveCamera> whiteCamera;  ///< Static camera with fixed view
std::shared_ptr<PerspectiveCamera> freeCamera;   ///< Free camera with user-controlled movement
std::shared_ptr<PerspectiveCamera> currentActiveCamera = whiteCamera;  ///< Currently active camera

// Movement speed - Optimized for smooth control
float cameraSpeed = 30.0f;           ///< Base movement speed (increased)
float cameraSprintMultiplier = 2.5f; ///< Multiplier for fast movement (Z key)
float cameraSlowMultiplier = 0.25f;  ///< Multiplier for slow movement (V key)

bool isLightEnabled = false;  ///< Flag indicating if the spotlight is currently enabled

// Stores original light colors
glm::vec3 originalDiffuseColor;   ///< Original diffuse color of the spotlight
glm::vec3 originalSpecularColor;  ///< Original specular color of the spotlight
float originalRadius = 200.0f;   ///< Original radius of the spotlight

// Rotation speed - Optimized for smooth rotation (in degrees)
float cameraRotationSpeed = 4.5f;  ///< Camera rotation speed (increased for faster and smoother rotation)

// Camera rotation system (spectator-style: pitch and yaw only, no roll)
float cameraPitch = 0.0f;  ///< Camera pitch rotation (up/down)
float cameraYaw = 0.0f;    ///< Camera yaw rotation (left/right)

// Smoothing for fluid movement
glm::vec3 cameraVelocity = glm::vec3(0.0f);  ///< Current velocity with inertia
float cameraSmoothing = 0.75f;  ///< Smoothing factor (0-1, higher = smoother, reduced for faster response)
float cameraAcceleration = 0.35f;  ///< Acceleration factor (how quickly it reaches target velocity)

// Light control mode
bool lightControlMode = false;  ///< If true, controls affect the light instead of the camera
float lightSpeed = 10.0f;  ///< Light movement speed
std::shared_ptr<SpotLight> controllableSpotlight = nullptr;  ///< Reference to the controllable spotlight

/**
 * @brief Updates and displays the on-screen text overlay (HUD).
 * 
 * This function generates a formatted text string containing:
 * - Game status and selected tower information
 * - Win message if the game is won
 * - Context-aware controls based on current mode (camera/light)
 * - Game objective and rules reminder
 * - Footer with additional controls
 * 
 * The text is displayed via Engine::setScreenText().
 */
void textOverlay()
{
    std::stringstream text;
    
    // ========================================
    // ELEGANT HEADER - TOP LEFT
    // ========================================
    text << "==== TOWER OF HANOI 3D ==== Gruppo 05 ====\n\n";
    
    // Game status in a compact way
    text << "Status: " << HanoiGame::getStatus();
    
    // Show selected tower
    int selectedTower = HanoiGame::getSelectedTower();
    if (selectedTower >= 0) {
        text << "  [Tower " << (char)('A' + selectedTower) << " Selected]";
    }
    
    // Win message
    if (HanoiGame::isGameWon()) {
        text << "\n*** CONGRATULATIONS! YOU WON! ***";
    }
    
    // ========================================
    // CONTEXT-AWARE CONTROLS (2 COLUMNS)
    // ========================================
    text << "\n\n--- CONTROLS ---";
    
    // Column 1: Game controls
    text << "\nTowers: 1,2,3";
    text << "\nGame: N=New U=Undo H=Redo";
    
    // Column 2: Camera/Light mode
    text << "      ";
    if (lightControlMode) {
        text << "-- LIGHT MODE --";
        text << "\n                     Move: IJKL  UpDown: UO";
        text << "\n                     Rotate: TG  Exit: M";
    } else if (currentActiveCamera == freeCamera) {
        text << "-- FREE CAMERA --";
        text << "\n                     Move: WASD  UpDown: RF";
        text << "\n                     Rotate: Arrows/QEYX";
        text << "\n                     Speed: Z=Fast V=Slow";
        text << "\nSwitch: C=Static L=Light";
    } else {
        text << "-- STATIC CAMERA --";
        text << "\n                     Switch: C=Free Cam";
        text << "\n                     Light: L=Toggle M=Control";
    }
    
    // ========================================
    // QUICK RULES REMINDER
    // ========================================
    text << "\n\n--- OBJECTIVE ---";
    text << "\nMove all 7 disks to Tower C (right)";
    text << "\nRule: Larger disk cannot be on smaller";
    text << "\nOptimal: " << HanoiGame::getMinMoves() << " moves";
    
    // ========================================
    // FOOTER WITH GROUP
    // ========================================
    text << "\n\n------------------------------------------------";
    text << "\n[B]=Reset [P]=Debug [ESC]=Exit";
    text << "\nGraphics Engine Project | Gruppo 05";
    
    Engine::setScreenText(text.str());
}


/**
 * @brief Toggles between camera control mode and light control mode.
 * 
 * When activated, switches input controls from camera movement to spotlight movement.
 * The controllable spotlight is found by name "Spot001" in the scene.
 * 
 * @note If the spotlight is not found, the mode toggle fails and camera control remains active.
 */
void toggleLightControlMode()
{
    lightControlMode = !lightControlMode;
    
    if (lightControlMode) {
        // Activate light control mode
        std::shared_ptr<Node> spotNode = Engine::findObjectByName("Spot001");
        if (spotNode) {
            controllableSpotlight = std::dynamic_pointer_cast<SpotLight>(spotNode);
            if (controllableSpotlight) {
            } else {
                lightControlMode = false;
            }
        } else {
            lightControlMode = false;
        }
    } else {
        // Deactivate light control mode
        controllableSpotlight = nullptr;
    }
    textOverlay(); // Update HUD
}

/**
 * @brief Initializes and configures the static and free cameras.
 * 
 * Creates two cameras:
 * - Static camera (whiteCamera): Fixed view of the table/game area
 * - Free camera (freeCamera): User-controllable camera with smooth movement
 * 
 * Both cameras are added to the scene and the static camera is set as the initial active camera.
 * 
 * @param scene The root node of the scene to add cameras to.
 */
void intializeAndSetCameras(std::shared_ptr<Node> scene)
{
    // STATIC CAMERA (White Camera) - Custom view of the table
    whiteCamera = std::make_shared<PerspectiveCamera>();
    whiteCamera->setName("StaticCamera");
    whiteCamera->setFarClipping(5000.0f);
    whiteCamera->setNearClipping(0.1f);
    
    // Custom position and rotation found with debug
    whiteCamera->setPosition(glm::vec3(-1350.83f, 1788.11f, -723.588f));
    whiteCamera->setRotation(glm::vec3(-45.25f, 146.0f, 0.0f));
    
    scene->addChild(whiteCamera);

    // FREE CAMERA (Free Camera) - Side/angled view, positioned to see the disks
    freeCamera = std::make_shared<PerspectiveCamera>();
    freeCamera->setName("FreeCamera");
    freeCamera->setFarClipping(5000.0f);
    freeCamera->setNearClipping(0.1f);
    
    // Custom position and rotation found with debug
    freeCamera->setPosition(glm::vec3(-217.231f, 1393.07f, 86.9064f));
    
    // Initialize with custom rotation
    // Pitch = how much looking up/down, Yaw = horizontal rotation
    cameraPitch = -5.75f;  // Looking slightly downward
    cameraYaw = 92.0f;     // Horizontal rotation
    freeCamera->setRotation(glm::vec3(cameraPitch, cameraYaw, 0.0f));
    
    scene->addChild(freeCamera);
    
    // Set the initial camera (static camera)
    Engine::setActiveCamera(whiteCamera);
    currentActiveCamera = whiteCamera;

}

/**
 * @brief Resets the scene to its initial state.
 * 
 * This function:
 * - Removes all children from the scene (including cameras and lights)
 * - Reinitializes cameras
 * - Reloads the scene from the OVO file
 * - Reconfigures lights (Omni001 and Spot001)
 * - Reinitializes the Hanoi game
 * - Updates the HUD
 */
void resetScene() {
    // Get the current scene
    std::shared_ptr<Node> scene = Engine::getScene();

    // Remove all children from the scene (including camera and light)
    scene->removeAllChildren();

    // Re-add the perspective camera
    intializeAndSetCameras(scene);

    // Reload the scene from the OVO file
    std::shared_ptr<Node> ovoScene = OVOParser::fromFile("scena1.ovo");
    if (ovoScene) {
        scene->addChild(ovoScene);
        
        std::shared_ptr<Node> omni001 = Engine::findObjectByName("Omni001");
        std::shared_ptr<Node> spot001 = Engine::findObjectByName("Spot001");
        
        if (omni001) {
            std::shared_ptr<PointLight> pointLight = std::dynamic_pointer_cast<PointLight>(omni001);
            if (pointLight) {
                pointLight->setRadius(8.0f);
                pointLight->setDiffuseColor(glm::vec3(0.5f, 0.5f, 0.5f));
                pointLight->setAmbientColor(glm::vec3(0.15f, 0.15f, 0.15f));
                pointLight->setSpecularColor(glm::vec3(0.6f, 0.6f, 0.6f));
            }
        }
        
        if (spot001) {
            std::shared_ptr<SpotLight> spotlight = std::dynamic_pointer_cast<SpotLight>(spot001);
            if (spotlight) {
                // Save original colors for reference
                originalDiffuseColor = spotlight->getDiffuseColor();
                originalSpecularColor = spotlight->getSpecularColor();

                originalDiffuseColor = originalDiffuseColor * 1.2f;
                originalSpecularColor = originalSpecularColor * 1.2f;
                
                // Turn off the light at startup
                spotlight->setDiffuseColor(glm::vec3(0.0f, 0.0f, 0.0f));
                spotlight->setSpecularColor(glm::vec3(0.0f, 0.0f, 0.0f));
                spotlight->setAmbientColor(glm::vec3(0.0f, 0.0f, 0.0f));
                isLightEnabled = false;
            }
        }
        
        HanoiGame::init(scene);
        
        textOverlay();
    }
    else {
        std::cerr << "[Error] Unable to reload OVO file." << std::endl;
    }
}

/**
 * @brief Toggles the spotlight on/off.
 * 
 * Finds the spotlight "Spot001" in the scene and toggles its state.
 * When turning on, enhances the light intensity for better visibility.
 * Also toggles the lamp mesh appearance if "lightLamp" is found.
 */
void switchLight()
{
    // Find the spotlight in the scene using the name "Spot001"
    std::shared_ptr<Node> spotlightNode = Engine::findObjectByName("Spot001");

    if (!spotlightNode) {
        std::cerr << "[Error] Spotlight 'Spot001' not found in the scene." << std::endl;
        return;
    }

    // Perform a dynamic cast to SpotLight
    std::shared_ptr<SpotLight> spotlight = std::dynamic_pointer_cast<SpotLight>(spotlightNode);
    
    if (!spotlight) {
        std::cerr << "[Error] Object found is not a spotlight." << std::endl;
        return;
    }

    std::shared_ptr<Node> lightLamp = Engine::findObjectByName("lightLamp");
    std::shared_ptr<Mesh> lampMesh = std::dynamic_pointer_cast<Mesh>(lightLamp);

    // Toggle light state
    if (isLightEnabled) {
        // TURN OFF LIGHT
        spotlight->setDiffuseColor(glm::vec3(0.0f, 0.0f, 0.0f));
        spotlight->setSpecularColor(glm::vec3(0.0f, 0.0f, 0.0f));
        spotlight->setAmbientColor(glm::vec3(0.0f, 0.0f, 0.0f));
        
        // Turn off lamp mesh too
        if (lampMesh) {
            lampMesh->getMaterial()->setAmbientColor(glm::vec3(0.1f, 0.1f, 0.1f));
            lampMesh->getMaterial()->setDiffuseColor(glm::vec3(0.1f, 0.1f, 0.1f));
            lampMesh->getMaterial()->setEmissionColor(glm::vec3(0.0f, 0.0f, 0.0f));
        }
        
        isLightEnabled = false;
    }
    else {
        glm::vec3 enhancedDiffuse = originalDiffuseColor * 1.8f; // 1.8x more intense
        glm::vec3 enhancedSpecular = originalSpecularColor * 1.5f; // 1.5x more intense
        
        spotlight->setDiffuseColor(enhancedDiffuse);
        spotlight->setSpecularColor(enhancedSpecular);
        spotlight->setAmbientColor(glm::vec3(0.2f, 0.2f, 0.2f)); // Ambient slightly increased
        
        // Turn on lamp mesh too
        if (lampMesh) {
            lampMesh->getMaterial()->setAmbientColor(glm::vec3(1.0f, 1.0f, 1.0f));
            lampMesh->getMaterial()->setDiffuseColor(glm::vec3(1.0f, 1.0f, 1.0f));
            lampMesh->getMaterial()->setEmissionColor(glm::vec3(1.5f, 1.5f, 1.2f)); // Brighter
        }
        
        isLightEnabled = true;
    }
}

/**
 * @brief Switches between static and free camera modes.
 * 
 * Toggles between the static camera (whiteCamera) and free camera (freeCamera).
 * When switching to free camera, displays control instructions.
 * Updates the HUD after switching.
 */
void nextCamera() {
    // Switch between cameras
    if (currentActiveCamera == whiteCamera) {
        currentActiveCamera = freeCamera;
        Engine::setActiveCamera(freeCamera);
    }
    else {
        currentActiveCamera = whiteCamera;
        Engine::setActiveCamera(whiteCamera);
    }
    textOverlay(); // Update HUD
}

/**
 * @brief Main entry point of the application.
 * 
 * Initializes the graphics engine, sets up cameras, loads the scene,
 * configures lights, and runs the main game loop.
 * 
 * The main loop handles:
 * - Engine updates and event processing
 * - Hanoi game updates
 * - Camera movement smoothing
 * - Rendering and buffer swapping
 * 
 * @return 0 on successful completion, 1 on error.
 */
int main() {
    try {
        std::cout << "[INFO] Application starting..." << std::endl;
        
        // Initialize the engine with window title, width, and height
        Engine::init("Test Scene", 1000, 800);
        
        // Set a slightly lighter background (very dark gray instead of black)
        Engine::setBackGround(0.1f, 0.1f, 0.15f);

        textOverlay();

        // Callback for special keys (arrow keys) - for camera rotation
        Engine::setMethodSpecialCallback([](int key, int mouseX, int mouseY) {
            if (currentActiveCamera != freeCamera) return; // Only for free camera
            
            bool rotationChanged = false;
            
            switch (key) {
            case Constants::KEYBOARD_KEY_UP: // UP arrow - look up
                cameraPitch -= cameraRotationSpeed * 1.5f;
                if (cameraPitch < -89.0f) cameraPitch = -89.0f;
                rotationChanged = true;
                break;
            case Constants::KEYBOARD_KEY_DOWN: // DOWN arrow - look down
                cameraPitch += cameraRotationSpeed * 1.5f;
                if (cameraPitch > 89.0f) cameraPitch = 89.0f;
                rotationChanged = true;
                break;
            case Constants::KEYBOARD_KEY_LEFT: // LEFT arrow - rotate left
                cameraYaw -= cameraRotationSpeed * 1.5f;
                rotationChanged = true;
                break;
            case Constants::KEYBOARD_KEY_RIGHT: // RIGHT arrow - rotate right
                cameraYaw += cameraRotationSpeed * 1.5f;
                rotationChanged = true;
                break;
            }
            
            if (rotationChanged) {
                freeCamera->setRotation(glm::vec3(cameraPitch, cameraYaw, 0.0f));
            }
        });
        
        Engine::setKeyboardCallback([](const unsigned char key, const int mouseX, const int mouseY) {

            // ========================================
            // TOWER OF HANOI - Keys 1, 2, 3
            // ========================================
            if (key >= '1' && key <= '3') {
                int tower = key - '1';  // 0, 1, 2
                if (HanoiGame::handleTowerKey(tower)) {
                    textOverlay();  // Update HUD with new state
                }
                return;
            }
            
            if (key == 'n' || key == 'N') {
                HanoiGame::reset();
                textOverlay();
                return;
            }
            
            // Undo/Redo
            if (key == 'u' || key == 'U') {
                HanoiGame::undo();
                textOverlay();
                return;
            }
            
            if (key == 'h' || key == 'H') {
                HanoiGame::redo();
                textOverlay();
                return;
            }
            
            switch (key) {
            case 'b':
            case 'B':
                resetScene();
                return;
            case 'c':
                nextCamera();
                return;
            case 'p': // 'p' key to print debug info
                HanoiGame::printAllDiskPositions();
                return;
            case 'm': // 'm' key for light control mode
                toggleLightControlMode();
                return;
            case 27: // ESC to exit
                Engine::stop();
                return;
            }
            
            // Light on/off - only if NOT in control mode
            if (!lightControlMode && key == 'l') {
                switchLight();
                return;
            }

            // Light control mode - USE DIFFERENT KEYS from camera
            if (lightControlMode && controllableSpotlight) {
                glm::vec3 lightPos = controllableSpotlight->getPosition();
                glm::vec3 lightDir = controllableSpotlight->getDirection();
                
                bool positionChanged = false;
                bool directionChanged = false;

                switch (key) {
                // Light movement with I/J/K/L keys (different from W/A/S/D)
                case 'i': // Move light FORWARD (Z negative)
                    lightPos.z -= lightSpeed;
                    positionChanged = true;
                    break;
                case 'k': // Move light BACKWARD (Z positive)
                    lightPos.z += lightSpeed;
                    positionChanged = true;
                    break;
                case 'j': // Move light LEFT (X negative)
                    lightPos.x -= lightSpeed;
                    positionChanged = true;
                    break;
                case 'l': // Move light RIGHT (X positive)
                    lightPos.x += lightSpeed;
                    positionChanged = true;
                    break;
                case 'u': // Move light UP (Y positive)
                    lightPos.y += lightSpeed;
                    positionChanged = true;
                    break;
                case 'o': // Move light DOWN (Y negative)
                    lightPos.y -= lightSpeed;
                    positionChanged = true;
                    break;
                
                // Rotate light direction
                case 't': // Rotate light direction down
                    lightDir.y -= 0.1f;
                    lightDir = glm::normalize(lightDir);
                    directionChanged = true;
                    break;
                case 'g': // Rotate light direction up
                    lightDir.y += 0.1f;
                    lightDir = glm::normalize(lightDir);
                    directionChanged = true;
                    break;
                }

                if (positionChanged) {
                    controllableSpotlight->setPosition(lightPos);
                }
                
                if (directionChanged) {
                    controllableSpotlight->setDirection(lightDir);
                }
                
                if (positionChanged || directionChanged) {
                    return;
                }
            }

            
            glm::vec3 cameraPosition = freeCamera->getPosition();
            bool rotationChanged = false;
            
            // Variables for smooth movement
            static bool moveForward = false, moveBackward = false;
            static bool moveLeft = false, moveRight = false;
            static bool moveUp = false, moveDown = false;
            static bool sprintMode = false, slowMode = false;

            switch (key) {
            case 'q': // Look UP (negative pitch)
            case 'Q':
                cameraPitch -= cameraRotationSpeed;
                if (cameraPitch < -89.0f) cameraPitch = -89.0f; // Limit to avoid gimbal lock
                rotationChanged = true;
                break;
            case 'e': // Look DOWN (positive pitch)
            case 'E':
                cameraPitch += cameraRotationSpeed;
                if (cameraPitch > 89.0f) cameraPitch = 89.0f; // Limit to avoid gimbal lock
                rotationChanged = true;
                break;
            case 'y': // Rotate LEFT (negative yaw)
            case 'Y':
                cameraYaw -= cameraRotationSpeed;
                rotationChanged = true;
                break;
            case 'x': // Rotate RIGHT (positive yaw)
            case 'X':
                cameraYaw += cameraRotationSpeed;
                rotationChanged = true;
                break;
            
            // Toggle for fast/slow mode
            case 'z': // Sprint mode
            case 'Z':
                sprintMode = !sprintMode;
                slowMode = false; // Disable slow mode
                break;
            case 'v': // Slow mode
            case 'V':
                slowMode = !slowMode;
                sprintMode = false; // Disable sprint mode
                break;
            }

            // Calculate directional vectors from pitch/yaw rotation
            glm::vec3 direction;
            direction.x = cos(glm::radians(cameraYaw)) * cos(glm::radians(cameraPitch));
            direction.y = sin(glm::radians(cameraPitch));
            direction.z = sin(glm::radians(cameraYaw)) * cos(glm::radians(cameraPitch));
            glm::vec3 cameraFront = glm::normalize(direction);
            
            // Calculate right and up for movement
            glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f);
            glm::vec3 cameraRight = glm::normalize(glm::cross(cameraFront, worldUp));
            glm::vec3 cameraUp = worldUp; // Up is always vertical

            // NEW: Smooth camera movement with acceleration
            glm::vec3 targetVelocity = glm::vec3(0.0f);
            float currentSpeed = cameraSpeed;
            
            // Apply speed multipliers
            if (sprintMode) {
                currentSpeed *= cameraSprintMultiplier;
            } else if (slowMode) {
                currentSpeed *= cameraSlowMultiplier;
            }

            // Calculate target velocity based on keys pressed
            switch (key) {
            case 'w': // Move forward
            case 'W':
                targetVelocity += cameraFront * currentSpeed;
                break;
            case 's': // Move backward
            case 'S':
                targetVelocity -= cameraFront * currentSpeed;
                break;
            case 'a': // Move left (strafe)
            case 'A':
                targetVelocity -= cameraRight * currentSpeed;
                break;
            case 'd': // Move right (strafe)
            case 'D':
                targetVelocity += cameraRight * currentSpeed;
                break;
            case 'r': // Move UP (vertical)
            case 'R':
                targetVelocity += cameraUp * currentSpeed;
                break;
            case 'f': // Move DOWN (vertical)
            case 'F':
                targetVelocity -= cameraUp * currentSpeed;
                break;
            }

            if (glm::length(targetVelocity) > 0.0f) {
                cameraVelocity = glm::mix(cameraVelocity, targetVelocity, cameraAcceleration);
                cameraPosition += cameraVelocity;
                freeCamera->setPosition(cameraPosition);
            } else {
                cameraVelocity *= cameraSmoothing;
                if (glm::length(cameraVelocity) > 0.01f) {
                    cameraPosition += cameraVelocity;
                    freeCamera->setPosition(cameraPosition);
                } else {
                    cameraVelocity = glm::vec3(0.0f);
                }
            }
            
            if (rotationChanged) {
                freeCamera->setRotation(glm::vec3(cameraPitch, cameraYaw, 0.0f));
            }
        });

        std::shared_ptr<Node> scene = std::make_shared<Node>();
        scene->setName("RootNode");
        Engine::setScene(scene);

        intializeAndSetCameras(scene);

        std::shared_ptr<Node> ovoScene = OVOParser::fromFile("scena1.ovo");
        if (ovoScene) {
            scene->addChild(ovoScene);
            
            // Configure lights
            std::shared_ptr<Node> omni001 = Engine::findObjectByName("Omni001");
            if (omni001) {
                std::shared_ptr<PointLight> pointLight = std::dynamic_pointer_cast<PointLight>(omni001);
                if (pointLight) {
                    pointLight->setRadius(8.0f);
                    pointLight->setDiffuseColor(glm::vec3(0.5f, 0.5f, 0.5f));
                    pointLight->setAmbientColor(glm::vec3(0.15f, 0.15f, 0.15f));
                    pointLight->setSpecularColor(glm::vec3(0.6f, 0.6f, 0.6f));
                }
            }
            
            HanoiGame::init(scene);
            
            // Configure shadow plane at the table surface height
            // The shadow rendering code adds a small offset to prevent z-fighting
            Engine::setShadowPlaneY(325.5f);  // Same as BOARD_Y - table surface
            
            std::cout << "[INFO] Shadow plane configured at Y = 325.5 (table surface)" << std::endl;
            
            textOverlay();  // Update HUD
        }
        else {
            std::cerr << "[Error] Unable to load OVO file." << std::endl;
            std::cerr << "[Error] Make sure scena1.ovo is in the current directory." << std::endl;
        }

        // Configure Spot001 light at startup
        std::shared_ptr<Node> spotlightNode = Engine::findObjectByName("Spot001");
        if (spotlightNode) {
            std::shared_ptr<SpotLight> spotlight = std::dynamic_pointer_cast<SpotLight>(spotlightNode);
            if (spotlight) {
                originalDiffuseColor = spotlight->getDiffuseColor() * 1.2f;
                originalSpecularColor = spotlight->getSpecularColor() * 1.2f;
                
                spotlight->setDiffuseColor(glm::vec3(0.0f, 0.0f, 0.0f));
                spotlight->setSpecularColor(glm::vec3(0.0f, 0.0f, 0.0f));
                spotlight->setAmbientColor(glm::vec3(0.0f, 0.0f, 0.0f));
                isLightEnabled = false;
            }
        }

        while (Engine::isRunning()) {
            Engine::update();       // Handle events and callbacks
            
            HanoiGame::update(0.016f);
            
            if (currentActiveCamera == freeCamera && glm::length(cameraVelocity) > 0.01f) {
                cameraVelocity *= cameraSmoothing;
                glm::vec3 pos = freeCamera->getPosition();
                pos += cameraVelocity;
                freeCamera->setPosition(pos);
            }
            
            Engine::clearScreen();  // Clear the screen for the new frame
            Engine::render();       // Render the scene

            Engine::swapBuffers();  // Swap buffers to display the frame
        }

        Engine::quit();

        std::cout << "[INFO] Application closed successfully." << std::endl;
        return 0;
    }
    catch (const std::exception& e) {
        std::cerr << "[FATAL ERROR] Exception caught: " << e.what() << std::endl;
        return 1;
    }
    catch (...) {
        std::cerr << "[FATAL ERROR] Unknown exception caught." << std::endl;
        return 1;
    }
}
