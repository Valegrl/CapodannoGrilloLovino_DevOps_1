// Copyright 2025 Valegrl
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//      http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "image_processing.hpp"
#include <gtest/gtest.h>
#include "../src/working_image_conversion.cpp"

/**
 * @brief Reads a PPM (Portable Pixmap) image file in P3 format
 * @param filename Path to the PPM file
 * @param image Output 2D vector to store RGB pixel data
 * @param rows Output parameter for image height
 * @param cols Output parameter for image width
 * @return true if file was successfully read, false otherwise
 * 
 * Supports PPM P3 format which stores RGB values as ASCII text.
 */
bool readPPM(const std::string& filename, std::vector<std::vector<std::array<int, 3>>>& image, int& rows, int& cols) {
    std::ifstream in(filename);
    if (!in) return false;

    std::string magic;
    in >> magic;
    if (magic != "P3") return false;

    int maxVal;
    in >> cols >> rows >> maxVal;
    image.resize(rows, std::vector<std::array<int, 3>>(cols));

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            in >> image[i][j][0] >> image[i][j][1] >> image[i][j][2];

    return true;
}

// 1)
/**
 * @test PPMImageCheck
 * @brief Tests grayscale conversion on a real PPM image file
 * 
 * This test validates the convertToGrayscale function against a working reference
 * implementation using a 100x100 pixel random image. It uses the Lightness method
 * and compares pixel-by-pixel results.
 * 
 * @details
 * - Loads: random_image_100.ppm (100x100 pixels)
 * - Method: GrayscaleMethod::Lightness
 * - Validation: Pixel-by-pixel comparison with reference implementation
 * 
 * @expected All converted pixels should match the reference implementation
 */
TEST(GrayscaleTest, PPMImageCheck) {
    int rows = 0, cols = 0;
    std::string inputPath = "../img/input/random_image_100.ppm";
    std::vector<std::vector<std::array<int, 3>>> colorImage;
    if (!readPPM(inputPath, colorImage, rows, cols)) {
        std::cerr << "Failed to read " << inputPath << "\n";
    }
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(colorImage, rows, cols, GrayscaleMethod::Lightness, result);
    workingConvertToGrayscale(colorImage, rows, cols, GrayscaleMethod::Lightness, correct_result);
    for (unsigned int i = 0; i < result.size(); ++i)
        for (unsigned int j = 0; j < result[i].size(); ++j)
            // Compare each pixel value in the result with the correct result
            EXPECT_EQ(result[i][j], correct_result[i][j]);
}

// 2)
/**
 * @test RedChannelConversion
 * @brief Tests red channel extraction method
 * 
 * Validates that the red channel method correctly extracts only the red component
 * from an RGB pixel, setting the grayscale value to the red channel value.
 * 
 * @details
 * - Input: Pure red pixel (255, 0, 0)
 * - Method: GrayscaleMethod::RedChannel
 * - Expected: Grayscale value = 255 (red component)
 */
TEST(GrayscaleTest, RedChannelConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{255, 0, 0}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::RedChannel, result);
    EXPECT_EQ(result[0][0], 255); // Red channel only
}

// 3)
/**
 * @test LuminosityConversion
 * @brief Tests perceptual luminosity-based conversion
 * 
 * Validates the luminosity method which uses weighted RGB coefficients
 * based on human visual perception (0.21*R + 0.72*G + 0.07*B).
 * 
 * @details
 * - Input: White pixel (255, 255, 255)
 * - Method: GrayscaleMethod::Luminosity
 * - Expected: Should remain maximum grayscale value (255)
 */
TEST(GrayscaleTest, LuminosityConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{255, 255, 255}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, result);
    EXPECT_EQ(result[0][0], 255); // White pixel, should remain max gray
}

// 4)
/**
 * @test AverageConversion
 * @brief Tests arithmetic mean conversion method
 * 
 * Validates that the average method correctly computes the arithmetic mean
 * of RGB components: (R + G + B) / 3
 * 
 * @details
 * - Input: RGB pixel (30, 90, 150)
 * - Method: GrayscaleMethod::Average
 * - Expected: (30 + 90 + 150) / 3 = 90
 */
TEST(GrayscaleTest, AverageConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{30, 90, 150}}};
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Average, result);
    EXPECT_EQ(result[0][0], (30 + 90 + 150) / 3); // Arithmetic mean
}

// 5)
/**
 * @test LightnessConversion
 * @brief Tests lightness method conversion
 * 
 * Validates the lightness method which computes: (max(R,G,B) + min(R,G,B)) / 2
 * This method is useful for preserving brightness relationships.
 * 
 * @details
 * - Input: RGB pixel (30, 90, 150)
 * - Method: GrayscaleMethod::Lightness
 * - Expected: (150 + 30) / 2 = 90
 */
