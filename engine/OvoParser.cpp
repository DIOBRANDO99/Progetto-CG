#include "OvoParser.h"


#include <stack>
#include <glm/ext.hpp>


#define GLM_ENABLE_EXPERIMENTAL
#pragma warning(disable:4996) // Disable Visual Studio warning


// Stores materials during file parsing.
std::unordered_map<std::string, std::shared_ptr<Material>> OVOParser::materials;


/**
 * @brief Converts byte data into a C++ string.
 *
 * This method analyzes a buffer of byte data and converts it into a C++ string terminated with a null character (0x00).
 * The function iterates through bytes until it finds the null terminator and builds the string from the read bytes.
 *
 * @param data Pointer to the byte data to analyze.
 *
 * @return The string converted from the byte data.
 */
std::string LIB_API OVOParser::parseString(const uint8_t* data)
{
    std::string string;


    uint32_t pointer = 0;


    // Until it finds the null terminator (0x00).
    while (data[pointer] != 0x00)
    {
        // Convert the current byte to a character.
        const char character = (char)data[pointer];


        // Add the character to the string.
        string += character;


        // Increment the pointer to move to the next byte.
        ++pointer;
    }
    return string;
}


/**
 * @brief Loads a scene from a .ovo file and returns the root node of the scene.
 *
 * This method opens a .ovo file specified by the `filePath`, processes the data contained in the file,
 * and constructs a node hierarchy representing the scene. Data is read in chunks, each of which
 * represents a different type of object in the scene (nodes, materials, lights, and meshes). The node hierarchy
 * is constructed using a stack to manage nodes and their remaining child count.
 *
 * @param filePath The path of the .ovo file from which to load the scene.
 *
 * @return The root node of the constructed scene.
 *
 * @note The function handles different chunk types:
 * - Type 0: File version
 * - Type 1: Scene node
 * - Type 9: Material
 * - Type 16: Light
 * - Type 18: Mesh
 */
std::shared_ptr<Node> LIB_API OVOParser::fromFile(const std::string filePath)
{
    // Clear the materials map.
    OVOParser::materials.clear();


    // Open the file in binary mode.
    FILE* file = fopen(filePath.c_str(), "rb");


    if (file == nullptr)
    {
        LOG_ERROR("Failed to read file \"" + filePath + "\".");
        return nullptr;
    }


    DEBUG("Loading file \"" << filePath.c_str() << "\" ...");


    // Initialize a stack to manage the node hierarchy --> Node, Number of Children
    std::stack<std::pair<std::shared_ptr<Node>, uint32_t>> hierarchy;


    // Create the root node of the scene.
    std::shared_ptr<Node> sceneRoot = std::make_shared<Node>();
    sceneRoot->setName("Scene Root");
    hierarchy.push(std::make_pair(sceneRoot, 1));


    // Start reading and processing file chunks.
    while (true)
    {
        uint32_t chunkType;
        uint32_t chunkSize;


        // fread: reads data from a file and stores it in a variable.
        // Read the chunk type and size.
        fread(&chunkType, sizeof(uint32_t), 1, file);
        if (feof(file))
            break;
        fread(&chunkSize, sizeof(uint32_t), 1, file);


        // Allocate memory for chunk data and read the data.
        uint8_t* chunkData = new uint8_t[chunkSize];
        fread(chunkData, sizeof(uint8_t), chunkSize, file);


        DEBUG("Reading chunk: Type=" << chunkType << ", Size=" << chunkSize);



        // Handle chunks based on their type.
        if (chunkType == 0) // Version
        {
            uint32_t version;


            // memcpy: copies a block of memory from a source to a destination.
            // Copy from chunkData to version
            memcpy(&version, chunkData, sizeof(uint32_t));
            DEBUG("Version: " << version)
        }
        else if (chunkType == 1) // Node
        {
            // Parse the chunk data to obtain a new node and the number of children.
            const std::pair<std::shared_ptr<Node>, uint32_t> ret = OVOParser::parseNodeChunk(chunkData, chunkSize);
            // Get the current node from the top of the hierarchy.
            auto& top = hierarchy.top();
            // Add the new node as a child of the current node in the hierarchy.
            top.first->addChild(ret.first);
            // Decrement the counter of remaining children to add for the current node.
            --top.second;
            // Verify that the remaining children counter is not negative.
            assert(top.second >= 0);
            // Add the new node and its children counter to the hierarchy.
            hierarchy.push(ret);
        }
        else if (chunkType == 9) // Material
        {
            const std::pair<std::shared_ptr<Material>, std::string> ret = OVOParser::parseMaterialChunk(chunkData, chunkSize);
            const std::shared_ptr<Material> material = ret.first;
            const std::string materialName = ret.second;
            OVOParser::materials[materialName] = material;
        }
        else if (chunkType == 16) // Light
        {
            const std::pair<std::shared_ptr<Light>, uint32_t> ret = OVOParser::parseLightChunk(chunkData, chunkSize);
            auto& top = hierarchy.top();
            top.first->addChild(ret.first);
            --top.second;
            assert(top.second >= 0);
            hierarchy.push(ret);
        }
        else if (chunkType == 18) // Mesh
        {
            const std::pair<std::shared_ptr<Mesh>, uint32_t> ret = OVOParser::parseMeshChunk(chunkData, chunkSize);
            auto& top = hierarchy.top();
            top.first->addChild(ret.first);
            --top.second;
            assert(top.second >= 0);
            hierarchy.push(ret);
        }
        else
        {
            WARNING("Unsupported chunk ID " << chunkType);
        }


        // Remove nodes from the stack once all children have been processed.
        while (hierarchy.size() > 0 && hierarchy.top().second == 0)
        {
            hierarchy.pop();
        }


        // Deallocate the memory allocated for chunk_data.
        delete[] chunkData;
    }


    // Close the file.
    fclose(file);


    return sceneRoot;
}


