#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkVector4f;
struct hkpMoppCompilerPrimitive;
struct hkpMoppSplittingPlaneDirection;

class hkpMoppMediator : public hkReferencedObject {
public:
    virtual void setSplittingPlaneDirections(const hkpMoppSplittingPlaneDirection *, int) = 0;
    virtual int getNumPrimitives() = 0;
    virtual void getPrimitives(hkpMoppCompilerPrimitive *) = 0;
    virtual void projectPrimitives(const hkVector4f &, int, hkpMoppCompilerPrimitive *, int, float *, float *) = 0;
    virtual void findExtents(const hkVector4f &, int, const hkpMoppCompilerPrimitive *, int, float *, float *) = 0;
    virtual void splitPrimitive(const hkpMoppCompilerPrimitive &, const hkVector4f &, float, int, hkpMoppCompilerPrimitive *) = 0;
    virtual int getPrimitiveProperties(const hkpMoppCompilerPrimitive &, unsigned int *) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkpMoppMediator);
    virtual ~hkpMoppMediator() {}
};
