#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

NiSingleInterpController::NiSingleInterpController() {
    m_spInterpolator = 0;
}

unsigned short NiSingleInterpController::GetInterpolatorCount() const {
    return 1;
}

NiInterpolator *NiSingleInterpController::GetInterpolator(unsigned short usIndex) const {
    return m_spInterpolator;
}

void NiSingleInterpController::SetInterpolator(NiInterpolator *pkInterpolator, unsigned short usIndex) {
    m_spInterpolator = pkInterpolator;
}

const char *NiSingleInterpController::GetInterpolatorID(unsigned short usIndex) {
    return 0;
}

unsigned short NiSingleInterpController::GetInterpolatorIndex(const char *pcID) const {
    return 0;
}

bool NiSingleInterpController::TargetIsRequiredType() const {
    return InterpTargetIsCorrectType(m_pkTarget);
}

void NiSingleInterpController::GuaranteeTimeRange(float fStartTime, float fEndTime) {
    if (m_spInterpolator)
        m_spInterpolator->GuaranteeTimeRange(fStartTime, fEndTime);
}

void NiSingleInterpController::CopyMembers(NiSingleInterpController *pkDest, NiCloningProcess &kCloning) {
    NiInterpController::CopyMembers(pkDest, kCloning);
    if (m_spInterpolator) {
        NiObject *pCreateSharedClone = m_spInterpolator->CreateSharedClone(kCloning);
        pkDest->m_spInterpolator = static_cast<NiInterpolator *>(pCreateSharedClone);
    }
}

void NiSingleInterpController::ProcessClone(NiCloningProcess &kCloning) {
    NiTimeController::ProcessClone(kCloning);
    if (m_spInterpolator)
        m_spInterpolator->ProcessClone(kCloning);
}

void NiSingleInterpController::LoadBinary(NiStream &kStream) {
    NiInterpController::LoadBinary(kStream);
    NiObject *pResolveLinkID = kStream.ResolveLinkID();
    m_spInterpolator = static_cast<NiInterpolator *>(pResolveLinkID);
}

void NiSingleInterpController::LinkObject(NiStream &kStream) {
    NiInterpController::LinkObject(kStream);
}

bool NiSingleInterpController::RegisterStreamables(NiStream &kStream) {
    bool updated = NiInterpController::RegisterStreamables(kStream);
    if (!updated)
        return updated;
    NiInterpolator *attached = m_spInterpolator;
    if (attached)
        attached->RegisterStreamables(kStream);
    return true;
}

void NiSingleInterpController::SaveBinary(NiStream &kStream) {
    NiInterpController::SaveBinary(kStream);
    kStream.SaveLinkID(m_spInterpolator);
}

bool NiSingleInterpController::IsEqual(NiObject *pkObject) {
    if (!NiInterpController::IsEqual(pkObject))
        return false;
    if ((m_spInterpolator && !static_cast<NiSingleInterpController *>(pkObject)->m_spInterpolator) || (!m_spInterpolator
        && static_cast<NiSingleInterpController *>(pkObject)->m_spInterpolator))
        return false;
    if (m_spInterpolator && !m_spInterpolator->IsEqual(static_cast<NiSingleInterpController *>(pkObject)->m_spInterpolator))
        return false;
    return true;
}

unsigned short NiSingleInterpController::GetInterpolatorIndexFx(const BSFixedString &arName) const {
    if (operator==(m_pkTarget->GetName(), arName))
        return 0;
    return INVALID_INDEX;
}
