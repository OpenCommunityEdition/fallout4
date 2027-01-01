#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "shared/ai/packagedefs.h"
#include "shared/ai/packagelocation.h"
#include "shared/formcomponents/tesform.h"
#include "shared/havok/testraplistener.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace ActiveTriggers { bool IsRefInTrigger(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTrigger); }

PackageLocation::PackageLocation() {
    eLocType = 3;
    iRad = 0;
    uiRefCollectionIndex = 0;
    pObject = 0;
}

PackageLocation::~PackageLocation() {
    eLocType = -1;
    iRad = 0;
    pObject = 0;
}

PACK_LOC_TYPE PackageLocation::GetLocType() const {
    return static_cast<PACK_LOC_TYPE>(eLocType);
}

unsigned int PackageLocation::GetRadius() const {
    switch (eLocType) {
    case -1:
    case 1:
    case '\r':
        return 0;
    default:
        return iRad;
    }
}

void PackageLocation::SetRadius(unsigned int aiRad) {
    char t = eLocType;
    if (t != -1 && t != 1 && t != '\r')
        iRad = aiRad;
}

bool PackageLocation::IsRefAtLocationTrigger(Actor *apPackOwner, TESObjectREFR *apRef, bool &abRefInsideTriggerOut) {
    abRefInsideTriggerOut = false;
    TESObjectREFR *ptrigger = GetRunningPackageLocReference(apPackOwner);
    if (!ptrigger)
        return false;
    if (ptrigger->GetObjectReference()->GetFormTypeAsChar() != 27)
        return false;
    if (TESTrapListener::GetListener(ptrigger))
        abRefInsideTriggerOut = ActiveTriggers::IsRefInTrigger(apRef->GetHandle(), ptrigger->GetHandle());
    return true;
}

TESObjectCELL *PackageLocation::GetLocCell() const {
    return static_cast<TESObjectCELL *>(eLocType == 1 ? pObject : 0);
}

void PackageLocation::SetLocCell(TESObjectCELL *apCell) {
    eLocType = 1;
    pObject = apCell;
}

TESForm *PackageLocation::GetLocObject() const {
    return eLocType == 4 ? pObject : 0;
}

BGSKeyword *PackageLocation::GetLocLinkedRefKeyword() const {
    return static_cast<BGSKeyword *>(eLocType == 6 ? pObject : 0);
}

void PackageLocation::SetLocLinkedRefKeyword(BGSKeyword *apKeyword) {
    if (eLocType == 6)
        pObject = apKeyword;
}

PACK_INTERRUPT_LOCATION PackageLocation::GetLocInterruptData() const {
    if (eLocType == '\n')
        return static_cast<PACK_INTERRUPT_LOCATION>(eObjType);
    return PIL_NONE;
}

void PackageLocation::SetLocObject(TESForm *apObj) {
    eLocType = 4;
    pObject = apObj;
}

unsigned char PackageLocation::GetPackageTargetUID() const {
    return eLocType == 11 ? uiPackDataUID : 255;
}

PACKAGE_OBJECT_TYPE PackageLocation::GetLocObjectType() const {
    return eLocType == 5 ? eObjType : POTYPE_NONE;
}

void PackageLocation::SetLocObjectType(PACKAGE_OBJECT_TYPE aeType) {
    eLocType = 5;
    eObjType = aeType;
}

void PackageLocation::SetLocAlias(unsigned int auiAliasID) {
    eLocType = '\t';
    eObjType = static_cast<PACKAGE_OBJECT_TYPE>(auiAliasID);
}

void PackageLocation::SetRefAlias(unsigned int auiAliasID) {
    eLocType = 8;
    eObjType = static_cast<PACKAGE_OBJECT_TYPE>(auiAliasID);
}

void PackageLocation::SetRefCollectionAlias(unsigned int auiAliasID, unsigned int auiRefCollectionIndex) {
    eLocType = 14;
    eObjType = static_cast<PACKAGE_OBJECT_TYPE>(auiAliasID);
    uiRefCollectionIndex = auiRefCollectionIndex;
}

void PackageLocation::SetInterruptLoc(PACK_INTERRUPT_LOCATION aeLoc) {
    eLocType = '\n';
    eObjType = static_cast<PACKAGE_OBJECT_TYPE>(aeLoc);
}

void PackageLocation::SetPackageTargetUID(unsigned char auID) {
    eLocType = 11;
    uiPackDataUID = auID;
}

bool PackageLocation::IsLocationGeneric() {
    bool bflag = false;
    switch (GetLocType()) {
    case PLT_OBJECT:
    case PLT_TYPE:
        bflag = true;
        break;
    }
    return bflag;
}

TESObjectCELL *PackageLocation::GetAsInteriorCell(Actor &arActor) const {
    TESForm *pForm = 0;
    switch (eLocType) {
    case 1:
        if (pObject) {
            if (static_cast<TESObjectCELL *>(pObject)->GetInterior())
                pForm = pObject;
            else
                pForm = 0;
        }
        break;
    case '\r':
        return arActor.GetEditorLocationInteriorCell();
    }
    return static_cast<TESObjectCELL *>(pForm);
}
