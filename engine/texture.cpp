#include "texture.h"

#include <GL/freeglut.h>

#define FREEIMAGE_LIB
#include <FreeImage.h>

/**
 * @brief Creates a new instance of `Texture` by loading an image file from the specified path.
 *
 * The constructor loads an image from a file using FreeImage and creates an OpenGL texture. If image loading fails,
 * the `bitmap` pointer is set to `nullptr`.
 *
 * @param path The path of the image file to load as a texture.
 *
 * If the image is loaded successfully, it is converted to a 32-bit (RGBA) format and configured as an OpenGL texture.
 * If loading fails, it is simply set to `nullptr` and no texture is created.
 */
Texture::Texture(const std::string path)
    : Object{ "Texture" }, _textureId{ 0 }
{
    // Load the image from the specified path using FreeImage.
    FIBITMAP* bmp = FreeImage_Load(FreeImage_GetFileType(path.c_str(), 0), path.c_str());

    if (bmp == nullptr)
    {
        LOG_ERROR("Impossible to load the texture \"" + path + "\".");
        this->_bitmap = nullptr;
        return;
    }

    // Convert the loaded image to a 32-bit (RGBA) format.
    this->_bitmap = (void*)FreeImage_ConvertTo32Bits(bmp);

    // Unload the original image that is no longer needed to free memory.
    FreeImage_Unload(bmp);

    // Number of textures = 1 // Generate the ID
    glGenTextures(1, &this->_textureId);
    glBindTexture(GL_TEXTURE_2D, this->_textureId); // Currently active texture

    // Set texture wrapping mode to GL_REPEAT,
    // which repeats the texture if coordinates exceed the [0,1] range.
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    // Magnification filter // prevents aliasing when enlarging
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // Minification filter // prevents jittering
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    const int width = FreeImage_GetWidth((FIBITMAP*)this->_bitmap);
    const int height = FreeImage_GetHeight((FIBITMAP*)this->_bitmap);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_BGRA_EXT, GL_UNSIGNED_BYTE, (void*)FreeImage_GetBits((FIBITMAP*)this->_bitmap));
}

/**
 * @brief Frees the memory used by this texture.
 *
 * This destructor deletes the texture associated with the specified ID in OpenGL and unloads
 * the loaded image to free memory.
 */
Texture::~Texture()
{
    // Delete the texture associated with the specified ID to free resources in OpenGL.
    glDeleteTextures(1, &this->_textureId);

    if (this->_bitmap != nullptr)
        // Unload the image to free memory used by FreeImage.
        FreeImage_Unload((FIBITMAP*)this->_bitmap);
}

///// Render texture

/**
 * @brief Renders the texture.
 *
 * This function is automatically called by the engine and should not be called manually.
 *
 * @param viewMatrix Matrix to use for rendering this object.
 *
 * Binds the current texture to the 2D texture target in OpenGL and enables the use of 2D textures.
 * The texture identified by `this->_textureId` is used for mapping on 3D objects.
 */
void LIB_API Texture::render(const glm::mat4 viewMatrix) const
{
    glBindTexture(GL_TEXTURE_2D, this->_textureId);

    // Enable the use of 2D textures in OpenGL.
    glEnable(GL_TEXTURE_2D);
}

/**
 * @brief Checks if the texture was loaded correctly.
 *
 * @return `true` if the texture was loaded successfully, `false` otherwise.
 */
bool Texture::isLoaded() const {
    return (_textureId != 0 && _bitmap != nullptr);
}
