#pragma once


#define LIB_NAME      "Engine"
#define LIB_VERSION   10


#include <sstream>


#include "OvoParser.h"
#include "PerspectiveCamera.h"
#include "camera.h"
#include "Common.h"
#include "material.h"
#include "list.h"
#include "mesh.h"
#include "light.h"


/**
 * @class Engine
 * @brief The main graphics engine class.
 *
 * Manages engine initialization, window management, rendering,
 * and scene and camera management.
 * Requires a call to `init` to initialize the engine before use
 * and `quit` to release resources on termination.
 */
class LIB_API Engine
{
public:


    /**
     * @brief Initializes the graphics engine.
     * @param windowTitle Window title.
     * @param windowWidth Window width.
     * @param windowHeight Window height.
     */
    static void init(const std::string windowTitle, const int windowWidth, const int windowHeight);


    // Getter


    /**
     * @brief Returns the active camera.
     * @return Shared pointer to the active camera.
     */
    static std::shared_ptr<Camera> getActiveCamera();


    /**
     * @brief Returns the current scene.
     * @return Shared pointer to the scene.
     */
    static std::shared_ptr<Node> getScene();


    // Setter


    /**
     * @brief Sets the background color.
     * @param red Red component (0.0 - 1.0).
     * @param green Green component (0.0 - 1.0).
     * @param blue Blue component (0.0 - 1.0).
     */
    static void setBackGround(const float red, const float green, const float blue);


    /**
     * @brief Sets the current scene.
     * @param newScene Shared pointer to the new scene.
     */
    static void setScene(const std::shared_ptr<Node> newScene);


    /**
     * @brief Sets the active camera.
     * @param newActiveCamera Shared pointer to the new active camera.
     */
    static void setActiveCamera(const std::shared_ptr<Camera> newActiveCamera);


    /**
     * @brief Sets the text to display on screen.
     * @param newText Text to display.
     */
    static void setScreenText(const std::string newText);


    // Set Callback


    /**
     * @brief Sets the keyboard callback function.
     * @param newKeyboardCallback Keyboard callback function.
     */
    static void setKeyboardCallback(void (*newKeyboardCallback) (const unsigned char key, const int mouseX, const int mouseY));


    /**
     * @brief Sets the blinking callback function.
     * @param callback Blinking callback function.
     */
    static void setBlinkingCallback(void (*callback)());


    /**
     * @brief Sets the mouse callback function.
     * @param newMouseCallback Mouse callback function.
     */
    static void setMouseCallback(void(*newMouseCallback)(int button, int state, int mouseX, int mouseY));


    /**
     * @brief Sets the special keys callback function.
     * @param newSpecialCallback Special keys callback function.
     */
    static void setMethodSpecialCallback(void(*newSpecialCallback) (int key, int mouseX, int mouseY));


    // State and rendering functions


    /**
     * @brief Checks if the engine is running.
     * @return `true` if the engine is running, otherwise `false`.
     */
    static bool isRunning();


    /**
     * @brief Renders the scene.
     */
    static void render();


    /**
     * @brief Timer callback function.
     * @param value Value associated with the timer.
     */
    static void timerCallback(int value);


    /**
     * @brief Updates the engine state.
     */
    static void update();


    /**
     * @brief Clears the screen.
     */
    static void clearScreen();


    /**
     * @brief Swaps buffers for rendering.
     */
    static void swapBuffers();


    /**
     * @brief Stops engine execution.
     */
    static void stop();


    /**
     * @brief Terminates engine execution and releases resources.
     */
    static void quit();


    // Object management functions


    /**
     * @brief Finds an object in the scene by name.
     * @param nameToFind Name of the object to search for.
     * @return Shared pointer to the found object, or `nullptr` if not found.
     */
    static std::shared_ptr<Node> findObjectByName(const std::string nameToFind);


    /**
     * @brief Finds an object in the scene by ID.
     * @param idToFind ID of the object to search for.
     * @return Shared pointer to the found object, or `nullptr` if not found.
     */
    static std::shared_ptr<Node> findObjectByID(int idToFind);


    /**
     * @brief Gets the node selected by a click.
     * @param mouseX Mouse X coordinate.
     * @param mouseY Mouse Y coordinate.
     * @return Shared pointer to the selected node.
     */
    static std::shared_ptr<Node> getNodeByClick(int mouseX, int mouseY);


    /**
     * @brief Removes an object from the scene.
     * @param nodeToRemove Shared pointer to the object to remove.
     * @param root Scene root.
     * @return `true` if the object was removed, otherwise `false`.
     */
    static bool removeObject(const std::shared_ptr<Node>& nodeToRemove, const std::shared_ptr<Node>& root);


    /**
     * @brief Removes an object from the scene.
     * @param nodeToRemove Shared pointer to the object to remove.
     * @return `true` if the object was removed, otherwise `false`.
     */
    static bool removeObject(const std::shared_ptr<Node>& nodeToRemove);


    /**
     * @brief Removes all objects from the scene.
     */
    static void removeAllObjects();
    static glm::mat4 getGlobalTransform(const std::shared_ptr<Node>& node);
    static glm::vec3 getGlobalPosition(const std::shared_ptr<Node>& node);

    /**
     * @brief Sets the shadow plane for planar projected shadows.
     * @param planeY The Y coordinate of the shadow plane (e.g., floor/table height).
     */
    static void setShadowPlaneY(float planeY);

    /**
     * @brief Calculates the shadow projection matrix.
     * @param lightPos The position of the light source (w=1 for point light, w=0 for directional).
     * @param plane The plane equation coefficients (a, b, c, d) where ax + by + cz + d = 0.
     * @return The 4x4 shadow projection matrix.
     */
    static glm::mat4 calculateShadowMatrix(const glm::vec4& lightPos, const glm::vec4& plane);


private:


    /**
     * @brief Window resize callback function.
     * @param width New window width.
     * @param height New window height.
     */
    static void resizeCallback(const int width, const int height);


    static void (*blinkingCallback)(); ///< Blinking callback function.


    static std::shared_ptr<Node> findObjectByName(const std::string nameToFind, const std::shared_ptr<Node> root);
    static std::shared_ptr<Node> findObjectByID(int idToFind, const std::shared_ptr<Node> root);


    static bool isInitializedFlag; ///< Flag indicating if the engine has been initialized.
    static bool isRunningFlag; ///< Flag indicating if the engine is running.
    static int windowId;  ///< Window ID.


    static int windowWidth; ///< Window width.
    static int windowHeight; ///< Window height.


    static std::shared_ptr<Node> scene; ///< Pointer to the scene.
    static std::shared_ptr<Camera> activeCamera;  ///< Pointer to the active camera.
    static std::shared_ptr<Material> shadowMaterial; ///< Pointer to the shadow material.
    static std::string screenText; ///< Text to display on screen.
    static int frames; ///< Frame counter
    static float fps; ///< Frames per second
    
    static float shadowPlaneY; ///< Y coordinate of the shadow plane
    static bool shadowsEnabled; ///< Flag to enable/disable shadows
};
