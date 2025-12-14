#pragma once

#define GL_TEXTURE_MAX_ANISOTROPY_EXT        0x84FE

#define GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT    0x84FF


#include "Common.h"
#include "object.h"


/**
 * @file Texture.h
 * @brief Declaration of the Texture class for texture management in OpenGL.
 *
 * The `Texture` class allows loading images from files and applying them as textures
 * on 3D models. It is designed to integrate with OpenGL and uses the FreeImage library
 * for image loading.
 */

 /**
  * @class Texture
  * @brief Represents a texture that allows applying images to a 3D model.
  *
  * The `Texture` class represents a texture that is applied to 3D models,
  * enabling the display of images on mesh surfaces. It handles loading
  * an image from a specified path and rendering the texture on 3D objects.
  */
class LIB_API Texture : public Object
{
public:
    /**
     * @brief Constructor of the Texture class.
     *
     * This constructor loads an image from a specified path using the FreeImage library
     * and configures the texture in OpenGL. If loading fails, the texture is invalid.
     *
     * @param path The path to the image file to load as a texture.
     */
    Texture(const std::string path);


    /**
     * @brief Destructor of the Texture class.
     *
     * Releases all allocated resources, including OpenGL textures and loaded image data.
     */
    ~Texture();


    /**
     * @brief Checks if the texture was loaded successfully.
     *
     * @return `true` if the texture was loaded successfully, `false` otherwise.
     */
    bool isLoaded() const;


    /**
     * @brief Renders the texture.
     *
     * Binds the current texture to the 2D texture target in OpenGL
     * and enables 2D texture usage for rendering.
     *
     * @param viewMatrix The view matrix to use for rendering.
     */
    void render(const glm::mat4 viewMatrix) const override;


private:
    /**
     * @brief Pointer to the image data in memory.
     *
     * This pointer is used to store the image data loaded
     * via the FreeImage library. It is converted to an OpenGL-compatible format.
     */
    void* _bitmap;


    /**
     * @brief OpenGL texture identifier.
     *
     * This ID is assigned by OpenGL to uniquely represent the texture.
     */
    unsigned int _textureId;
};
