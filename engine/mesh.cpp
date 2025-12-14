#include "mesh.h"


#include <GL/freeglut.h>


bool Mesh::isColorPickingMode = false;


/**
 * @brief Constructor for the Mesh class.
 *
 * Initializes a mesh with a default material and enables shadow casting.
 */
Mesh::Mesh()
    : Node{ "Mesh" }
{
    this->setMaterial(std::make_shared<Material>());
    this->setShadows(true);
}


/**
 * @brief Destructor for the Mesh class.
 *
 * Frees resources associated with the mesh, including the material.
 */
Mesh::~Mesh()
{
    _material.reset(); // Free the shared pointer to the material.
}


// Getter


bool LIB_API Mesh::getShadows() const
{
    return this->_castShadows;
}


std::shared_ptr<Material> LIB_API Mesh::getMaterial() const
{
    return this->_material;
}


const MeshData LIB_API &Mesh::getMeshData() const {
    return _meshData;
}



// Setter


void LIB_API Mesh::setMaterial(const std::shared_ptr<Material> newMaterial)
{
    this->_material = newMaterial;
}


void LIB_API Mesh::setShadows(const bool newShadows)
{
    this->_castShadows = newShadows;
}


void LIB_API Mesh::setMeshData(const MeshData& data)
{
    _meshData = data;
}


// Render Mesh


void LIB_API Mesh::render(const glm::mat4 viewMatrix) const
{
    Node::render(viewMatrix);


    if (Mesh::isColorPickingMode)
    {
        int id = this->getId();
        float idRange = id / 255.0f;


        glDisable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);
        glColor4f(idRange, idRange, idRange, 1.0f);


        for (const auto& face : _meshData.getFaces())
        {
            glBegin(GL_TRIANGLES);


            const glm::vec3 vertex_0 = _meshData.getVertices()[std::get<0>(face)];
            const glm::vec3 vertex_1 = _meshData.getVertices()[std::get<1>(face)];
            const glm::vec3 vertex_2 = _meshData.getVertices()[std::get<2>(face)];


            glVertex3f(vertex_0.x, vertex_0.y, vertex_0.z);
            glVertex3f(vertex_1.x, vertex_1.y, vertex_1.z);
            glVertex3f(vertex_2.x, vertex_2.y, vertex_2.z);


            glEnd();
        }


        glEnable(GL_LIGHTING);
        glEnable(GL_TEXTURE_2D);
    }
    else
    {
        this->_material->render(viewMatrix);


        for (const auto& face : _meshData.getFaces())
        {
            glBegin(GL_TRIANGLES);


            const glm::vec3 vertex_0 = _meshData.getVertices()[std::get<0>(face)];
            const glm::vec3 vertex_1 = _meshData.getVertices()[std::get<1>(face)];
            const glm::vec3 vertex_2 = _meshData.getVertices()[std::get<2>(face)];


            const glm::vec3 normal_0 = _meshData.getNormals()[std::get<0>(face)];
            const glm::vec3 normal_1 = _meshData.getNormals()[std::get<1>(face)];
            const glm::vec3 normal_2 = _meshData.getNormals()[std::get<2>(face)];


            const glm::vec2 uv_0 = _meshData.getUVs()[std::get<0>(face)];
            const glm::vec2 uv_1 = _meshData.getUVs()[std::get<1>(face)];
            const glm::vec2 uv_2 = _meshData.getUVs()[std::get<2>(face)];


            glTexCoord2f(uv_0.x, uv_0.y);
            glNormal3f(normal_0.x, normal_0.y, normal_0.z);
            glVertex3f(vertex_0.x, vertex_0.y, vertex_0.z);


            glTexCoord2f(uv_1.x, uv_1.y);
            glNormal3f(normal_1.x, normal_1.y, normal_1.z);
            glVertex3f(vertex_1.x, vertex_1.y, vertex_1.z);


            glTexCoord2f(uv_2.x, uv_2.y);
            glNormal3f(normal_2.x, normal_2.y, normal_2.z);
            glVertex3f(vertex_2.x, vertex_2.y, vertex_2.z);


            glEnd();
        }
        // NOTE: Old per-mesh shadow code removed.
        // Shadows are now handled centrally in Engine::render() using planar projected shadows.
    }
}
