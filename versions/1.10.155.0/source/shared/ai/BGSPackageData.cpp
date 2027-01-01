#include <string.h>
#include "bscore/bsstring.h"
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bssystem/bsfixedstring.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/ai/bgsaiworldlocation.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/bgspackagedata.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/packagelocation.h"
#include "shared/ai/packagetarget.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern BSFixedString kPackageDataLocationWrapperTypeName;

const BSFixedString kPackageDataRefTypeName("Ref");
const BSFixedString kPackageDataFloatTypeName("Float");
const BSFixedString kPackageDataBoolTypeName("Bool");
const BSFixedString kPackageDataIntTypeName("Int");
const BSFixedString kPackageDataLocationTypeName("Location");
const BSFixedString kPackageDataTargetSelectorTypeName("TargetSelector");

BGSPackageDataValidationContext::BGSPackageDataValidationContext(TESObjectREFR &arUser, const TESQuest *apQuest) : rUser(arUser),
    pQuest(apQuest) {
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,
    5> > BGSPackageDataRefOLD::GetRefOrContainer(AITargetContext &arAITargetContext) const {
    return Data;
}

unsigned int BGSPackageDataRefOLD::GetAcquireType() const {
    return 1;
}

bool BGSPackageDataRefOLD::GetHasFurtherTargets() const {
    return false;
}

void BGSPackageDataRefOLD::AdvanceToNextTarget() {
}

int BGSPackageDataRefOLD::GetCount() const {
    return 1;
}

void BGSPackageDataRefOLD::InternalLoad(TESFile *apFile) {
    if (apFile->GetTESChunk() == CNAM_ID) {
        unsigned int referenceID;
        ourMemset(&referenceID, 0, 4);
        apFile->GetChunkData(&referenceID, 4);
        apFile->NextChunk();
        Data.SetViaFormIDAndConvertLater(referenceID);
    }
}

void BGSPackageDataRefOLD::InitItem(TESForm *apForm) {
    TESForm *pform = TESForm::GetFormByNumericID(Data);
    if (pform) {
        TESObjectREFR *pref = pform->IsReference();
        if (pref) {
            if (pref->QRefCount()) {
                BSPointerHandle<TESObjectREFR> out = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(pref);
                Data = out;
                return;
            }
        }
    }
    Data = BSUntypedPointerHandle<>::hNull;
}

const IAIWorldLocation *BGSPackageDataLocation::AllocateLocation(AIWorldLocationContext &arContext) const {
    return Pointer ? Pointer->AllocateLocation(arContext) : 0;
}

const PackageLocation *BGSPackageDataLocation::GetAsPackageLocation() const {
    return Pointer ? Pointer->GetAsPackageLocation() : 0;
}

bool BGSPackageDataLocation::IsRefAtLocation(AIWorldLocationContext &arUser, TESObjectREFR *apThatRef) const {
    bool bResult = false;
    if (Pointer) {
        const PackageLocation *ploc = Pointer->GetAsPackageLocation();
        if (ploc)
            bResult = const_cast<PackageLocation *>(ploc)->IsRefAtLocation(arUser, apThatRef);
    }
    return bResult;
}

bool BGSPackageDataLocation::QIsCurrLoc() const {
    return Pointer->GetLocType() == PLT_CURRLOC;
}

BGSPackageDataLocationWrapper::BGSPackageDataLocationWrapper() : pLocation(0) {}

BGSPackageDataLocationWrapper::BGSPackageDataLocationWrapper(const IAIWorldLocation *apLocation) {
    pLocation = apLocation;
}

void BGSPackageDataLocationWrapper::InitItem(TESForm *) {
}

void BGSPackageDataLocationWrapper::Load(TESFile *) {
}

bool BGSPackageDataLocationWrapper::Compare(const IPackageData *) const {
    return true;
}

bool BGSPackageDataLocationWrapper::Validate(BGSPackageDataValidationContext &) const {
    return true;
}

void BGSPackageDataLocationWrapper::RemapInterruptData(PACK_INTERRUPT_TARGET, PACK_INTERRUPT_LOCATION, BSPointerHandle<TESObjectREFR,
    BSUntypedPointerHandle<21, 5> >) {
}

void BGSPackageDataLocationWrapper::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    BGSAIWorldLocation::SaveLocation(pLocation, apSaveGameBuffer);
}

