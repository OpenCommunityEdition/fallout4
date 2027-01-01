#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsyssphereemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysvolumeemitter.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiPSysSphereEmitter::NiPSysSphereEmitter() {
    m_fEmitterRadius = 0.0f;
}

void NiPSysSphereEmitter::CopyMembers(NiPSysSphereEmitter *pkDest, NiCloningProcess &kCloning) {
    NiPSysVolumeEmitter::CopyMembers(pkDest, kCloning);
    float fValue = m_fEmitterRadius;
    pkDest->m_fEmitterRadius = fValue;
}

void NiPSysSphereEmitter::ProcessClone(NiCloningProcess &kCloning) {
    NiPSysVolumeEmitter::ProcessClone(kCloning);
}

namespace CreateNS_NiPSysSphereEmitter {

NiObject *Create() {
    return NiPSysSphereEmitter::CreateObject();
}

}  // namespace CreateNS_NiPSysSphereEmitter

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
