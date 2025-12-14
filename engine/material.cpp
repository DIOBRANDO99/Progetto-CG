#include "material.h"
#include <GL/freeglut.h>
#include <glm/gtc/type_ptr.hpp>

/**
 * @brief Default constructor for the `Material` class.
 *
 * Creates a new instance of `Material` with the following default parameters:
 * - Emission color: (0.0f, 0.0f, 0.0f)
 * - Ambient color: (0.75f, 0.75f, 0.75f)
 * - Diffuse color: (0.75f, 0.75f, 0.75f)
 * - Specular color: (0.75f, 0.75f, 0.75f)
 * - Shininess: 64.0f
 * - Alpha value: 1.0f
 * - Texture: No texture applied.
 */
Material::Material()
    : Object("Material")
{
    this->setEmissionColor(glm::vec3(0.0f, 0.0f, 0.0f));
    this->setAmbientColor(glm::vec3(0.75f, 0.75f, 0.75f));
    this->setDiffuseColor(glm::vec3(0.75f, 0.75f, 0.75f));
    this->setSpecularColor(glm::vec3(0.75f, 0.75f, 0.75f));
    this->setShininess(64.0f);
    this->setAlpha(1.0f);
    this->setTexture(nullptr);
}

// Getter

glm::vec3 LIB_API Material::getEmissionColor() const {
    return _emissionColor;
}

glm::vec3 LIB_API Material::getAmbientColor() const {
    return _ambientColor;
}

glm::vec3 LIB_API Material::getDiffuseColor() const {
    return _diffuseColor;
}

glm::vec3 LIB_API Material::getSpecularColor() const {
    return _specularColor;
}

float LIB_API Material::getShininess() const {
    return _shininess;
}

float LIB_API Material::getAlpha() const {
    return _alpha;
}

std::shared_ptr<Texture> LIB_API Material::getTexture() const {
    return _texture;
}

// Setter

void LIB_API Material::setEmissionColor(const glm::vec3 newColor) {
    this->_emissionColor = newColor;
}

void LIB_API Material::setAmbientColor(const glm::vec3 newColor) {
    this->_ambientColor = newColor;
}

void LIB_API Material::setDiffuseColor(const glm::vec3 newColor) {
    this->_diffuseColor = newColor;
}

void LIB_API Material::setSpecularColor(const glm::vec3 newColor) {
    this->_specularColor = newColor;
}

void LIB_API Material::setShininess(const float newShininess) {
    this->_shininess = newShininess;
}

void LIB_API Material::setAlpha(const float newAlpha) {
    this->_alpha = newAlpha;
}

void LIB_API Material::setTexture(const std::shared_ptr<Texture> newTexture) {
    this->_texture = newTexture;
}

// Render Material

void LIB_API Material::render(const glm::mat4 viewMatrix) const {
    glDisable(GL_TEXTURE_2D);

    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, glm::value_ptr(this->_emissionColor));
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, glm::value_ptr(this->_ambientColor));
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, glm::value_ptr(this->_diffuseColor));
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, glm::value_ptr(this->_specularColor));
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, this->_shininess);

    if (this->_texture != nullptr) {
        this->_texture->render(viewMatrix);
    }
}
