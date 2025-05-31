# Grayscale Image Conversion Utility

This project provides a utility to convert `.ppm` images to `.pgm` format using various grayscale conversion methods. The tool processes all `.ppm` images in a specified input folder and saves the converted `.pgm` images in an output folder.

---

## Features

- **Supported Grayscale Methods**:
  - `Lightness`: Average of the brightest and darkest color channels.
  - `Average`: Mean of all three color channels.
  - `Luminosity`: Weighted average emphasizing green, followed by red, and then blue.
  - `Desaturation`: Average of the maximum and minimum color channel values.
  - `RedChannel`: Uses the red channel as the grayscale value.
  - `GreenChannel`: Uses the green channel as the grayscale value.
  - `BlueChannel`: Uses the blue channel as the grayscale value.

- **Batch Processing**:
  - Converts all `.ppm` images in the input folder.
  - Saves the converted `.pgm` images in the output folder.

- **Some Error Handling stuff (already handled for you):**:
  - Validates input arguments.
  - Handles invalid grayscale methods.
  - Skips files that cannot be read or written.

---

## Usage

### Command-Line Syntax

```bash
./convert_grayscale <input_folder> <output_folder> <grayscale_method>
```

## Team Members and Roles

Our development team is composed of three MSc students who collaborated closely (roles often overlapping) to implement testing, automation, and integration:

* **Mario Capodanno** – CI/CD Coordinator
* **Valerio Grillo** – Testing Coordinator
* **Emanuele Lovino** – Automation Coordinator

*(All team members contributed to testing, automation, and integration efforts. Sharing responsibilities helped us to work in parallel.)*

## Comprehensive Test Suites

We implemented an extensive suite of unit and integration tests (using GoogleTest) to verify every aspect of the image conversion logic. The tests ensure that each grayscale conversion method works correctly for normal scenarios and edge cases, contributing to code robustness. Below is an overview of our testing strategy:

### Unit Tests for Grayscale Methods

Each grayscale conversion algorithm is covered by unit tests with known inputs and expected outputs. For each conversion mode we have implemented unit tests covering:

* **Lightness**
* **Average**
* **Luminosity**
* **RootMeanSquare**
* **RedChannel**
* **GreenChannel**
* **BlueChannel**

For each method, the test suite uses representative pixel values to ensure the formula is correctly implemented.

### Integration Test with Real Image

We include a high-level integration test that processes an actual image file. The `PPMImageCheck` test reads a real 100×100 PPM image and converts it using the tool, then compares the output pixel-by-pixel against a known correct reference implementation. This ensures that the entire conversion pipeline (file I/O + processing) works correctly on real data. By using a reference grayscale function (`workingConvertToGrayscale`) and comparing results, we guarantee our main conversion function produces identical output for every pixel.

### Edge Case and Robustness Tests

To further ensure robustness, our test suite covers a range of edge cases and unusual scenarios:

* **Extreme Values**: We test conversion on extreme RGB values, such as pure black `(0,0,0)` and pure white `(255,255,255)`, to ensure methods like Lightness handle min and max correctly (e.g. Lightness of white yields 255, of black yields 0).
* **Out-of-Range Inputs**: Although typical images have 0–255 channel values, we added tests for invalid values beyond this range. For instance, a pixel with values above 255 (`{300,300,300}`) or negative values (`{-300,-300,-300}`) is passed into the conversion functions. These tests verify that our code handles such inputs consistently (e.g., currently by producing the same result as the reference algorithm) and helps document the behavior for out-of-range data.
* **Dimension Consistency**: We verify that converting an image does not alter its dimensions. A test creates a 100×100 image and ensures the output grayscale image is also 100×100. This guards against any indexing or allocation bugs in the conversion routine.
* **Deterministic Results**: A **RandomicityCheck** test runs the conversion on a sample image twice and confirms that the output is identical each time, ensuring the function is pure and has no hidden state that could cause non-deterministic behavior.

Overall, the test suite contains **23 tests** covering every function and branch of the conversion logic.

## Challenges Faced

During development our team encountered several challenges. We document them here along with how we addressed them:

**Challenges Faced**

* **Write relevant tests.**
At first, it wasn’t clear which features or edge cases needed coverage. We solved this by writing initial tests for core functionality (e.g., conversion methods, out‐of‐range checks). These early tests served as a template, making it easier to add and organize new tests.

* **GoogleTest.**
Integrating GoogleTest (submodule setup, CMake configuration, using ASSERT/EXPECT macros) required some trial and error. We overcame this by reading the official documentation and experimenting.



## Test Suite Overview

This project’s test suite includes a comprehensive set of teststests to verify the grayscale conversion functionality. Each test is described below with its method, input, expected output, and purpose.

Okay, here are the test descriptions reordered to match the index of the provided code snippets:

### 1 - PPMImageCheck (Integration Test)

