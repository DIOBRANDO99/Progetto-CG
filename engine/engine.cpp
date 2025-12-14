#include "engine.h"
#include "MeshData.h"

#ifdef _linux
#include <unistd.h>
#endif

#include <GL/freeglut.h>
#include <glm/gtc/type_ptr.hpp>
#include <FreeImage.h>

bool Engine::isInitializedFlag = false;
bool Engine::isRunningFlag = false;
int Engine::windowId = 0;

// Loaded scene
std::shared_ptr<Node> Engine::scene;

std::shared_ptr<Camera> Engine::activeCamera;
int Engine::windowWidth = 0;
int Engine::windowHeight = 0;
std::string Engine::screenText;

// Material for shadows
std::shared_ptr<Material> Engine::shadowMaterial = std::make_shared<Material>();

float Engine::shadowPlaneY = 325.5f;  // Default Y for the shadow plane (table/floor)
bool Engine::shadowsEnabled = true;

int Engine::frames = 0;
float Engine::fps = 0.0f;
void (*Engine::blinkingCallback)() = nullptr;

int timeCallback = 0;


// If the _WINDOWS symbol is defined.
#ifdef _WINDOWS
#include <Windows.h>

/**
 * @brief Entry point for Windows DLL.
 * 
 * This function is automatically called by the operating system when a process loads or unloads a DLL.
 * 
 * @param instDLL A handle to the DLL being loaded or unloaded.
 * @param reason A code indicating why the DllMain function was called.
 * @param _reserved Reserved parameter.
 * @return Always returns true.
 */ 
int APIENTRY DllMain(HANDLE instDLL, DWORD reason, LPVOID _reserved)
{
    switch (reason)
    {
    case DLL_PROCESS_ATTACH:
        break;

    case DLL_PROCESS_DETACH:
        break;
    }

    return true;
}
#endif

/**
 * @brief Initializes the graphics engine and creates a window with the specified parameters.
 *
 * This function configures and initializes the graphics engine, including window parameters,
 * OpenGL rendering system, and the FreeImage library for image manipulation.
 * It also checks if the engine has already been initialized to avoid multiple initializations.
 *
 * @param windowTitle The title to assign to the created window.
 * @param windowWidth The width of the window in pixels.
 * @param windowHeight The height of the window in pixels.
 *
 * @note If the engine has already been initialized, this function emits an error and returns without doing anything.
 *
 * @warning Make sure to call this function before any other engine method.
 */
void LIB_API Engine::init(const std::string windowTitle, const int windowWidth, const int windowHeight)
{
    // Check if the engine has already been initialized
    if (Engine::isInitializedFlag)
    {
        LOG_ERROR("Engine has already been initialized.");
        return;
    }

    int argc = 0;

    // Initialize the FreeGLUT library. 
    glutInit(&argc, NULL);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH | GLUT_STENCIL);

    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

    Engine::windowId = glutCreateWindow(windowTitle.c_str());

    glutReshapeWindow(windowWidth, windowHeight);

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);


    glutDisplayFunc(render);

    glutReshapeFunc(resizeCallback);

    glutTimerFunc(50, timerCallback, 0);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);
    glEnable(GL_LIGHTING);
    glEnable(GL_CULL_FACE);
    glEnable(GL_TEXTURE_2D);

    const glm::vec4 ambient(0.2f, 0.2f, 0.2f, 1.0f);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, glm::value_ptr(ambient));
    glLightModelf(GL_LIGHT_MODEL_LOCAL_VIEWER, 1.0f);

    FreeImage_Initialise();

    glViewport(0, 0, windowWidth, windowHeight);

    Engine::shadowMaterial->setAmbientColor(glm::vec3(0.0f, 0.0f, 0.0f));
    Engine::shadowMaterial->setDiffuseColor(glm::vec3(0.0f, 0.0f, 0.0f));
    Engine::shadowMaterial->setSpecularColor(glm::vec3(0.0f, 0.0f, 0.0f));
    Engine::shadowMaterial->setShininess(0.0f);

    Engine::isInitializedFlag = true;
    Engine::isRunningFlag = true;
}

///// Getter

/**
 * @brief Returns the root object of the current scene.
 *
 * @return A shared pointer to the root object of the current scene.
 */
std::shared_ptr<Node> LIB_API Engine::getScene()
{
    return Engine::scene;
}

