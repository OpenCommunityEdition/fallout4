#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiObjectNET::NiObjectNET() {
    m_spControllers = 0;
    pExtra = 0;
}

NiObjectNET::~NiObjectNET() {
    RemoveAllExtraData();
}

void NiObjectNET::ProcessClone(NiCloningProcess &kCloning) {
    NiObject::ProcessClone(kCloning);
    if (pExtra)
        pExtra->ProcessClone(kCloning);
    if (m_spControllers)
        m_spControllers->ProcessClone(kCloning);
}

void NiObjectNET::SetName(const BSFixedString &strName) {
    m_kName = strName;
}

void NiObjectNET::DeleteExtraData(unsigned short usExtraDataIndex) {
    if (pExtra)
        pExtra->Remove(usExtraDataIndex);
}

bool NiObjectNET::InsertExtraData(NiExtraData *pkExtra) {
    if (!pkExtra)
        return false;
    if (!pExtra)
        pExtra = new NiExtraDataContainer(1);
    pExtra->Add(pkExtra);
    return true;
}

bool NiObjectNET::AddExtraData(const BSFixedString &kKey, NiExtraData *pkExtra) {
    if (kKey.QEmpty())
        return false;
    if (!pkExtra)
        return false;
    if (pkExtra->GetName().QEmpty()) {
        pkExtra->SetName(kKey);
    } else if (operator!=(kKey, pkExtra->GetName()))
        return false;
    return InsertExtraData(pkExtra);
}

NiExtraData *NiObjectNET::GetExtraData(const BSFixedString &kKey) const {
    if (kKey.QLength() != 0 && pExtra)
        return pExtra->FindExtra(kKey);
    return 0;
}

bool NiObjectNET::RemoveExtraDataAt(unsigned short usExtraDataIndex) {
    if (pExtra)
        return pExtra->Remove(usExtraDataIndex);
    return false;
}

void NiObjectNET::SetControllers(NiTimeController *pkControl) {
    m_spControllers = pkControl;
}

void NiObjectNET::RemoveController(NiTimeController *pkControl) {
    if (pkControl && m_spControllers) {
        if (m_spControllers == pkControl) {
            NiPointer<NiTimeController> spSave(pkControl);
            m_spControllers = pkControl->GetNext();
            spSave->SetNext(0);
        } else {
            NiTimeController *pkPrev = m_spControllers;
            NiTimeController *pkCurr;
            for (pkCurr = pkPrev->GetNext(); pkCurr && pkCurr != pkControl; pkCurr = pkCurr->GetNext())
                pkPrev = pkCurr;
            if (pkCurr) {
                NiPointer<NiTimeController> spControl(pkControl);
                pkPrev->SetNext(pkControl->GetNext());
                spControl->SetNext(0);
            }
        }
    }
}

void NiObjectNET::RemoveAllControllers() {
    m_spControllers = 0;
}

NiTimeController *NiObjectNET::GetController(const NiRTTI *pkRTTI) const {
    for (NiTimeController *pkCtrl = m_spControllers; pkCtrl; pkCtrl = pkCtrl->GetNext()) {
        for (const NiRTTI *pkTmp = pkCtrl->GetRTTI(); pkTmp; pkTmp = pkTmp->GetBaseRTTI()) {
            if (pkTmp == pkRTTI)
                return pkCtrl;
        }
    }
    return 0;
}

void NiObjectNET::LoadBinary(NiStream &kStream) {
    NiObject::LoadBinary(kStream);
    kStream.LoadFixedString(m_kName);
    kStream.ReadMultipleLinkIDs();
    kStream.ReadLinkID();
}

void NiObjectNET::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
    unsigned int uiNumberOfLinkIDs = kStream.GetNumberOfLinkIDs();
    if (uiNumberOfLinkIDs != 0) {
        if (!pExtra)
            pExtra = new NiExtraDataContainer(uiNumberOfLinkIDs);
        pExtra->LinkObject(kStream, uiNumberOfLinkIDs);
    }
    NiObject *pObjectFromLinkID = kStream.GetObjectFromLinkID();
    m_spControllers = static_cast<NiTimeController *>(pObjectFromLinkID);
}

void NiObjectNET::SaveBinary(NiStream &kStream) {
    NiObject::SaveBinary(kStream);
    kStream.SaveFixedString(m_kName);
    if (pExtra) {
        pExtra->SaveBinary(kStream);
    } else {
        int iValue = 0;
        NiStreamSaveBinary(kStream, iValue);
    }
    NiTimeController *pControllers = m_spControllers;
    if (m_spControllers) {
        NiTimeController *pControllers2 = m_spControllers;
        do {
            if (pControllers2->IsStreamable())
                break;
            pControllers2 = pControllers2->GetNext();
        } while (pControllers2);
        pControllers = pControllers2;
    }
    kStream.SaveLinkID(pControllers);
}

void NiObjectNET::PostLinkObject(NiStream &kStream) {
    NiObject::PostLinkObject(kStream);
}

void NiObjectNET::MoveExtraDataFrom(NiObjectNET &arFrom) {
    NiExtraDataContainer *pExtra2 = arFrom.pExtra;
    if (pExtra2) {
        if (pExtra) {
            pExtra->MoveExtras(*pExtra2);
            arFrom.RemoveAllExtraData();
        } else {
            arFrom.pExtra = 0;
            pExtra = pExtra2;
        }
    }
}