*   **Method:** Lightness
*   **Input:** A real 100×100 PPM image of random pixels (`random_image_100.ppm`).
*   **Expected Output:** The resulting 100×100 grayscale image should match a known-correct reference conversion pixel-for-pixel (every converted pixel equals the reference).
*   **Purpose:** Verifies `convertToGrayscale` on a full-size image by comparing its output against a trusted implementation using the Lightness method. This ensures end-to-end correctness of the conversion on real image data.

### 2 - RedChannelConversion

*   **Method:** RedChannel
*   **Input:** A single pure red pixel `(255, 0, 0)`.
*   **Expected Output:** Grayscale value of **255**, which equals the original red component.
*   **Purpose:** Confirms that using the RedChannel method returns the pixel’s red channel as the grayscale intensity, ignoring the other color components.

### 3 - LuminosityConversion

*   **Method:** Luminosity (perceptual weighted method)
*   **Input:** A single white pixel `(255, 255, 255)`.
*   **Expected Output:** **255** – the pixel remains maximum brightness in grayscale.
*   **Purpose:** Validates the luminosity formula (0.21 R + 0.72 G + 0.07 B) on a high-value input. A white pixel should remain the maximum grayscale value, confirming the weighting doesn’t distort full-intensity inputs.

### 4 - AverageConversion

*   **Method:** Average (arithmetic mean)
*   **Input:** A single pixel with RGB values `(30, 90, 150)`.
*   **Expected Output:** **90** – the average `(30 + 90 + 150) / 3 = 90`.
*   **Purpose:** Validates the arithmetic mean method by ensuring the grayscale value is the simple average of the RGB components.

### 5 - LightnessConversion

*   **Method:** Lightness (average of brightest and darkest channels)
*   **Input:** A single pixel with RGB values `(30, 90, 150)`.
*   **Expected Output:** **90** – computed as `(max(30,90,150) + min(30,90,150)) / 2 = (150 + 30) / 2 = 90`.
*   **Purpose:** Validates the Lightness method, which should take the average of the highest and lowest channel values.

### 6 - LightnessBlack

*   **Method:** Lightness
*   **Input:** A single pure black pixel `(0, 0, 0)`.
*   **Expected Output:** **0** – computed as `(max(0,0,0) + min(0,0,0)) / 2 = 0`.
*   **Purpose:** Tests an edge case where all channels are at minimum. It ensures the Lightness method correctly handles black by producing a grayscale value of 0.

### 7 - LightnessWhite

*   **Method:** Lightness
*   **Input:** A single pure white pixel `(255, 255, 255)`.
*   **Expected Output:** **255** – computed as `(255 + 255) / 2 = 255`.
*   **Purpose:** Tests the opposite edge case (maximum values in all channels). It confirms the Lightness method outputs 255 for a white pixel, demonstrating correct handling of maximum intensity.

### 8 - AveragePureRed

*   **Method:** Average
*   **Input:** A single pure red pixel `(255, 0, 0)`.
*   **Expected Output:** **85** – the average `(255 + 0 + 0) / 3 = 85`.
*   **Purpose:** Checks the average method on an extreme case where only the red channel has a value. The result 85 confirms the formula correctly divides the sum (255) by 3.

### 9 - AveragePureGreen

*   **Method:** Average
*   **Input:** A single pure green pixel `(0, 255, 0)`.
*   **Expected Output:** **85** – the average `(0 + 255 + 0) / 3 = 85`.
*   **Purpose:** Ensures the average method produces the correct mean for a pixel with only the green channel at full intensity (the sum 255/3 = 85).

### 10 - AveragePureBlue

*   **Method:** Average
*   **Input:** A single pure blue pixel `(0, 0, 255)`.
*   **Expected Output:** **85** – the average `(0 + 0 + 255) / 3 = 85`.
*   **Purpose:** Ensures the average method produces the correct mean for a pixel with only the blue channel at full intensity.

### 11 - LuminosityPureRed

*   **Method:** Luminosity
*   **Input:** A single red-tinted pixel `(100, 0, 0)`.
*   **Expected Output:** **21** – calculated by the weighted formula `0.21*100 + 0.72*0 + 0.07*0` (rounded to integer 21).
*   **Purpose:** Checks the luminosity calculation for a pixel with only a red component. This ensures the red weight (21%) is applied correctly, yielding a lower grayscale value (21) proportional to the red intensity.

### 12 - LuminosityPureGreen

*   **Method:** Luminosity
*   **Input:** A single green-tinted pixel `(0, 100, 0)`.
*   **Expected Output:** **72** – from the formula `0.21*0 + 0.72*100 + 0.07*0`, the high green weight produces 72.
*   **Purpose:** Ensures the luminosity method properly emphasizes the green channel (72% weight). A medium-strength green yields a grayscale value of 72, confirming the weighting logic.

### 13 - LuminosityPureBlue

