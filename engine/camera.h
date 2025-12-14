#pragma once
#define GLM_ENABLE_EXPERIMENTAL


#include "node.h"
#include "Common.h"
#include <glm/glm.hpp>
#include <glm/gtx/string_cast.hpp>
#include <glm/gtc/matrix_inverse.hpp>


/**
 * @class Camera
 * @brief Base class for representing cameras in the scene.
 *
 * The `Camera` class represents a camera in the 3D scene and provides basic functionality
 * such as field of view (FOV), clipping planes, window dimensions, and active state.
 */
class LIB_API Camera : public Node
{
public:
    /**
     * @brief Constructor for the `Camera` class.
     * 
     * Initializes a camera with default values for FOV, clipping planes, and window size.
     * 
     * @param type The type of camera, passed to the base `Node` class.
     */
    Camera(const std::string& type);
    
    /**
     * @brief Virtual destructor.
     */
    virtual ~Camera() = default;
    /**
     * @brief Calculates and returns the inverse matrix of the camera.
     * @return The inverse matrix as `glm::mat4`.
     */
    glm::mat4 getInverseMatrix();


    /**
     * @brief Returns the field of view (FOV) of the camera.
     * @return The field of view value in degrees.
     */
    float getFov() const;


    /**
     * @brief Returns the distance of the near clipping plane.
     * @return The distance of the near clipping plane.
     */
    float getNearClipping() const;


    /**
     * @brief Returns the distance of the far clipping plane.
     * @return The distance of the far clipping plane.
     */
    float getFarClipping() const;


    /**
     * @brief Returns the width of the window/viewport.
     * @return The window width in pixels.
     */
    int getWindowWidth() const;


    /**
     * @brief Returns the height of the window/viewport.
     * @return The window height in pixels.
     */
    int getWindowHeight() const;


    /**
     * @brief Checks if the camera is active.
     * @return `true` if the camera is active, otherwise `false`.
     */
    bool isActive() const;


    // Setter 
    /**
     * @brief Sets the distance of the near clipping plane.
     * 
     * Objects closer than this distance will be clipped and not rendered.
     * 
     * @param newNearClipping The new distance of the near clipping plane.
     */
    void setNearClipping(const float newNearClipping);


    /**
     * @brief Sets the distance of the far clipping plane.
     * 
     * Objects farther than this distance will be clipped and not rendered.
     * 
     * @param newFarClipping The new distance of the far clipping plane.
     */
    void setFarClipping(const float newFarClipping);


    /**
     * @brief Sets the window/viewport dimensions for the camera.
     * 
     * These dimensions are used for aspect ratio calculations and viewport setup.
     * 
     * @param newWidth The new window width in pixels.
     * @param newHeight The new window height in pixels.
     */
    void setWindowSize(const int newWidth, const int newHeight);


    /**
     * @brief Sets the field of view (FOV) of the camera.
     * 
     * The FOV determines how wide the camera's viewing angle is.
     * 
     * @param newFov The new field of view value in degrees.
     */
    void setFov(const float newFov);


    /**
     * @brief Sets the active state of the camera.
     * 
     * Only one camera should be active at a time. The active camera is used for rendering.
     * 
     * @param newIsActive `true` to activate the camera, `false` to deactivate it.
     */
    void setActive(const bool newIsActive);


protected:
    float _fov;             ///< Field of view of the camera (in degrees).
    float _nearClipping;    ///< Distance of the near clipping plane.
    float _farClipping;     ///< Distance of the far clipping plane.
    int _windowWidth;       ///< Width of the camera's window/viewport (in pixels).
    int _windowHeight;      ///< Height of the camera's window/viewport (in pixels).
    bool _isActive;         ///< Indicates if the camera is active.
};
