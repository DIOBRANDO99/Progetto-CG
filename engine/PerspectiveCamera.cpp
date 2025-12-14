#include "PerspectiveCamera.h"

#include <GL/freeglut.h>
#include <glm/gtc/type_ptr.hpp>

/**
 * @brief Constructor for the perspective camera.
 *
 * Initializes a new instance of `PerspectiveCamera` with default parameters.
 * This camera applies a perspective projection for scene rendering.
 */
PerspectiveCamera::PerspectiveCamera()
    : Camera{ "PerspectiveCamera" }
{}

///// Render PerspectiveCamera

/**
 * @brief Renders the scene using a perspective projection.
 *
 * Configures a perspective projection matrix in OpenGL and applies rendering
 * with perspective effect. This function is automatically called by the engine
 * and should not be invoked manually.
 *
 * @param viewMatrix The view matrix to use for rendering this object.
 */
void LIB_API PerspectiveCamera::render(const glm::mat4 viewMatrix) const
{
    // Verifica se la telecamera � attiva
    if (!this->_isActive)
        return;

    Node::render(viewMatrix);

    // Calculate the window aspect ratio to maintain correct proportions
    const float aspectRatio = static_cast<float>(this->_windowWidth) / static_cast<float>(this->_windowHeight);

    // Configure the perspective projection matrix
    const glm::mat4 perspective_matrix = glm::perspective(glm::radians(this->_fov), aspectRatio, this->_nearClipping, this->_farClipping);

    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(perspective_matrix));
}
