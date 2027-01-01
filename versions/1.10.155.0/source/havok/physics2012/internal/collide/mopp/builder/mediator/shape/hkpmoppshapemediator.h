#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/internal/collide/mopp/builder/mediator/hkpmoppmediator.h"

class hkVector4f;
class hkpShapeContainer;
struct hkpMoppCompilerPrimitive;
struct hkpMoppSplittingPlaneDirection;

class hkpMoppShapeMediator : public hkpMoppMediator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpMoppShapeMediator);
    hkpMoppShapeMediator(const hkpShapeContainer *);
    virtual ~hkpMoppShapeMediator();
    virtual void setSplittingPlaneDirections(const hkpMoppSplittingPlaneDirection *, int);
    virtual int getNumPrimitives();
    virtual void splitPrimitive(const hkpMoppCompilerPrimitive &, const hkVector4f &, float, int, hkpMoppCompilerPrimitive *);
    virtual void getPrimitives(hkpMoppCompilerPrimitive *);
    virtual void projectPrimitives(const hkVector4f &, int, hkpMoppCompilerPrimitive *, int, float *, float *);
    virtual void findExtents(const hkVector4f &, int, const hkpMoppCompilerPrimitive *, int, float *, float *);
    virtual int getPrimitiveProperties(const hkpMoppCompilerPrimitive &, unsigned int *);
private:
    void projectPrimitive(const hkpMoppCompilerPrimitive &, const hkVector4f &, int, float *, float *);
protected:
    const hkpShapeContainer *m_shape;
    int m_numChildShapes;
};
