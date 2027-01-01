#include <float.h>
#include <string.h>
#include <windows.h>
#include "bscore/bsstring.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysEmitterCtlr::NiPSysEmitterCtlr(const char *pcModifierName) : NiPSysModifierCtlr(BSFixedString(pcModifierName)) {
    m_pkLastBirthRateInterpolator = 0;
    m_fLastScaledTime = -FLT_MAX;
    fFracParticle = 0.0f;
    m_bLastActive = false;
}

NiPSysEmitterCtlr::NiPSysEmitterCtlr() {
    m_pkLastBirthRateInterpolator = 0;
    fFracParticle = 0.0f;
    m_bLastActive = false;
    m_fLastScaledTime = -FLT_MAX;
}

void NiPSysEmitterCtlr::Stop() {
    fFracParticle = 0.0f;
    m_fLastScaledTime = -FLT_MAX;
    NiTimeController::Stop();
}

void NiPSysEmitterCtlr::GuaranteeTimeRange(float fStartTime, float fEndTime) {
    NiSingleInterpController::GuaranteeTimeRange(fStartTime, fEndTime);
    if (m_spEmitterActiveInterpolator)
        m_spEmitterActiveInterpolator->GuaranteeTimeRange(fStartTime, fEndTime);
}

unsigned short NiPSysEmitterCtlr::GetInterpolatorCount() const {
    return 2;
}

const char *NiPSysEmitterCtlr::GetInterpolatorID(unsigned short usIndex) {
    if (!usIndex)
        return ms_pcBirthRate;
    if (usIndex == 1)
        return ms_pcEmitterActive;
    return 0;
}

unsigned short NiPSysEmitterCtlr::GetInterpolatorIndex(const char *pcID) const {
    int comparison = BSstricmp(pcID, ms_pcBirthRate);
    if (!comparison)
        return comparison;
    if (!BSstricmp(pcID, ms_pcEmitterActive))
        return 1;
    return INVALID_INDEX;
}

NiInterpolator *NiPSysEmitterCtlr::GetInterpolator(unsigned short usIndex) const {
    if (usIndex == 0)
        return m_spInterpolator;
    if (usIndex == 1)
        return m_spEmitterActiveInterpolator;
    return 0;
}

void NiPSysEmitterCtlr::SetInterpolator(NiInterpolator *pkInterpolator, unsigned short usIndex) {
    if (usIndex == 0)
        m_spInterpolator = pkInterpolator;
    else if (usIndex == 1)
        m_spEmitterActiveInterpolator = pkInterpolator;
}

void NiPSysEmitterCtlr::SynchronizePoseInterpolator(NiInterpolator *, unsigned short) {
}

void NiPSysEmitterCtlr::SetTargetData() {
}

void NiPSysEmitterCtlr::CopyMembers(NiPSysEmitterCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierCtlr::CopyMembers(pkDest, kCloning);
    if (m_spEmitterActiveInterpolator) {
        NiObject *pCreateClone = m_spEmitterActiveInterpolator->CreateClone(kCloning);
        pkDest->m_spEmitterActiveInterpolator = static_cast<NiInterpolator *>(pCreateClone);
    }
    if ((pkDest->m_uFlags.QFlags() & 6) == 0 && 0.0f == pkDest->m_fPhase)
        pkDest->m_fPhase = static_cast<float>(rand()) * 3.051851e-05f * 100.0f;
}

void NiPSysEmitterCtlr::ProcessClone(NiCloningProcess &kCloning) {
    NiPSysModifierCtlr::ProcessClone(kCloning);
    if (m_spEmitterActiveInterpolator)
        m_spEmitterActiveInterpolator->ProcessClone(kCloning);
}

namespace CreateNS_NiPSysEmitterCtlr {

NiObject *Create() {
    return NiPSysEmitterCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysEmitterCtlr

NiObject *NiPSysEmitterCtlr::CreateObject() {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    return new NiPSysEmitterCtlr;
}

void NiPSysEmitterCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierCtlr::LoadBinary(kStream);
    kStream.ReadLinkID();
}

bool NiPSysEmitterCtlr::RegisterStreamables(NiStream &kStream) {
    if (!NiPSysModifierCtlr::RegisterStreamables(kStream))
        return false;
    if (m_spEmitterActiveInterpolator)
        m_spEmitterActiveInterpolator->RegisterStreamables(kStream);
    return true;
}

void NiPSysEmitterCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierCtlr::SaveBinary(kStream);
    kStream.SaveLinkID(m_spEmitterActiveInterpolator);
}

bool NiPSysEmitterCtlr::IsEqual(NiObject *pkObject) {
    if (!NiPSysModifierCtlr::IsEqual(pkObject))
        return false;
    if ((!static_cast<NiPSysEmitterCtlr *>(pkObject)->m_spEmitterActiveInterpolator && m_spEmitterActiveInterpolator)
        || (static_cast<NiPSysEmitterCtlr *>(pkObject)->m_spEmitterActiveInterpolator && !m_spEmitterActiveInterpolator))
        return false;
    if (static_cast<NiPSysEmitterCtlr *>(pkObject)->m_spEmitterActiveInterpolator
        && !static_cast<NiPSysEmitterCtlr *>(pkObject)->m_spEmitterActiveInterpolator->IsEqual(m_spEmitterActiveInterpolator))
        return false;
    return true;
}
