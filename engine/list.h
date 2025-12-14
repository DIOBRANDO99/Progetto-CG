#pragma once


#include "node.h"
#include "Common.h"
#include <vector>
#include <memory>
#include <glm/glm.hpp>


/**
 * @class List
 * @brief Manages a list of nodes and their transformation matrices for rendering.
 *
 * The `List` class maintains a list of nodes and their associated transformation matrices
 * that are used for rendering. The list is used to sort and
 * manage the rendering of objects in the scene.
 */
class LIB_API List : public Object {


public:


    /**
     * @brief Default constructor for the `List` class.
     */
    List() = default;


    // Getter


    /**
     * @brief Returns the list of nodes to render.
     * @return A reference to `std::vector<std::pair<std::shared_ptr<Node>, glm::mat4>>` containing
     *         the nodes and their global transformation matrices.
     */
    std::vector<std::pair<std::shared_ptr<Node>, glm::mat4>>& getListRendering();


    // Setter


    /**
     * @brief Sets the list of nodes to render.
     * @param newListRendering The new vector containing nodes and their transformation matrices.
     */
    void setListRendering(std::vector<std::pair<std::shared_ptr<Node>, glm::mat4>> newListRendering);


    /**
     * @brief Reorders the list of objects to render based on priority.
     *
     * The order of importance is:
     * - Camera
     * - Light
     * - Rest (e.g., Mesh).
     */
    void sortListRendering();


    /**
     * @brief Generates a list of nodes and their associated global transformation matrices for rendering.
     * @param sceneRoot The root node of the scene.
     * @param parentWorldMatrix The global transformation matrix of the parent node.
     * @return A vector of pairs containing nodes and global transformation matrices.
     */
    static std::vector<std::pair<std::shared_ptr<Node>, glm::mat4>> pass(const std::shared_ptr<Node> sceneRoot, const glm::mat4 parentWorldMatrix);


    /**
     * @brief Renders all objects in the list.
     * @param inversaCamera The inverse camera matrix, needed to calculate the view matrix.
     */
    void render(const glm::mat4 inversaCamera) const override;


private:


    ///< List of nodes and their transformation matrices for rendering.
    std::vector<std::pair<std::shared_ptr<Node>, glm::mat4>> _listRendering;
};
