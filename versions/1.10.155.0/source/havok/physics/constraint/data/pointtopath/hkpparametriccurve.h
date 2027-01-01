#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
class hkpParametricCurve;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;

class hkpParametricCurve : public hkReferencedObject {
public:
    virtual void getPoint(float, hkVector4f &) const = 0;
    virtual float getNearestPoint(float, const hkVector4f &, hkVector4f &) const = 0;
    virtual void getTangent(float, hkVector4f &) const = 0;
    virtual float getStart() const = 0;
    virtual float getEnd() const = 0;
    virtual float getLengthFromStart(float) const = 0;
    virtual void getBinormal(float, hkVector4f &) const = 0;
    virtual hkBool isClosedLoop() const = 0;
    virtual void getPointsToDraw(hkArray<hkVector4f, hkContainerHeapAllocator> &) const = 0;
    virtual void transformPoints(const hkTransformf &) = 0;
    virtual hkpParametricCurve *clone() = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkpParametricCurve);
    static const hkClass &staticClass();
protected:
    hkpParametricCurve();
public:
    hkpParametricCurve(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    static const hkInternalClassMember Members[];
};
