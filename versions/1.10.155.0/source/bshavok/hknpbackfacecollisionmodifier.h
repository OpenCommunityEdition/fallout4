#pragma once
#include "bscore/bstsingleton.h"
#include "havok/source/physics/physics/dynamics/modifier/hknpmodifier.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 p);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static hkSimdFloat32 GetDotProductAgainstShape(const hknpTriangleShape & arTri, const hkRotationf & arTriRot, const hkVector4f & arContactNormWS);
    static unsigned int CheckBackface(const hknpCdBody * apCdBody, const hkVector4f & arContactNorm, bool abFlip);
    virtual int getEnabledFunctions();
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpManifold *);
};
