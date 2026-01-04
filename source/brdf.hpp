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

#include "./math.hpp"
#include <cstdint>

/**
 * Reference for the algorithm used:
 *  - https://learnopengl.com/PBR/IBL/Specular-IBL
 *  - https://learnopengl.com/code_viewer_gh.php?code=src/6.pbr/2.2.1.ibl_specular/2.2.1.brdf.fs
 */

namespace brdf {

inline float RadicalInverse_VdC(uint32_t bits)
{
    // http://holger.dammertz.org/stuff/notes_HammersleyOnHemisphere.html
    // efficient VanDerCorpus calculation.

	bits = (bits << 16u) | (bits >> 16u);
	bits = ((bits & 0x55555555u) << 1u) | ((bits & 0xAAAAAAAAu) >> 1u);
	bits = ((bits & 0x33333333u) << 2u) | ((bits & 0xCCCCCCCCu) >> 2u);
	bits = ((bits & 0x0F0F0F0Fu) << 4u) | ((bits & 0xF0F0F0F0u) >> 4u);
	bits = ((bits & 0x00FF00FFu) << 8u) | ((bits & 0xFF00FF00u) >> 8u);

	return float(bits) * 2.3283064365386963e-10;
}

inline vec2 Hammersley(uint32_t i, uint32_t N)
{
	return vec2{
        static_cast<float>(i) / static_cast<float>(N),
        RadicalInverse_VdC(i)
    };
}

inline vec3 ImportanceSampleGGX(vec2 Xi, float roughness, vec3 N)
{
	float a = roughness * roughness;

	float phi = 2.0f * PI * Xi.x;
	float cosTheta = std::sqrt((1.0f - Xi.y) / (1.0f + (a * a - 1.0f) * Xi.y));
	float sinTheta = std::sqrt(1.0f - cosTheta * cosTheta);

	// from spherical coordinates to cartesian coordinates
	vec3 H;
	H.x = std::cos(phi) * sinTheta;
	H.y = std::sin(phi) * sinTheta;
	H.z = cosTheta;

	// from tangent-space vector to world-space sample vector
	vec3 up = std::abs(N.z) < 0.999f ? vec3{0.0f, 0.0f, 1.0f} : vec3{1.0f, 0.0f, 0.0f};
	vec3 tangent = normalize(cross(up, N));
	vec3 bitangent = cross(N, tangent);

	vec3 sampleVec = tangent * H.x + bitangent * H.y + N * H.z;
	return normalize(sampleVec);
}

inline float GeometrySchlickGGX(float NdotV, float roughness)
{
	float a = roughness;
	float k = (a * a) / 2.0f;

	float nom = NdotV;
	float denom = NdotV * (1.0f - k) + k;

	return nom / std::max(denom, 1e-4f);
}

inline float GeometrySmith(float roughness, float NoV, float NoL)
{
	float ggx2 = GeometrySchlickGGX(NoV, roughness);
	float ggx1 = GeometrySchlickGGX(NoL, roughness);

	return ggx1 * ggx2;
}

inline vec2 IntegrateBRDF(float NdotV, float roughness, uint32_t samples)
{
	vec3 V;
	V.x = std::sqrt(1.0f - NdotV * NdotV);
	V.y = 0.0f;
	V.z = NdotV;

	float A = 0.0f;
	float B = 0.0f;

	vec3 N = vec3{0.0f, 0.0f, 1.0f};

	for (uint32_t i = 0u; i < samples; ++i)
	{
		vec2 Xi = Hammersley(i, samples);
		vec3 H = ImportanceSampleGGX(Xi, roughness, N);
		vec3 L = normalize(2.0f * dot(V, H) * H - V);

		float NoL = std::max(L.z, 0.0f);
		float NoH = std::max(H.z, 0.0f);
		float VoH = std::max(dot(V, H), 0.0f);
		float NoV = std::max(dot(N, V), 0.0f);

		if (NoL > 0.0f)
		{
			float G = GeometrySmith(roughness, NoV, NoL);

			float G_Vis = (G * VoH) / (NoH * NoV);
			float Fc = std::pow(1.0f - VoH, 5.0f);

			A += (1.0f - Fc) * G_Vis;
			B += Fc * G_Vis;
		}
	}

    A /= static_cast<float>(samples);
    B /= static_cast<float>(samples);

	return {A, B};
}

} // namespace brdf

inline vec2* generateBrdfLut(uint32_t size, uint32_t sampleCount)
{
    vec2* data = new vec2[size * size];

    float tx = 1.0f / static_cast<float>(size);

    #pragma omp parallel for collapse(2) schedule(dynamic, 64)
    for (uint32_t y = 0; y < size; y++) {
        for (uint32_t x = 0; x < size; x++) {
			float roughness = (static_cast<float>(y) + 0.5f) * tx;
			float NdotV = std::max((static_cast<float>(x) + 0.5f) * tx, 1e-3f);
            data[y * size + x] = brdf::IntegrateBRDF(NdotV, roughness, sampleCount);
        }
    }

    return data;
}

inline void freeBrdfLut(vec2* brdfLut)
{
    delete[] brdfLut;
}
