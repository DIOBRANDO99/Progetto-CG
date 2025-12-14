#pragma once


#include "Common.h"


#include <tuple>
#include <vector>
#include <glm/glm.hpp>


/**
 * @class MeshData
 * @brief Represents mesh data: vertices, faces, normals, UV coordinates.
 *
 * This class manages the geometric data needed to render a mesh in the scene.
 * It includes information about:
 * - Vertices (`_vertices`): Positions of points in 3D space.
 * - Faces (`_faces`): Triangle definitions through vertex indices.
 * - Normals (`_normals`): Vectors for lighting and shading.
 * - UV coordinates (`_uvs`): Texture mapping.
 */
class LIB_API MeshData
{
public:
    // Getter


    /**
     * @brief Returns the list of vertices for this mesh.
     * @return A constant reference to the vertex vector.
     */
    const std::vector<glm::vec3>& getVertices() const;


    /**
     * @brief Returns the list of faces for this mesh.
     *
     * Faces are represented as tuples of indices, each containing three indices that form a triangle.
     * @return A constant reference to the face vector.
     */
    const std::vector<std::tuple<uint32_t, uint32_t, uint32_t>>& getFaces() const;


    /**
     * @brief Returns the list of normals for this mesh.
     * @return A constant reference to the normal vector.
     */
    const std::vector<glm::vec3>& getNormals() const;


    /**
     * @brief Returns the list of UV coordinates for this mesh.
     * @return A constant reference to the UV coordinate vector.
     */
    const std::vector<glm::vec2>& getUVs() const;


    // Setter


    /**
     * @brief Sets the mesh data, including vertices, faces, normals, and UV coordinates.
     *
     * @param newVertices The new vertices for the mesh.
     * @param newFaces The new faces for the mesh, represented as tuples of vertex indices.
     * @param newNormals The new normals for the mesh.
     * @param newUvs The new UV coordinates for the mesh.
     */
    void set_mesh_data(
        const std::vector<glm::vec3> new_vertices,
        const std::vector<std::tuple<uint32_t, uint32_t, uint32_t>> new_faces,
        const std::vector<glm::vec3> new_normals,
        const std::vector<glm::vec2> new_uvs);


private:
    std::vector<glm::vec3> _vertices; ///< List of mesh vertices.
    std::vector<std::tuple<uint32_t, uint32_t, uint32_t>> _faces; ///< List of mesh faces.
    std::vector<glm::vec3> _normals; ///< List of mesh normals.
    std::vector<glm::vec2> _uvs; ///< List of mesh UV coordinates.
};