/**
 * @brief Returns a pointer to the active camera.
 *
 * @return A shared pointer to the active camera.
 */
std::shared_ptr<Camera> LIB_API Engine::getActiveCamera() {
    return activeCamera;
}


///// Setter

/**
 * @brief Sets the background color of the scene.
 *
 * @param red The amount of red in the background color, between 0.0f and 1.0f.
 * @param green The amount of green in the background color, between 0.0f and 1.0f.
 * @param blue The amount of blue in the background color, between 0.0f and 1.0f.
 */
void LIB_API Engine::setBackGround(const float red, const float green, const float blue)
{
    glClearColor(red, green, blue, 1.0f);
}

/**
 * @brief Sets the text to display on the screen.
 *
 * @param newText The text to display on the screen.
 */
void LIB_API Engine::setScreenText(const std::string newText)
{
    Engine::screenText = newText;
}

/**
 * @brief Sets the scene to be rendered.
 *
 * @param newScene Shared pointer to the new scene to set.
 *
 * @note The active camera is set to `nullptr`, which means the new scene
 *       will not have an active camera until one is set via `setActiveCamera`.
 */
void LIB_API Engine::setScene(const std::shared_ptr<Node> newScene)
{
    Engine::scene = newScene;
    Engine::activeCamera = nullptr;
}

/**
 * @brief Sets the active camera for rendering the scene.
 *
 * @param newActiveCamera Shared pointer to the new camera to set.
 */
void LIB_API Engine::setActiveCamera(const std::shared_ptr<Camera> newActiveCamera)
{
    if (Engine::activeCamera != nullptr)
    {
        // Disable the old camera
        Engine::activeCamera->setActive(false);
    }

    // Set the window dimensions of the new camera
    newActiveCamera->setWindowSize(Engine::windowWidth, Engine::windowHeight);
    newActiveCamera->setActive(true);

    Engine::activeCamera = newActiveCamera;
}

///// Set Callback

/**
 * @brief Sets a custom callback for handling key press events.
 *
 * @param newKeyboardCallback Pointer to the callback function that will handle key press events.
 *                            The callback receives:
 *                            - `key`: The code of the pressed key.
 *                            - `mouseX` and `mouseY`: Mouse coordinates at the time of press (not used).
 */
void LIB_API Engine::setKeyboardCallback(void (*newKeyboardCallback) (const unsigned char key, const int mouseX, const int mouseY))
{
    // Which function should be called whenever the user presses a key on the keyboard.
    glutKeyboardFunc(newKeyboardCallback);
}

/**
 * @brief Sets a callback to handle blinking.
 *
 * @param callback Pointer to the callback function to call for updating blinking.
 */
void LIB_API Engine::setBlinkingCallback(void (*callback)()) {
    Engine::blinkingCallback = callback;
}

/**
 * @brief Sets a callback to handle mouse events.
 *
 * @param newMouseCallback Pointer to the callback function for handling mouse events.
 *                        The callback function must accept four parameters:
 *                        - `int button`: The mouse button that generated the event.
 *                        - `int state`: The state of the mouse button (pressed or released).
 *                        - `int mouseX`: The X coordinate of the mouse at the time of the event.
 *                        - `int mouseY`: The Y coordinate of the mouse at the time of the event.
 */
void LIB_API Engine::setMouseCallback(void(*newMouseCallback)(int button, int state, int mouseX, int mouseY)) {
    glutMouseFunc(newMouseCallback);
}

/**
 * @brief Sets a callback function to handle special key presses.
 *
 * This function registers a callback that is called whenever a special key
 * (such as arrow keys) is pressed.
 *
 * @param newSpecialCallback Pointer to the callback function.
 *        - key code of the special key pressed.
 *        - mouseX and mouseY are the mouse coordinates at the time of the press.
 */
void LIB_API Engine::setMethodSpecialCallback(void(*newSpecialCallback) (int key, int mouseX, int mouseY)) {
    glutSpecialFunc(newSpecialCallback);
}

/**
 * @brief Renders the current scene.
 *
 * This function handles rendering of the entire scene, including 3D objects, shadows,
 * and text displayed on the screen.
 *
 * If the scene or camera are not set, the function performs no rendering.
 */
