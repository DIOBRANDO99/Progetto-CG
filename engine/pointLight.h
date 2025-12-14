#pragma once


#include "Common.h"
#include "light.h"


/**
 * @file PointLight.h
 * @brief Declaration of the PointLight class.
 *
 * The `PointLight` class represents a light source that emits light in all directions
 * from a specific position, with a visible effect up to a distance defined by the radius.
 */


 /**
  * @class PointLight
  * @brief Represents a point light.
  *
  * A `PointLight` emits light in all directions from a specific position
  * and is used to simulate light sources such as a light bulb or candle.
  *
  * The point light has a visible effect up to a certain distance, defined by the radius.
  * Beyond this distance, the light gradually attenuates.
  */
class LIB_API PointLight : public Light
{
public:
    /**
     * @brief Default constructor.
     *
     * Initializes a `PointLight` with a default radius of `1.0f`.
     */
    PointLight();


    virtual ~PointLight() = default;


    /**
     * @brief Sets the radius of the point light.
     *
     * @param newRadius The maximum distance of the light's influence.
     */
    void setRadius(const float newRadius);


    /**
     * @brief Renders the point light.
     *
     * Configures the point light parameters in OpenGL for the current scene.
     *
     * @param viewMatrix The view matrix to use.
     */
    void render(const glm::mat4 viewMatrix) const override;


private:
    float _radius; ///< Maximum distance of the light's influence.
};
