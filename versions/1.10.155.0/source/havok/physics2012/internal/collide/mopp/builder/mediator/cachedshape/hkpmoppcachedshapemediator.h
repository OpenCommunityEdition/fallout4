#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/internal/collide/mopp/builder/mediator/hkpmoppmediator.h"
#include "havok/physics2012/internal/collide/mopp/builder/splitter/hkpmoppsplittypes.h"

class hkVector4f;
class hkpConvexShape;
class hkpShapeContainer;
struct hkContainerHeapAllocator;
struct hkpMoppCompilerPrimitive;
struct hkpMoppSplittingPlaneDirection;

class hkpMoppCachedShapeMediator : public hkpMoppMediator {
public:
    struct hkpConvexShapeData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConvexShapeData);
        unsigned int m_key;
        hkpMoppExtent m_extents[13];
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpMoppCachedShapeMediator);
    hkpMoppCachedShapeMediator(const hkpShapeContainer *);
    virtual ~hkpMoppCachedShapeMediator();
    virtual void setSplittingPlaneDirections(const hkpMoppSplittingPlaneDirection *, int);
    virtual int getNumPrimitives();
    virtual void splitPrimitive(const hkpMoppCompilerPrimitive &, const hkVector4f &, float, int, hkpMoppCompilerPrimitive *);
    virtual void getPrimitives(hkpMoppCompilerPrimitive *);
    virtual void projectPrimitives(const hkVector4f &, int, hkpMoppCompilerPrimitive *, int, float *, float *);
    virtual void findExtents(const hkVector4f &, int, const hkpMoppCompilerPrimitive *, int, float *, float *);
    virtual int getPrimitiveProperties(const hkpMoppCompilerPrimitive &, unsigned int *);
private:
    void addConvexShape(const hkpConvexShape *, unsigned int, const hkpMoppSplittingPlaneDirection *, int);
    void projectPrimitive(const hkpMoppCompilerPrimitive &, int, float *, float *);
protected:
    hkArray<hkpConvexShapeData, hkContainerHeapAllocator> m_arrayConvexShapeData;
    const hkpShapeContainer *m_shapeCollection;
    int m_numChildShapes;
};