void LIB_API Engine::render()
{
    // If there's no scene or camera, exit
    if (Engine::scene == nullptr || Engine::activeCamera == nullptr)
        return;

    Engine::activeCamera->setWindowSize(Engine::windowWidth, Engine::windowHeight);

    Engine::activeCamera->render(glm::mat4(1.0f));
    // ----------------------------// ----------------------------// ----------------------------

    int maxNrOfLights;
    glGetIntegerv(GL_MAX_LIGHTS, &maxNrOfLights);

    // Disable all lights.
    for (int i = 0; i < maxNrOfLights; i++)
        glDisable(GL_LIGHT0 + i);

    std::vector<std::pair<std::shared_ptr<Node>, glm::mat4>> render = List::pass(Engine::scene, glm::mat4(1.0f));

    List renderList;
    renderList.setListRendering(render);

    renderList.sortListRendering();

    const glm::mat4 inverseCameraMatrix = Engine::activeCamera->getInverseMatrix();

    renderList.render(inverseCameraMatrix);
    
    if (Engine::shadowsEnabled)
    {
        glm::vec3 lightPosition(-1500.0f, 1200.0f, 0.0f);
        
        // Search for a light in the render list
        for (const auto& node : renderList.getListRendering())
        {
            std::shared_ptr<Light> light = std::dynamic_pointer_cast<Light>(node.first);
            if (light != nullptr)
            {
                // Extract position from the light's world matrix
                glm::mat4 lightWorldMatrix = node.second;
                lightPosition = glm::vec3(lightWorldMatrix[3][0], lightWorldMatrix[3][1], lightWorldMatrix[3][2]);
                
                static bool lightPrinted = false;
                if (!lightPrinted) {
                    std::cout << "[SHADOW] Using light at position: (" 
                              << lightPosition.x << ", " 
                              << lightPosition.y << ", " 
                              << lightPosition.z << ")" << std::endl;
                    lightPrinted = true;
                }
                break;
            }
        }
        
        float shadowOffset = 1.5f;  // Small offset to prevent z-fighting
        glm::vec4 groundPlane(0.0f, 1.0f, 0.0f, -(Engine::shadowPlaneY + shadowOffset));
        
        // Light position as vec4 (w=1 for point light)
        glm::vec4 lightPos4(lightPosition.x, lightPosition.y, lightPosition.z, 1.0f);
        
        // Calculate the shadow projection matrix
        glm::mat4 shadowProjectionMatrix = Engine::calculateShadowMatrix(lightPos4, groundPlane);
        
        // ----- SHADOW RENDERING -----
        
        // Disable lighting and textures for flat shadow color
        glDisable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);
        
        // Enable blending for semi-transparent shadows
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        
        // Disable face culling so shadows render from all angles
        glDisable(GL_CULL_FACE);
        
        glDepthMask(GL_FALSE);
        
        // Set shadow color (semi-transparent dark)
        glColor4f(0.05f, 0.05f, 0.05f, 0.6f);
        
        static bool shadowCountPrinted = false;
        int shadowMeshCount = 0;
        
        // Render shadows for all meshes that cast shadows
        for (const auto& node : renderList.getListRendering())
        {
            std::shared_ptr<Mesh> mesh = std::dynamic_pointer_cast<Mesh>(node.first);
            
            if (mesh != nullptr && mesh->getShadows())
            {
                shadowMeshCount++;
                
                // Calculate the final shadow matrix: projection * object_world_matrix
                glm::mat4 shadowMatrix = shadowProjectionMatrix * node.second;
                
                // Apply view matrix and shadow transformation
                glPushMatrix();
                glLoadMatrixf(glm::value_ptr(inverseCameraMatrix * shadowMatrix));
                
                // Render the mesh geometry as shadow
                const MeshData& meshData = mesh->getMeshData();
                for (const auto& face : meshData.getFaces())
                {
                    glBegin(GL_TRIANGLES);
                    
                    const glm::vec3 v0 = meshData.getVertices()[std::get<0>(face)];
                    const glm::vec3 v1 = meshData.getVertices()[std::get<1>(face)];
                    const glm::vec3 v2 = meshData.getVertices()[std::get<2>(face)];
                    
                    glVertex3f(v0.x, v0.y, v0.z);
                    glVertex3f(v1.x, v1.y, v1.z);
                    glVertex3f(v2.x, v2.y, v2.z);
                    
                    glEnd();
                }
                
                glPopMatrix();
            }
        }
        
        // Restore OpenGL state
        glDepthMask(GL_TRUE);   // Re-enable depth writing
        glEnable(GL_CULL_FACE);
        glDisable(GL_BLEND);
        glEnable(GL_LIGHTING);
        glEnable(GL_TEXTURE_2D);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    }

    glClear(GL_DEPTH_BUFFER_BIT); 


    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(glm::ortho(0.0f, (float)Engine::windowWidth, 0.0f, (float)Engine::windowHeight, -1.0f, 1.0f)));
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(glm::value_ptr(glm::mat4(1.0f)));

    // Disable lighting for text rendering
    glDisable(GL_LIGHTING);

    // Set text color to white.
    glColor3f(1.0f, 1.0f, 1.0f);

    // Set the position for rendering text.
    glRasterPos2f(16.0f, 5.0f);

    std::string fps = "FPS: " + std::to_string((int)Engine::fps);

    // Draw the "FPS" text and the screen text.
    glutBitmapString(GLUT_BITMAP_8_BY_13, (unsigned char*)fps.c_str());

    glRasterPos2f(16.0f, Engine::windowHeight - 32.0f);

    glutBitmapString(GLUT_BITMAP_8_BY_13, (unsigned char*)Engine::screenText.c_str());

    glEnable(GL_LIGHTING);

    Engine::frames++;
}

