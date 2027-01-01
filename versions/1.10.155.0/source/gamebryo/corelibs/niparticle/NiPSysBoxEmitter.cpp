#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysboxemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysvolumeemitter.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiPSysBoxEmitter.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysBoxEmitter::NiPSysBoxEmitter(const char *pcName, NiAVObject *pkEmitterObj, float fEmitterWidth, float fEmitterHeight,
    float fEmitterDepth, float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle,
    float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar,
    float fRadiusVar) : NiPSysVolumeEmitter(pcName, pkEmitterObj, fSpeed, fSpeedVar, fDeclination, fDeclinationVar, fPlanarAngle,
    fPlanarAngleVar, kInitialColor, fInitialRadius, fLifeSpan, fLifeSpanVar, fRadiusVar) {
    m_fEmitterWidth = fEmitterWidth;
    m_fEmitterHeight = fEmitterHeight;
    m_fEmitterDepth = fEmitterDepth;
}

NiPSysBoxEmitter::NiPSysBoxEmitter() {
    m_fEmitterWidth = 0.0f;
    m_fEmitterHeight = 0.0f;
    m_fEmitterDepth = 0.0f;
}

NiObject *NiPSysBoxEmitter::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_PARTICLES, true, BS_FILE, 63);
    NiPSysBoxEmitter *pkObject = new NiPSysBoxEmitter;
    NiPSysVolumeEmitter::CopyMembers(pkObject, kCloning);
    pkObject->m_fEmitterWidth = m_fEmitterWidth;
    pkObject->m_fEmitterHeight = m_fEmitterHeight;
    pkObject->m_fEmitterDepth = m_fEmitterDepth;
    return pkObject;
}

void NiPSysBoxEmitter::CopyMembers(NiPSysBoxEmitter *pkDest, NiCloningProcess &kCloning) {
    NiPSysVolumeEmitter::CopyMembers(pkDest, kCloning);
    pkDest->m_fEmitterWidth = m_fEmitterWidth;
    pkDest->m_fEmitterHeight = m_fEmitterHeight;
    float fValue = m_fEmitterDepth;
    pkDest->m_fEmitterDepth = fValue;
}

void NiPSysBoxEmitter::ProcessClone(NiCloningProcess &kCloning) {
    NiPSysVolumeEmitter::ProcessClone(kCloning);
}

namespace CreateNS_NiPSysBoxEmitter {

NiObject *Create() {
    return NiPSysBoxEmitter::CreateObject();
}

}  // namespace CreateNS_NiPSysBoxEmitter

NiObject *NiPSysBoxEmitter::CreateObject() {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    return new NiPSysBoxEmitter;
}

void NiPSysBoxEmitter::LoadBinary(NiStream &kStream) {
    NiPSysVolumeEmitter::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fEmitterWidth);
    NiStreamLoadBinary(kStream, m_fEmitterHeight);
    NiStreamLoadBinary(kStream, m_fEmitterDepth);
}

void NiPSysBoxEmitter::LinkObject(NiStream &kStream) {
    NiPSysVolumeEmitter::LinkObject(kStream);
}

bool NiPSysBoxEmitter::RegisterStreamables(NiStream &kStream) {
    return NiPSysVolumeEmitter::RegisterStreamables(kStream);
}

void NiPSysBoxEmitter::SaveBinary(NiStream &kStream) {
    NiPSysVolumeEmitter::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fEmitterWidth);
    NiStreamSaveBinary(kStream, m_fEmitterHeight);
    NiStreamSaveBinary(kStream, m_fEmitterDepth);
}

bool NiPSysBoxEmitter::IsEqual(NiObject *pkObject) {
    return NiPSysVolumeEmitter::IsEqual(pkObject) && m_fEmitterWidth == static_cast<NiPSysBoxEmitter *>(pkObject)->m_fEmitterWidth
        && m_fEmitterHeight == static_cast<NiPSysBoxEmitter *>(pkObject)->m_fEmitterHeight
        && m_fEmitterDepth == static_cast<NiPSysBoxEmitter *>(pkObject)->m_fEmitterDepth;
}
