#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkVector4f;
template <class T> class hkArrayBase;

struct hkStridedVertices {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkStridedVertices);
    hkStridedVertices(const hkVector4f *, int);
    hkStridedVertices(const hkArrayBase<hkVector4f> &);
    hkStridedVertices();
    int getSize() const;
    void getVertex(int, hkVector4f &) const;
    void set(const hkArrayBase<hkVector4f> &);
    const float *m_vertices;
    int m_numVertices;
    int m_striding;
};
