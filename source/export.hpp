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

#ifndef EXPORT_HPP
#define EXPORT_HPP

#include <fstream>
#include <cstring>
#include <cstdint>

#include "./math.hpp"

/* === DDS Structures === */

struct DDS_PIXELFORMAT {
    uint32_t dwSize;
    uint32_t dwFlags;
    uint32_t dwFourCC;
    uint32_t dwRGBBitCount;
    uint32_t dwRBitMask;
    uint32_t dwGBitMask;
    uint32_t dwBBitMask;
    uint32_t dwABitMask;
};

struct DDS_HEADER {
    uint32_t dwSize;
    uint32_t dwFlags;
    uint32_t dwHeight;
    uint32_t dwWidth;
    uint32_t dwPitchOrLinearSize;
    uint32_t dwDepth;
    uint32_t dwMipMapCount;
    uint32_t dwReserved1[11];
    DDS_PIXELFORMAT ddspf;
    uint32_t dwCaps;
    uint32_t dwCaps2;
    uint32_t dwCaps3;
    uint32_t dwCaps4;
    uint32_t dwReserved2;
};

struct DDS_HEADER_DXT10 {
    uint32_t dxgiFormat;
    uint32_t resourceDimension;
    uint32_t miscFlag;
    uint32_t arraySize;
    uint32_t miscFlags2;
};

/* === DDS Constants === */

constexpr uint32_t DDS_MAGIC = 0x20534444; // "DDS "
constexpr uint32_t DDS_FOURCC = 0x00000004;
constexpr uint32_t DDS_RGB = 0x00000040;
constexpr uint32_t DDS_ALPHAPIXELS = 0x00000001;
constexpr uint32_t DDS_HEADER_FLAGS_TEXTURE = 0x00001007; // DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT
constexpr uint32_t DDS_SURFACE_FLAGS_TEXTURE = 0x00001000; // DDSCAPS_TEXTURE
constexpr uint32_t FOURCC_DX10 = 0x30315844; // "DX10"

/* === DXGI formats === */

constexpr uint32_t DXGI_FORMAT_R32G32_FLOAT = 16;
constexpr uint32_t DXGI_FORMAT_R16G16_FLOAT = 34;
constexpr uint32_t D3D10_RESOURCE_DIMENSION_TEXTURE2D = 3;

/* === Export Functions === */

inline bool exportToDDS(const vec2* data, uint32_t width, uint32_t height, const char* filename)
{
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        return false;
    }

    // Magic DDS number
    file.write(reinterpret_cast<const char*>(&DDS_MAGIC), sizeof(uint32_t));

    // Main DDS Header
    DDS_HEADER header = {};
    header.dwSize = sizeof(DDS_HEADER);
    header.dwFlags = DDS_HEADER_FLAGS_TEXTURE;
    header.dwHeight = height;
    header.dwWidth = width;
    header.dwPitchOrLinearSize = width * 2 * sizeof(float); // 2 channels * 4 bytes each
    header.dwDepth = 0;
    header.dwMipMapCount = 1;
    
    // Pixel format for DX10 extension
    header.ddspf.dwSize = sizeof(DDS_PIXELFORMAT);
    header.ddspf.dwFlags = DDS_FOURCC;
    header.ddspf.dwFourCC = FOURCC_DX10;
    header.ddspf.dwRGBBitCount = 0;
    header.ddspf.dwRBitMask = 0;
    header.ddspf.dwGBitMask = 0;
    header.ddspf.dwBBitMask = 0;
    header.ddspf.dwABitMask = 0;
    
    header.dwCaps = DDS_SURFACE_FLAGS_TEXTURE;
    header.dwCaps2 = 0;
    header.dwCaps3 = 0;
    header.dwCaps4 = 0;
    header.dwReserved2 = 0;

    // Write the main header
    file.write(reinterpret_cast<const char*>(&header), sizeof(DDS_HEADER));

    // DX10 header to specify RG32_FLOAT format
    DDS_HEADER_DXT10 headerDX10 = {};
    headerDX10.dxgiFormat = DXGI_FORMAT_R32G32_FLOAT;
    headerDX10.resourceDimension = D3D10_RESOURCE_DIMENSION_TEXTURE2D;
    headerDX10.miscFlag = 0;
    headerDX10.arraySize = 1;
    headerDX10.miscFlags2 = 0;

    // Write the DX10 header
    file.write(reinterpret_cast<const char*>(&headerDX10), sizeof(DDS_HEADER_DXT10));

    // Write texture data
    file.write(reinterpret_cast<const char*>(data), width * height * sizeof(vec2));

    file.close();
    return true;
}

inline bool exportToDDS(const uint16_t* data, uint32_t width, uint32_t height, const char* filename)
{
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        return false;
    }

    // Magic DDS number
    file.write(reinterpret_cast<const char*>(&DDS_MAGIC), sizeof(uint32_t));

    // Main DDS Header
    DDS_HEADER header = {};
    header.dwSize = sizeof(DDS_HEADER);
    header.dwFlags = DDS_HEADER_FLAGS_TEXTURE;
    header.dwHeight = height;
    header.dwWidth = width;
    header.dwPitchOrLinearSize = width * 2 * sizeof(uint16_t); // 2 channels * 2 bytes each
    header.dwDepth = 0;
    header.dwMipMapCount = 1;
    
    // Pixel format for DX10 extension
    header.ddspf.dwSize = sizeof(DDS_PIXELFORMAT);
    header.ddspf.dwFlags = DDS_FOURCC;
    header.ddspf.dwFourCC = FOURCC_DX10;
    header.ddspf.dwRGBBitCount = 0;
    header.ddspf.dwRBitMask = 0;
    header.ddspf.dwGBitMask = 0;
    header.ddspf.dwBBitMask = 0;
    header.ddspf.dwABitMask = 0;
    
    header.dwCaps = DDS_SURFACE_FLAGS_TEXTURE;
    header.dwCaps2 = 0;
    header.dwCaps3 = 0;
    header.dwCaps4 = 0;
    header.dwReserved2 = 0;

    // Write the main header
    file.write(reinterpret_cast<const char*>(&header), sizeof(DDS_HEADER));

    // DX10 header to specify RG16_FLOAT format
    DDS_HEADER_DXT10 headerDX10 = {};
    headerDX10.dxgiFormat = DXGI_FORMAT_R16G16_FLOAT;
    headerDX10.resourceDimension = D3D10_RESOURCE_DIMENSION_TEXTURE2D;
    headerDX10.miscFlag = 0;
    headerDX10.arraySize = 1;
    headerDX10.miscFlags2 = 0;

    // Write the DX10 header
    file.write(reinterpret_cast<const char*>(&headerDX10), sizeof(DDS_HEADER_DXT10));

    // Write texture data
    file.write(reinterpret_cast<const char*>(data), width * height * 2 * sizeof(uint16_t));

    file.close();
    return true;
}

inline bool exportToRaw(const vec2* data, uint32_t width, uint32_t height, const char* filename)
{
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        return false;
    }

    file.write(reinterpret_cast<const char*>(data), width * height * sizeof(vec2));
    file.close();

    return true;
}

inline bool exportToRaw(const uint16_t* data, uint32_t width, uint32_t height, const char* filename)
{
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        return false;
    }

    file.write(reinterpret_cast<const char*>(data), width * height * 2 * sizeof(uint16_t));
    file.close();

    return true;
}

#endif // EXPORT_HPP
