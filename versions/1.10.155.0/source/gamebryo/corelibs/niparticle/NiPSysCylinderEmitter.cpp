#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsyscylinderemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysvolumeemitter.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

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

void NiPSysCylinderEmitter::LoadBinary(NiStream &kStream) {
    NiPSysVolumeEmitter::LoadBinary(kStream);
    NiBinaryStream *s = &kStream.Istr();
    s->Read(&m_fEmitterRadius, 4);
    NiBinaryStream *s2 = &kStream.Istr();
    s2->Read(&m_fEmitterHeight, 4);
}

void NiPSysCylinderEmitter::LinkObject(NiStream &kStream) {
    NiPSysVolumeEmitter::LinkObject(kStream);
}

bool NiPSysCylinderEmitter::RegisterStreamables(NiStream &kStream) {
    return NiPSysVolumeEmitter::RegisterStreamables(kStream);
}

bool NiPSysCylinderEmitter::IsEqual(NiObject *pkObject) {
    return NiPSysVolumeEmitter::IsEqual(pkObject)
        && m_fEmitterRadius == static_cast<NiPSysCylinderEmitter *>(pkObject)->m_fEmitterRadius
        && m_fEmitterHeight == static_cast<NiPSysCylinderEmitter *>(pkObject)->m_fEmitterHeight;
}
