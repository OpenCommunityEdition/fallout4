#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/pointtopath/hkpparametriccurve.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkpLinearParametricCurve : public hkpParametricCurve {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpLinearParametricCurve);
    static const hkClass &staticClass();
    hkpLinearParametricCurve(hkFinishLoadedObjectFlag flag) : hkpParametricCurve(flag), m_points(flag), m_distance(flag) {}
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
    virtual hkpParametricCurve *clone();
    static const hkInternalClassMember Members[];
    float m_smoothingFactor;
    hkBool m_closedLoop;
    hkVector4f m_dirNotParallelToTangentAlongWholePath;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_points;
    hkArray<float, hkContainerHeapAllocator> m_distance;
};