/**
 * @brief Timer callback function.
 *
 * This function is called periodically via `glutTimerFunc` to update
 * the frame count and calculate elapsed time for blinking.
 *
 * @param value The parameter used by `glutTimerFunc()`. Not used in the function.
 */
void LIB_API Engine::timerCallback(int value)
{
    timeCallback++; // every 50 ms

    if (timeCallback == 20) {
        Engine::fps = Engine::frames;
        Engine::frames = 0;
        std::cout << "fps: " << Engine::fps << std::endl;
        timeCallback = 0;
    }

    if (Engine::blinkingCallback != nullptr) {
        Engine::blinkingCallback();
    }

    glutTimerFunc(50, timerCallback, 0);
}

/**
 * @brief Executes callbacks.
 *
 * This function calls `glutMainLoopEvent` to process events such as keyboard input, mouse input,
 * or window resize events. It ensures that all registered callbacks for these events are executed.
 */
void LIB_API Engine::update()
{
    glutMainLoopEvent();
}

/**
 * @brief Clears the rendering window content.
 *
 * @details
 * - `GL_COLOR_BUFFER_BIT` specifies that the color buffer must be cleared.
 * - `GL_DEPTH_BUFFER_BIT` specifies that the depth buffer must be cleared.
 */
void LIB_API Engine::clearScreen()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

/**
 * @brief Swaps the back and front buffers.
 *
 * This function uses `glutSwapBuffers` to swap the front buffer with the back buffer
 * in an application using double buffering. The front buffer contains the currently
 * displayed frame, while the back buffer contains the next frame to be displayed.
 */
void LIB_API Engine::swapBuffers()
{
    glutSwapBuffers();
}

/**
 * @brief Sends a stop directive to the engine.
 */
void LIB_API Engine::stop()
{
    Engine::isRunningFlag = false;
}

/**
 * @brief De-initializes the engine.
 *
 * This function frees resources used by the engine and closes the main GLUT loop.
 * It should be called only once at the end of engine usage, and no other engine function
 * should be called after this.
 */
void LIB_API Engine::quit()
{
    FreeImage_DeInitialise();

    glutLeaveMainLoop();
}

/**
 * @brief Returns the running state flag.
 *
 * @return `true` if the engine is still running, `false` if it has been stopped.
 */
bool LIB_API Engine::isRunning()
{
    return Engine::isRunningFlag;
}

/**
 * @brief Handles window resizing.
 *
 * This function is automatically called by GLUT when the window is resized.
 *
 * @param width The new width of the window.
 * @param height The new height of the window.
 */
void LIB_API Engine::resizeCallback(const int width, const int height)
{
    // Current width of the window after resizing.
    Engine::windowWidth = width;
    // Current height of the window after resizing.
    Engine::windowHeight = height;

    std::cout << "width: " << Engine::windowWidth << std::endl;
    std::cout << "height: " << Engine::windowHeight << std::endl;

    // If an active camera exists 
    if (Engine::activeCamera != nullptr)
        Engine::activeCamera->setWindowSize(Engine::windowWidth, Engine::windowHeight);

    glViewport(0, 0, width, height);
}

