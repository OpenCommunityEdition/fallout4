#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/constraint/data/pointtopath/hkpparametriccurve.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkpLinearParametricCurve : public hkpParametricCurve {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpLinearParametricCurve(hkFinishLoadedObjectFlag);
    hkpLinearParametricCurve();
    virtual void getPoint(float, hkVector4f &) const;
    virtual float getNearestPoint(float, const hkVector4f &, hkVector4f &) const;
    virtual void getTangent(float, hkVector4f &) const;
    virtual float getStart() const;
    virtual float getEnd() const;
    virtual float getLengthFromStart(float) const;
    virtual void getBinormal(float, hkVector4f &) const;
    virtual hkBool isClosedLoop() const;
    void addPoint(const hkVector4f &);
    float getSmoothingFactor() const;
    void setSmoothingFactor(float);
    virtual void getPointsToDraw(hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
    void setClosedLoop(hkBool);
    virtual void transformPoints(const hkTransformf &);
    virtual hkpParametricCurve * clone();
    static const hkInternalClassMember Members[0];
    float m_smoothingFactor;  // 0x10
    hkBool m_closedLoop;  // 0x14
    hkVector4f m_dirNotParallelToTangentAlongWholePath;  // 0x20
    hkArray<hkVector4f, hkContainerHeapAllocator> m_points;  // 0x30
    hkArray<float, hkContainerHeapAllocator> m_distance;  // 0x40
};
