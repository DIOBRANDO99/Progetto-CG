#include "light.h"

#include <GL/freeglut.h>
#include <iostream>

// Tracks the next ID to assign to a new light.
int Light::nextLightId = 0;

/**
 * @brief Constructor for the `Light` class.
 * @param type The type of light (e.g., "PointLight", "SpotLight").
 */
Light::Light(const std::string& type)
    : Node{ type }
{
    this->setPriority(1);

    int maxNumberOfLights;
    glGetIntegerv(GL_MAX_LIGHTS, &maxNumberOfLights);

    this->_lightId = Light::nextLightId;
    std::cout << "This light: " << this->_lightId << std::endl;

    if (this->_lightId >= maxNumberOfLights)
    {
        WARNING("Maximum number of lights exceeded: (" << maxNumberOfLights << ").");
        return;
    }

    this->setAmbientColor(glm::vec3(0.0f, 0.0f, 0.0f));
    this->setDiffuseColor(glm::vec3(1.0f, 1.0f, 1.0f));
    this->setSpecularColor(glm::vec3(1.0f, 1.0f, 1.0f));

    Light::nextLightId++;
}

/**
 * @brief Destructor for the `Light` class.
 */
Light::~Light()
{
    nextLightId--;
}

// Getter

/**
 * @brief Returns the OpenGL light number associated with the ID.
 * @param lightId The light ID.
 * @return The OpenGL light number.
 */
int LIB_API Light::getCurrentLight(const int lightId) const
{
    return GL_LIGHT0 + lightId;
}

/**
 * @brief Returns the ambient color of the light.
 * @return The ambient color as a `glm::vec3`.
 */
glm::vec3 LIB_API Light::getAmbientColor() const
{
    return _ambientColor;
}

/**
 * @brief Returns the diffuse color of the light.
 * @return The diffuse color as a `glm::vec3`.
 */
glm::vec3 LIB_API Light::getDiffuseColor() const
{
    return _diffuseColor;
}

/**
 * @brief Returns the specular color of the light.
 * @return The specular color as a `glm::vec3`.
 */
glm::vec3 LIB_API Light::getSpecularColor() const
{
    return _specularColor;
}

// Setter

/**
 * @brief Sets the ambient color of the light.
 * @param newColor The new ambient color as a `glm::vec3`.
 */
void LIB_API Light::setAmbientColor(const glm::vec3 newColor)
{
    this->_ambientColor = newColor;
}

/**
 * @brief Sets the diffuse color of the light.
 * @param newColor The new diffuse color as a `glm::vec3`.
 */
void LIB_API Light::setDiffuseColor(const glm::vec3 newColor)
{
    this->_diffuseColor = newColor;
}

/**
 * @brief Sets the specular color of the light.
 * @param newColor The new specular color as a `glm::vec3`.
 */
void LIB_API Light::setSpecularColor(const glm::vec3 newColor)
{
    this->_specularColor = newColor;
}

/**
 * @brief Resets the light ID counter.
 * 
 * This method can be used to initialize the light system,
 * resetting the light ID counter to its initial value.
 */
void LIB_API Light::resetNextLightId()
{
    Light::nextLightId = 0;
}
