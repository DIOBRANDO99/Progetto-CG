#pragma once


#include "node.h"
#include "Common.h"


/**
 * @class Light
 * @brief Serves as a base for implementing lights in the scene.
 *
 * The `Light` class represents a generic light within the scene and serves as a base class
 * for deriving other specific light types, such as point lights, directional lights, or spotlights.
 * It includes attributes for ambient, diffuse, and specular colors, as well as a unique ID to
 * identify each light. ID management ensures that the maximum number of lights supported
 * by OpenGL is not exceeded.
 */
class LIB_API Light : public Node
{
public:


    /**
     * @brief Constructor of the `Light` class.
     * @param type The type of light (e.g., "PointLight", "SpotLight").
     */
    Light(const std::string& type);


    /**
     * @brief Destructor of the `Light` class.
     *
     * Removes the light by decrementing the global light ID counter.
     */
    ~Light();


    // Getter


    /**
     * @brief Returns the OpenGL light number associated with the ID.
     * @param lightId The light ID.
     * @return The OpenGL light number.
     */
    int getCurrentLight(const int lightId) const;


    /**
     * @brief Returns the ambient color of the light.
     * @return The ambient color of the light as a `glm::vec3`.
     */
    glm::vec3 getAmbientColor() const;


    /**
     * @brief Returns the diffuse color of the light.
     * @return The diffuse color of the light as a `glm::vec3`.
     */
    glm::vec3 getDiffuseColor() const;


    /**
     * @brief Returns the specular color of the light.
     * @return The specular color of the light as a `glm::vec3`.
     */
    glm::vec3 getSpecularColor() const;


    // Setter


    /**
     * @brief Sets the ambient color of the light.
     * @param newColor The new ambient color as a `glm::vec3`.
     */
    void setAmbientColor(const glm::vec3 newColor);


    /**
     * @brief Sets the diffuse color of the light.
     * @param newColor The new diffuse color as a `glm::vec3`.
     */
    void setDiffuseColor(const glm::vec3 newColor);


    /**
     * @brief Sets the specular color of the light.
     * @param newColor The new specular color as a `glm::vec3`.
     */
    void setSpecularColor(const glm::vec3 newColor);


    /**
     * @brief Resets the light ID counter.
     *
     * This method can be used to initialize the lighting system,
     * resetting the light ID counter to its initial value.
     */
    static void resetNextLightId();


protected:


    static int nextLightId;  ///< ID of the next available light.


    glm::vec3 _ambientColor;   ///< Ambient color of the light.
    glm::vec3 _diffuseColor;   ///< Diffuse color of the light.
    glm::vec3 _specularColor;  ///< Specular color of the light.


    int _lightId;              ///< ID of the current light.
};
