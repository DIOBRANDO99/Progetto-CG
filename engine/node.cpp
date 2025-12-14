#include "node.h"


#include "GL/freeglut.h"
#include <glm/gtc/type_ptr.hpp>


/**
 * @brief Constructor for the Node class.
 *
 * The constructor initializes a `Node` object by setting a unique ID and name.
 * Additionally, it configures the base matrix, position, rotation, and scale of the object:
 *
 * - The base matrix (`baseMatrix`) is set as an identity matrix.
 * - The position (`position`) is set to (0.0f, 0.0f, 0.0f).
 * - The rotation (`rotation`) is set to (0.0f, 0.0f, 0.0f).
 * - The scale (`scale`) is set to (1.0f, 1.0f, 1.0f) -> normal scale.
 */
Node::Node()
    :Object("Node")
{
    this->setBaseMatrix(glm::mat4(1.0f));
    this->setPosition(glm::vec3(0.0f, 0.0f, 0.0f));
    this->setRotation(glm::vec3(0.0f, 0.0f, 0.0f));
    this->setScale(glm::vec3(1.0f, 1.0f, 1.0f));
    this->setPriority(0);
}


/**
 * @brief Constructor for the Node class with custom type.
 *
 * The constructor initializes a `Node` object by setting a unique ID and name.
 * You specify a type and it sets:
 *
 * - The base matrix (`baseMatrix`) is set as an identity matrix.
 * - The position (`position`) is set to (0.0f, 0.0f, 0.0f).
 * - The rotation (`rotation`) is set to (0.0f, 0.0f, 0.0f).
 * - The scale (`scale`) is set to (1.0f, 1.0f, 1.0f) -> normal scale.
 *
 * @param type The type of the `Node` object. This value is passed to the base class `Object` constructor.
 */
Node::Node(std::string type)
    : Object(type)
{
    this->setBaseMatrix(glm::mat4(1.0f));
    this->setPosition(glm::vec3(0.0f, 0.0f, 0.0f));
    this->setRotation(glm::vec3(0.0f, 0.0f, 0.0f));
    this->setScale(glm::vec3(1.0f, 1.0f, 1.0f));
    this->setPriority(0);
}



///// Getter


/**
 * @brief Returns the position offset of the node.
 *
 * This method returns the position offset value of the node,
 * which represents the node's position relative to the base matrix.
 *
 * @return The position offset value as a `glm::vec3` vector.
 */
glm::vec3 LIB_API Node::getPosition() const
{
    return this->_position;
}


/**
 * @brief Returns the rotation offset of the node.
 *
 * This method returns the rotation offset value of the node,
 * which represents the node's rotation relative to the base matrix.
 *
 * @return The rotation offset value as a `glm::vec3` vector (in degrees).
 */
glm::vec3 LIB_API Node::getRotation() const
{
    return this->_rotation;
}


/**
 * @brief Returns the scale offset of the node.
 *
 * This method returns the scale offset value of the node,
 * which represents the node's scale relative to the base matrix.
 *
 * @return The scale offset value as a `glm::vec3` vector.
 */
glm::vec3 LIB_API Node::getScale() const
{
    return this->_scale;
}


/**
 * @brief Returns the local model matrix for this node.
 *
 * The local model matrix is calculated by combining the base matrix with
 * translation, rotation, and scaling applied to the node. This method is used
 * to determine the final position and orientation of the node in
 * 3D space.
 *
 * The localMatrix is calculated in the following order:
 *
 *  1. Base matrix
 *  2. Scale matrix
 *  3. X rotation matrix
 *  4. Y rotation matrix
 *  5. Z rotation matrix
 *  6. Translation matrix
 *
 * The final transformation matrix is obtained by combining the translation matrix,
 * rotation matrix, and scale matrix, then multiplying the result
 * with the base matrix.
 *
 * @return The local matrix for this node as a `glm::mat4`.
 */