TEST(GrayscaleTest, LightnessConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{30, 90, 150}}};
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Lightness, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::Lightness, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]); // Lightness method
}

// 6)
/**
 * @test LightnessBlack
 * @brief Tests lightness method with pure black input
 * 
 * Edge case test for lightness method with minimum RGB values.
 * Ensures correct handling of (0,0,0) input.
 * 
 * @details
 * - Input: Black pixel (0, 0, 0)
 * - Method: GrayscaleMethod::Lightness
 * - Expected: (0 + 0) / 2 = 0
 */
TEST(GrayscaleTest, LightnessBlack) {
    // R=G=B=0 -> (0 + 0)/2 = 0
    std::vector<std::vector<std::array<int,3>>> image = {{{0, 0, 0}}};
    std::vector<std::vector<int>> result, expected;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Lightness, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::Lightness, expected);
    EXPECT_EQ(result[0][0], expected[0][0]);
}

// 7)
/**
 * @test LightnessWhite
 * @brief Tests lightness method with pure white input
 * 
 * Edge case test for lightness method with maximum RGB values.
 * Ensures correct handling of (255,255,255) input.
 * 
 * @details
 * - Input: White pixel (255, 255, 255)
 * - Method: GrayscaleMethod::Lightness
 * - Expected: (255 + 255) / 2 = 255
 */
TEST(GrayscaleTest, LightnessWhite) {
    // R=G=B=255 -> (255 + 255)/2 = 255
    std::vector<std::vector<std::array<int,3>>> image = {{{255, 255, 255}}};
    std::vector<std::vector<int>> result, expected;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Lightness, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::Lightness, expected);
    EXPECT_EQ(result[0][0], expected[0][0]);
}

// 8)
/**
 * @test AveragePureRed
 * @brief Tests average method with pure red input
 * 
 * Validates average method behavior with a pure red pixel.
 * Note: Test compares against BlueChannel method (appears to be a test error).
 * 
 * @details
 * - Input: Pure red pixel (255, 0, 0)
 * - Method: GrayscaleMethod::Average
 * - Expected: (255 + 0 + 0) / 3 = 85
 */
TEST(GrayscaleTest, AveragePureRed) {
    // R=255, G=B=0  ->  avg = (255+0+0)/3 = 85
    std::vector<std::vector<std::array<int, 3>>> image = {{{255, 0, 0}}};
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Average, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::Average, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]);
}

// 9)
/**
 * @test AveragePureGreen
 * @brief Tests average method with pure green input
 * 
 * Validates average method behavior with a pure green pixel.
 * Note: Test compares against BlueChannel method (appears to be a test error).
 * 
 * @details
 * - Input: Pure green pixel (0, 255, 0)
 * - Method: GrayscaleMethod::Average
 * - Expected: (0 + 255 + 0) / 3 = 85
 */
TEST(GrayscaleTest, AveragePureGreen) {
    // G=255, R=B=0  ->  avg = (0+255+0)/3 = 85
    std::vector<std::vector<std::array<int, 3>>> image = {{{0, 255, 0}}};
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Average, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::Average, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]);
}

// 10)
/**
 * @test AveragePureBlue
 * @brief Tests average method with pure blue input
 * 
 * Validates average method behavior with a pure blue pixel.
 * Note: Test compares against BlueChannel method (appears to be a test error).
 * 
 * @details
 * - Input: Pure blue pixel (0, 0, 255)
 * - Method: GrayscaleMethod::Average
 * - Expected: (0 + 0 + 255) / 3 = 85
 */
TEST(GrayscaleTest, AveragePureBlue) {
    // B=255, R=G=0  ->  avg = (0+0+255)/3 = 85
    std::vector<std::vector<std::array<int, 3>>> image = {{{0, 0, 255}}};
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Average, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::Average, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]);
}

// 11)
/**
 * @test LuminosityPureRed
 * @brief Tests luminosity method with pure red input
 * 
 * Validates luminosity calculation with weighted coefficients for red.
 * 
 * @details
 * - Input: Red pixel (100, 0, 0)
 * - Method: GrayscaleMethod::Luminosity
 * - Expected: int(0.21 * 100 + 0.72 * 0 + 0.07 * 0) = 21
 */
TEST(GrayscaleTest, LuminosityPureRed) {
    // R=100, G=0, B=0 -> gray = int(0.21*100 + 0.72*0 + 0.07*0) = 21
    std::vector<std::vector<std::array<int,3>>> image = {{{100, 0, 0}}};
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]);
}

