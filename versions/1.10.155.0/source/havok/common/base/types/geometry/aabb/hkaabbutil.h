#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkMotionState;
class hkQsTransformf;

namespace hkAabbUtil {

struct OffsetAabbInput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(OffsetAabbInput);
    hkPadSpu<const hkMotionState *> m_motionState;
    hkTransformf m_transforms[4];
    hkPadSpu<int> m_numTransforms;
    hkTransformf m_startTransform;
    hkTransformf m_endTransformInv;
};

// Boxes around what is given by half extents, which a radius makes larger.
void calcAabb(const hkTransformf &localToWorld, const hkVector4f &halfExtents, const hkSimdFloat32 &extraRadius, hkAabb &aabbOut);
void calcAabb(const hkTransformf &localToWorld, const hkVector4f &halfExtents, const hkVector4f &center, const hkSimdFloat32 &extraRadius, hkAabb &aabbOut);
void calcAabb(const hkTransformf &localToWorld, const hkVector4f &halfExtents, const hkVector4f &center, hkAabb &aabbOut);
void calcAabb(const hkTransformf &localToWorld, const hkAabb &aabbLocal, const hkSimdFloat32 &extraRadius, hkAabb &aabbOut);
void calcAabb(const hkTransformf &localToWorld, const hkAabb &aabbLocal, hkAabb &aabbOut);
void calcAabb(const hkQsTransformf &localToWorld, const hkAabb &aabbLocal, hkAabb &aabbOut);
void calcAabb(const hkVector4f &center, const hkSimdFloat32 &radius, hkAabb &aabbOut);
void calcAabb(const float *vertexIn, int numVertices, int striding, hkAabb &aabbOut);
void calcAabb(const hkVector4f *vertexIn, int numVertices, hkAabb &aabbOut);
void calcAabb(const hkVector4f *const *vertexIn, int numVertices, hkAabb &aabbOut);
void transformAabbIntoLocalSpace(const hkTransformf &localToWorld, const hkAabb &aabbIn, hkAabb &aabbOut);
hkSimdFloat32 getOuterRadius(const hkAabb &aabb);
hkSimdFloat32 distanceSquared(const hkAabb &aabb, const hkVector4f &position);
hkSimdFloat32 calcMinGap(const hkAabb &inner, const hkAabb &outer);
void initOffsetAabbInput(const hkMotionState *motionState, OffsetAabbInput &input);

// Bit i of the index is set where component i is that of the minimum.
void getVertex(const hkAabb &aabb, int index, hkVector4f &vertex);
template <int INDEX> void getVertex(const hkAabb &aabb, hkVector4f &vertex);
void get8Vertices(const hkAabb &aabb, hkVector4f *vertices);

void expandAabbByMotion(const hkAabb &aabbIn, const hkVector4f &motion, hkAabb &aabbOut);
void expandAabbByMotion(const hkAabb &aabbIn, const hkVector4f &motionA, const hkVector4f &motionB, const hkSimdFloat32 &radius, hkAabb &aabbOut);
void expandAabbByMotionCircle(const hkAabb &aabbIn, const hkVector4f &motionA, const hkVector4f &motionB, const hkSimdFloat32 &radius, hkAabb &aabbOut);

}  // namespace hkAabbUtil

#include "havok/common/base/types/geometry/aabb/hkaabbutil.inl"
