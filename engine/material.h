#pragma once


#include <memory>
#include "object.h"
#include "texture.h"
#include "Common.h"


/**
 * @class Material
 * @brief Represents a material that provides color and texture to meshes.
 *
 * The `Material` class manages the visual attributes of a material, such as emission color,
 * ambient color, diffuse color, and specular color. It also supports defining
 * shininess, alpha value, and applying a texture.
 *
 * A material is applied to a mesh to determine how it interacts with light
 * and how it is displayed in the scene.
 */
class LIB_API Material : public Object
{
public:
    /**
     * @brief Default constructor for the `Material` class.
     *
     * Initializes a material with default values for emission, ambient color,
     * diffuse color, specular color, shininess, and transparency.
     */
    Material();
    virtual ~Material() = default;


    // Getter


    /**
     * @brief Returns the emission color of the material.
     * @return The emission color of the material.
     */
    glm::vec3 getEmissionColor() const;

    /**
     * @brief Returns the ambient color of the material.
     * @return The ambient color of the material.
     */
    glm::vec3 getAmbientColor() const;

    /**
     * @brief Returns the diffuse color of the material.
     * @return The diffuse color of the material.
     */
    glm::vec3 getDiffuseColor() const;

    /**
     * @brief Returns the specular color of the material.
     * @return The specular color of the material.
     */
    glm::vec3 getSpecularColor() const;

    /**
     * @brief Returns the shininess of the material.
     * @return The shininess value.
     */
    float getShininess() const;

    /**
     * @brief Returns the alpha value of the material.
     * @return The alpha value.
     */
    float getAlpha() const;

    /**
     * @brief Returns the texture associated with the material.
     * @return The texture pointer.
     */
    std::shared_ptr<Texture> getTexture() const;


    // Setter


    /**
     * @brief Changes the emission color of the material.
     * @param newColor The new emission color.
     */
    void setEmissionColor(const glm::vec3 newColor);


    /**
     * @brief Changes the ambient color of the material.
     * @param newColor The new ambient color.
     */
    void setAmbientColor(const glm::vec3 newColor);


    /**
     * @brief Changes the diffuse color of the material.
     * @param newColor The new diffuse color.
     */
    void setDiffuseColor(const glm::vec3 newColor);


    /**
     * @brief Changes the specular color of the material.
     * @param newColor The new specular color.
     */
    void setSpecularColor(const glm::vec3 newColor);


    /**
     * @brief Changes the shininess value of the material.
     * @param newShininess The new shininess value.
     */
    void setShininess(const float newShininess);


    /**
     * @brief Changes the alpha value of the material.
     * @param newAlpha The new alpha value.
     */
    void setAlpha(const float newAlpha);


    /**
     * @brief Sets the texture associated with the material.
     * @param newTexture The new texture to apply.
     */
    void setTexture(const std::shared_ptr<Texture> newTexture);


    /**
     * @brief Renders the material using the current settings.
     * @param viewMatrix The view matrix to use.
     */
    void render(const glm::mat4 viewMatrix) const override;


private:
    glm::vec3 _emissionColor; ///< Emission color of the material.
    glm::vec3 _ambientColor; ///< Ambient color of the material.
    glm::vec3 _diffuseColor; ///< Diffuse color of the material.
    glm::vec3 _specularColor; ///< Specular color of the material.
    float _shininess; ///< Shininess of the material.
    float _alpha; ///< Alpha value of the material.
    std::shared_ptr<Texture> _texture; ///< Texture applied to the material.
};
