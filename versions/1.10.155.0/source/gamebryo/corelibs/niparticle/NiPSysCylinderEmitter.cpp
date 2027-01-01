#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsyscylinderemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysvolumeemitter.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiPSysCylinderEmitter.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysCylinderEmitter::NiPSysCylinderEmitter(const char *pcName, NiAVObject *pkEmitterObj, float fEmitterRadius, float fEmitterHeight,
    float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar,
    NiColorA kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar) : NiPSysVolumeEmitter(pcName,
    pkEmitterObj, fSpeed, fSpeedVar, fDeclination, fDeclinationVar, fPlanarAngle, fPlanarAngleVar, kInitialColor, fInitialRadius,
    fLifeSpan, fLifeSpanVar, fRadiusVar), m_fEmitterRadius(fEmitterRadius), m_fEmitterHeight(fEmitterHeight) {
}

NiPSysCylinderEmitter::NiPSysCylinderEmitter() {
    m_fEmitterRadius = 0.0f;
    m_fEmitterHeight = 0.0f;
}

NiObject *NiPSysCylinderEmitter::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_PARTICLES, true, BS_FILE, 68);
    NiPSysCylinderEmitter *pkObject = new NiPSysCylinderEmitter;
    NiPSysVolumeEmitter::CopyMembers(pkObject, kCloning);
    pkObject->m_fEmitterRadius = m_fEmitterRadius;
    pkObject->m_fEmitterHeight = m_fEmitterHeight;
    return pkObject;
}

void NiPSysCylinderEmitter::CopyMembers(NiPSysCylinderEmitter *pkDest, NiCloningProcess &kCloning) {
    NiPSysVolumeEmitter::CopyMembers(pkDest, kCloning);
    pkDest->m_fEmitterRadius = m_fEmitterRadius;
    pkDest->m_fEmitterHeight = m_fEmitterHeight;
}

void NiPSysCylinderEmitter::ProcessClone(NiCloningProcess &kCloning) {
    NiPSysVolumeEmitter::ProcessClone(kCloning);
}

namespace CreateNS_NiPSysCylinderEmitter {

NiObject *Create() {
    return NiPSysCylinderEmitter::CreateObject();
}

}  // namespace CreateNS_NiPSysCylinderEmitter

NiObject *NiPSysCylinderEmitter::CreateObject() {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    return new NiPSysCylinderEmitter;
}

void NiPSysCylinderEmitter::LoadBinary(NiStream &kStream) {
    NiPSysVolumeEmitter::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fEmitterRadius);
    NiStreamLoadBinary(kStream, m_fEmitterHeight);
}

void NiPSysCylinderEmitter::LinkObject(NiStream &kStream) {
    NiPSysVolumeEmitter::LinkObject(kStream);
}

bool NiPSysCylinderEmitter::RegisterStreamables(NiStream &kStream) {
    return NiPSysVolumeEmitter::RegisterStreamables(kStream);
}

void NiPSysCylinderEmitter::SaveBinary(NiStream &kStream) {
    NiPSysVolumeEmitter::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fEmitterRadius);
    NiStreamSaveBinary(kStream, m_fEmitterHeight);
}

bool NiPSysCylinderEmitter::IsEqual(NiObject *pkObject) {
    return NiPSysVolumeEmitter::IsEqual(pkObject)
        && m_fEmitterRadius == static_cast<NiPSysCylinderEmitter *>(pkObject)->m_fEmitterRadius
        && m_fEmitterHeight == static_cast<NiPSysCylinderEmitter *>(pkObject)->m_fEmitterHeight;
}
