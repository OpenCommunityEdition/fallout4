#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysboxemitter.h"
#include "gamebryo/corelibs/niparticle/nipsysvolumeemitter.h"

void NiPSysBoxEmitter::ProcessClone(NiCloningProcess &kCloning) {
    NiPSysVolumeEmitter::ProcessClone(kCloning);
}

namespace CreateNS_NiPSysBoxEmitter {

NiObject * Create() {
    return NiPSysBoxEmitter::CreateObject();
}

}  // namespace CreateNS_NiPSysBoxEmitter

void NiPSysBoxEmitter::LinkObject(NiStream &kStream) {
    NiPSysVolumeEmitter::LinkObject(kStream);
}

bool NiPSysBoxEmitter::RegisterStreamables(NiStream &kStream) {
    return NiPSysVolumeEmitter::RegisterStreamables(kStream);
}

bool NiPSysBoxEmitter::IsEqual(NiObject *pkObject) {
    return NiPSysVolumeEmitter::IsEqual(pkObject) && m_fEmitterWidth == static_cast<NiPSysBoxEmitter *>(pkObject)->m_fEmitterWidth
        && m_fEmitterHeight == static_cast<NiPSysBoxEmitter *>(pkObject)->m_fEmitterHeight
            && m_fEmitterDepth == static_cast<NiPSysBoxEmitter *>(pkObject)->m_fEmitterDepth;
}
