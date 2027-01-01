#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsyscylinderemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysvolumeemitter.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysCylinderEmitter::NiPSysCylinderEmitter() {
    m_fEmitterRadius = 0.0f;
    m_fEmitterHeight = 0.0f;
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
