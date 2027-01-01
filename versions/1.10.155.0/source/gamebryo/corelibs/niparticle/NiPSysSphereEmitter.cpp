#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsyssphereemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysvolumeemitter.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiPSysSphereEmitter.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysSphereEmitter::NiPSysSphereEmitter(const char *pcName, NiAVObject *pkEmitterObj, float fEmitterRadius, float fSpeed,
    float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor,
    float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar) : NiPSysVolumeEmitter(pcName, pkEmitterObj, fSpeed,
    fSpeedVar, fDeclination, fDeclinationVar, fPlanarAngle, fPlanarAngleVar, kInitialColor, fInitialRadius, fLifeSpan, fLifeSpanVar,
    fRadiusVar), m_fEmitterRadius(fEmitterRadius) {
}

NiPSysSphereEmitter::NiPSysSphereEmitter() : m_fEmitterRadius(0.0f) {}

NiObject *NiPSysSphereEmitter::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_PARTICLES, true, BS_FILE, 71);
    NiPSysSphereEmitter *pkObject = new NiPSysSphereEmitter;
    NiPSysVolumeEmitter::CopyMembers(pkObject, kCloning);
    pkObject->m_fEmitterRadius = m_fEmitterRadius;
    return pkObject;
}

void NiPSysSphereEmitter::CopyMembers(NiPSysSphereEmitter *pkDest, NiCloningProcess &kCloning) {
    NiPSysVolumeEmitter::CopyMembers(pkDest, kCloning);
    pkDest->m_fEmitterRadius = m_fEmitterRadius;
}

void NiPSysSphereEmitter::ProcessClone(NiCloningProcess &kCloning) {
    NiPSysVolumeEmitter::ProcessClone(kCloning);
}

namespace CreateNS_NiPSysSphereEmitter {

NiObject *Create() {
    return NiPSysSphereEmitter::CreateObject();
}

}  // namespace CreateNS_NiPSysSphereEmitter

NiObject *NiPSysSphereEmitter::CreateObject() {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    return new NiPSysSphereEmitter;
}

void NiPSysSphereEmitter::LoadBinary(NiStream &kStream) {
    NiPSysVolumeEmitter::LoadBinary(kStream);
    NiBinaryStream *s = &kStream.Istr();
    s->Read(&m_fEmitterRadius, 4);
}

void NiPSysSphereEmitter::LinkObject(NiStream &kStream) {
    NiPSysVolumeEmitter::LinkObject(kStream);
}

bool NiPSysSphereEmitter::RegisterStreamables(NiStream &kStream) {
    return NiPSysVolumeEmitter::RegisterStreamables(kStream);
}

void NiPSysSphereEmitter::SaveBinary(NiStream &kStream) {
    NiPSysVolumeEmitter::SaveBinary(kStream);
    NiBinaryStream *s = &kStream.Ostr();
    s->Write(&m_fEmitterRadius, 4);
}

bool NiPSysSphereEmitter::IsEqual(NiObject *pkObject) {
    if (!NiPSysVolumeEmitter::IsEqual(pkObject))
        return false;
    if (m_fEmitterRadius != static_cast<NiPSysSphereEmitter *>(pkObject)->m_fEmitterRadius)
        return false;
    return true;
}
