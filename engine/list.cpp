#include "list.h"
#include "node.h"
#include <algorithm>

// Getter

/**
 * @brief Returns a reference to the list of objects to render.
 * @return A reference to `std::vector<std::pair<std::shared_ptr<Node>, glm::mat4>>`.
 */
LIB_API std::vector<std::pair<std::shared_ptr<Node>, glm::mat4>>& List::getListRendering() {
    return _listRendering;
}

// Setter

/**
 * @brief Sets the list of objects to render.
 * @param newListRendering The new vector containing nodes and transformation matrices.
 */
void LIB_API List::setListRendering(std::vector<std::pair<std::shared_ptr<Node>, glm::mat4>> newListRendering) {
    _listRendering = newListRendering;
}

/**
 * @brief Generates a list of nodes and their global transformation matrices for rendering.
 * 
 * This method recursively traverses the scene graph starting from the root node,
 * building a list of all nodes with their computed world transformation matrices.
 * 
 * @param sceneRoot The root node of the scene.
 * @param parentWorldMatrix The global transformation matrix of the parent node.
 * @return A vector of pairs containing nodes and their global transformation matrices.
 */
std::vector<std::pair<std::shared_ptr<Node>, glm::mat4>> LIB_API List::pass(const std::shared_ptr<Node> sceneRoot, const glm::mat4 parentWorldMatrix) {
    std::vector<std::pair<std::shared_ptr<Node>, glm::mat4>> renderListPass;

    // Add the current node with its global transformation matrix.
    renderListPass.push_back(std::make_pair(sceneRoot, parentWorldMatrix * sceneRoot->getLocalMatrix()));

    // Iterate over the root node's children and recursively build the list.
    for (const auto& child : sceneRoot->getChildren()) {
        auto childRenderList = List::pass(child, parentWorldMatrix * sceneRoot->getLocalMatrix());
        renderListPass.insert(renderListPass.end(), childRenderList.begin(), childRenderList.end());
    }

    return renderListPass;
}

/**
 * @brief Riordina la lista degli oggetti da renderizzare in base alla priorit�.
 */
void List::sortListRendering() {
    std::sort(_listRendering.begin(), _listRendering.end(),
        [](const std::pair<std::shared_ptr<Node>, glm::mat4> a, const std::pair<std::shared_ptr<Node>, glm::mat4> b) {
            return a.first->getPriority() > b.first->getPriority();
        });
}

/**
 * @brief Renders all objects in the rendering list.
 * 
 * For each object in the list, calculates the view matrix and renders the node.
 * 
 * @param inversaCamera The inverse matrix of the camera.
 */
void LIB_API List::render(const glm::mat4 inversaCamera) const {
    glm::mat4 viewMatrix(1.0f);

    // For each element in the list, calculate the view matrix and render the node.
    for (const auto& node : _listRendering) {
        viewMatrix = inversaCamera * node.second;
        node.first->render(viewMatrix);
    }
}
