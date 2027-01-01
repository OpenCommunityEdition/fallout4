#include <float.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysresetonloopctlr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysResetOnLoopCtlr::NiPSysResetOnLoopCtlr() {
    m_fLastScaledTime = -FLT_MAX;
}

bool NiPSysResetOnLoopCtlr::TargetIsRequiredType() const {
    NiObjectNET *child = m_pkTarget;
    if (!child)
        return false;
    NiRTTI *pkTmp = const_cast<NiRTTI *>(child->GetRTTI());
    if (!pkTmp)
        return false;
    do {
        if (pkTmp == &NiParticleSystem::ms_RTTI)
            return true;
        pkTmp = const_cast<NiRTTI *>(pkTmp->GetBaseRTTI());
    } while (pkTmp);
    return false;
}

void NiPSysResetOnLoopCtlr::CopyMembers(NiPSysResetOnLoopCtlr *pkDest, NiCloningProcess &kCloning) {
    NiTimeController::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysResetOnLoopCtlr {

NiObject *Create() {
    return NiPSysResetOnLoopCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysResetOnLoopCtlr

NiObject *NiPSysResetOnLoopCtlr::CreateObject() {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    return new NiPSysResetOnLoopCtlr;
}

void NiPSysResetOnLoopCtlr::LoadBinary(NiStream &kStream) {
    NiTimeController::LoadBinary(kStream);
}

void NiPSysResetOnLoopCtlr::LinkObject(NiStream &kStream) {
    NiTimeController::LinkObject(kStream);
}

bool NiPSysResetOnLoopCtlr::RegisterStreamables(NiStream &kStream) {
    return NiTimeController::RegisterStreamables(kStream);
}

void NiPSysResetOnLoopCtlr::SaveBinary(NiStream &kStream) {
    NiTimeController::SaveBinary(kStream);
}

bool NiPSysResetOnLoopCtlr::IsEqual(NiObject *pkObject) {
    return NiTimeController::IsEqual(pkObject);
}
