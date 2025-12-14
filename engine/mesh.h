#pragma once


#include "material.h"
#include "node.h"
#include "MeshData.h"
#include "Common.h"


/**
 * @class Mesh
 * @brief Represents a mesh that is rendered within a scene.
 *
 * A mesh is a three-dimensional representation of a shape. It includes geometric data,
 * such as vertices and faces, and is associated with a material to define the visual appearance
 * of the surface. Meshes can also cast shadows.
 */
class LIB_API Mesh : public Node
{
public:
    /**
     * @brief Constructor of the Mesh class.
     *
     * Initializes a mesh with a default material and enables shadows.
     */
    Mesh();


    /**
     * @brief Destructor of the Mesh class.
     *
     * Releases resources associated with the mesh, including the material.
     */
    ~Mesh();


    // Getter


    /**
     * @brief Checks if the mesh casts shadows.
     * @return `true` if the mesh casts shadows, `false` otherwise.
     */
    bool getShadows() const;


    /**
     * @brief Returns the material associated with the mesh.
     * @return A shared pointer to the mesh's material.
     */
    std::shared_ptr<Material> getMaterial() const;


    // Setter


    /**
     * @brief Sets a new material for the mesh.
     * @param newMaterial A shared pointer to the new material.
     */
    void setMaterial(const std::shared_ptr<Material> newMaterial);


    /**
     * @brief Sets whether the mesh should cast shadows.
     * @param newCastShadows `true` to enable shadows, `false` to disable them.
     */
    void setShadows(const bool newCastShadows);


    /**
     * @brief Sets the mesh data.
     * @param data The geometric data of the mesh (vertices, faces, normals, and UV coordinates).
     */
    void setMeshData(const MeshData& data);


    /**
     * @brief Renders the mesh.
     * @param viewMatrix The view matrix to use for rendering.
     */
    void render(const glm::mat4 viewMatrix) const override;
    const MeshData& getMeshData() const;


    /**
     * @brief Mode for rendering the mesh with colors only (without lighting).
     */
    static bool isColorPickingMode;


private:
    MeshData _meshData; ///< Mesh data, including vertices, faces, normals, and UV coordinates.
    std::shared_ptr<Material> _material; ///< Material associated with the mesh.
    bool _castShadows; ///< Indicates whether the mesh should cast shadows.
};
