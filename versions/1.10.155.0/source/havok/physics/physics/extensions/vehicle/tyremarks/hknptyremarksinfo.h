#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
class hknpTyremarksWheel;
class hknpVehicleData;
class hknpVehicleInstance;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hknpTyremarkPoint;

struct hknpTyremarkPoint {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpTyremarkPoint);
    hknpTyremarkPoint(hkFinishLoadedObjectFlag) {}
    hknpTyremarkPoint();
    float getTyremarkStrength() const;
    static const hkInternalClassMember Members[];
    hkVector4f m_pointLeft;
    hkVector4f m_pointRight;
};

class hknpTyremarksWheel : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpTyremarksWheel);
    static const hkClass &staticClass();
    hknpTyremarksWheel(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_tyremarkPoints(flag) {}
    hknpTyremarksWheel();
    virtual ~hknpTyremarksWheel() {}
    void setNumPoints(int);
    void addTyremarkPoint(hknpTyremarkPoint &);
    const hknpTyremarkPoint &getTyremarkPoint(int) const;
    static const hkInternalClassMember Members[];
    int m_currentPosition;
    int m_numPoints;
    hkArray<hknpTyremarkPoint, hkContainerHeapAllocator> m_tyremarkPoints;
};

class hknpTyremarksInfo : public hkReferencedObject {
public:
    virtual void updateTyremarksInfo(float, const hknpVehicleInstance *);
    virtual void getWheelTyremarksStrips(const hknpVehicleInstance *, int, hkVector4f *) const;
    HK_DECLARE_CLASS_ALLOCATOR(hknpTyremarksInfo);
    static const hkClass &staticClass();
    hknpTyremarksInfo(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_tyremarksWheel(flag) {}
    hknpTyremarksInfo(const hknpVehicleData &, int);
    virtual ~hknpTyremarksInfo();
    static const hkInternalClassMember Members[];
    float m_minTyremarkEnergy;
    float m_maxTyremarkEnergy;
    hkArray<hknpTyremarksWheel *, hkContainerHeapAllocator> m_tyremarksWheel;
};