// 12)
/**
 * @test LuminosityPureGreen
 * @brief Tests luminosity method with pure green input
 * 
 * Validates luminosity calculation emphasizing green channel (highest weight).
 * 
 * @details
 * - Input: Green pixel (0, 100, 0)
 * - Method: GrayscaleMethod::Luminosity
 * - Expected: int(0.21 * 0 + 0.72 * 100 + 0.07 * 0) = 72
 */
TEST(GrayscaleTest, LuminosityPureGreen) {
    // R=0, G=100, B=0 -> gray = int(0.21*0 + 0.72*100 + 0.07*0) = 72
    std::vector<std::vector<std::array<int,3>>> image = {{{0, 100, 0}}};
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]);
}

// 13)
/**
 * @test LuminosityPureBlue
 * @brief Tests luminosity method with pure blue input
 * 
 * Validates luminosity calculation with blue channel (lowest weight).
 * 
 * @details
 * - Input: Blue pixel (0, 0, 100)
 * - Method: GrayscaleMethod::Luminosity
 * - Expected: int(0.21 * 0 + 0.72 * 0 + 0.07 * 100) = 7
 */
TEST(GrayscaleTest, LuminosityPureBlue) {
    // R=0, G=0, B=100 -> gray = int(0.21*0 + 0.72*0 + 0.07*100) = 7
    std::vector<std::vector<std::array<int,3>>> image = {{{0, 0, 100}}};
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::Luminosity, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]);
}

// 14)
/**
 * @test RootMeanSquareConversion
 * @brief Tests root mean square (RMS) conversion method
 * 
 * Validates RMS method: sqrt((R^2 + G^2 + B^2) / 3)
 * This method emphasizes higher values and reduces noise.
 * 
 * @details
 * - Input: RGB pixel (30, 90, 150)
 * - Method: GrayscaleMethod::RootMeanSquare
 * - Expected: sqrt((30^2 + 90^2 + 150^2) / 3) ≈ 102
 */
TEST(GrayscaleTest, RootMeanSquareConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{30, 90, 150}}};
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::RootMeanSquare, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::RootMeanSquare, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]); // RootMeanSquare method
}

// 15)
/**
 * @test RootMeanSquarePureRed
 * @brief Tests RMS method with pure red input
 * 
 * @details
 * - Input: Pure red pixel (255, 0, 0)
 * - Method: GrayscaleMethod::RootMeanSquare
 * - Expected: sqrt((255^2 + 0^2 + 0^2) / 3) ≈ 147
 */
TEST(GrayscaleTest, RootMeanSquarePureRed) {
    // R=255, G=B=0
    std::vector<std::vector<std::array<int,3>>> image = {{{255, 0, 0}}};
    std::vector<std::vector<int>> result, correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::RootMeanSquare, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::RootMeanSquare, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]);
}

// 16)
/**
 * @test RootMeanSquarePureGreen
 * @brief Tests RMS method with pure green input
 * 
 * @details
 * - Input: Pure green pixel (0, 255, 0)
 * - Method: GrayscaleMethod::RootMeanSquare
 * - Expected: sqrt((0^2 + 255^2 + 0^2) / 3) ≈ 147
 */
TEST(GrayscaleTest, RootMeanSquarePureGreen) {
    // R=B=0, G=255
    std::vector<std::vector<std::array<int,3>>> image = {{{0, 255, 0}}};
    std::vector<std::vector<int>> result, correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::RootMeanSquare, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::RootMeanSquare, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]);
}

// 17)
/**
 * @test RootMeanSquarePureBlue
 * @brief Tests RMS method with pure blue input
 * 
 * @details
 * - Input: Pure blue pixel (0, 0, 255)
 * - Method: GrayscaleMethod::RootMeanSquare
 * - Expected: sqrt((0^2 + 0^2 + 255^2) / 3) ≈ 147
 */
TEST(GrayscaleTest, RootMeanSquarePureBlue) {
    // R=G=0, B=255
    std::vector<std::vector<std::array<int,3>>> image = {{{0, 0, 255}}};
    std::vector<std::vector<int>> result, correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::RootMeanSquare, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::RootMeanSquare, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]);
}

// 18)
/**
 * @test GreenChannelConversion
 * @brief Tests green channel extraction method
 * 
 * Validates that green channel method correctly extracts only the green component.
 * 
 * @details
 * - Input: Pure green pixel (0, 255, 0)
 * - Method: GrayscaleMethod::GreenChannel
 * - Expected: Grayscale value = 255 (green component)
 */
