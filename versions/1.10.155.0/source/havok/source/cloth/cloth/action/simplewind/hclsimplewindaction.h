#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/havokenums.h"
#include "havok/source/cloth/cloth/action/hclaction.h"

class hclSimClothInstance;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hclSimpleWindAction : public hclAction {
public:
    virtual void step(float);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclSimpleWindAction(hkFinishLoadedObjectFlag &);
    hclSimpleWindAction(const hkVector4f &);
    const hkVector4f & getCurrentAirVelocity();
    virtual void apply(hclSimClothInstance *, float, hkVector4f *) const;
    virtual hclActionSpuDispatchId getSpuDispatchId() const;
protected:
    void _updateAirVelocity();
public:
    static const hkInternalClassMember Members[0];
    hkVector4f m_windDirection;  // 0x10
    float m_windMinSpeed;  // 0x20
    float m_windMaxSpeed;  // 0x24
    float m_windFrequency;  // 0x28
    float m_maximumDrag;  // 0x2c
protected:
    hkVector4f m_airVelocity;  // 0x30
    float m_currentTime;  // 0x40
};
