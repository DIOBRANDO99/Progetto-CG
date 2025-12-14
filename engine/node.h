#pragma once


#include <memory>
#include "object.h"
#include "Common.h"


/**
 * @class Node
 * @brief Represents a node in a 3D scene hierarchy.
 *
 * The `Node` class is used to represent an object in the scene, with support for transformations,
 * child node hierarchies, and rendering.
 */
class LIB_API Node : public Object, public std::enable_shared_from_this<Node>
{
public:
    /**
     * @brief Default constructor.
     * 
     * Creates a node with default transformation values (identity matrix, zero position/rotation/scale).
     */
    Node();
    
    /**
     * @brief Constructor with type specification.
     * @param type The type identifier for this node.
     */
    Node(std::string type);
    
    /**
     * @brief Virtual destructor.
     */
    virtual ~Node() = default;



    /**
     * @brief Gets the local position of the node.
     * @return The position vector relative to the parent node.
     */
    glm::vec3 getPosition() const;
    
    /**
     * @brief Gets the local rotation of the node.
     * @return The rotation vector (Euler angles) relative to the parent node.
     */
    glm::vec3 getRotation() const;
    
    /**
     * @brief Gets the local scale of the node.
     * @return The scale vector relative to the parent node.
     */
    glm::vec3 getScale() const;
    
    /**
     * @brief Gets the rendering priority of the node.
     * @return The priority value (higher values are rendered first).
     */
    int getPriority() const;
    
    /**
     * @brief Gets the local transformation matrix.
     * @return The 4x4 transformation matrix for this node.
     */
    glm::mat4 getLocalMatrix() const;
    
    /**
     * @brief Alias for getLocalMatrix().
     * @return The local transformation matrix.
     */
    glm::mat4 getTransform() const;
    
    /**
     * @brief Calculates the world transformation matrix.
     * 
     * Computes the global transformation by combining this node's local transformation
     * with the parent's world transformation.
     * 
     * @param parentMatrix The world transformation matrix of the parent node.
     * @return The world transformation matrix for this node.
     */
    glm::mat4 getWorldMatrix(const glm::mat4& parentMatrix = glm::mat4(1.0f)) const;
    
    /**
     * @brief Gets the parent node.
     * @return A shared pointer to the parent node, or nullptr if this is a root node.
     */
    std::shared_ptr<Node> getParent() const;
    
    /**
     * @brief Gets a copy of the children vector.
     * @return A vector containing shared pointers to all child nodes.
     */
    std::vector<std::shared_ptr<Node>> getChildren() const;
    
    /**
     * @brief Gets a reference to the children vector.
     * @return A reference to the vector of child nodes.
     */
    std::vector<std::shared_ptr<Node>>& getChildren();


    /**
     * @brief Sets the local position of the node.
     * @param newPosition The new position vector.
     */
    void setPosition(const glm::vec3 newPosition);
    
    /**
     * @brief Sets the local rotation of the node.
     * @param newRotation The new rotation vector (Euler angles in degrees).
     */
    void setRotation(const glm::vec3 newRotation);
    
    /**
     * @brief Sets the local scale of the node.
     * @param newScale The new scale vector.
     */
    void setScale(const glm::vec3 newScale);
    
    /**
     * @brief Sets the base transformation matrix directly.
     * 
     * This method allows setting the transformation matrix directly, bypassing
     * the position/rotation/scale decomposition.
     * 
     * @param newBaseMatrix The new 4x4 transformation matrix.
     */
    void setBaseMatrix(const glm::mat4 newBaseMatrix);
    
    /**
     * @brief Sets the rendering priority of the node.
     * @param p The new priority value.
     */
    void setPriority(int p);


    /**
     * @brief Adds a child node to this node.
     * 
     * The child node's parent reference is automatically updated.
     * 
     * @param newChild A shared pointer to the child node to add.
     */
    void addChild(const std::shared_ptr<Node> newChild);
    
    /**
     * @brief Removes all child nodes from this node.
     * 
     * The parent references of the removed children are cleared.
     */
    void removeAllChildren();
    
    /**
     * @brief Renders this node and its children.
     * 
     * Applies the node's transformation and renders it using the provided view matrix.
     * Then recursively renders all child nodes.
     * 
     * @param viewMatrix The view matrix (camera inverse matrix) for rendering.
     */
    void render(const glm::mat4 viewMatrix) const override;


private:
    int priority; ///< Node priority.
    std::vector<std::shared_ptr<Node>> children; ///< Vector of child nodes.
    glm::mat4 _baseMatrix; ///< Base transformation matrix.
    glm::vec3 _position;   ///< Local position relative to the parent node.
    glm::vec3 _rotation;   ///< Local rotation relative to the parent node (Euler angles).
    glm::vec3 _scale;      ///< Local scale relative to the parent node.
    std::weak_ptr<Node> parent; ///< Weak pointer to the parent node (prevents circular references).
};
