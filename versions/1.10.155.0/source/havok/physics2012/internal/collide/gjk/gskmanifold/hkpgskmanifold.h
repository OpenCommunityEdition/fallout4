#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkpGskManifold {
    struct ContactPoint {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ContactPoint);
        void zeroVerts() { m_allVerts = 0; }
        unsigned char m_dimA;
        unsigned char m_dimB;
        unsigned short m_id;
        union {
            unsigned char m_vert[4];
            unsigned int m_allVerts;
        };
    };
    typedef unsigned short VertexId;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpGskManifold);
    unsigned short getVertexId(const ContactPoint &, int) const;
    void init();
    hkpGskManifold();
    int getTotalSizeInBytes() const { return (m_numVertsB + m_numContactPoints * 4 + m_numVertsA) * 2 + 4; }
    const unsigned short *getVertexIds() const;
    unsigned short *getVertexIds();
    unsigned char m_numVertsA;
    unsigned char m_numVertsB;
    unsigned char m_numContactPoints;
    ContactPoint m_contactPoints[4];
    unsigned char m_padding[32];
};
