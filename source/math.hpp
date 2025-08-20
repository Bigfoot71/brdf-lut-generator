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

#ifndef MATH_HPP
#define MATH_HPP

#include <cmath>

constexpr float PI = 3.1415926535897931f;

struct vec2 { float x, y; };
struct vec3 { float x, y, z; };

constexpr vec3 operator+(const vec3& v0, const vec3& v1)
{
    return {v0.x + v1.x, v0.y + v1.y, v0.z + v1.z};
}

constexpr vec3 operator-(const vec3& v0, const vec3& v1)
{
    return {v0.x - v1.x, v0.y - v1.y, v0.z - v1.z};
}

constexpr vec3 operator*(const vec3& v0, const vec3& v1)
{
    return {v0.x * v1.x, v0.y * v1.y, v0.z * v1.z};
}

constexpr vec3 operator*(const vec3& v, float s)
{
    return {v.x * s, v.y * s, v.z * s};
}

constexpr vec3 operator*(float s, const vec3& v)
{
    return {v.x * s, v.y * s, v.z * s};
}

constexpr float dot(vec3 a, vec3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

constexpr vec3 normalize(vec3 v)
{
    float len_sq = v.x * v.x + v.y * v.y + v.z * v.z;
    if (len_sq == 0.0f) return {0, 0, 0};
    float inv_len = 1.0f / std::sqrt(len_sq);
    return {v.x * inv_len, v.y * inv_len, v.z * inv_len};
}

constexpr vec3 cross(vec3 a, vec3 b)
{
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

#endif // MATH_HPP
