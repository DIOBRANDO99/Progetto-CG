#include "spotLight.h"


#include <GL/freeglut.h>
#include "glm/ext.hpp"


/**
 * @brief Constructor for the `SpotLight` class.
 *
 * Creates a new instance of `SpotLight` with the following default parameters:
 *
 * - Direction: `(0.0f, 1.0f, 0.0f)` (upward).
 * - Cutoff angle: `45.0f` degrees, defines the width of the cone.
 * - Exponent: `8.0f`, influences the concentration of light in the cone.
 * - Radius: `1.0f`, determines the distance at which the light has an effect.
 */
SpotLight::SpotLight()
    : Light{ "SpotLight" }
{
    this->setDirection(glm::vec3(0.0f, 1.0f, 0.0f));
    this->setCutoff(45.0f);
    this->setExponent(8.0f);
    this->setRadius(1.0f);
}


///// Setter


/**
 * @brief Sets the cutoff angle for this `SpotLight`.
 *
 * The cutoff angle determines the width of the light cone.
 *
 * @param newCutoff The new cutoff value (in degrees) for this spot light.
 */
void LIB_API SpotLight::setCutoff(const float newCutoff)
{
    this->_cutoff = newCutoff;
}


/**
 * @brief Sets the radius of the `SpotLight`.
 *
 * This value defines the distance at which the light has an effect.
 *
 * @param newRadius The new radius for this spot light.
 */
void LIB_API SpotLight::setRadius(const float newRadius)
{
    this->_radius = newRadius;
}


/**
 * @brief Sets the exponent of the `SpotLight`.
 *
 * The exponent controls the concentration of light within the cone.
 * A higher value makes the light cone narrower and more focused.
 *
 * @param newExponent The new exponent for this `SpotLight`.
 */
void LIB_API SpotLight::setExponent(const float newExponent)
{
    this->_exponent = newExponent;
}


/**
 * @brief Changes the direction the light is pointing toward.
 *
 * The direction specifies the vector toward which the light cone is oriented.
 *
 * @param newDirection The new light direction.
 */
void LIB_API SpotLight::setDirection(const glm::vec3 newDirection)
{
    this->_direction = newDirection;
}


/**
 * @brief Gets the current direction of the light.
 *
 * @return The directional vector of the light.
 */
glm::vec3 LIB_API SpotLight::getDirection() const
{
    return this->_direction;
}


///// Render spotLight


/**
 * @brief Renders the spot light.
 *
 * This function configures the spot light parameters in OpenGL,
 * including the position, direction, and colors of the light.
 *
 * @param viewMatrix The view matrix to use for rendering this object.
 */
void LIB_API SpotLight::render(const glm::mat4 viewMatrix) const
{
    Node::render(viewMatrix);


    // Enable the light source specified by the current ID.
    glEnable(GL_LIGHT0 + this->_lightId);


    // Position of the light in the scene coordinate system.
    const glm::vec4 lightPosition(this->_direction, 1.0f);


    // Direction of the light cone.
    const glm::vec3 lightDirection(0.0f, -0.1f, 0.0f);


    // Colors of the light.
    const glm::vec4 ambient(this->_ambientColor, 1.0f);
    const glm::vec4 diffuse(this->_diffuseColor, 1.0f);
    const glm::vec4 specular(this->_specularColor, 1.0f);


    // Calculate attenuation based on the radius.
    const float constantAttenuation = 1.0f / (this->_radius / 100);


    // Get the identifier of the current light.
    const int currentLight = Light::getCurrentLight(this->_lightId);


    // Configure the light parameters in OpenGL.
    glLightfv(currentLight, GL_POSITION, glm::value_ptr(lightPosition));
    glLightfv(currentLight, GL_SPOT_DIRECTION, glm::value_ptr(lightDirection));
    glLightfv(currentLight, GL_AMBIENT, glm::value_ptr(ambient));
    glLightfv(currentLight, GL_DIFFUSE, glm::value_ptr(diffuse));
    glLightfv(currentLight, GL_SPECULAR, glm::value_ptr(specular));
    glLightfv(currentLight, GL_SPOT_CUTOFF, &this->_cutoff);
    glLightf(currentLight, GL_CONSTANT_ATTENUATION, constantAttenuation);
    glLightf(currentLight, GL_SPOT_EXPONENT, this->_exponent);
}
