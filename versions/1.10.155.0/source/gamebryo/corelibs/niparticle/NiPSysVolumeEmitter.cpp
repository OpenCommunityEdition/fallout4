#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysvolumeemitter.h"

NiPSysVolumeEmitter::NiPSysVolumeEmitter() {
    m_pkEmitterObj = 0;
}

void NiPSysVolumeEmitter::CopyMembers(NiPSysVolumeEmitter *pkDest, NiCloningProcess &kCloning) {
    NiPSysEmitter::CopyMembers(pkDest, kCloning);
}

void NiPSysVolumeEmitter::LoadBinary(NiStream &kStream) {
    NiPSysEmitter::LoadBinary(kStream);
    kStream.ReadLinkID();
}

void NiPSysVolumeEmitter::LinkObject(NiStream &kStream) {
    NiPSysEmitter::LinkObject(kStream);
    m_pkEmitterObj = static_cast<NiAVObject *>(kStream.GetObjectFromLinkID());
}

bool NiPSysVolumeEmitter::RegisterStreamables(NiStream &kStream) {
    return NiPSysEmitter::RegisterStreamables(kStream);
}

void NiPSysVolumeEmitter::SaveBinary(NiStream &kStream) {
    NiPSysEmitter::SaveBinary(kStream);
    kStream.SaveLinkID(m_pkEmitterObj);
}

bool NiPSysVolumeEmitter::IsEqual(NiObject *pkObject) {
    if (!NiPSysEmitter::IsEqual(pkObject))
        return false;
    if ((m_pkEmitterObj && !static_cast<NiPSysVolumeEmitter *>(pkObject)->m_pkEmitterObj) || (!m_pkEmitterObj
        && static_cast<NiPSysVolumeEmitter *>(pkObject)->m_pkEmitterObj))
        return false;
    return true;
}
