#include "MeshData.h"

// Getter

/**
 * @brief Returns the list of vertices for this mesh.
 * @return A constant reference to the vector of vertices.
 */
LIB_API const std::vector<glm::vec3>& MeshData::getVertices() const {
    return _vertices;
}

/**
 * @brief Returns the list of faces for this mesh.
 *
 * Faces are represented as tuples of indices, each containing three indices that form a triangle.
 * @return A constant reference to the vector of faces.
 */
LIB_API const std::vector<std::tuple<uint32_t, uint32_t, uint32_t>>& MeshData::getFaces() const {
    return _faces;
}

/**
 * @brief Returns the list of normals for this mesh.
 * @return A constant reference to the vector of normals.
 */
LIB_API const std::vector<glm::vec3>& MeshData::getNormals() const {
    return _normals;
}

/**
 * @brief Returns the list of UV coordinates for this mesh.
 * @return A constant reference to the vector of UV coordinates.
 */
LIB_API const std::vector<glm::vec2>& MeshData::getUVs() const {
    return _uvs;
}

// Setter

/**
 * @brief Sets the mesh data, including vertices, faces, normals, and UV coordinates.
 *
 * @param newVertices The new vertices for the mesh.
 * @param newFaces The new faces for the mesh, represented as tuples of vertex indices.
 * @param newNormals The new normals for the mesh.
 * @param newUvs The new UV coordinates for the mesh.
 */
void LIB_API MeshData::set_mesh_data(
    const std::vector<glm::vec3> newVertices,
    const std::vector<std::tuple<uint32_t, uint32_t, uint32_t>> newFaces,
    const std::vector<glm::vec3> newNormals,
    const std::vector<glm::vec2> newUvs)
{
    // Assign the new data to the class's private members
    _vertices = newVertices;
    _faces = newFaces;
    _normals = newNormals;
    _uvs = newUvs;
}
