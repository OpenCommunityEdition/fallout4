#include "f4_common.h"
#include <stddef.h>
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "NiRefObject.h"
#include "MemoryManager.h"

// @f4 0x141c6cd00
// NiPSysBoxEmitter::NiPSysBoxEmitter   nipsysboxemitter.cpp:34
namespace f4m_141c6cd10 {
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
    virtual void Anchor();
    unsigned __int64 m_uiUnknown08;
    unsigned __int64 m_uiUnknown10;
    unsigned __int64 m_uiUnknown18;
    unsigned __int64 m_uiUnknown20;
    unsigned __int64 m_uiUnknown28;
    unsigned __int64 m_uiUnknown30;
    unsigned __int64 m_uiUnknown38;
    unsigned __int64 m_uiUnknown40;
    unsigned __int64 m_uiUnknown48;
    unsigned __int64 m_uiUnknown50;
    unsigned __int64 m_uiUnknown58;
    unsigned __int64 m_uiUnknown60;
    unsigned __int64 m_uiUnknown68;
    unsigned __int64 m_uiUnknown70;
protected:
    NiPSysVolumeEmitter(char const* pcName, NiAVObject* pkEmitterObj,
        float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar,
        float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor,
        float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);
};

class NiPSysBoxEmitter : public NiPSysVolumeEmitter
{
public:
    NiPSysBoxEmitter(char const* pcName, NiAVObject* pkEmitterObj,
        float fEmitterWidth, float fEmitterHeight, float fEmitterDepth,
        float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar,
        float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor,
        float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);
    virtual void Anchor();
private:
    float m_fEmitterWidth;
    float m_fEmitterHeight;
    float m_fEmitterDepth;
};

// src: PC_PDB_2019 0x141c6cd10
NiPSysBoxEmitter::NiPSysBoxEmitter(char const* pcName, NiAVObject* pkEmitterObj,
    float fEmitterWidth, float fEmitterHeight, float fEmitterDepth,
    float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar,
    float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor,
    float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar)
    : NiPSysVolumeEmitter(pcName, pkEmitterObj, fSpeed, fSpeedVar, fDeclination,
        fDeclinationVar, fPlanarAngle, fPlanarAngleVar, kInitialColor,
        fInitialRadius, fLifeSpan, fLifeSpanVar, fRadiusVar),
      m_fEmitterWidth(fEmitterWidth), m_fEmitterHeight(fEmitterHeight),
      m_fEmitterDepth(fEmitterDepth)
{
}
}   // namespace f4m_141c6cd10

// @f4 0x142af3050
// `dynamic initializer for 'NiPSysBoxEmitter::ms_RTTI''   nipsysboxemitter.cpp:21
namespace f4m_142af3060 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysBoxEmitter_ms_RTTI;
extern TypeInfo NiPSysVolumeEmitter_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysBoxEmitter type by name.  src: STRING "NiPSysBoxEmitter"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysBoxEmitter_ms_RTTI, "NiPSysBoxEmitter", &NiPSysVolumeEmitter_ms_RTTI);
}
}   // namespace f4m_142af3060
