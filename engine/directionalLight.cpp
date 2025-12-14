#include "directionalLight.h"


#include <GL/freeglut.h>
#include <glm/gtc/type_ptr.hpp>


/**
 * @brief Constructor of the DirectionalLight class.
 *
 * Creates a new instance of `DirectionalLight` with the following default parameters:
 * - Direction: (0.0f, 1.0f, 0.0f) (Upward).
 *
 * Note: The default direction indicates that the light is oriented upward along the Y axis,
 * simulating the effect of light coming from above, like the sun.
 */
DirectionalLight::DirectionalLight()
    : Light{ "DirectionalLight" }
{
    this->setDirection(glm::vec3(0.0f, 1.0f, 0.0f));
}


/**
 * @brief Changes the direction in which the light is pointed.
 *
 * @param newDirection The new direction vector for the light.
 */
void LIB_API DirectionalLight::setDirection(const glm::vec3 newDirection)
{
    this->_direction = newDirection;
}


/**
 * @brief Renders the directional light.
 *
 * This function is automatically called by the engine and should not be invoked manually.
 *
 * @param viewMatrix The view matrix to use for rendering.
 *
 * Details:
 * - Enables the light source specified by the light ID.
 * - Sets the light position as a 4D vector, where the value `w = 0.0f` indicates a directional light.
 * - Sets the ambient, diffuse, and specular colors of the light.
 */
void LIB_API DirectionalLight::render(const glm::mat4 viewMatrix) const
{
    // Call the base class `Node` method to handle basic rendering.
    Node::render(viewMatrix);


    // Enable the current light in OpenGL.
    glEnable(GL_LIGHT0 + this->_lightId);


    // Light position: the w component = 0.0f indicates a directional light.
    const glm::vec4 lightPosition(_direction, 0.0f);


    // Ambient, diffuse, and specular colors of the light.
    const glm::vec4 ambient(this->_ambientColor, 1.0f);
    const glm::vec4 diffuse(this->_diffuseColor, 1.0f);
    const glm::vec4 specular(this->_specularColor, 1.0f);


    // Get the ID of the current light.
    const int currentLight = Light::getCurrentLight(this->_lightId);


    // Configure the light properties in OpenGL.
    glLightfv(currentLight, GL_POSITION, glm::value_ptr(lightPosition));
    glLightfv(currentLight, GL_AMBIENT, glm::value_ptr(ambient));
    glLightfv(currentLight, GL_DIFFUSE, glm::value_ptr(diffuse));
    glLightfv(currentLight, GL_SPECULAR, glm::value_ptr(specular));
}
