#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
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
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleDriverInputAnalogStatus);
    static const hkClass &staticClass();
    hknpVehicleDriverInputAnalogStatus(hkFinishLoadedObjectFlag flag) : hknpVehicleDriverInputStatus(flag) {}
    hknpVehicleDriverInputAnalogStatus() {}
    virtual ~hknpVehicleDriverInputAnalogStatus() {}
    virtual hknpVehicleDriverInputStatus *clone() const;
    static const hkInternalClassMember Members[];
    float m_positionX;
    float m_positionY;
    hkBool m_handbrakeButtonPressed;
    hkBool m_reverseButtonPressed;
};

class hknpVehicleDefaultAnalogDriverInput : public hknpVehicleDriverInput {
public:
    virtual float calcAcceleratorInput(const float, const hknpVehicleInstance *, const hknpVehicleDriverInputAnalogStatus *, hknpVehicleDriverInput::FilteredDriverInputOutput &) const;
    virtual float calcBrakeInput(const float, const hknpVehicleInstance *, const hknpVehicleDriverInputAnalogStatus *, hknpVehicleDriverInput::FilteredDriverInputOutput &) const;
    virtual hkBool calcTryingToReverse(const float, const hknpVehicleInstance *, const hknpVehicleDriverInputAnalogStatus *, hknpVehicleDriverInput::FilteredDriverInputOutput &);
    virtual float calcSteeringInput(const float, const hknpVehicleInstance *, const hknpVehicleDriverInputAnalogStatus *, hknpVehicleDriverInput::FilteredDriverInputOutput &) const;
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleDefaultAnalogDriverInput);
    static const hkClass &staticClass();
    hknpVehicleDefaultAnalogDriverInput(hkFinishLoadedObjectFlag flag) : hknpVehicleDriverInput(flag) {}
    hknpVehicleDefaultAnalogDriverInput();
    virtual void calcDriverInput(const float, const hknpVehicleInstance *, const hknpVehicleDriverInputStatus *, hknpVehicleDriverInput::FilteredDriverInputOutput &);
    static const hkInternalClassMember Members[];
    float m_slopeChangePointX;
    float m_initialSlope;
    float m_deadZone;
    hkBool m_autoReverse;
};
