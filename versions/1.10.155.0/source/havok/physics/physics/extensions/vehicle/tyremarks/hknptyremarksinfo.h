#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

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
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpTyremarkPoint(hkFinishLoadedObjectFlag);
    hknpTyremarkPoint();
    float getTyremarkStrength() const;
    static const hkInternalClassMember Members[0];
    hkVector4f m_pointLeft;  // 0x0
    hkVector4f m_pointRight;  // 0x10
};

class hknpTyremarksWheel : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpTyremarksWheel(hkFinishLoadedObjectFlag);
    hknpTyremarksWheel();
    virtual ~hknpTyremarksWheel();
    void setNumPoints(int);
    void addTyremarkPoint(hknpTyremarkPoint &);
    const hknpTyremarkPoint & getTyremarkPoint(int) const;
    static const hkInternalClassMember Members[0];
    int m_currentPosition;  // 0x10
    int m_numPoints;  // 0x14
    hkArray<hknpTyremarkPoint, hkContainerHeapAllocator> m_tyremarkPoints;  // 0x18
};

class hknpTyremarksInfo : public hkReferencedObject {
public:
    virtual void updateTyremarksInfo(float, const hknpVehicleInstance *);
    virtual void getWheelTyremarksStrips(const hknpVehicleInstance *, int, hkVector4f *) const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpTyremarksInfo(hkFinishLoadedObjectFlag);
    hknpTyremarksInfo(const hknpVehicleData &, int);
    virtual ~hknpTyremarksInfo();
    static const hkInternalClassMember Members[0];
    float m_minTyremarkEnergy;  // 0x10
    float m_maxTyremarkEnergy;  // 0x14
    hkArray<hknpTyremarksWheel *, hkContainerHeapAllocator> m_tyremarksWheel;  // 0x18
};
