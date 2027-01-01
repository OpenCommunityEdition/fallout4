#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysboxemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysvolumeemitter.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiPSysBoxEmitter::NiPSysBoxEmitter() {
    m_fEmitterWidth = 0.0f;
    m_fEmitterHeight = 0.0f;
    m_fEmitterDepth = 0.0f;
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
