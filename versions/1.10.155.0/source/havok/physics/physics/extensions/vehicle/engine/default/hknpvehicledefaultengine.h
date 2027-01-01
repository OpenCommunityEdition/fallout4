#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"
#include "havok/physics/physics/extensions/vehicle/engine/hknpvehicleengine.h"
#include "havok/physics/physics/extensions/vehicle/transmission/hknpvehicletransmission.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkInternalClassMember;

class hknpVehicleDefaultEngine : public hknpVehicleEngine {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpVehicleDefaultEngine);
    static const hkClass &staticClass();
    hknpVehicleDefaultEngine(hkFinishLoadedObjectFlag flag) : hknpVehicleEngine(flag) {}
    hknpVehicleDefaultEngine();
    virtual void calcEngineInfo(const float, const hknpVehicleInstance *, const hknpVehicleDriverInput::FilteredDriverInputOutput &, const hknpVehicleTransmission::TransmissionOutput &, hknpVehicleEngine::EngineOutput &);
    static const hkInternalClassMember Members[];
    float m_minRPM;
    float m_optRPM;
    float m_maxRPM;
    float m_maxTorque;
    float m_torqueFactorAtMinRPM;
    float m_torqueFactorAtMaxRPM;
    float m_resistanceFactorAtMinRPM;
    float m_resistanceFactorAtOptRPM;
    float m_resistanceFactorAtMaxRPM;
    float m_clutchSlipRPM;
};
