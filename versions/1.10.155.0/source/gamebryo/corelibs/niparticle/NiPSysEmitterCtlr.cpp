#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"

unsigned short NiPSysEmitterCtlr::GetInterpolatorCount() const {
    return 2;
}

void NiPSysEmitterCtlr::SynchronizePoseInterpolator(NiInterpolator *__formal, unsigned short __formal_) {
}

void NiPSysEmitterCtlr::SetTargetData() {
}

namespace CreateNS_NiPSysEmitterCtlr {

NiObject * Create() {
    return NiPSysEmitterCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysEmitterCtlr

bool NiPSysEmitterCtlr::IsEqual(NiObject *pkObject) {
    if (!NiPSysModifierCtlr::IsEqual(pkObject))
        return false;
    if ((!static_cast<NiPSysEmitterCtlr *>(pkObject)->m_spEmitterActiveInterpolator &&m_spEmitterActiveInterpolator)
        || (static_cast<NiPSysEmitterCtlr *>(pkObject)->m_spEmitterActiveInterpolator && !m_spEmitterActiveInterpolator))
        return false;
    if (static_cast<NiPSysEmitterCtlr *>(pkObject)->m_spEmitterActiveInterpolator
        && !static_cast<NiPSysEmitterCtlr *>(pkObject)->m_spEmitterActiveInterpolator->IsEqual(m_spEmitterActiveInterpolator))
        return false;
    return true;
}
