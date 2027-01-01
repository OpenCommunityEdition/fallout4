#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleDriverInputStatus;
class hknpVehicleInstance;
struct hkInternalClassMember;

class hknpVehicleDriverInputStatus : public hkReferencedObject {
public:
    virtual hknpVehicleDriverInputStatus *clone() const = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleDriverInputStatus);
    static const hkClass &staticClass();
    hknpVehicleDriverInputStatus(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hknpVehicleDriverInputStatus() {}
    virtual ~hknpVehicleDriverInputStatus() {}
    static const hkInternalClassMember Members[];
};

class hknpVehicleDriverInput : public hkReferencedObject {
public:
    struct FilteredDriverInputOutput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(FilteredDriverInputOutput);
        float m_acceleratorPedalInput;
        float m_brakePedalInput;
        float m_steeringWheelInput;
        hkBool m_handbrakeOn;
        hkBool m_tryingToReverse;
    };
    virtual void calcDriverInput(const float, const hknpVehicleInstance *, const hknpVehicleDriverInputStatus *, FilteredDriverInputOutput &) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleDriverInput);
    static const hkClass &staticClass();
    hknpVehicleDriverInput(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hknpVehicleDriverInput() {}
    static const hkInternalClassMember Members[];
};
