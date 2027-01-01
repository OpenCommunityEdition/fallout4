#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkVector4f;

class hkGeomEdge {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkGeomEdge);
    hkGeomEdge();
    const hkVector4f *getVertex(const hkVector4f *) const;
    hkGeomEdge *getMirror(hkGeomEdge *) const;
    hkGeomEdge *getNext(hkGeomEdge *) const;
    unsigned short m_vertex;
    unsigned short m_mirror;
    unsigned short m_next;
    unsigned short m_info : 16;
};
