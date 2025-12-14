#pragma once

/**
 * @file test_material.h
 * @brief Test suite for Material class
 * 
 * This file contains test functions for testing the Material class functionality,
 * including color properties, texture management, and material attributes.
 */

// Test function declarations
void test_material_creation();
void test_material_diffuse_color();
void test_material_specular_color();
void test_material_ambient_color();
void test_material_shininess();
void test_material_texture();
void test_material_default_values();

// Run all Material tests
void runAllMaterialTests();

