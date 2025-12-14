#pragma once


#include "light.h"
#include "Common.h"


/**
 * @class DirectionalLight
 * @brief Represents a directional light.
 *
 * A directional light comes from an infinite distance with a specific direction.
 * This light simulates illumination sources like the sun, emitting parallel rays
 * that illuminate the scene from a specific direction.
 */
class LIB_API DirectionalLight : public Light
{


public:


    /**
     * @brief Default constructor of the `DirectionalLight` class.
     *
     * Initializes the directional light with a default direction
     * oriented upward (0.0f, 1.0f, 0.0f).
     */
    DirectionalLight();
    virtual ~DirectionalLight() = default;


    /**
     * @brief Changes the direction of the directional light.
     * @param newDirection The new direction vector for the light.
     */
    void setDirection(const glm::vec3 newDirection);


    /**
     * @brief Renders the directional light.
     *
     * @param viewMatrix The view matrix used for rendering.
     */
    void render(const glm::mat4 viewMatrix) const override;


private:


    glm::vec3 _direction; ///< Light direction.
};
