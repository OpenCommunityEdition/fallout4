#include <float.h>
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#ifdef BETAVERSION
#include <ctype.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void *_NiMalloc(unsigned __int64);
int BSsprintf(char *, unsigned __int64, const char *, ...);
#endif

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

void NiTimeController::StartAnimations(NiObjectNET *pkObj) {
    NiTimeController *pkControl = pkObj->GetControllers();
    while (pkControl) {
        pkControl->Start(-FLT_MAX);
        pkControl = pkControl->m_spNext;
    }
    BSGeometry *pgeom = pkObj->IsGeometry();
    if (pgeom) {
        if (pgeom->QProperty(1) && pgeom->QProperty(1)->GetControllers())
            StartAnimations(pgeom->QProperty(1));
        if (pgeom->QProperty(0) && pgeom->QProperty(0)->GetControllers())
            StartAnimations(pgeom->QProperty(0));
    }
    if (pkObj->IsNode()) {
        for (unsigned int i = 0; i < static_cast<NiNode *>(pkObj)->GetArrayCount(); ++i) {
            NiAVObject *pkChild = static_cast<NiNode *>(pkObj)->GetAt(i);
            if (pkChild)
                StartAnimations(pkChild);
        }
    }
}

void NiTimeController::StartAnimations(NiObjectNET *pkObj, float fTime) {
    NiTimeController *pkControl = pkObj->GetControllers();
    while (pkControl) {
        pkControl->Start(fTime);
        pkControl = pkControl->m_spNext;
    }
    BSGeometry *pgeom = pkObj->IsGeometry();
    if (pgeom) {
        if (pgeom->QProperty(1) && pgeom->QProperty(1)->GetControllers())
            StartAnimations(pgeom->QProperty(1), fTime);
        if (pgeom->QProperty(0) && pgeom->QProperty(0)->GetControllers())
            StartAnimations(pgeom->QProperty(0), fTime);
    }
    if (pkObj->IsNode()) {
        for (unsigned int i = 0; i < static_cast<NiNode *>(pkObj)->GetArrayCount(); ++i) {
            NiAVObject *pkChild = static_cast<NiNode *>(pkObj)->GetAt(i);
            if (pkChild)
                StartAnimations(pkChild, fTime);
        }
    }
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

void NiTimeController::SaveBinary(NiStream &kStream) {
    NiObject::SaveBinary(kStream);
    NiTimeController *pkController = m_spNext;
    while (pkController) {
        if (pkController->IsStreamable())
            break;
        pkController = pkController->m_spNext;
    }
    kStream.SaveLinkID(pkController);
    NiBinaryStream *m_pkOstr = &kStream.Ostr();
    NiStreamSaveBinary(kStream, m_uFlags);
    m_pkOstr = &kStream.Ostr();
    NiStreamSaveBinary(kStream, m_fFrequency);
    m_pkOstr = &kStream.Ostr();
    NiStreamSaveBinary(kStream, m_fPhase);
    m_pkOstr = &kStream.Ostr();
    NiStreamSaveBinary(kStream, m_fLoKeyTime);
    m_pkOstr = &kStream.Ostr();
    NiStreamSaveBinary(kStream, m_fHiKeyTime);
    kStream.SaveLinkID(m_pkTarget);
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

#ifdef BETAVERSION
char *NiTimeController::GetViewerString(const char *pcPrefix, NiTimeController::AnimType eType) {
    unsigned __int64 uiValue = strlen(pcPrefix) + 12;
    void *p_NiMalloc = _NiMalloc(uiValue);
    switch (eType) {
    case APP_INIT:
        BSsprintf(static_cast<char *>(p_NiMalloc), uiValue, "%s = APP_INIT", pcPrefix);
        break;
    case APP_TIME:
        BSsprintf(static_cast<char *>(p_NiMalloc), uiValue, "%s = APP_TIME", pcPrefix);
        break;
    }
    return static_cast<char *>(p_NiMalloc);
}
#endif
