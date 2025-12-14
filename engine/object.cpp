#include "object.h"

#include <sstream>

int Object::nextId = 0;

/**
 * @brief Constructor for the Object class.
 * @param type The type of the object.
 *
 * The constructor automatically assigns a unique ID to the object and sets
 * the object's name in the format "[<id>]".
 */
Object::Object(const std::string type)
    : _type(type)
{
    this->_id = Object::nextId++;

    std::stringstream stream;
    stream << '[' << this->getId() << ']';
    this->_name = stream.str();
}

/**
 * @brief Destructor for the `Object` class.
 */
Object::~Object()
{
    nextId--;
}


///// Getter

/**
 * @brief Returns the unique ID assigned to this object.
 *
 * This method returns the ID that is auto-generated for the object
 * at the time of its creation. The ID uniquely identifies
 * each instance of the `Object` class.
 *
 * @return The object's ID.
 */
int LIB_API Object::getId() const
{
    return this->_id;
}

/**
 * @brief Returns the name of this object.
 *
 * @return The object's name as a string.
 */
std::string LIB_API Object::getName() const
{
    return this->_name;
}

/**
 * @brief Returns the type of this object.
 *
 * @return The object's type as a string.
 */
const std::string LIB_API Object::getType() const {
    return _type;
}

////// Setter

/**
 * @brief Sets a new name for this object.
 *
 * @param newName The new name to assign to the object.
 */
void LIB_API Object::setName(const std::string newName)
{
    this->_name = newName;
}

/**
 * @brief Sets a new type for this object.
 *
 * @param type The new type to assign to the object.
 */
void LIB_API Object::setType(const std::string& type) {
    this->_type = type;
}

///// Other

/**
 * @brief Resets the ID generator to zero.
 *
 * This method restores the ID counter to zero.
 */
void LIB_API Object::resetIdGenerator() {
    nextId = 0;
}
