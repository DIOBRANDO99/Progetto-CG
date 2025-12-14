#pragma once


#include "Common.h"
#include "camera.h"


/**
 * @file PerspectiveCamera.h
 * @brief Declaration of the `PerspectiveCamera` class.
 *
 * The `PerspectiveCamera` class represents a camera that uses perspective projection
 * to simulate the visual perception of objects based on their distance from the camera.
 */


 /**
  * @class PerspectiveCamera
  * @brief Represents a camera with perspective projection.
  *
  * This class extends the base `Camera` class to implement perspective projection.
  * Unlike orthographic cameras, perspective cameras simulate the visual perception of objects,
  * where distant objects appear smaller than nearby ones, creating a depth effect.
  */
class LIB_API PerspectiveCamera : public Camera
{
public:
    /**
     * @brief Default constructor for `PerspectiveCamera`.
     *
     * Initializes a perspective camera with default parameters for the field of view,
     * near and far clipping planes, and aspect ratio.
     */
    PerspectiveCamera();


    virtual ~PerspectiveCamera() = default;


    /**
     * @brief Renders the scene using perspective projection.
     *
     * Configures a perspective projection matrix in OpenGL and applies rendering
     * with a perspective effect.
     *
     * @param viewMatrix The view matrix to use for rendering.
     */
    void render(const glm::mat4 viewMatrix) const override;
};
