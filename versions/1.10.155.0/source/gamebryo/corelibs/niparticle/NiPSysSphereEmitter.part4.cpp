#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141c796d0
// NiPSysSphereEmitter::NiPSysSphereEmitter   nipsyssphereemitter.cpp:33
namespace f4m_141c796e0 {
class NiAVObject;

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class NiPSysVolumeEmitter
{
public:
    virtual ~NiPSysVolumeEmitter();

protected:
    NiPSysVolumeEmitter(const char* pcName, NiAVObject* pkEmitterObj, float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);

    uint8_t data[0x70];
};

class NiPSysSphereEmitter : public NiPSysVolumeEmitter
{
public:
    NiPSysSphereEmitter(const char* pcName, NiAVObject* pkEmitterObj, float fEmitterRadius, float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);
    virtual ~NiPSysSphereEmitter();

    float m_fEmitterRadius;
};

// src: PC_PDB_2019 0x141c796e0
NiPSysSphereEmitter::NiPSysSphereEmitter(const char* pcName, NiAVObject* pkEmitterObj, float fEmitterRadius, float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar)
    : NiPSysVolumeEmitter(pcName, pkEmitterObj, fSpeed, fSpeedVar, fDeclination, fDeclinationVar, fPlanarAngle, fPlanarAngleVar, kInitialColor, fInitialRadius, fLifeSpan, fLifeSpanVar, fRadiusVar)
    , m_fEmitterRadius(fEmitterRadius)
{
}
}   // namespace f4m_141c796e0

// @f4 0x142af3d20
// `dynamic initializer for 'NiPSysSphereEmitter::ms_RTTI''   nipsyssphereemitter.cpp:21
namespace f4m_142af3d30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysSphereEmitter_ms_RTTI;
extern TypeInfo NiPSysVolumeEmitter_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysSphereEmitter type by name.  src: STRING "NiPSysSphereEmitter"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysSphereEmitter_ms_RTTI, "NiPSysSphereEmitter", &NiPSysVolumeEmitter_ms_RTTI);
}
}   // namespace f4m_142af3d30
