#include <float.h>
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

NiTimeController::~NiTimeController() {}

unsigned int NiTimeController::ItemsInList() const {
    unsigned int uiCount = 0;
    for (const NiTimeController *pkControl = this; pkControl; pkControl = pkControl->m_spNext)
        ++uiCount;
    return uiCount;
}

void NiTimeController::Start(float fTime) {
    m_uFlags.SetBit(true, 8);
    m_fLastTime = -FLT_MAX;
    if ((m_uFlags.QFlags() & 1) != 0)
        m_fStartTime = fTime;
}

void NiTimeController::Stop() {
    m_uFlags.SetBit(false, 8);
    m_fLastTime = -FLT_MAX;
    if ((m_uFlags.QFlags() & 1) != 0)
        m_fStartTime = -FLT_MAX;
}

void NiTimeController::SetTarget(NiObjectNET *pkTarget) {
    if (m_pkTarget != pkTarget) {
        this->IncRefCount();
        if (m_pkTarget && m_pkTarget->GetControllers())
            m_pkTarget->RemoveController(this);
        m_pkTarget = pkTarget;
        if (pkTarget) {
            for (NiTimeController *pControllers = pkTarget->GetControllers(); pControllers; pControllers = pControllers->m_spNext) {
                if (pControllers == this) {
                    this->DecRefCount();
                    return;
                }
            }
            pkTarget->PrependController(this);
        }
        this->DecRefCount();
    }
}

void NiTimeController::OnPreDisplay() {
}

void NiTimeController::ProcessClone(NiCloningProcess &kCloning) {
    NiObject::ProcessClone(kCloning);
    if (m_spNext)
        m_spNext->ProcessClone(kCloning);
}

void NiTimeController::LinkObject(NiStream &kStream) {
    NiObject *pObjectFromLinkID = kStream.GetObjectFromLinkID();
    m_spNext = static_cast<NiTimeController *>(pObjectFromLinkID);
    m_pkTarget = static_cast<NiObjectNET *>(kStream.GetObjectFromLinkID());
}

bool NiTimeController::RegisterStreamables(NiStream &kStream) {
    if (!NiObject::RegisterStreamables(kStream))
        return false;
    if (m_spNext)
        m_spNext->RegisterStreamables(kStream);
    return true;
}

bool NiTimeController::IsEqual(NiObject *pkObject) {
    if (!NiObject::IsEqual(pkObject) || m_uFlags.QFlags() != static_cast<NiTimeController *>(pkObject)->m_uFlags.QFlags()
        || m_fFrequency != static_cast<NiTimeController *>(pkObject)->m_fFrequency
        || m_fPhase != static_cast<NiTimeController *>(pkObject)->m_fPhase
        || m_fLoKeyTime != static_cast<NiTimeController *>(pkObject)->m_fLoKeyTime
        || m_fHiKeyTime != static_cast<NiTimeController *>(pkObject)->m_fHiKeyTime)
        return false;
    if (m_pkTarget && !static_cast<NiTimeController *>(pkObject)->m_pkTarget)
        return false;
    if (!m_pkTarget && static_cast<NiTimeController *>(pkObject)->m_pkTarget)
        return false;
    return true;
}
