#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclBuffer;
class hclBufferUsageTracker;
class hclClothInstance;
class hclTransformSetUsageTracker;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclUpdateAllVertexFramesOperator : public hclOperator {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclUpdateAllVertexFramesOperator(hkFinishLoadedObjectFlag);
    hclUpdateAllVertexFramesOperator();
    virtual ~hclUpdateAllVertexFramesOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const;
    void executeCpu(hclBuffer &) const;
    static const hkInternalClassMember Members[0];
    hkArray<unsigned short, hkContainerHeapAllocator> m_vertToNormalID;  // 0x20
    hkArray<unsigned char, hkContainerHeapAllocator> m_triangleFlips;  // 0x30
    hkArray<unsigned short, hkContainerHeapAllocator> m_referenceVertices;  // 0x40
    hkArray<float, hkContainerHeapAllocator> m_tangentEdgeCosAngle;  // 0x50
    hkArray<float, hkContainerHeapAllocator> m_tangentEdgeSinAngle;  // 0x60
    hkArray<float, hkContainerHeapAllocator> m_biTangentFlip;  // 0x70
    unsigned int m_bufferIdx;  // 0x80
    unsigned int m_numUniqueNormalIDs;  // 0x84
    hkBool m_updateNormals;  // 0x88
    hkBool m_updateTangents;  // 0x89
    hkBool m_updateBiTangents;  // 0x8a
};
