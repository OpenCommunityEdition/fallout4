#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

// @f4 0x141c624a0
// NiPSysCylinderEmitter::NiPSysCylinderEmitter   nipsyscylinderemitter.cpp:34
namespace f4m_141c624b0 {
class NiAVObject;

struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

extern uint8_t DAT_142e26f38[];

void NiPSysVolumeEmitter_ctor(void* object, char const* pcName, NiAVObject* pkEmitterObj,
    float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar,
    float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor,
    float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);

class NiPSysCylinderEmitter
{
public:
    NiPSysCylinderEmitter(char const* pcName, NiAVObject* pkEmitterObj, float fEmitterRadius,
        float fEmitterHeight, float fSpeed, float fSpeedVar, float fDeclination,
        float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar,
        NiColorA kInitialColor, float fInitialRadius, float fLifeSpan,
        float fLifeSpanVar, float fRadiusVar);

    uint8_t base[0x78];
    float m_fEmitterRadius;
    float m_fEmitterHeight;
};

// src: PC_PDB_2019 0x141c624b0
NiPSysCylinderEmitter::NiPSysCylinderEmitter(char const* pcName, NiAVObject* pkEmitterObj,
    float fEmitterRadius, float fEmitterHeight, float fSpeed, float fSpeedVar,
    float fDeclination, float fDeclinationVar, float fPlanarAngle,
    float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius,
    float fLifeSpan, float fLifeSpanVar, float fRadiusVar)
{
    NiPSysVolumeEmitter_ctor(this, pcName, pkEmitterObj, fSpeed, fSpeedVar, fDeclination,
        fDeclinationVar, fPlanarAngle, fPlanarAngleVar, kInitialColor,
        fInitialRadius, fLifeSpan, fLifeSpanVar, fRadiusVar);
    *(void**)this = DAT_142e26f38;
    m_fEmitterRadius = fEmitterRadius;
    m_fEmitterHeight = fEmitterHeight;
}
}   // namespace f4m_141c624b0

// @f4 0x142af2710
// `dynamic initializer for 'NiPSysCylinderEmitter::ms_RTTI''   nipsyscylinderemitter.cpp:21
namespace f4m_142af2720 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysCylinderEmitter_ms_RTTI;
extern TypeInfo NiPSysVolumeEmitter_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysCylinderEmitter type by name.  src: STRING "NiPSysCylinderEmitter"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysCylinderEmitter_ms_RTTI, "NiPSysCylinderEmitter", &NiPSysVolumeEmitter_ms_RTTI);
}
}   // namespace f4m_142af2720
