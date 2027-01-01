#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleDriverInputAnalogStatus;
class hknpVehicleDriverInputStatus;
class hknpVehicleInstance;
struct hkInternalClassMember;

class hknpVehicleDriverInputAnalogStatus : public hknpVehicleDriverInputStatus {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpVehicleDriverInputAnalogStatus(hkFinishLoadedObjectFlag);
    hknpVehicleDriverInputAnalogStatus();
    virtual ~hknpVehicleDriverInputAnalogStatus();
    virtual hknpVehicleDriverInputStatus * clone() const;
    static const hkInternalClassMember Members[0];
    float m_positionX;  // 0x10
    float m_positionY;  // 0x14
    hkBool m_handbrakeButtonPressed;  // 0x18
    hkBool m_reverseButtonPressed;  // 0x19
};

class hknpVehicleDefaultAnalogDriverInput : public hknpVehicleDriverInput {
public:
    virtual float calcAcceleratorInput(const float, const hknpVehicleInstance *, const hknpVehicleDriverInputAnalogStatus *, hknpVehicleDriverInput::FilteredDriverInputOutput &) const;
    virtual float calcBrakeInput(const float, const hknpVehicleInstance *, const hknpVehicleDriverInputAnalogStatus *, hknpVehicleDriverInput::FilteredDriverInputOutput &) const;
    virtual hkBool calcTryingToReverse(const float, const hknpVehicleInstance *, const hknpVehicleDriverInputAnalogStatus *, hknpVehicleDriverInput::FilteredDriverInputOutput &);
    virtual float calcSteeringInput(const float, const hknpVehicleInstance *, const hknpVehicleDriverInputAnalogStatus *, hknpVehicleDriverInput::FilteredDriverInputOutput &) const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpVehicleDefaultAnalogDriverInput(hkFinishLoadedObjectFlag);
    hknpVehicleDefaultAnalogDriverInput();
    virtual void calcDriverInput(const float, const hknpVehicleInstance *, const hknpVehicleDriverInputStatus *, hknpVehicleDriverInput::FilteredDriverInputOutput &);
    static const hkInternalClassMember Members[0];
    float m_slopeChangePointX;  // 0x10
    float m_initialSlope;  // 0x14
    float m_deadZone;  // 0x18
    hkBool m_autoReverse;  // 0x1c
};
