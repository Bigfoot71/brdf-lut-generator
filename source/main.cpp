/**
 * MIT License
 * 
 * Copyright (c) 2025 Le Juez Victor
 * 
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 * 
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 * 
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

/**
 * MIT License
 * 
 * Copyright (c) 2025 Le Juez Victor
 * 
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 * 
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 * 
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include <iostream>
#include <string>
#include <cstdlib>
#include <cstring>

#include "./convert.hpp"
#include "./export.hpp"
#include "./brdf.hpp"

void printUsage(const char* programName)
{
    std::cout << "Usage: " << programName << " [OPTIONS]\n";
    std::cout << "Generate BRDF Look-Up Table\n\n";
    std::cout << "Options:\n";
    std::cout << "  -d, --dimensions DIMENSIONS Size of the LUT (default: 512)\n";
    std::cout << "  -s, --samples SAMPLES       Number of samples for generation (default: 1024)\n";
    std::cout << "  -o, --output PATH           Output file path (default: brdf_lut.dds)\n";
    std::cout << "  -f, --format FORMAT         Output format: 16 or 32 (bit float) (default: 16)\n";
    std::cout << "  -t, --type TYPE             Output type: dds or raw (default: dds)\n";
    std::cout << "  --help                      Show this help message\n\n";
    std::cout << "Examples:\n";
    std::cout << "  " << programName << " -d 1024 -s 2048 -o output.dds -f 32 -t dds\n";
    std::cout << "  " << programName << " --dimensions 256 --samples 512 --format 16 --type raw\n";
}

int main(int argc, char* argv[])
{
    // Default parameters
    uint32_t dimensions = 512;
    uint32_t sampleCount = 1024;
    std::string outputPath = "brdf_lut.dds";
    int format = 16; // 16-bit or 32-bit float
    std::string outputType = "dds"; // dds or raw

    // Parse command line arguments
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0) {
            printUsage(argv[0]);
            return 0;
        }
        else if ((strcmp(argv[i], "-d") == 0 || strcmp(argv[i], "--dimensions") == 0) && i + 1 < argc) {
            dimensions = static_cast<uint32_t>(std::atoi(argv[++i]));
            if (dimensions == 0) {
                std::cerr << "Error: Invalid dimensions value\n";
                return 1;
            }
        }
        else if ((strcmp(argv[i], "-s") == 0 || strcmp(argv[i], "--samples") == 0) && i + 1 < argc) {
            sampleCount = static_cast<uint32_t>(std::atoi(argv[++i]));
            if (sampleCount == 0) {
                std::cerr << "Error: Invalid sample count value\n";
                return 1;
            }
        }
        else if ((strcmp(argv[i], "-o") == 0 || strcmp(argv[i], "--output") == 0) && i + 1 < argc) {
            outputPath = argv[++i];
        }
        else if ((strcmp(argv[i], "-f") == 0 || strcmp(argv[i], "--format") == 0) && i + 1 < argc) {
            format = std::atoi(argv[++i]);
            if (format != 16 && format != 32) {
                std::cerr << "Error: Format must be 16 or 32\n";
                return 1;
            }
        }
        else if ((strcmp(argv[i], "-t") == 0 || strcmp(argv[i], "--type") == 0) && i + 1 < argc) {
            outputType = argv[++i];
            if (outputType != "dds" && outputType != "raw") {
                std::cerr << "Error: Type must be 'dds' or 'raw'\n";
                return 1;
            }
        }
        else {
            std::cerr << "Error: Unknown argument '" << argv[i] << "'\n";
            std::cerr << "Use --help for usage information\n";
            return 1;
        }
    }

    // Display configuration
    std::cout << "BRDF LUT Generator Configuration:\n";
    std::cout << "  Dimensions: " << dimensions << "x" << dimensions << "\n";
    std::cout << "  Samples: " << sampleCount << "\n";
    std::cout << "  Output: " << outputPath << "\n";
    std::cout << "  Format: " << format << "-bit float\n";
    std::cout << "  Type: " << outputType << "\n\n";

    // Generate BRDF LUT
    std::cout << "Generating BRDF LUT...\n";
    vec2* brdfData = generateBrdfLut(dimensions, sampleCount);
    if (!brdfData) {
        std::cerr << "Error: Failed to generate BRDF LUT\n";
        return 1;
    }

    std::cout << "Generation complete!\n";

    bool exportSuccess = false;

    if (format == 32) {
        // Export as 32-bit float (vec2)
        std::cout << "Exporting as 32-bit float (" << outputType << ")...\n";
        if (outputType == "dds") {
            exportSuccess = exportToDDS(brdfData, dimensions, dimensions, outputPath.c_str());
        } else {
            exportSuccess = exportToRaw(brdfData, dimensions, dimensions, outputPath.c_str());
        }
    }
    else {
        // Convert to 16-bit and export
        std::cout << "Converting to 16-bit float...\n";
        size_t dataCount = dimensions * dimensions * 2; // 2 components per pixel
        uint16_t* halfData = convertToHalf(reinterpret_cast<const float*>(brdfData), dataCount);
        
        if (!halfData) {
            std::cerr << "Error: Failed to convert to 16-bit format\n";
            freeBrdfLut(brdfData);
            return 1;
        }
        
        std::cout << "Exporting as 16-bit float (" << outputType << ")...\n";
        if (outputType == "dds") {
            exportSuccess = exportToDDS(halfData, dimensions, dimensions, outputPath.c_str());
        } else {
            exportSuccess = exportToRaw(halfData, dimensions, dimensions, outputPath.c_str());
        }
        
        freeHalfArray(halfData);
    }

    // Cleanup
    freeBrdfLut(brdfData);

    if (exportSuccess) {
        std::cout << "Successfully exported BRDF LUT to: " << outputPath << "\n";
        return 0;
    }
    else {
        std::cerr << "Error: Failed to export BRDF LUT\n";
        return 1;
    }
}
