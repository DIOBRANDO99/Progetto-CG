#include "camera.h"


/**
 * @brief Constructor for the Camera class.
 *
 * Initializes a new Camera instance with default values:
 * - Field of view (FOV): 90 degrees
 * - Near clipping plane: 0.01
 * - Far clipping plane: 1000.0
 * - Active state: false
 * - Window dimensions: width and height set to 0
 * - Priority: 2
 *
 * @param type The type of the camera.
 */
Camera::Camera(const std::string& type)
    : Node{ type }
{
    this->setFov(90.0f);
    this->setNearClipping(0.01f);
    this->setFarClipping(1000.0f);
    this->_isActive = false;
    this->setWindowSize(0, 0);
    this->setPriority(2);
}


/**
 * @brief Returns the field of view (FOV) of the camera.
 * @return Field of view (FOV) in degrees.
 */
float Camera::getFov() const {
    return this->_fov;
}


/**
 * @brief Returns the distance of the near clipping plane.
 * @return Near clipping plane distance.
 */
float Camera::getNearClipping() const {
    return this->_nearClipping;
}


/**
 * @brief Returns the distance of the far clipping plane.
 * @return Far clipping plane distance.
 */
float Camera::getFarClipping() const {
    return this->_farClipping;
}


/**
 * @brief Returns the width of the window/viewport.
 * @return Window width in pixels.
 */
int Camera::getWindowWidth() const {
    return this->_windowWidth;
}


/**
 * @brief Returns the height of the window/viewport.
 * @return Window height in pixels.
 */
int Camera::getWindowHeight() const {
    return this->_windowHeight;
}


/**
 * @brief Checks if the camera is active.
 * @return true if the camera is active, false otherwise.
 */
bool Camera::isActive() const {
    return this->_isActive;
}


/**
 * @brief Calculates the inverse matrix of the camera.
 * 
 * The inverse matrix is computed from the camera's local transformation matrix
 * and is used for view transformations in rendering.
 * 
 * @return Inverse matrix of the camera as `glm::mat4`.
 */
glm::mat4 Camera::getInverseMatrix() {
    return glm::inverse(getLocalMatrix());
}


/**
 * @brief Sets the distance of the near clipping plane.
 * @param newNearClipping New distance of the near clipping plane.
 */
void Camera::setNearClipping(const float newNearClipping) {
    this->_nearClipping = newNearClipping;
}


/**
 * @brief Sets the distance of the far clipping plane.
 * @param newFarClipping New distance of the far clipping plane.
 */
void Camera::setFarClipping(const float newFarClipping) {
    this->_farClipping = newFarClipping;
}


/**
 * @brief Sets the window/viewport dimensions.
 * @param newWidth New window width in pixels.
 * @param newHeight New window height in pixels.
 */
void Camera::setWindowSize(const int newWidth, const int newHeight) {
    this->_windowWidth = newWidth;
    this->_windowHeight = newHeight;
}


/**
 * @brief Sets the field of view (FOV) of the camera.
 * @param newFov New field of view (FOV) in degrees.
 */
void Camera::setFov(const float newFov) {
    this->_fov = newFov;
}


/**
 * @brief Sets the active state of the camera.
 * @param newIsActive New active state of the camera.
 */
void Camera::setActive(const bool newIsActive) {
    this->_isActive = newIsActive;
}
