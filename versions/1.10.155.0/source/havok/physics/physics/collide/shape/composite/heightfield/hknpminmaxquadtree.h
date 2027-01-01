#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

struct hknpMinMaxQuadTree {
    struct MinMaxLevel {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MinMaxLevel);
        static const hkClass &staticClass();
        MinMaxLevel(hkFinishLoadedObjectFlag flag) : m_minMaxData(flag) {}
        MinMaxLevel(const MinMaxLevel &);
        MinMaxLevel();
        static const hkInternalClassMember Members[];
        hkArray<unsigned int, hkContainerHeapAllocator> m_minMaxData;
        unsigned short m_xRes;
        unsigned short m_zRes;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpMinMaxQuadTree);
    static const hkClass &staticClass();
    hknpMinMaxQuadTree(hkFinishLoadedObjectFlag flag) : m_coarseTreeData(flag) {}
    hknpMinMaxQuadTree();
    void init(int, int, const hkSimdFloat32 &, const hkSimdFloat32 &);
    void setMinMax(int x, int z, const hkSimdFloat32 &min, const hkSimdFloat32 &max);
    void getMinMax(int level, int x, int z, hkVector4f *minOut, hkVector4f *maxOut) const;
    void updateRegion(int, int, int, int, float *, float *);
    void buildTree(float *newMinOut, float *newMaxOut);
    static const hkInternalClassMember Members[];
    hkArray<MinMaxLevel, hkContainerHeapAllocator> m_coarseTreeData;
    hkVector4f m_offset;
    float m_multiplier;
    float m_invMultiplier;
};
