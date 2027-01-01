#pragma once
#include "havok/cloth/cloth/operator/meshmeshdeform/hclmeshmeshdeformoperator.h"

class hkMatrix4f;
class hkVector4f;

struct hclMeshMeshDeformBlendParameters {
    const hkMatrix4f * m_triangleTransforms;  // 0x0
    const hclMeshMeshDeformOperator::TriangleVertexPair * m_influences;  // 0x8
    unsigned int m_numInfluences;  // 0x10
};

struct hclMeshMeshDeformParameters {
    const hkMatrix4f * m_triangleTransforms;  // 0x0
    const hclMeshMeshDeformOperator::TriangleVertexPair * m_influences;  // 0x8
    const unsigned short * m_influenceStartPerVertex;  // 0x10
};

class BaseMeshMeshDeformOutput {
public:
    static void prefetchNext(const hkVector4f *);
    static void prefetchNext(const void *, unsigned int);
    static void initBlend(hkVector4f &);
    static void transformPosition(const hkVector4f &, const hkMatrix4f &, hkVector4f &);
    static void transformDirection(const hkVector4f &, const hkMatrix4f &, hkVector4f &);
    static void blendTransformed(hkVector4f &, const hkVector4f &, const hkVector4f &);
    static void fastNormalize3(hkVector4f &);
    static void next(void *&, unsigned int);
};

class SimdMeshMeshDeformOutput : public BaseMeshMeshDeformOutput {
public:
    static void storeBlend(void *, const hkVector4f &);
};

class FloatMeshMeshDeformOutput : public BaseMeshMeshDeformOutput {
public:
    static void storeBlend(void *, const hkVector4f &);
};

class EmptyMeshMeshDeformOutput {
public:
    static void prefetchNext(const void *, unsigned int);
    static void initBlend(hkVector4f &) {}
    static void transformPosition(const hkVector4f &, const hkMatrix4f &, hkVector4f &);
    static void transformDirection(const hkVector4f &, const hkMatrix4f &, hkVector4f &) {}
    static void blendTransformed(hkVector4f &, const hkVector4f &, const hkVector4f &) {}
    static void storeBlend(void *, const hkVector4f &);
    static void fastNormalize3(hkVector4f &) {}
    static void next(void *&, unsigned int);
};
