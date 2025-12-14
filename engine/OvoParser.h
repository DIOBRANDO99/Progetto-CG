#pragma once


#include <unordered_map>
#include <filesystem>
#include "Common.h"
#include "mesh.h"
#include "node.h"
#include "light.h"
#include "material.h"
#include "MeshData.h"
#include "texture.h"
#include "directionalLight.h"
#include "pointLight.h"
#include "spotLight.h"


/**
 * @class OVOParser
 * @brief Parser for loading scene graphs from OVO files.
 *
 * The `OVOParser` class provides functionality to load and parse scene data from the OVO file format.
 * It converts data from these files into a scene graph structure composed of nodes, meshes, materials, and lights.
 *
 * ### Main features:
 * - Loading a complete scene graph from an OVO file.
 * - Parsing data chunks corresponding to nodes, meshes, materials, and lights.
 * - Extracting strings from binary data.
 * - Managing a map to avoid material duplication.
 */
class LIB_API OVOParser
{
public:
    /**
     * @brief Loads a scene graph from an OVO file.
     *
     * This function reads an `.ovo` file specified by the `filePath` path, parses the data contained within,
     * and constructs a scene graph structure composed of nodes, meshes, lights, and materials.
     *
     * @param filePath The path to the `.ovo` file to load.
     * @return A shared pointer to the root node of the loaded scene.
     *
     * @throws std::runtime_error If the file cannot be opened or if the file data is corrupted.
     */
    static std::shared_ptr<Node> fromFile(const std::string filePath);


private:
    /**
     * @brief Parses a data chunk to create a scene node.
     *
     * This method extracts node data from the provided chunk and constructs a `Node` object.
     * It includes information such as the node name, transformation matrix, and number of children.
     *
     * @param chunkData The chunk data in binary format.
     * @param chunkSize The size of the chunk in bytes.
     * @return A pair containing a shared pointer to the node and the number of associated children.
     */
    static std::pair<std::shared_ptr<Node>, uint32_t> parseNodeChunk(const uint8_t* chunkData, const uint32_t chunkSize);


    /**
     * @brief Parses a data chunk to create a mesh.
     *
     * This method extracts mesh data from the provided chunk and constructs a `Mesh` object populated
     * with information about vertices, faces, normals, and UV coordinates.
     *
     * @param chunkData The chunk data in binary format.
     * @param chunkSize The size of the chunk in bytes.
     * @return A pair containing a shared pointer to the mesh and the number of associated children.
     */
    static std::pair<std::shared_ptr<Mesh>, uint32_t> parseMeshChunk(const uint8_t* chunkData, const uint32_t chunkSize);


    /**
     * @brief Parses a data chunk to create a material.
     *
     * This method extracts material data from the provided chunk and constructs a `Material` object
     * with information such as the name, albedo and emission colors, roughness, transparency, and textures.
     *
     * @param chunkData The chunk data in binary format.
     * @param chunkSize The size of the chunk in bytes.
     * @return A pair containing a shared pointer to the material and the material name.
     */
    static std::pair<std::shared_ptr<Material>, std::string> parseMaterialChunk(const uint8_t* chunkData, const uint32_t chunkSize);


    /**
     * @brief Parses a data chunk to create a light.
     *
     * This method extracts light data from the provided chunk and constructs a `Light` object of a
     * specific type (PointLight, DirectionalLight, or SpotLight), populated with information such as color,
     * direction, influence radius, and light type.
     *
     * @param chunkData The chunk data in binary format.
     * @param chunkSize The size of the chunk in bytes.
     * @return A pair containing a shared pointer to the light and the number of associated children.
     */
    static std::pair<std::shared_ptr<Light>, uint32_t> parseLightChunk(const uint8_t* chunkData, const uint32_t chunkSize);


    /**
     * @brief Converts a byte array to a null-terminated string.
     *
     * This method extracts a string from a byte buffer, terminated by a null character (`\0`).
     *
     * @param data Pointer to the binary data buffer.
     * @return The string extracted from the provided data.
     */
    static std::string parseString(const uint8_t* data);


    /**
     * @brief Map containing materials loaded during parsing.
     *
     * This map is used to avoid material duplication during scene loading.
     * The key is the material name, while the value is a shared pointer to the material itself.
     */
    static std::unordered_map<std::string, std::shared_ptr<Material>> materials;
};
