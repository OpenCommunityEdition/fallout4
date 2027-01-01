#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hclBuffer;
class hclBufferUsageTracker;
class hclClothInstance;
class hclTransformSetUsageTracker;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclMeshMeshDeformOperator : public hclOperator {
public:
    enum ScaleNormalBehaviour {
        SCALE_NORMAL_IGNORE,
        SCALE_NORMAL_APPLY,
        SCALE_NORMAL_INVERT,
    };
    struct TriangleVertexPair {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkVector4f m_localPosition;  // 0x0
        hkVector4f m_localNormal;  // 0x10
        unsigned short m_triangleIndex;  // 0x20
        float m_weight;  // 0x24
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclMeshMeshDeformOperator(hkFinishLoadedObjectFlag);
    hclMeshMeshDeformOperator();
    virtual ~hclMeshMeshDeformOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const;
    void executeCpu(const hclBuffer &, const hclBuffer &) const;
    static void _calculateTriangleTransform(const hkVector4f &, const hkVector4f &, const hkVector4f &, hclMeshMeshDeformOperator::ScaleNormalBehaviour, hkMatrix4f &);
    static const hkInternalClassMember Members[0];
    hkArray<unsigned short, hkContainerHeapAllocator> m_inputTrianglesSubset;  // 0x20
    hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerHeapAllocator> m_triangleVertexPairs;  // 0x30
    hkArray<unsigned short, hkContainerHeapAllocator> m_triangleVertexStartForVertex;  // 0x40
    unsigned int m_inputBufferIdx;  // 0x50
    unsigned int m_outputBufferIdx;  // 0x54
    unsigned short m_startVertex;  // 0x58
    unsigned short m_endVertex;  // 0x5a
    hkEnum<hclMeshMeshDeformOperator::ScaleNormalBehaviour, unsigned int> m_scaleNormalBehaviour;  // 0x5c
    hkBool m_deformNormals;  // 0x60
    hkBool m_partialDeform;  // 0x61
};
