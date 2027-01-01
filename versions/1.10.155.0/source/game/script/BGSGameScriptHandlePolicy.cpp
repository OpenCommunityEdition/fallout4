#include "bscore/bscoretypes.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsscript/bsscriptobject.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/magic/activeeffect.h"
#include "game/script/bgsgamescripthandlepolicy.h"
#include "game/script/bgsgamescripthandlepolicy.local.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace GameScript { namespace { bool PersistObject(unsigned __int64); } }
namespace GameScript { namespace { bool ReleaseObject(unsigned __int64); } }
namespace GameScript { bool WriteFormIDToSave(BSStorage &, unsigned int); }
namespace GameScript { bool ReadFormIDFromSaveNoRemap(const BSStorage &, unsigned int &); }

namespace GameScript { namespace {

unsigned short GetType(unsigned __int64 ahHandle) {
    return ahHandle >> 48;
}

BGSBaseAlias *GetAlias(unsigned short ausAliasID, unsigned int auiFormID) {
    TESForm *pFormByNumericID = TESForm::GetFormByNumericID(auiFormID);
    if (pFormByNumericID && pFormByNumericID->GetFormTypeAsChar() == 80 && ausAliasID != 0xFFFF)
        return static_cast<TESQuest *>(pFormByNumericID)->GetAlias(ausAliasID);
    return 0;
}

FindBaseObjVisitor::FindBaseObjVisitor(unsigned short ausTargetInventoryID) : pFoundObj(0), pCurrentObj(0),
                                       usTargetInventoryID(ausTargetInventoryID) {}

TESForm *FindBaseObjVisitor::QFoundObj() const {
    return pFoundObj;
}

BSContainer::ForEachResult FindBaseObjVisitor::operator()(const BGSInventoryItem &arItem) {
    pCurrentObj = arItem.QObject();
    arItem.ForEachExtraList(*this);
    return static_cast<BSContainer::ForEachResult>(!pFoundObj);
}

BSContainer::ForEachResult FindBaseObjVisitor::operator()(const ExtraDataList &arItem) {
    unsigned short usValue = 0;
    unsigned int uiValue = 0;
    arItem.GetUniqueID(usValue, uiValue);
    if (usValue == usTargetInventoryID)
        pFoundObj = pCurrentObj;
    return static_cast<BSContainer::ForEachResult>(!pFoundObj);
}

FindRefrObjVisitor::FindRefrObjVisitor(unsigned short ausTargetInventoryID) : pFoundRef(0), eResult(BSContainer::Continue),
                                       usTargetInventoryID(ausTargetInventoryID) {}

TESObjectREFR *FindRefrObjVisitor::QFoundObj() const {
    return pFoundRef;
}

FindUniqueIDVisitor::FindUniqueIDVisitor(const TESObjectREFR *apRefr) : pRefr(apRefr), eResult(BSContainer::Continue), usUniqueID(0) {}

unsigned short FindUniqueIDVisitor::QFoundID() const {
    return usUniqueID;
}

AddUniqueIDVisitor::AddUniqueIDVisitor(const TESObjectREFR *apRefr, unsigned short ausNewUniqueID, unsigned int auiNewBaseID) :
                                       pRefr(apRefr), uiNewBaseID(auiNewBaseID), usNewUniqueID(ausNewUniqueID), bSuccess(false) {}

bool AddUniqueIDVisitor::QSuccess() const {
    return bSuccess;
}

bool IsAliasType(unsigned int auiTypeID) {
    return (auiTypeID - 160 <= 2 || auiTypeID == 165) ? true : false;
}

bool IsActiveEffectType(unsigned int auiTypeID) {
    return (auiTypeID == 163) ? true : false;
}

bool IsInputEnableLayerType(unsigned int auiTypeID) {
    return (auiTypeID == 164) ? true : false;
}

bool IsFormType(unsigned int auiTypeID) {
    return auiTypeID - 160 > 5;
}

bool FindInputLayerByID(const BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> &apCurLayer, unsigned int auiLayerID) {
    return apCurLayer && apCurLayer->QLayerID() == auiLayerID;
}

HandlePromoteFunctor::HandlePromoteFunctor() {}

BSContainer::ForEachResult HandlePromoteFunctor::operator()(unsigned __int64 akHandle, bool abWantPersist, bool &arbShouldDelete) {
    if (abWantPersist)
        arbShouldDelete = PersistObject(akHandle);
    else
        arbShouldDelete = ReleaseObject(akHandle);
    return BSContainer::Continue;
}

MergeHandlePromoteFunctor::MergeHandlePromoteFunctor(BSTHashMap<unsigned __int64, bool, BSTDefaultScatterTable> &arDest) : rDest(arDest) {}

FindActiveEffectFunctor::FindActiveEffectFunctor(unsigned short ausEffectID) : usEffectID(ausEffectID) {
    spEffect = 0;
}

}}  // namespace GameScript

namespace GameScript {

unsigned __int64 HandlePolicy::EmptyHandle() const {
    return 0xFFFF00000000;
}

bool HandlePolicy::HasParent(unsigned __int64 ahChildHandle) const {
    return HandleIsType(64, ahChildHandle);
}

unsigned __int64 HandlePolicy::GetHandleForFormID(unsigned int auiFormID) {
    return auiFormID | 0xFFFF00000000;
}

unsigned __int64 HandlePolicy::GetHandleForInputEnableLayerID(unsigned int auiLayerID) {
    return auiLayerID | 0x3000000000000;
}

BaseHandleReaderWriter::BaseHandleReaderWriter(const BSScript::IObjectHandlePolicy &aHandlePolicy) : TheHandlePolicy(aHandlePolicy) {}

unsigned short BaseHandleReaderWriter::GetHandleVersion() const {
    return 2;
}

bool BaseHandleReaderWriter::ReadHandle(const BSStorage &aStorage, unsigned __int64 &arObjHandle) const {
    unsigned __int64 uiEmptyHandle = TheHandlePolicy.EmptyHandle();
    unsigned __int64 uiValue = uiEmptyHandle;
    bool bReadHandleNoRemap = ReadHandleNoRemap(aStorage, uiValue);
    unsigned __int64 uiSaveRemappedHandle = TheHandlePolicy.GetSaveRemappedHandle(uiValue);
    arObjHandle = uiSaveRemappedHandle;
    if (uiSaveRemappedHandle == uiEmptyHandle)
        arObjHandle = uiValue;
    return bReadHandleNoRemap;
}

bool SaveFileHandleReaderWriter::WriteFormID(BSStorage &arkStorage, unsigned int auiFormID) const {
    return WriteFormIDToSave(arkStorage, auiFormID);
}

bool SaveFileHandleReaderWriter::ReadFormID(const BSStorage &arkStorage, unsigned int &aruiFormID) const {
    return ReadFormIDFromSaveNoRemap(arkStorage, aruiFormID);
}

}  // namespace GameScript
