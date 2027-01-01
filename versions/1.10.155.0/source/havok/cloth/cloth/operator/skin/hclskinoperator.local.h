#pragma once
#include "havok/cloth/cloth/operator/skin/hclskinoperator.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"

class hkMatrix4f;
class hkQuaternionf;
class hkVector4f;
struct hclDualQuaternion;
struct hclSkinningParameters;

struct hclDualQuaternion {
    hkQuaternionf m_nondualQuaternion;  // 0x0
    hkQuaternionf m_dualQuaternion;  // 0x10
};

struct hclSkinningParameters {
    const hkMatrix4f * m_compositeMatrices;  // 0x0
    const hclDualQuaternion * m_dualQuaternions;  // 0x8
    const hclSkinOperator::BoneInfluence * m_boneInfluences;  // 0x10
    const unsigned short * m_startInfluencePerVertex;  // 0x18
    hclBuffer m_bufferIn;  // 0x20
    hclBuffer m_bufferOut;  // 0x130
    int m_numBones;  // 0x240
};

class LinearBlendSkinning {
public:
    static void prefetchBones(const hclSkinningParameters &);
    static const void * getBones(const hclSkinningParameters &);
};

class DualQuaternionSkinning {
public:
    static void prefetchBones(const hclSkinningParameters &);
    static const void * getBones(const hclSkinningParameters &);
};

class SimdSkinInput {
public:
    static void prefetchNext(const void * __restrict, unsigned int);
    static void getCurrentVector(const void * __restrict, hkVector4f &);
    static void next(const void * __restrict &, unsigned int);
    static void nextPtr(hkVector4f *&);
};

class SimdSkinOutput {
public:
    static void prefetchNext(const void * __restrict, unsigned int);
    static void initBlend(hkVector4f &);
    static void transformPosition(const hkVector4f &, const hkMatrix4f &, hkVector4f &);
    static void transformDirection(const hkVector4f &, const hkQuaternionf &, hkVector4f &);
    static void transformDirection(const hkVector4f &, const hkQuaternionf &, const hkQuaternionf &, const hkVector4f &, hkQuaternionf &);
    static void transformDirection(const hkVector4f &, const hkMatrix4f &, hkVector4f &);
    static void blendTransformed(hkVector4f &, const hkVector4f &, const hkVector4f &);
    static void storeBlend(void * __restrict, const hkVector4f &);
    static void next(void * __restrict &, unsigned int);
    static void nextPtr(int *&);
};

class EmptySkinInputOutput {
public:
    static void prefetchNext(const void * __restrict, unsigned int);
    static void getCurrentVector(const void * __restrict, hkVector4f &);
    static void next(void * __restrict &, unsigned int);
    static void next(const void * __restrict &, unsigned int);
    static void initBlend(hkVector4f &);
    static void transformPosition(const hkVector4f &, const hkMatrix4f &, hkVector4f &);
    static void transformDirection(const hkVector4f &, const hkQuaternionf &, hkVector4f &);
    static void transformDirection(const hkVector4f &, const hkQuaternionf &, const hkQuaternionf &, const hkVector4f &, hkQuaternionf &);
    static void transformDirection(const hkVector4f &, const hkMatrix4f &, hkVector4f &);
    static void blendTransformed(hkVector4f &, const hkVector4f &, const hkVector4f &);
    static void storeBlend(void * __restrict, const hkVector4f &);
    static void nextPtr(hkVector4f *&);
    static void nextPtr(int *&);
};

class FloatSkinInput {
public:
    static void prefetchNext(const void * __restrict, unsigned int);
    static void getCurrentVector(const void * __restrict, hkVector4f &);
    static void next(const void * __restrict &, unsigned int);
};

class FloatSkinOutput {
public:
    static void prefetchNext(const void * __restrict, unsigned int);
    static void initBlend(hkVector4f &);
    static void transformPosition(const hkVector4f &, const hkMatrix4f &, hkVector4f &);
    static void transformDirection(const hkVector4f &, const hkQuaternionf &, hkVector4f &);
    static void transformDirection(const hkVector4f &, const hkQuaternionf &, const hkQuaternionf &, const hkVector4f &, hkQuaternionf &);
    static void transformDirection(const hkVector4f &, const hkMatrix4f &, hkVector4f &);
    static void blendTransformed(hkVector4f &, const hkVector4f &, const hkVector4f &);
    static void storeBlend(void * __restrict, const hkVector4f &);
    static void next(void * __restrict &, unsigned int);
};