/**
 * @brief Parses a byte chunk and converts it into a Node object.
 *
 * This function extracts data from the provided chunk and uses it to create a `Node` object
 * populated with the read information. The byte chunk contains the node name, a transformation
 * matrix, and the number of children the node has.
 *
 * @param chunkData The chunk data to parse.
 * @param chunkSize The size of the chunk.
 *
 * @return A pair (`std::pair`) containing:
 * - `std::shared_ptr<Node>`: Pointer to the created and configured node with extracted data.
 * - `uint32_t`: Number of remaining children that need to be processed.
 */
std::pair<std::shared_ptr<Node>, uint32_t> LIB_API OVOParser::parseNodeChunk(const uint8_t* chunkData, const uint32_t chunkSize)
{
    // Will be populated with data from the chunk.
    std::shared_ptr<Node> node = std::make_shared<Node>();


    // Tracks the current position in the chunk.
    uint32_t chunkPointer = 0;


    // Parse name
    {
        // Extract a string from the chunk, which represents the node name.
        const std::string nodeName = OVOParser::parseString(chunkData + chunkPointer);
        // Advance past the node name string.
        // Add 1 to account for the null terminator character (0x00).
        chunkPointer += static_cast<uint32_t>(nodeName.length() + 1);
        node->setName(nodeName);
    }


    // Parse matrix
    {
        glm::mat4 matrix;
        // Copy sizeof(glm::mat4) bytes.
        memcpy(&matrix, chunkData + chunkPointer, sizeof(glm::mat4));
        chunkPointer += sizeof(glm::mat4);
        // Set the node's base matrix with the matrix extracted from the data chunk.
        node->setBaseMatrix(matrix);
    }


    // Parse number of children
    uint32_t numberOfChildren;
    {
        memcpy(&numberOfChildren, chunkData + chunkPointer, sizeof(uint32_t));
        chunkPointer += sizeof(uint32_t);
    }


    return std::make_pair(node, numberOfChildren);
}


/**
 * @brief Parses a byte chunk and converts it into a Mesh object.
 *
 * This function extracts data from the provided chunk and uses it to create a `Mesh` object
 * populated with the read information. The byte chunk contains the mesh name, a transformation
 * matrix, the number of children, the target node name, the mesh subtype, the material name,
 * and various data related to the mesh geometry and physics.
 *
 * @param chunkData The chunk data to parse.
 * @param chunkSize The size of the chunk.
 *
 * @return A pair (`std::pair`) containing:
 * - `std::shared_ptr<Mesh>`: Pointer to the created and configured mesh with extracted data.
 * - `uint32_t`: Number of remaining children that need to be processed.
 */
