#include <float.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysresetonloopctlr.h"

#undef BS_FILE
#define BS_FILE "NiPSysResetOnLoopCtlr.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysResetOnLoopCtlr::NiPSysResetOnLoopCtlr() {
    m_fLastScaledTime = -FLT_MAX;
}

void NiPSysResetOnLoopCtlr::Update(NiUpdateData &UpdateData) {
    m_uFlags = m_uFlags & ~0x6;
    if (!m_pkTarget)
        return;
    if (DontDoUpdate(UpdateData.fTime))
        return;
    if (-FLT_MAX == m_fLastScaledTime)
        m_fLastScaledTime = m_fScaledTime;
    if (m_fLastScaledTime > m_fScaledTime)
        static_cast<NiParticleSystem *>(m_pkTarget)->ResetParticleSystem();
    m_fLastScaledTime = m_fScaledTime;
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

NiObject *NiPSysResetOnLoopCtlr::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_PARTICLES, true, BS_FILE, 60);
    NiPSysResetOnLoopCtlr *pkObject = new NiPSysResetOnLoopCtlr;
    NiTimeController::CopyMembers(pkObject, kCloning);
    return pkObject;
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
