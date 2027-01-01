#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkpMoppCompilerInput {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppCompilerInput);
    hkpMoppCompilerInput();
    void setAbsoluteFitToleranceOfTriangles(float);
    float getAbsoluteFitToleranceOfTriangles() const;
    void setAbsoluteFitToleranceOfAxisAlignedTriangles(const hkVector4f &);
    hkVector4f getAbsoluteFitToleranceOfAxisAlignedTriangles() const;
    void setRelativeFitToleranceOfInternalNodes(float);
    float getRelativeFitToleranceOfInternalNodes() const;
    void setAbsoluteFitToleranceOfInternalNodes(float);
    float getAbsoluteFitToleranceOfInternalNodes() const;
    hkVector4f m_absoluteFitToleranceOfAxisAlignedTriangles;
    float m_relativeFitToleranceOfInternalNodes;
    float m_absoluteFitToleranceOfInternalNodes;
    float m_absoluteFitToleranceOfTriangles;
    hkBool m_useShapeKeys;
    hkBool m_enablePrimitiveSplitting;
    hkBool m_enableChunkSubdivision;
    hkBool m_enableInterleavedBuilding;
    hkBool m_cachePrimitiveExtents;
};