*   **Method:** Luminosity
*   **Input:** A single blue-tinted pixel `(0, 0, 100)`.
*   **Expected Output:** **7** – from the formula `0.21*0 + 0.72*0 + 0.07*100`, the low blue weight yields 7.
*   **Purpose:** Ensures the luminosity method correctly handles a pixel with only a blue component. The result (7) confirms the smallest weight (7% for blue) is applied, producing a correspondingly low grayscale value.

### 14 - RootMeanSquareConversion (RMS)

*   **Method:** RootMeanSquare
*   **Input:** A single pixel with RGB values `(30, 90, 150)`.
*   **Expected Output:** Approximately **102** – calculated by the RMS formula `√((30² + 90² + 150²) / 3) ≈ 102`.
*   **Purpose:** Validates the RMS grayscale method, which emphasizes higher RGB values. The test ensures the implementation correctly computes the root-mean-square of the components (about 102 for this input) and matches the reference output.

### 15 - RootMeanSquarePureRed

*   **Method:** RootMeanSquare
*   **Input:** A single pure red pixel `(255, 0, 0)`.
*   **Expected Output:** Approximately **147** – from `√((255² + 0 + 0) / 3) ≈ 147`.
*   **Purpose:** Checks the RMS method with an extreme input on the red channel. The result (\~147) confirms the method’s handling of a large value in one channel and that it aligns with the reference calculation.

### 16 - RootMeanSquarePureGreen

*   **Method:** RootMeanSquare
*   **Input:** A single pure green pixel `(0, 255, 0)`.
*   **Expected Output:** Approximately **147** – from `√((0 + 255² + 0) / 3) ≈ 147`.
*   **Purpose:** Ensures the RMS method produces a similar result (\~147) for a large value in the green channel, consistent with the symmetric nature of the RMS formula (same magnitude as the pure red case).

### 17 - RootMeanSquarePureBlue

*   **Method:** RootMeanSquare
*   **Input:** A single pure blue pixel `(0, 0, 255)`.
*   **Expected Output:** Approximately **147** – from `√((0 + 0 + 255²) / 3) ≈ 147`.
*   **Purpose:** Ensures the RMS method produces the expected result (\~147) for a large value in the blue channel, again matching the other single-channel cases and the reference implementation.

### 18 - GreenChannelConversion

*   **Method:** GreenChannel
*   **Input:** A single pure green pixel `(0, 255, 0)`.
*   **Expected Output:** Grayscale value of **255**, equal to the green component of the input.
*   **Purpose:** Ensures the GreenChannel method correctly extracts only the green component as the grayscale value.

### 19 - BlueChannelConversion

*   **Method:** BlueChannel
*   **Input:** A single pure blue pixel `(0, 0, 255)`.
*   **Expected Output:** Grayscale value of **255**, equal to the blue component of the input.
*   **Purpose:** Ensures the BlueChannel method correctly extracts only the blue component as the grayscale value.

### 20 - DimensionConversion

*   **Method:** Lightness
*   **Input:** A 100×100 image filled with white pixels (each pixel `255,255,255`).
*   **Expected Output:** The output grayscale image is also 100×100 in size, preserving the same dimensions as the input.
*   **Purpose:** Verifies that the conversion function does not alter image dimensions and correctly allocates the output. The test checks that the number of rows and columns in the grayscale result matches the input image (100×100).

### 21 - InvalidRGBConversion

*   **Method:** GreenChannel (chosen to test out-of-range handling)
*   **Input:** A single pixel with invalid high values `(300, 300, 300)` (beyond the 0–255 range).
*   **Expected Output:** The grayscale result should be handled consistently with the reference implementation’s behavior.
*   **Purpose:** Ensures robust handling of RGB values that exceed the normal range. This test confirms that the conversion function either clamps or otherwise processes out-of-range values in the same way as the known-correct implementation, preventing unexpected results for over-saturated inputs.

### 22 - InvalidNegRGBConversion

*   **Method:** GreenChannel
*   **Input:** A single pixel with invalid negative values `(-300, -300, -300)`.
*   **Expected Output:** Consistent with the reference implementation’s behavior for negative inputs.
*   **Purpose:** Verifies that negative RGB values are handled gracefully. The function should treat negative inputs in a defined way, and this test asserts that it does so identically to the reference conversion.

### 23 - RandomicityCheck (Determinism Test)

*   **Method:** Lightness
*   **Input:** A 100×100 random image (the same `random_image_100.ppm` used in **PPMImageCheck**) loaded into memory.
*   **Expected Output:** Running `convertToGrayscale` twice on the same image and method produces identical grayscale outputs for every pixel. In other words, the second conversion’s result is exactly the same as the first.
*   **Purpose:** Ensures the grayscale conversion is deterministic and free from randomness or side effects. By comparing two back-to-back conversions on the same input, this test confirms that the function yields stable, repeatable results each time (all pixel values match between runs).