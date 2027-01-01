#pragma once
#include "bscore/bstsingleton.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/dynamics/modifier/hknpmodifier.h"

class hkRotationf;
class hkSimdFloat32;
class hkVector4f;
class hknpBackfaceCollisionModifier;
class hknpModifierSharedData;
class hknpSimulationThreadContext;
class hknpTriangleShape;
struct hknpCdBody;
struct hknpManifold;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class hknpBackfaceCollisionModifier : public hknpModifier, public BSTSingletonSDM<hknpBackfaceCollisionModifier, BSTSingletonSDMOpStaticBuffer> {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpBackfaceCollisionModifier);
    static hkSimdFloat32 GetDotProductAgainstShape(const hknpTriangleShape &arTri, const hkRotationf &arTriRot, const hkVector4f &arContactNormWS);
    static unsigned int CheckBackface(const hknpCdBody *apCdBody, const hkVector4f &arContactNorm, bool abFlip);
    virtual int getEnabledFunctions();
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpManifold *);
};