std::pair<std::shared_ptr<Mesh>, uint32_t> LIB_API OVOParser::parseMeshChunk(const uint8_t* chunkData, const uint32_t chunkSize)
{
    // Will be populated with data from the chunk.
    std::shared_ptr<Mesh> mesh = std::make_shared<Mesh>();
    MeshData meshData;


    // Tracks the current position in the chunk.
    uint32_t chunkPointer = 0;


    // Name
    {
        // Extract a string from the chunk, which is the mesh name.
        const std::string meshName = OVOParser::parseString(chunkData + chunkPointer);
        chunkPointer += static_cast<uint32_t>(meshName.length() + 1);
        mesh->setName(meshName);
    }


    // Matrix
    {
        glm::mat4 matrix;
        // Copy exactly sizeof(glm::mat4) bytes.
        memcpy(&matrix, chunkData + chunkPointer, sizeof(glm::mat4));
        chunkPointer += sizeof(glm::mat4);
        mesh->setBaseMatrix(matrix);


    }


    // Number of children
    uint32_t numberOfChildren;
    {
        // Copy the number of children from the current chunk position into the numberOfChildren variable.
        memcpy(&numberOfChildren, chunkData + chunkPointer, sizeof(uint32_t));
        // Update chunkPointer to advance past the number of children in the data chunk.
        chunkPointer += sizeof(uint32_t);
    }


    // Target node
    // The string is ignored, but the pointer is updated.
    chunkPointer += static_cast<uint32_t>(OVOParser::parseString(chunkData + chunkPointer).length() + 1);


    // Mesh sub-type // Ignored
    chunkPointer += sizeof(uint8_t);


    // Parse material name
    {
        // Parse the material name
        const std::string materialName = OVOParser::parseString(chunkData + chunkPointer);
        chunkPointer += static_cast<uint32_t>(materialName.length() + 1);


        // If there is no material
        if (materialName == "[none]")
        {
            // Leave the default material.
        }
        // Check if the material was not found in the materials map
        else if (OVOParser::materials.find(materialName) == OVOParser::materials.end())
        {
            WARNING("Out-of-order material loading is not supported.");
        }
        else
        {
            // Set the mesh material with the material found in the map.
            mesh->setMaterial(OVOParser::materials[materialName]);
        }
    }


    // Mesh radius size // Ignored
    chunkPointer += sizeof(float);


    // Mesh bounding box minimum corner // Ignored
    chunkPointer += sizeof(glm::vec3);


    // Mesh bounding box maximum corner // Ignored
    chunkPointer += sizeof(glm::vec3);


    // Physics
    {
        // Determine if the mesh has associated physics data.
        uint8_t hasPhysics;
        // Copy the physics data from the current chunk position into the hasPhysics variable.
        memcpy(&hasPhysics, chunkData + chunkPointer, sizeof(uint8_t));
        chunkPointer += sizeof(uint8_t);


        // Check if the mesh has associated physics data.
        if (hasPhysics)
        {
            // Advance chunkPointer to skip 40 bytes of data (related to physics)
            chunkPointer += 40;


            // Number of hulls (convex volumes)
            uint32_t numberOfHulls;
            memcpy(&numberOfHulls, chunkData + chunkPointer, sizeof(uint32_t));
            chunkPointer += sizeof(uint32_t);


            // Advance chunkPointer to skip 20 bytes of data
            chunkPointer += 20;


            // Loop to process each hull.
            for (uint32_t i = 0; i < numberOfHulls; ++i)
            {
                // Number of vertices of a hull.
                uint32_t numberOfHullVertices;
                memcpy(&numberOfHullVertices, chunkData + chunkPointer, sizeof(uint32_t));
                chunkPointer += sizeof(uint32_t);


                // Store the number of faces of the hull.
                uint32_t numberOfHullFaces;
                memcpy(&numberOfHullFaces, chunkData + chunkPointer, sizeof(uint32_t));
                chunkPointer += sizeof(uint32_t);


                // Advance chunkPointer to skip the hull's vertex and face data.
                chunkPointer += sizeof(glm::vec3) + numberOfHullVertices * sizeof(glm::vec3) + numberOfHullFaces * sizeof(uint32_t) * 3;
            }
        }
    }


    // Number of LODs --> number of levels of detail (LODs) of the mesh.
    uint32_t numberOfLods;
    // Copy the number of LODs from the current chunk position into the numberOfLods variable.
    memcpy(&numberOfLods, chunkData + chunkPointer, sizeof(uint32_t));
    // Update chunkPointer to advance past the number of LODs.
    chunkPointer += sizeof(uint32_t);


    // Only the first LOD is handled.
    if (numberOfLods > 1)
    {
        WARNING("Only one LOD is supported (current mesh has " << numberOfLods << "). Using the first one.");
    }


    // Loop to process each level of detail (LOD) of the mesh. -> stops after the first iteration.
    for (uint32_t i = 0; i < numberOfLods; ++i)
    {
        // Number of vertices.
        uint32_t numberOfVertices;
        memcpy(&numberOfVertices, chunkData + chunkPointer, sizeof(uint32_t));
        chunkPointer += sizeof(uint32_t);


        // Number of faces.
        uint32_t numberOfFaces;
        memcpy(&numberOfFaces, chunkData + chunkPointer, sizeof(uint32_t));
        chunkPointer += sizeof(uint32_t);


        std::vector<glm::vec3> vertices;
        std::vector<glm::vec3> normals;
        std::vector<glm::vec2> uvs;


        // Loop to process each vertex of the mesh.
        for (uint32_t j = 0; j < numberOfVertices; ++j)
        {
            glm::vec3 vertex;
            // Copy the vertex data from the current chunk position into the vertex variable.
            memcpy(&vertex, chunkData + chunkPointer, sizeof(glm::vec3));
            // Update chunkPointer to advance past the vertex data.
            chunkPointer += sizeof(glm::vec3);
            vertices.push_back(vertex);



            uint32_t normalRaw;
            // Copy the normal data from the current chunk position into the normal_raw variable.
            memcpy(&normalRaw, chunkData + chunkPointer, sizeof(uint32_t));
            chunkPointer += sizeof(uint32_t);
            // Convert the normal data into a glm::vec3 object.
            const glm::vec3 normal = glm::vec3(glm::unpackSnorm3x10_1x2(normalRaw));
            normals.push_back(normal);


            uint32_t uvRaw;
            // Copy the UV coordinate data from the current chunk position into the uv_raw variable.
            memcpy(&uvRaw, chunkData + chunkPointer, sizeof(uint32_t));
            chunkPointer += sizeof(uint32_t);
            // Convert the UV coordinate data into a glm::vec2 object.
            const glm::vec2 uv = glm::unpackHalf2x16(uvRaw);
            uvs.push_back(uv);


            chunkPointer += sizeof(uint32_t);
        }


        // Each face is represented as a tuple of three vertex indices.
        std::vector<std::tuple<uint32_t, uint32_t, uint32_t>> faces;


        // Loop to process each face of the mesh.
        for (uint32_t j = 0; j < numberOfFaces; ++j)
        {
            // Store the first vertex of the face.
            uint32_t face0;
            // Copy the first vertex of the face from the current chunk position into the face_0 variable.
            memcpy(&face0, chunkData + chunkPointer, sizeof(uint32_t));
            // Update chunkPointer to advance past the first vertex of the face.
            chunkPointer += sizeof(uint32_t);


            // Second vertex
            uint32_t face1;
            memcpy(&face1, chunkData + chunkPointer, sizeof(uint32_t));
            chunkPointer += sizeof(uint32_t);


            // Third vertex
            uint32_t face2;
            memcpy(&face2, chunkData + chunkPointer, sizeof(uint32_t));
            chunkPointer += sizeof(uint32_t);


            // Create a tuple representing the face with the three vertices.
            const auto face = std::make_tuple(face0, face1, face2);
            // Add the face to the faces vector.
            faces.push_back(face);
        }


        meshData.set_mesh_data(vertices, faces, normals, uvs);


        // We only consider the first LOD.
        break;
    }
    mesh->setMeshData(meshData);


    return std::make_pair(mesh, numberOfChildren);
}