void BGSPackageDataLocationWrapper::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    pLocation = BGSAIWorldLocation::LoadLocation(apLoadGameBuffer);
}

void BGSPackageDataLocationWrapper::InitLoadGame(BGSLoadFormBuffer *) {
}

void BGSPackageDataLocationWrapper::GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &arStringT, TESForm *apForm) const {
    arStringT.SPrintF("Wrapped location: %s", pLocation->QType().QString());
}

const BSFixedString &BGSPackageDataLocationWrapper::QType() const {
    return kPackageDataLocationWrapperTypeName;
}

const IAIWorldLocation *BGSPackageDataLocationWrapper::AllocateLocation(AIWorldLocationContext &) const {
    return const_cast<IAIWorldLocation *>(pLocation)->Clone();
}

bool BGSPackageDataLocationWrapper::IsRefAtLocation(AIWorldLocationContext &, TESObjectREFR *apThatRef) const {
    if (pLocation)
        return const_cast<IAIWorldLocation *>(pLocation)->IsRefAt(apThatRef);
    return false;
}

const PackageLocation *BGSPackageDataLocationWrapper::GetAsPackageLocation() const {
    return 0;
}

const BSFixedString &BGSPackageDataLocationWrapper::QTypeS() {
    return kPackageDataLocationWrapperTypeName;
}

void BGSPackageDataFloat::GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &arBuf, TESForm *) const {
    arBuf.SPrintF("%f", Data);
}

void BGSPackageDataFloat::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveData(&Data, 4, 0);
}

void BGSPackageDataFloat::InitLoadGame(BGSLoadFormBuffer *) {
}

void BGSPackageDataInt::GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &arBuf, TESForm *) const {
    arBuf.SPrintF("%d", Data);
}

void BGSPackageDataInt::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveData(&Data, 4, 0);
}

void BGSPackageDataInt::InitLoadGame(BGSLoadFormBuffer *) {
}

void BGSPackageDataBool::GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &arStringT, TESForm *apForm) const {
    arStringT.Set(QData() ? "True" : "False", 0);
}

bool BGSPackageDataBool::Validate(BGSPackageDataValidationContext &) const {
    return true;
}

const BSFixedString &BGSPackageDataBool::QType() const {
    return kPackageDataBoolTypeName;
}

void BGSPackageDataBool::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    unsigned char v = QData();
    apLoadGameBuffer->LoadData(&v, 1);
    SetData(v ? true : false);
}

void BGSPackageDataBool::InitLoadGame(BGSLoadFormBuffer *) {
}

void BGSPackageDataLocation::GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &arBuf, TESForm *apParentForm) const {
    if (Pointer)
        Pointer->GetDescription(arBuf, apParentForm);
}

void BGSPackageDataLocation::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    Pointer->SaveGame(apSaveGameBuffer);
}

void BGSPackageDataLocation::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Pointer->LoadGame(apLoadGameBuffer);
}

void BGSPackageDataLocation::InitLoadGame(BGSLoadFormBuffer *) {
}

void BGSPackageDataTargetSelector::GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &arBuf, TESForm *apParentForm) const {
    if (Pointer)
        Pointer->GetDescription(arBuf, apParentForm);
}

void BGSPackageDataTargetSelector::SaveGame(BGSSaveFormBuffer *) const {
}

void BGSPackageDataTargetSelector::LoadGame(BGSLoadFormBuffer *) {
}

void BGSPackageDataTargetSelector::InitLoadGame(BGSLoadFormBuffer *) {
}
