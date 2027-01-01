#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkStridedVertices {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkStridedVertices);
    hkStridedVertices() : m_numVertices(0) {}
    hkStridedVertices(const hkArrayBase<hkVector4f> &vertices) { set(vertices); }
    hkStridedVertices(const hkVector4f *vertices, int count) { set(vertices, count); }
    int getSize() const { return m_numVertices; }

    void getVertex(int index, hkVector4f &vertex) const {
        const float *v = hkAddByteOffsetConst(m_vertices, index * m_striding);
        vertex.set(v[0], v[1], v[2], m_striding >= static_cast<int>(sizeof(hkVector4f)) ? v[3] : 0.0f);
    }

    void set(const hkArrayBase<hkVector4f> &vertices) { set(vertices.begin(), vertices.getSize()); }

    template <class T>
    void set(const T *vertices, int count) {
        m_vertices = reinterpret_cast<const float *>(vertices);
        m_numVertices = count;
        m_striding = sizeof(T);
    }

    const float *m_vertices;
    int m_numVertices;
    int m_striding;
};