/**
 * @brief Parses a byte chunk and converts it into a Material object.
 *
 * This function extracts data from the provided chunk and uses it to create a `Material` object
 * populated with the read information. The byte chunk contains the material name, emission color,
 * albedo color, roughness, metalness, transparency, and texture and map names.
 *
 * @param chunkData The chunk data to parse.
 * @param chunkSize The size of the chunk.
 *
 * @return A pair (`std::pair`) containing:
 * - `std::shared_ptr<Material>`: Pointer to the created and configured material with extracted data.
 * - `std::string`: Material name.
 */
std::pair<std::shared_ptr<Material>, std::string> LIB_API OVOParser::parseMaterialChunk(const uint8_t* chunkData, const uint32_t chunkSize)
{
    // Will be populated with data from the chunk.
    std::shared_ptr<Material> material = std::make_shared<Material>();


    // Used to iterate through the chunk data.
    uint32_t chunkPointer = 0;


    // Material name
    {
        std::string materialName = OVOParser::parseString(chunkData + chunkPointer);
        chunkPointer += static_cast<uint32_t>(materialName.length() + 1);
        material->setName(materialName);
        if (materialName == "[none]") {
            WARNING("Material not found for mesh. Using default.");
        }
        else {
            DEBUG("Material loaded: " << materialName);
        }
    }


    // Emission
    {
        // Store the emission color of the material.
        glm::vec3 emission;
        memcpy(&emission, chunkData + chunkPointer, sizeof(glm::vec3));
        chunkPointer += sizeof(glm::vec3);
        material->setEmissionColor(emission);
    }


    // Albedo
    glm::vec3 albedo;
    {
        // Copy the albedo color data from the current chunk position into the albedo variable.
        memcpy(&albedo, chunkData + chunkPointer, sizeof(glm::vec3));
        chunkPointer += sizeof(glm::vec3);
    }


    // Roughness -> material roughness.
    float roughness;
    {
        memcpy(&roughness, chunkData + chunkPointer, sizeof(float));
        chunkPointer += sizeof(float);
    }


    // Metalness -> metallic property // Ignored
    chunkPointer += sizeof(float);


    // Transparency --> alpha
    {
        float alpha;
        memcpy(&alpha, chunkData + chunkPointer, sizeof(float));
        chunkPointer += sizeof(float);
        material->setAlpha(alpha);
    }


    // Texture name
    {
        std::string textureName = OVOParser::parseString(chunkData + chunkPointer);
        chunkPointer += static_cast<uint32_t>(textureName.length() + 1);


        // If it has a texture
        if (textureName != "[none]")
        {
            std::string fullTexturePath = textureName;
            
            // Try to find texture in multiple locations (for better organization)
            // 1. Try textures/ subdirectory first (organized location)
            // 2. Fall back to current directory (backwards compatibility)
            std::string texturesFolder = "textures/";
            if (!std::filesystem::exists(fullTexturePath) && 
                std::filesystem::exists(texturesFolder + textureName)) {
                fullTexturePath = texturesFolder + textureName;
            }


            // Create a Texture object and store it in a shared_ptr.
            std::shared_ptr<Texture> texture = std::make_shared<Texture>(fullTexturePath);


            // Assign the texture to the material.
            material->setTexture(texture);


        }
    }


    // Advance the pointer past the map name // Ignored


    // Normal map name
    chunkPointer += static_cast<uint32_t>(OVOParser::parseString(chunkData + chunkPointer).length() + 1);


    // Height map name
    chunkPointer += static_cast<uint32_t>(OVOParser::parseString(chunkData + chunkPointer).length() + 1);


    // Roughness map name
    chunkPointer += static_cast<uint32_t>(OVOParser::parseString(chunkData + chunkPointer).length() + 1);


    // Metalness map name
    chunkPointer += static_cast<uint32_t>(OVOParser::parseString(chunkData + chunkPointer).length() + 1);


    // Set the material's ambient color with the albedo color.
    material->setAmbientColor(albedo);
    material->setSpecularColor(albedo);
    material->setDiffuseColor(albedo);
    // Calculate and set the material's shininess based on roughness.
    // Maximum shininess = 128.0f
    material->setShininess((1.0f - std::sqrt(roughness)) * 128.0f);


    return std::make_pair(material, material->getName());
}


