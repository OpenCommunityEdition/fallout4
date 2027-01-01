#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/ai/packagedefs.h"
#include "shared/ai/packagetarget.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/world/tesobjectrefr.h"

PackageTarget::PackageTarget() : eTargType(2), iRefHandle(0), iValue(0) {}

PackageTarget::~PackageTarget() {}

PACK_TARG_TYPE PackageTarget::GetTargType() const {
    return static_cast<PACK_TARG_TYPE>(eTargType);
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PackageTarget::GetTargReference() const {
    if (eTargType == 0)
        return BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(iRefHandle);
    return BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(BSUntypedPointerHandle<21, 5>::hNull);
}

TESForm *PackageTarget::GetTargObject() const {
    if (eTargType == 1)
        return pObject;
    return 0;
}

PACKAGE_OBJECT_TYPE PackageTarget::GetTargObjectType() const {
    if (eTargType == 2)
        return static_cast<PACKAGE_OBJECT_TYPE>(iRefHandle);
    return POTYPE_NONE;
}

unsigned int PackageTarget::GetTargRefAlias() const {
    if (eTargType == 4)
        return iRefHandle;
    return 0xFFFFFFFF;
}

unsigned int PackageTarget::GetTargRefCollectionAlias() const {
    if (eTargType == 8)
        return iRefHandle;
    return 0xFFFFFFFF;
}

PACK_INTERRUPT_TARGET PackageTarget::GetTargInterruptData() const {
    if (eTargType == 5)
        return static_cast<PACK_INTERRUPT_TARGET>(iRefHandle);
    return PIT_NONE;
}

int PackageTarget::GetTargValue() const {
    return iValue;
}

BGSKeyword *PackageTarget::GetTargLinkedRefKeyword() const {
    if (eTargType == 3)
        return static_cast<BGSKeyword *>(pObject);
    return 0;
}

BGSKeyword *PackageTarget::GetTargKeyword() const {
    if (eTargType == 7)
        return static_cast<BGSKeyword *>(pObject);
    return 0;
}

void PackageTarget::SetTargReference(TESObjectREFR *apRef) {
    BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apRef);
    if (!eTargType)
        iRefHandle = hRef;
}

void PackageTarget::SetTargReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > apRef) {
    if (eTargType == 0)
        iRefHandle = apRef;
}

void PackageTarget::SetTargObject(TESForm *apObj) {
    if (eTargType == 1)
        pObject = apObj;
}

void PackageTarget::SetTargObjectType(PACKAGE_OBJECT_TYPE aeType) {
    if (eTargType == 2)
        iRefHandle = aeType;
}

void PackageTarget::SetTargRefAlias(unsigned int auiAliasID) {
    if (eTargType == 4)
        iRefHandle = auiAliasID;
}

void PackageTarget::SetTargRefCollectionAlias(unsigned int auiAliasID, int aiAliasCollectionIndex) {
    if (eTargType == 8) {
        iRefHandle = auiAliasID;
        iValue = aiAliasCollectionIndex;
    }
}

void PackageTarget::SetTargInterruptData(PACK_INTERRUPT_TARGET aeTarg) {
    if (eTargType == 5)
        iRefHandle = aeTarg;
}

void PackageTarget::SetTargValue(int aiValue) {
    iValue = aiValue;
}

void PackageTarget::SetTargLinkedRefKeyword(BGSKeyword *apKeyword) {
    if (eTargType == 3)
        pObject = apKeyword;
}

void PackageTarget::SetTargKeyword(BGSKeyword *apKeyword) {
    if (eTargType == 7)
        pObject = apKeyword;
}

void PackageTarget::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(reinterpret_cast<bool *>(this), 1);
    apLoadGameBuffer->LoadData(&iValue, 4);
    switch (eTargType) {
    case 0: {
        BSPointerHandle<TESObjectREFR> href;
        apLoadGameBuffer->LoadFormID(href);
        iRefHandle = href;
        break;
    }
    case 1:
    case 3:
    case 7: {
        unsigned int iformID = 0;
        apLoadGameBuffer->LoadFormID(iformID);
        pObject = TESForm::GetFormByNumericID(iformID);
        break;
    }
    case 2:
    case 4:
    case 5:
    case 8:
        apLoadGameBuffer->LoadData(&iRefHandle, 4);
        break;
    }
}
