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

NiObjectNET::NiObjectNET() {
    m_spControllers = 0;
    pExtra = 0;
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

void NiObjectNET::PostLinkObject(NiStream &kStream) {
    NiObject::PostLinkObject(kStream);
}

bool NiObjectNET::IsEqual(NiObject *pkObject) {
    if (!NiObject::IsEqual(pkObject))
        return false;
    if (operator!=(m_kName, static_cast<NiObjectNET *>(pkObject)->m_kName))
        return false;
    NiTimeController *pkControl0 = m_spControllers;
    NiTimeController *pkControl1 = static_cast<NiObjectNET *>(pkObject)->m_spControllers;
    unsigned int uiControlCount1;
    if (pkControl0)
        uiControlCount1 = pkControl0->ItemsInList();
    else
        uiControlCount1 = 0;
    unsigned int uiControlCount0;
    if (pkControl1)
        uiControlCount0 = pkControl1->ItemsInList();
    else
        uiControlCount0 = 0;
    if (uiControlCount1 != uiControlCount0)
        return false;
    while (pkControl0 && pkControl1) {
        if (!pkControl0->IsEqual(pkControl1))
            return false;
        pkControl0 = pkControl0->GetNext();
        pkControl1 = pkControl1->GetNext();
    }
    return true;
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
