#pragma once


#include <vector>
#include <glm/glm.hpp>


#include "Common.h"


/**
 * @class Object
 * @brief Represents a base object within the system.
 *
 * The Object class provides a common base for all objects in the system.
 * Each object has a unique identifier, a type, and an associated name.
 * The class serves as a base for other classes.
 */
class LIB_API Object
{
public:
    /**
     * @brief Default constructor.
     */
    Object() = default;


    /**
     * @brief Parameterized constructor.
     * @param type The type of the object.
     */
    Object(const std::string type);


    /**
     * @brief Destructor of the `Object` class.
     *
     * Removes the light by decrementing the global object ID counter.
     */
    virtual ~Object();


    // Getter


    /**
     * @brief Returns the object's ID.
     * @return The unique ID of the object.
     */
    int getId() const;


    /**
     * @brief Returns the object's name.
     * @return The name of the object.
     */
    std::string getName() const;


    /**
     * @brief Returns the object's type.
     * @return The type of the object.
     */
    const std::string getType() const;


    // Setter


    /**
     * @brief Sets the object's name.
     * @param newName The new name of the object.
     */
    void setName(const std::string newName);


    /**
     * @brief Sets the object's type.
     * @param type The new type of the object.
     */
    void setType(const std::string& type);


    /**
     * @brief Pure virtual method for rendering.
     * @param viewMatrix The view matrix (inverse camera multiplied by world matrix).
     */
    virtual void render(const glm::mat4 viewMatrix) const = 0;


    /**
     * @brief Resets the ID generator to zero.
     */
    static void resetIdGenerator();


private:
    int _id;  ///< Unique identifier of the object.
    std::string _name; ///< Name of the object.
    std::string _type; ///< Type of the object.


    static int nextId; ///< Next ID to assign to objects.
};
