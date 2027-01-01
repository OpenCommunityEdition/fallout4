#pragma once

// A vertex has N bits for x, M for y, and what is left for z.
template <class T, int N, int M>
inline void hkcdStaticMeshTreeBase::VertexCODEC<T, N, M>::decode(const hkAabb &aabb, const T &vertex, hkVector4f &output) {
    const int numBitsZ = sizeof(T) * 8 - N - M;
    const float x = static_cast<int>(vertex & ((1 << N) - 1)) * (1.0f / ((1 << N) - 1));
    const float y = static_cast<int>((vertex >> N) & ((1 << M) - 1)) * (1.0f / ((1 << M) - 1));
    const float z = static_cast<int>(vertex >> (N + M)) * (1.0f / ((1 << numBitsZ) - 1));
    hkVector4f scaled;
    scaled.set(x, y, z, 0.0f);
    hkVector4f extents;
    extents.setSub(aabb.m_max, aabb.m_min);
    scaled.mul(extents);
    output.setAdd(scaled, aabb.m_min);
}

// The size of one step.
template <class T, int N, int M>
__forceinline void hkcdStaticMeshTreeBase::VertexCODEC<T, N, M>::setupParameters(const hkAabb &aabb, CodecParameters &config) {
    const int numBitsZ = sizeof(T) * 8 - N - M;
    static const __declspec(align(16)) float invBitScalesBuffer[4] = { 1.0f / ((1 << N) - 1), 1.0f / ((1 << M) - 1), 1.0f / ((1 << numBitsZ) - 1), 1.0f };
    hkVector4f invBitScales;
    invBitScales.load<4>(invBitScalesBuffer);
    config.m_scale.setSub(aabb.m_max, aabb.m_min);
    config.m_origin = aabb.m_min;
    config.m_scale.setMul(invBitScales, config.m_scale);
}
