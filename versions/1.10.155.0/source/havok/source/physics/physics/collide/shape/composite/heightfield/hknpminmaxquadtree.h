#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

struct hknpMinMaxQuadTree {
    struct MinMaxLevel {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        MinMaxLevel(hkFinishLoadedObjectFlag);
        MinMaxLevel(const hknpMinMaxQuadTree::MinMaxLevel &);
        MinMaxLevel();
        static const hkInternalClassMember Members[0];
        hkArray<unsigned int, hkContainerHeapAllocator> m_minMaxData;  // 0x0
        unsigned short m_xRes;  // 0x10
        unsigned short m_zRes;  // 0x12
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpMinMaxQuadTree(hkFinishLoadedObjectFlag);
    hknpMinMaxQuadTree();
    void init(int, int, const hkSimdFloat32 &, const hkSimdFloat32 &);
    void setMinMax(int x, int z, const hkSimdFloat32 & min, const hkSimdFloat32 & max);
    void getMinMax(int level, int x, int z, hkVector4f * minOut, hkVector4f * maxOut) const;
    void updateRegion(int, int, int, int, float *, float *);
    void buildTree(float * newMinOut, float * newMaxOut);
    static const hkInternalClassMember Members[0];
    hkArray<hknpMinMaxQuadTree::MinMaxLevel, hkContainerHeapAllocator> m_coarseTreeData;  // 0x0
    hkVector4f m_offset;  // 0x10
    float m_multiplier;  // 0x20
    float m_invMultiplier;  // 0x24
};