/**
 * @brief Finds an object in the current scene by name.
 *
 * @param nameToFind The name of the object to find.
 * @return A shared pointer to the found object, or nullptr if no object with the specified name was found.
 */
std::shared_ptr<Node> LIB_API Engine::findObjectByName(const std::string nameToFind)
{
    const auto object = findObjectByName(nameToFind, Engine::scene);

    if (object == nullptr)
        WARNING("Could not find object with name \"" << nameToFind << "\".");

    return object;
}

/**
 * @brief Finds an object in the current scene by name.
 *
 * This function recursively searches for an object in the current scene starting from the specified root node.
 *
 * @param nameToFind The name of the object to find.
 * @param root The root node from which to start the search.
 * @return A shared pointer to the found object, or nullptr if no object with the specified name was found.
 */
std::shared_ptr<Node> LIB_API Engine::findObjectByName(const std::string nameToFind, const std::shared_ptr<Node> root)
{
    for (const auto& child : root->getChildren())
    {
        // Check if the child node's name matches the searched name.
        if (child->getName() == nameToFind)
            return child;

        const auto found = Engine::findObjectByName(nameToFind, child);

        if (found != nullptr)
            return found;
    }

    return nullptr;
}

/**
 * @brief Retrieves a node selected by clicking with the mouse.
 *
 * This function renders the scene in color picking mode to determine which
 * object was selected with a mouse click. It uses reading the color of the pixel under
 * the cursor to identify the object.
 *
 * @param mouseX The X coordinate of the mouse click in the window.
 * @param mouseY The Y coordinate of the mouse click in the window.
 *
 * @return A shared pointer to the selected node, or `nullptr` if no node corresponds
 *         to the mouse click.
 *
 * @note Color picking mode is enabled during rendering to associate a unique color
 *       with each object. After rendering, the color of the pixel under the cursor
 *       is read to determine the object's ID. Color picking mode is disabled once
 *       the operation is completed.
 */
std::shared_ptr<Node> LIB_API Engine::getNodeByClick(int mouseX, int mouseY)
{
    // Enable color picking
    Mesh::isColorPickingMode = true;

    Engine::render();

    unsigned char pixel[4];
    glReadPixels(mouseX, Engine::windowHeight - mouseY, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixel);

    Mesh::isColorPickingMode = false;

    int id = pixel[0];
    std::shared_ptr<Node> selectedObject = Engine::findObjectByID(id);

    return selectedObject;
}

/**
 * @brief Finds an object in the current scene by ID.
 *
 * @param idToFind The ID of the object to find.
 * @return A shared pointer to the found object, or nullptr if no object with the specified ID was found.
 */
std::shared_ptr<Node> LIB_API Engine::findObjectByID(int idToFind)
{
    const auto object = findObjectByID(idToFind, Engine::scene);

    // If the object with the specified ID was not found.
    if (object == nullptr)
        WARNING("Could not find object with ID \"" << idToFind << "\".");

    return object;
}

/**
 * @brief Finds an object in the current scene by ID.
 *
 * This function recursively searches for an object in the current scene starting from the specified root node.
 *
 * @param idToFind The ID of the object to find.
 * @param root The root node from which to start the search.
 * @return A shared pointer to the found object, or nullptr if no object with the specified ID was found.
 */
std::shared_ptr<Node> LIB_API Engine::findObjectByID(int idToFind, const std::shared_ptr<Node> root)
{
    if (root->getId() == idToFind)
        return root;

    for (const auto& child : root->getChildren())
    {
        const auto found = Engine::findObjectByID(idToFind, child);

        if (found != nullptr)
            return found;
    }

    return nullptr;
}

bool LIB_API Engine::removeObject(const std::shared_ptr<Node>& nodeToRemove)
{
    if (!scene)
    {
        std::cerr << "Error: Scene is not set. Cannot remove object." << std::endl;
        return false;
    }

    return removeObject(nodeToRemove, scene);
}

