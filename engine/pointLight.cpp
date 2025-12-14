#include "pointLight.h"

#include <GL/freeglut.h>
#include <glm/gtc/type_ptr.hpp>

/**
 * @brief Constructor for the PointLight class.
 *
 * Creates a new instance of PointLight with the following default parameters:
 * - Radius: `5.0f`.
 *
 * The point light emits light in all directions from a specific position with
 * a visible effect up to a distance defined by the radius.
 */
PointLight::PointLight()
    : Light{ "PointLight" }
{
    this->setRadius(5.0f);
}

///// Setter

/**
 * @brief Sets the radius of the `PointLight`.
 *
 * The radius determines the maximum distance up to which the light has an effect.
 * A larger radius increases the area illuminated by the light.
 *
 * @param newRadius The new radius of the `PointLight`.
 */
void LIB_API PointLight::setRadius(const float newRadius)
{
    this->_radius = newRadius;
}

///// Render PointLight

/**
 * @brief Renders the point light.
 *
 * This function configures the point light parameters in OpenGL,
 * including the position and colors of the light. It is automatically called by the engine.
 *
 * @param viewMatrix The view matrix to use for rendering this object.
 */
void LIB_API PointLight::render(const glm::mat4 viewMatrix) const
{
    Node::render(viewMatrix);

    // Enable the light source specified by the current ID.
    glEnable(GL_LIGHT0 + this->_lightId);

    // Define the light position as (0.0f, 0.0f, 0.0f, 1.0f),
    // which indicates a point light.
    const glm::vec4 lightPosition(0.0f, 0.0f, 0.0f, 1.0f);

    const glm::vec4 ambient(this->_ambientColor, 1.0f);
    const glm::vec4 diffuse(this->_diffuseColor, 1.0f);
    const glm::vec4 specular(this->_specularColor, 1.0f);

    // Special value to indicate a point light.
    float cutoff = 180.0f;

    // Calculate the constant attenuation of the light based on the radius.
    const float constantAttenuation = 1.0f / this->_radius;

    // Get the identifier of the current light.
    const int currentLight = Light::getCurrentLight(this->_lightId);

    // Configure the light parameters in OpenGL.
    glLightfv(currentLight, GL_POSITION, glm::value_ptr(lightPosition));
    glLightfv(currentLight, GL_AMBIENT, glm::value_ptr(ambient));
    glLightfv(currentLight, GL_DIFFUSE, glm::value_ptr(diffuse));
    glLightfv(currentLight, GL_SPECULAR, glm::value_ptr(specular));
    glLightfv(currentLight, GL_SPOT_CUTOFF, &cutoff);
    glLightf(currentLight, GL_CONSTANT_ATTENUATION, constantAttenuation);
}
