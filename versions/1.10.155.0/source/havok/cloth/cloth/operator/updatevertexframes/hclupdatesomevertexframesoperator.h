#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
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

class hclUpdateSomeVertexFramesOperator : public hclOperator {
public:
    struct Triangle {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Triangle);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned short m_indices[3];  // 0x0
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclUpdateSomeVertexFramesOperator);
    static const hkClass & staticClass();

    hclUpdateSomeVertexFramesOperator(hkFinishLoadedObjectFlag flag)
        : hclOperator(flag), m_involvedTriangles(flag), m_involvedVertices(flag), m_selectionVertexToInvolvedVertex(flag),
          m_involvedVertexToNormalID(flag), m_triangleFlips(flag), m_referenceVertices(flag), m_tangentEdgeCosAngle(flag),
          m_tangentEdgeSinAngle(flag), m_biTangentFlip(flag) {}

    hclUpdateSomeVertexFramesOperator()
        : hclOperator(HCL_OPERATOR_UPDATE_SOME_VERTEX_FRAMES), m_bufferIdx(0), m_updateNormals(true), m_updateTangents(true),
          m_updateBiTangents(true) {}

    virtual ~hclUpdateSomeVertexFramesOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const;
    void executeCpu(hclBuffer &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclUpdateSomeVertexFramesOperator::Triangle, hkContainerHeapAllocator> m_involvedTriangles;  // 0x20
    hkArray<unsigned short, hkContainerHeapAllocator> m_involvedVertices;  // 0x30
    hkArray<unsigned short, hkContainerHeapAllocator> m_selectionVertexToInvolvedVertex;  // 0x40
    hkArray<unsigned short, hkContainerHeapAllocator> m_involvedVertexToNormalID;  // 0x50
    hkArray<unsigned char, hkContainerHeapAllocator> m_triangleFlips;  // 0x60
    hkArray<unsigned short, hkContainerHeapAllocator> m_referenceVertices;  // 0x70
    hkArray<float, hkContainerHeapAllocator> m_tangentEdgeCosAngle;  // 0x80
    hkArray<float, hkContainerHeapAllocator> m_tangentEdgeSinAngle;  // 0x90
    hkArray<float, hkContainerHeapAllocator> m_biTangentFlip;  // 0xa0
    unsigned int m_bufferIdx;  // 0xb0
    unsigned int m_numUniqueNormalIDs;  // 0xb4
    hkBool m_updateNormals;  // 0xb8
    hkBool m_updateTangents;  // 0xb9
    hkBool m_updateBiTangents;  // 0xba
};