bool LIB_API Engine::removeObject(const std::shared_ptr<Node>& nodeToRemove, const std::shared_ptr<Node>& root)
{

    auto& children = root->getChildren(); // Get the children of the current node

    // Iterate over the root node's children
    for (auto it = children.begin(); it != children.end(); ++it)
    {
        if (*it == nodeToRemove)
        {
            children.erase(it);
            std::cout << "Removed node: " << nodeToRemove->getName() << std::endl;
            return true;
        }

        // Recursion to search in children
        if (removeObject(nodeToRemove, *it))
        {
            return true;
        }
    }

    return false; // Node not found
}

/**
 * @brief Removes all child nodes from the current scene.
 */
void LIB_API Engine::removeAllObjects() {
    if (!scene) {
        std::cerr << "Error: Scene is not set. Cannot remove objects." << std::endl;
        return;
    }

    // Remove all children of the scene
    scene->removeAllChildren();
    std::cout << "All objects have been removed from the scene." << std::endl;
}



/**
 * @brief Returns the global transformation matrix of a node.
 *
 * Recursively calculates the combined global transformation of a node
 * by summing the transformations of all its parents in the scene hierarchy.
 *
 * @param node The node for which to calculate the global matrix.
 * @return The global transformation matrix.
 */
glm::mat4 Engine::getGlobalTransform(const std::shared_ptr<Node>& node) {
    if (!node) {
        std::cerr << "Error: Node is null. Cannot compute global transform." << std::endl;
        return glm::mat4(1.0f);
    }
    if (!node->getParent()) {
        return node->getTransform();
    }
    return getGlobalTransform(node->getParent()) * node->getTransform();
}

glm::vec3 Engine::getGlobalPosition(const std::shared_ptr<Node>& node) {
    glm::mat4 globalTransform = getGlobalTransform(node);
    return glm::vec3(globalTransform[3][0], globalTransform[3][1], globalTransform[3][2]);
}

/**
 * @brief Sets the Y coordinate of the shadow plane.
 *
 * This function allows you to configure where shadows will be projected.
 * Typically, this should be set to the height of the floor or table surface.
 *
 * @param planeY The Y coordinate of the shadow receiving plane.
 */
void LIB_API Engine::setShadowPlaneY(float planeY)
{
    Engine::shadowPlaneY = planeY;
}

/**
 * @brief Calculates the shadow projection matrix for planar shadows.
 *
 * This function computes a 4x4 matrix that projects geometry onto a plane
 * based on a light source position. The resulting shadows are accurate
 * planar projections that follow the light direction.
 *
 * @param lightPos The position of the light source as a vec4.
 *                 Use w=1.0 for point lights, w=0.0 for directional lights.
 * @param plane The plane equation coefficients (a, b, c, d) where ax + by + cz + d = 0.
 *              For a horizontal plane at height h with normal pointing up: (0, 1, 0, -h)
 * @return The 4x4 shadow projection matrix.
 */
glm::mat4 LIB_API Engine::calculateShadowMatrix(const glm::vec4& lightPos, const glm::vec4& plane)
{
    float dot = plane.x * lightPos.x + 
                plane.y * lightPos.y + 
                plane.z * lightPos.z + 
                plane.w * lightPos.w;
    
    glm::mat4 shadowMat;
    
    // First column
    shadowMat[0][0] = dot - lightPos.x * plane.x;
    shadowMat[0][1] = -lightPos.y * plane.x;
    shadowMat[0][2] = -lightPos.z * plane.x;
    shadowMat[0][3] = -lightPos.w * plane.x;
    
    // Second column
    shadowMat[1][0] = -lightPos.x * plane.y;
    shadowMat[1][1] = dot - lightPos.y * plane.y;
    shadowMat[1][2] = -lightPos.z * plane.y;
    shadowMat[1][3] = -lightPos.w * plane.y;
    
    // Third column
    shadowMat[2][0] = -lightPos.x * plane.z;
    shadowMat[2][1] = -lightPos.y * plane.z;
    shadowMat[2][2] = dot - lightPos.z * plane.z;
    shadowMat[2][3] = -lightPos.w * plane.z;
    
    // Fourth column
    shadowMat[3][0] = -lightPos.x * plane.w;
    shadowMat[3][1] = -lightPos.y * plane.w;
    shadowMat[3][2] = -lightPos.z * plane.w;
    shadowMat[3][3] = dot - lightPos.w * plane.w;
    
    return shadowMat;
}