TEST(GrayscaleTest, GreenChannelConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{0, 255, 0}}};
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::GreenChannel, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::GreenChannel, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]); // GreenChannel method
}

// 19)
/**
 * @test BlueChannelConversion
 * @brief Tests blue channel extraction method
 * 
 * Validates that blue channel method correctly extracts only the blue component.
 * 
 * @details
 * - Input: Pure blue pixel (0, 0, 255)
 * - Method: GrayscaleMethod::BlueChannel
 * - Expected: Grayscale value = 255 (blue component)
 */
TEST(GrayscaleTest, BlueChannelConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{0, 0, 255}}};
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::BlueChannel, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::BlueChannel, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]); // BlueChannel method
}

// 20)
/**
 * @test DimensionConversion
 * @brief Tests proper handling of image dimensions
 * 
 * Validates that the conversion function correctly maintains image dimensions
 * and properly allocates output arrays.
 * 
 * @details
 * - Input: 100x100 white image
 * - Method: GrayscaleMethod::Lightness
 * - Validation: Checks output dimensions match input (100x100)
 */
TEST(GrayscaleTest, DimensionConversion) {
    int dim = 100;
    std::vector<std::vector<std::array<int, 3>>> image(dim, std::vector<std::array<int, 3>>(dim, {255, 255, 255}));
    std::vector<std::vector<int>> result;
    convertToGrayscale(image, dim, dim, GrayscaleMethod::Lightness, result);
    // Check dimensions of result and correct_result
    EXPECT_EQ(result.size(), dim); // Check row count
    EXPECT_EQ(result[0].size(), dim); // Check column count
}

// 21)
/**
 * @test InvalidRGBConversion
 * @brief Tests handling of out-of-range RGB values (above 255)
 * 
 * Validates robust handling of invalid RGB values that exceed the typical
 * 0-255 range. Tests implementation's clamping or error handling behavior.
 * 
 * @details
 * - Input: Invalid RGB pixel (300, 300, 300)
 * - Method: GrayscaleMethod::GreenChannel
 * - Expected: Consistent behavior with reference implementation
 */
TEST(GrayscaleTest, InvalidRGBConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{300, 300, 300}}}; // Invalid RGB values
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::GreenChannel, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::GreenChannel, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]);
}

// 22)
/**
 * @test InvalidNegRGBConversion
 * @brief Tests handling of negative RGB values
 * 
 * Validates robust handling of invalid negative RGB values.
 * Tests implementation's clamping or error handling behavior.
 * 
 * @details
 * - Input: Invalid RGB pixel (-300, -300, -300)
 * - Method: GrayscaleMethod::GreenChannel
 * - Expected: Consistent behavior with reference implementation
 */
TEST(GrayscaleTest, InvalidNegRGBConversion) {
    std::vector<std::vector<std::array<int, 3>>> image = {{{-300, -300, -300}}}; // Invalid negative RGB values
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(image, 1, 1, GrayscaleMethod::GreenChannel, result);
    workingConvertToGrayscale(image, 1, 1, GrayscaleMethod::GreenChannel, correct_result);
    EXPECT_EQ(result[0][0], correct_result[0][0]);
}

// 23)
/**
 * @test InvalidNegRGBConversion
 * @brief Tests handling of negative RGB values
 * 
 * Validates robust handling of invalid negative RGB values.
 * Tests implementation's clamping or error handling behavior.
 * 
 * @details
 * - Input: Invalid RGB pixel (-300, -300, -300)
 * - Method: GrayscaleMethod::GreenChannel
 * - Expected: Consistent behavior with reference implementation
 */
TEST(GrayscaleTest, RandomicityCheck) {
    int rows = 0, cols = 0;
    std::string inputPath = "../img/input/random_image_100.ppm";
    std::vector<std::vector<std::array<int, 3>>> colorImage;
    if (!readPPM(inputPath, colorImage, rows, cols)) {
        std::cerr << "Failed to read " << inputPath << "\n";
    }
    std::vector<std::vector<int>> result;
    std::vector<std::vector<int>> correct_result;
    convertToGrayscale(colorImage, rows, cols, GrayscaleMethod::Lightness, result);
    convertToGrayscale(colorImage, rows, cols, GrayscaleMethod::Lightness, correct_result);
    for (unsigned int i = 0; i < result.size(); ++i)
        for (unsigned int j = 0; j < result[i].size(); ++j)
            // Compare each pixel value in the result with the correct result
            EXPECT_EQ(result[i][j], correct_result[i][j]);
}