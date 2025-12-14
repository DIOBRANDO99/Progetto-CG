#include "test_material.h"
#include "test_utils.h"
#include "../engine/material.h"
#include <memory>
#include <glm/glm.hpp>

/**
 * @file test_material.cpp
 * @brief Implementation of test functions for Material class
 * 
 * These tests verify the correctness of the Material class operations,
 * including color management, texture handling, and material properties.
 */

/**
 * @brief Test: Material creation
 * 
 * Verifies that a Material can be created successfully.
 */
void test_material_creation() {
    auto material = std::make_shared<Material>();
    
    ASSERT_TRUE(material != nullptr, 
                "Material should be created successfully");
}

/**
 * @brief Test: Diffuse color
 * 
 * Verifies that diffuse color can be set and retrieved correctly.
 */
void test_material_diffuse_color() {
    auto material = std::make_shared<Material>();
    
    glm::vec3 testColor(0.8f, 0.2f, 0.3f);
    material->setDiffuseColor(testColor);
    
    glm::vec3 retrievedColor = material->getDiffuseColor();
    ASSERT_VEC3_EQ(retrievedColor, testColor, 0.001f, 
                   "Retrieved diffuse color should match set color");
}

/**
 * @brief Test: Specular color
 * 
 * Verifies that specular color can be set and retrieved correctly.
 */
void test_material_specular_color() {
    auto material = std::make_shared<Material>();
    
    glm::vec3 testColor(1.0f, 1.0f, 1.0f);
    material->setSpecularColor(testColor);
    
    glm::vec3 retrievedColor = material->getSpecularColor();
    ASSERT_VEC3_EQ(retrievedColor, testColor, 0.001f, 
                   "Retrieved specular color should match set color");
}

/**
 * @brief Test: Ambient color
 * 
 * Verifies that ambient color can be set and retrieved correctly.
 */
void test_material_ambient_color() {
    auto material = std::make_shared<Material>();
    
    glm::vec3 testColor(0.1f, 0.1f, 0.1f);
    material->setAmbientColor(testColor);
    
    glm::vec3 retrievedColor = material->getAmbientColor();
    ASSERT_VEC3_EQ(retrievedColor, testColor, 0.001f, 
                   "Retrieved ambient color should match set color");
}

/**
 * @brief Test: Shininess
 * 
 * Verifies that shininess can be set and retrieved correctly.
 */
void test_material_shininess() {
    auto material = std::make_shared<Material>();
    
    float testShininess = 32.0f;
    material->setShininess(testShininess);
    
    float retrievedShininess = material->getShininess();
    ASSERT_FLOAT_EQ(retrievedShininess, testShininess, 0.001f, 
                    "Retrieved shininess should match set value");
    
    // Test boundary values
    material->setShininess(0.0f);
    ASSERT_FLOAT_EQ(material->getShininess(), 0.0f, 0.001f, 
                    "Shininess should accept 0.0");
    
    material->setShininess(128.0f);
    ASSERT_FLOAT_EQ(material->getShininess(), 128.0f, 0.001f, 
                    "Shininess should accept high values");
}

/**
 * @brief Test: Texture management
 * 
 * Verifies that textures can be set and retrieved.
 */
void test_material_texture() {
    auto material = std::make_shared<Material>();
    
    // Test 1: Set texture to nullptr
    material->setTexture(nullptr);
    auto retrievedTexture1 = material->getTexture();
    ASSERT_EQ(retrievedTexture1, nullptr, 
              "Retrieved texture should be nullptr when set to nullptr");
    
    auto texture = std::make_shared<Texture>("dummy_texture.dds");
    
    material->setTexture(texture);
    
    auto retrievedTexture2 = material->getTexture();
    ASSERT_EQ(retrievedTexture2, texture, 
              "Retrieved texture should match set texture pointer");
}

/**
 * @brief Test: Default values
 * 
 * Verifies that a newly created material has sensible default values.
 */
void test_material_default_values() {
    auto material = std::make_shared<Material>();
    
    // Check that default values are reasonable
    glm::vec3 diffuse = material->getDiffuseColor();
    glm::vec3 specular = material->getSpecularColor();
    glm::vec3 ambient = material->getAmbientColor();
    
    ASSERT_TRUE(diffuse.x >= 0.0f && diffuse.x <= 1.0f, 
                "Diffuse R component should be in valid range");
    ASSERT_TRUE(diffuse.y >= 0.0f && diffuse.y <= 1.0f, 
                "Diffuse G component should be in valid range");
    ASSERT_TRUE(diffuse.z >= 0.0f && diffuse.z <= 1.0f, 
                "Diffuse B component should be in valid range");
    
    // Shininess should be non-negative
    float shininess = material->getShininess();
    ASSERT_TRUE(shininess >= 0.0f, 
                "Shininess should be non-negative");
}

/**
 * @brief Run all Material test functions
 */
void runAllMaterialTests() {
    printTestSection("MATERIAL CLASS TESTS");
    
    RUN_TEST(test_material_creation);
    RUN_TEST(test_material_diffuse_color);
    RUN_TEST(test_material_specular_color);
    RUN_TEST(test_material_ambient_color);
    RUN_TEST(test_material_shininess);
    RUN_TEST(test_material_texture);
    RUN_TEST(test_material_default_values);
}

