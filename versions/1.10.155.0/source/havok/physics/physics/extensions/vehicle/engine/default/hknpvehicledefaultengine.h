#pragma once
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"
#include "havok/physics/physics/extensions/vehicle/engine/hknpvehicleengine.h"
#include "havok/physics/physics/extensions/vehicle/transmission/hknpvehicletransmission.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpVehicleInstance;
struct hkInternalClassMember;

class hknpVehicleDefaultEngine : public hknpVehicleEngine {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpVehicleDefaultEngine(hkFinishLoadedObjectFlag);
    hknpVehicleDefaultEngine();
    virtual void calcEngineInfo(const float, const hknpVehicleInstance *, const hknpVehicleDriverInput::FilteredDriverInputOutput &, const hknpVehicleTransmission::TransmissionOutput &, hknpVehicleEngine::EngineOutput &);
    static const hkInternalClassMember Members[0];
    float m_minRPM;  // 0x10
    float m_optRPM;  // 0x14
    float m_maxRPM;  // 0x18
    float m_maxTorque;  // 0x1c
    float m_torqueFactorAtMinRPM;  // 0x20
    float m_torqueFactorAtMaxRPM;  // 0x24
    float m_resistanceFactorAtMinRPM;  // 0x28
    float m_resistanceFactorAtOptRPM;  // 0x2c
    float m_resistanceFactorAtMaxRPM;  // 0x30
    float m_clutchSlipRPM;  // 0x34
};