/**
 * @brief Parses a byte chunk and converts it into a Light object.
 *
 * This function extracts data from the provided chunk and uses it to create a `Light` object
 * of a specific type (PointLight, DirectionalLight, or SpotLight) populated with the read information.
 * The byte chunk contains the light name, transformation matrix, number of children,
 * light type, color, influence radius, direction, cutoff, and exponent.
 *
 * @param chunkData The chunk data to parse.
 * @param chunkSize The size of the chunk.
 *
 * @return A pair (`std::pair`) containing:
 * - `std::shared_ptr<Light>`: Pointer to the created and configured `Light` with extracted data. The light type
 *   is determined by the value of the `subtype` field.
 * - `uint32_t`: Number of children associated with the light.
 */
std::pair<std::shared_ptr<Light>, uint32_t> LIB_API OVOParser::parseLightChunk(const uint8_t* chunkData, const uint32_t chunkSize)
{
    // Used to iterate through the chunk data.
    uint32_t chunkPointer = 0;


    // Light name
    std::string lightName;
    {
        lightName = OVOParser::parseString(chunkData + chunkPointer);
        chunkPointer += static_cast<uint32_t>(lightName.length() + 1);
    }


    // Matrix
    glm::mat4 matrix;
    {
        memcpy(&matrix, chunkData + chunkPointer, sizeof(glm::mat4));
        chunkPointer += sizeof(glm::mat4);
    }


    // Number of children
    uint32_t numberOfChildren;
    {
        memcpy(&numberOfChildren, chunkData + chunkPointer, sizeof(uint32_t));
        chunkPointer += sizeof(uint32_t);
    }


    // Target node // Ignored
    chunkPointer += static_cast<uint32_t>(OVOParser::parseString(chunkData + chunkPointer).length() + 1);


    // Light type:
    // 0: Point
    // 1: Directional
    // 2: Spot
    uint8_t subtype;
    {
        memcpy(&subtype, chunkData + chunkPointer, sizeof(uint8_t));
        chunkPointer += sizeof(uint8_t);
    }


    // Light color
    glm::vec3 color;
    {
        memcpy(&color, chunkData + chunkPointer, sizeof(glm::vec3));
        chunkPointer += sizeof(glm::vec3);
    }


    // Influence radius --> light influence radius
    float radius;
    {
        memcpy(&radius, chunkData + chunkPointer, sizeof(float));
        chunkPointer += sizeof(float);
    }


    // Direction
    glm::vec3 direction;
    {
        memcpy(&direction, chunkData + chunkPointer, sizeof(glm::vec3));
        chunkPointer += sizeof(glm::vec3);
    }


    // Cutoff
    float cutoff;
    {
        memcpy(&cutoff, chunkData + chunkPointer, sizeof(float));
        chunkPointer += sizeof(float);
    }


    // Exponent
    float spot_exponent;
    {
        memcpy(&spot_exponent, chunkData + chunkPointer, sizeof(float));
        chunkPointer += sizeof(float);
    }


    // Check if the light type is Point (type 0).
    if (subtype == 0) // Point
    {
        std::shared_ptr<PointLight> light = std::make_shared<PointLight>();


        // Set the PointLight name.
        light->setName(lightName);
        light->setBaseMatrix(matrix);
        light->setDiffuseColor(color);
        light->setSpecularColor(color);
        light->setRadius(radius / 250.0f); // Arbitrary


        return std::make_pair(light, numberOfChildren);


    }


    // Check if the light type is Directional (type 1).
    else if (subtype == 1) // Directional
    {
        std::shared_ptr<DirectionalLight> light = std::make_shared<DirectionalLight>();


        // Set the DirectionalLight name.
        light->setName(lightName);
        light->setBaseMatrix(matrix);
        light->setDiffuseColor(color);
        light->setDirection(direction);


       // std::cout << light->getName() << std::endl;
        // std::cout << light->getId() << std::endl;


        return std::make_pair(light, numberOfChildren);
    }
    // Check if the light type is Spot (type 2).
    else if (subtype == 2) // Spot
    {
        std::shared_ptr<SpotLight> light = std::make_shared<SpotLight>();


        // Set the SpotLight name.
        light->setName(lightName);
        light->setBaseMatrix(matrix);
        light->setDiffuseColor(color);
        light->setSpecularColor(color);
        light->setCutoff(cutoff);
        light->setRadius(radius);
        light->setExponent(spot_exponent);
        light->setDirection(direction);


        return std::make_pair(light, numberOfChildren);


    }
    else
    {
        // If the light type does not match any known types.
        // Set a default light type -> PointLight.
        WARNING("Unknown light subtype: " << (uint32_t)subtype << ". Defaulting to a point light.");


        return std::make_pair(std::make_shared<PointLight>(), 0);
    }
}