glm::mat4 LIB_API Node::getLocalMatrix() const
{
    // Create a translation matrix based on the node's position
    const glm::mat4 translationMatrix = glm::translate(glm::mat4(1.0f), this->_position);


    const glm::mat4 rotationMatrix =
        glm::rotate(glm::mat4(1.0f), glm::radians(this->_rotation.z), glm::vec3(0.0f, 0.0f, 1.0f)) *
        glm::rotate(glm::mat4(1.0f), glm::radians(this->_rotation.y), glm::vec3(0.0f, 1.0f, 0.0f)) *
        glm::rotate(glm::mat4(1.0f), glm::radians(this->_rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));


    const glm::mat4 scaleMatrix = glm::scale(glm::mat4(1.0f), this->_scale);


    // Scaling is applied first, followed by rotation, and finally translation
    const glm::mat4 offsetMatrix = translationMatrix * rotationMatrix * scaleMatrix;


    // Multiply the base matrix with the calculated transformation matrix
    return offsetMatrix * this->_baseMatrix;
}


/**
 * @brief Returns a copy of the vector containing pointers to child objects.
 *
 * @return A copy of the vector of shared pointers (`std::shared_ptr`) to child objects.
 */
std::vector<std::shared_ptr<Node>> LIB_API Node::getChildren() const
{
    return this->children;
}


std::vector<std::shared_ptr<Node>>& Node::getChildren()
{
    return this->children; // Returns a modifiable reference
}



/**
 * @brief Returns the priority of the node.
 *
 * @return The priority value of the node.
 */
int LIB_API Node::getPriority() const {
    return priority;
}


///// Setter


/**
 * @brief Sets the scale offset of the node.
 *
 * @param newScale The new scale offset as a `glm::vec3` vector.
 */
void LIB_API Node::setScale(const glm::vec3 newScale)
{
    this->_scale = newScale;
}


/**
 * @brief Sets the base matrix for this node.
 *
 * @param newBaseMatrix The new base matrix as a `glm::mat4`.
 */
void LIB_API Node::setBaseMatrix(const glm::mat4 newBaseMatrix)
{
    this->_baseMatrix = newBaseMatrix;
}


/**
 * @brief Sets the position offset of the node.
 *
 * @param newPosition The new position offset as a `glm::vec3` vector.
 */
void LIB_API Node::setPosition(const glm::vec3 newPosition)
{
    this->_position = newPosition;
}


/**
 * @brief Sets the rotation offset of the node.
 *
 * @param newRotation The new rotation offset as a `glm::vec3` vector.
 */
void LIB_API Node::setRotation(const glm::vec3 newRotation)
{
    this->_rotation = newRotation;
}


/**
 * @brief Sets the priority of the node.
 *
 * @param p The new priority value as an integer.
 */
void LIB_API Node::setPriority(int p) {
    priority = p;
}


///// Other


/**
 * @brief Adds an object as a child of this node.
 *
 * This method adds a shared pointer (`std::shared_ptr`) to a node object
 * as a child of the current node.
 *
 * @param newChild The shared pointer to the new child node to add.
 */
void LIB_API Node::addChild(const std::shared_ptr<Node> newChild)
{
    if (newChild) {
        newChild->parent = shared_from_this(); // Set the parent of the child
        this->children.push_back(newChild);
    }
}


void LIB_API Node::removeAllChildren()
{
    this->children.clear();
    std::cout << "All children nodes have been removed from: " << this->getName() << std::endl;
}


///// Render function for a Node


/**
 * @brief Performs rendering of the node.
 *
 * This function is called automatically by MyEngine and should not be called manually.
 *
 * @param viewMatrix The view matrix to use for rendering this node.
 */
void LIB_API Node::render(const glm::mat4 viewMatrix) const
{
    // Set the matrix mode to GL_MODELVIEW
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(glm::value_ptr(viewMatrix));
}


glm::mat4 Node::getWorldMatrix(const glm::mat4& parentMatrix) const {
    return parentMatrix * getLocalMatrix();
}


glm::mat4 Node::getTransform() const {
    return getLocalMatrix();
}


std::shared_ptr<Node> Node::getParent() const {
    return this->parent.lock();
}
