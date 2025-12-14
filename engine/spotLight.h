#pragma once


#include "Common.h"
#include "light.h"


/**
 * @file SpotLight.h
 * @brief Declaration of the SpotLight class for representing a spot light.
 *
 * A `SpotLight` emits light in a cone shape with a specific angle and distance.
 */


 /**
  * @class SpotLight
  * @brief Represents a spot light in a 3D scene.
  *
  * A `SpotLight` emits light in a cone shape and is used to simulate
  * effects like a flashlight or spotlight. The light is directional and has attenuation
  * based on radius and cutoff angle.
  */
class LIB_API SpotLight : public Light
{
public:
    /**
     * @brief Default constructor.
     *
     * Initializes a `SpotLight` with default parameters:
     * - Direction: `(0.0f, 1.0f, 0.0f)`.
     * - Cutoff: `45.0f`.
     * - Exponent: `8.0f`.
     * - Radius: `1.0f`.
     */
    SpotLight();


    virtual ~SpotLight() = default;


    /**
     * @brief Sets the cutoff angle for this `SpotLight`.
     *
     * @param newCutoff The cutoff angle (in degrees).
     */
    void setCutoff(const float newCutoff);


    /**
     * @brief Sets the light radius.
     *
     * @param newRadius The maximum distance of the light's influence.
     */
    void setRadius(const float newRadius);


    /**
     * @brief Sets the light exponent.
     *
     * @param newExponent The concentration level of the light within the cone.
     */
    void setExponent(const float newExponent);


    /**
     * @brief Sets the light direction.
     *
     * @param newDirection The directional vector of the light.
     */
    void setDirection(const glm::vec3 newDirection);


    /**
     * @brief Gets the current light direction.
     *
     * @return The directional vector of the light.
     */
    glm::vec3 getDirection() const;


    /**
     * @brief Renders the spot light in the scene.
     *
     * @param viewMatrix The view matrix to use for rendering.
     */
    void render(const glm::mat4 viewMatrix) const override;


private:
    float _cutoff; ///< Light cone angle (in degrees).
    float _radius; ///< Maximum distance of the light's influence.
    float _exponent; ///< Light concentration within the cone.
    glm::vec3 _direction; ///< Light direction.
};
