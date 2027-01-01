#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

struct hkcdAdf {
    struct IDistanceField {
        virtual ~IDistanceField();
        virtual float evaluateDistance(const hkVector4f &) const = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    struct BuildConfig {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        BuildConfig();
        const hkcdAdf::IDistanceField * m_df;  // 0x0
        int m_minDepth;  // 0x8
        float m_accuracy;  // 0xc
        bool m_enforceContinuity;  // 0x10
        bool m_enforceDomainRatio;  // 0x11
    };
    struct Cell {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Cell();
        void reset();
        hkAabb m_aabb;  // 0x0
        hkVector4f m_normal;  // 0x20
        hkVector4f m_distanceZ0;  // 0x30
        hkVector4f m_distanceZ1;  // 0x40
    };
    static void * operator new(unsigned __int64 n, void * p) { return p; }
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkcdAdf(hkFinishLoadedObjectFlag f);
    hkcdAdf();
    void clear();
    void build(const hkcdAdf::BuildConfig &, const hkAabb &);
    bool locateCell(const hkVector4f &, hkVector4f &, hkcdAdf::Cell &) const;
    void evaluate(const hkVector4f &, hkSimdFloat32 *, hkVector4f *, hkcdAdf::Cell *) const;
    void collectLeaves(hkArray<hkAabb, hkContainerHeapAllocator> &) const;
    static const hkInternalClassMember Members[0];
    float m_accuracy;  // 0x0
    hkAabb m_domain;  // 0x10
    hkVector4f m_origin;  // 0x30
    hkVector4f m_scale;  // 0x40
    float m_range[2];  // 0x50
    hkArray<unsigned int, hkContainerHeapAllocator> m_nodes;  // 0x58
    hkArray<unsigned short, hkContainerHeapAllocator> m_voxels;  // 0x68
};
