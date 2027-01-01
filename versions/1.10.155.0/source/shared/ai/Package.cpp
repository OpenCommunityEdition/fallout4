#include <math.h>
#include "bscore/bscoretypes.h"
#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/custompackages/guardpackage.h"
#include "game/ai/processlists.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "shared/ai/package.h"
#include "shared/ai/package.local.h"
#include "shared/ai/packagedata.h"
#include "shared/ai/packagedatacustom.h"
#include "shared/ai/packagedataescort.h"
#include "shared/ai/packagedatafollow.h"
#include "shared/ai/packagedatapatrol.h"
#include "shared/ai/packagedatauseweapon.h"
#include "shared/ai/packagedefs.h"
#include "shared/ai/packageeventaction.h"
#include "shared/ai/packagelocation.h"
#include "shared/ai/packageschedule.h"
#include "shared/ai/packagetarget.h"
#include "shared/ai/tescondition.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsidlecollection.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

extern const char *PackageTypeNames[45];
extern SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation;
extern BGSSaveLoadGame *pSaveLoadGame;

SettingT<GameSettingCollection> fTargetSearchRadius("fTargetSearchRadius", 20000.0f);

PackageCreator::PackageCreator() {
    IFormFactory::RegisterFormFactory(82, this);
}

PackageCreator::~PackageCreator() {
    IFormFactory::UnregisterFormFactory(82);
}

const char *PackageCreator::GetFormName() const {
    return "Package";
}

ENUM_FORM_ID PackageCreator::GetFormID() const {
    return PACK_ID;
}

OBJECT_TYPE PackageCreator::GetObjectType() const {
    return OBJECT_PACKAGE;
}

OBJECT_CATEGORY_TYPE PackageCreator::GetObjectCategory() const {
    return CATEGORY_CHARACTER;
}

const char *PackageCreator::GetObjectName() const {
    return "Package";
}

namespace {

PackageCreator sPackageFactory;

}  // namespace

SettingT<GameSettingCollection> sCrimeTypeSteal("sCrimeTypeSteal", "Steal");
SettingT<GameSettingCollection> sCrimeTypePickpocket("sCrimeTypePickpocket", "Pickpocket");
SettingT<GameSettingCollection> sCrimeTypeTrespass("sCrimeTypeTrespass", "Trespass");
SettingT<GameSettingCollection> sCrimeTypeAttack("sCrimeTypeAttack", "Attack");
SettingT<GameSettingCollection> sCrimeTypeMurder("sCrimeTypeMurder", "Murder");
SettingT<GameSettingCollection> sCrimeTypeEscape("sCrimeTypeEscape", "Escape Jail");

TESPackage::~TESPackage() {
    if (!TESDataHandler::QInstance().GetClearingData()) {
        ++uiRefCount;
        if (pSaveLoadGame->GetSaveGameLoading() || PackData.cPackType != 26)
            ProcessLists::QInstance().NullOutActorsPackage(this);
        --uiRefCount;
    }
    if (TESDataHandler::QInstance().IsFormIDCreated(GetFormID()))
        PackData.iPackFlags &= ~0x800;
    TESPackage::ClearData();
}

void TESPackage::ClearData() {
    delete pPackLoc;
    PackageTarget *pPackTarg2 = pPackTarg;
    delete pPackTarg2;
    delete pIdleCollection;
    delete pPackData;
    packConditions.ClearAllConditionItems();
    TESForm::ClearData();
}

void TESPackage::SetUnlockDoorsAtStart(bool abVal) {
    if (abVal)
        PackData.iPackFlags |= 0x40;
    else
        PackData.iPackFlags &= ~0x40;
}

void TESPackage::SetUnlockDoorsAtEnd(bool abVal) {
    if (abVal)
        PackData.iPackFlags |= 0x80;
    else
        PackData.iPackFlags &= ~0x80;
}

bool TESPackage::GetOncePerDay() {
    return PackData.iPackFlags >> 10 & 1 ? true : false;
}

void TESPackage::SetOncePerDay(bool abVal) {
    if (abVal)
        PackData.iPackFlags |= 0x400;
    else
        PackData.iPackFlags &= ~0x400;
}

void TESPackage::SetPackageLocation(const PackageLocation *apPackLoc) {
    if (apPackLoc) {
        if (!pPackLoc)
            pPackLoc = new PackageLocation;
        pPackLoc->Copy(apPackLoc, false);
    } else {
        PackageLocation *member = pPackLoc;
        if (member)
            delete member;
        pPackLoc = 0;
    }
}

bool TESPackage::GetAcquireRadius(Actor *apActor, float &afResult) {
    afResult = 0.0f;
    if (PackData.cPackType == 12) {
        afResult = GetLocationRadius(apActor);
        return true;
    }
    return false;
}

int TESPackage::GetInitialTargetCount() {
    PackageTarget *ptarget = GetPackageTarget();
    if (!ptarget)
        return 0;
    if (!ptarget->GetTargType() || ptarget->GetTargType() == PTT_LINKEDREF || ptarget->GetTargType() == PTT_SELF)
        return 1;
    int count = ptarget->GetTargValue();
    if (count > 0)
        return count;
    if (ePROCEDURE_TYPE == PACKAGE_PROCEDURE_USEITEMAT)
        return 1;
    if (ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_ACTIVATE || ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_ACQUIRE
        || ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_ACQUIRE_GENERIC)
        return 0x7FFFFFFF;
    return 0;
}

TESUseWeaponPackageData *TESPackage::GetOrCreateUseWeaponPackageData() {
    TESPackageData *data = pPackData;
    if (!data) {
        data = new TESUseWeaponPackageData;
        pPackData = data;
    }
    return static_cast<TESUseWeaponPackageData *>(data);
}

TESPatrolPackageData *TESPackage::GetOrCreatePatrolPackageData() {
    TESPackageData *data = pPackData;
    if (!data) {
        data = new TESPatrolPackageData;
        pPackData = data;
    }
    return static_cast<TESPatrolPackageData *>(data);
}

TESEscortPackageData *TESPackage::GetOrCreateEscortPackageData() {
    TESPackageData *pPackageData = pPackData;
    if (!pPackageData) {
        pPackageData = new TESEscortPackageData;
        pPackData = pPackageData;
    }
    return static_cast<TESEscortPackageData *>(pPackageData);
}

PackageLocation *TESPackage::GetPackageSearchLocation() {
    switch (PackData.cPackType) {
    case '\0':
    case 12:
    case 17:
    case 28:
        return pPackLoc;
    case 2:
    case 3:
    case 8:
    case 16: {
        PackageLocation *psecLoc = GetPackageSecondLocation();
        if (psecLoc && psecLoc->GetLocType() == PLT_FIRSTLOC)
            return pPackLoc;
        return GetPackageSecondLocation();
    }
    }
    return 0;
}

void TESPackage::SetPackageTarget(PackageTarget *apPackTarg) {
    if (apPackTarg) {
        if (!pPackTarg)
            pPackTarg = new PackageTarget;
        pPackTarg->Copy(apPackTarg);
    } else {
        PackageTarget *pPackTarg2 = pPackTarg;
        delete pPackTarg2;
        pPackTarg = 0;
    }
}

void TESPackage::SetPackageIdles(BGSIdleCollection *apIdles) {
    if (apIdles) {
        if (!pIdleCollection)
            pIdleCollection = new BGSIdleCollection;
        pIdleCollection->CopyComponent(apIdles);
    } else {
        BGSIdleCollection *old = pIdleCollection;
        if (old)
            delete old;
        pIdleCollection = 0;
    }
}

void TESPackage::SetPackageSchedule(PackageSchedule *apPackSched) {
    if (apPackSched) {
        packSched.Copy(apPackSched);
    } else {
        PackageSchedule temp;
        packSched.Copy(&temp);
    }
}

void TESPackage::SetPackageConditions(TESCondition *apPackCond) {
    if (apPackCond) {
        packConditions.Copy(apPackCond, 0);
    } else {
        TESCondition temp;
        packConditions.Copy(&temp, 0);
    }
}

bool TESPackage::GetIsCreated() const {
    return PackData.iPackFlags >> 11 & 1 ? true : false;
}

void TESPackage::SetIsCreated(bool abVal) {
    if (TESDataHandler::QInstance().IsFormIDCreated(GetFormID())) {
        if (abVal)
            PackData.iPackFlags |= 0x800;
        else
            PackData.iPackFlags &= ~0x800;
    }
}

bool TESPackage::GetLoadIntoFurniture() const {
    return (PackData.iPackFlags & 0x1000) ? false : true;
}

void TESPackage::SetLoadIntoFurniture(bool abVal) {
    if (abVal)
        PackData.iPackFlags &= ~0x1000;
    else
        PackData.iPackFlags |= 0x1000;
}

bool TESPackage::IsScriptPackage() {
    return PackData.iPackFlags >> 14 & 1 ? true : false;
}

void TESPackage::SetScriptPackage(bool abVal) {
    if (abVal)
        PackData.iPackFlags |= 0x4000;
    else
        PackData.iPackFlags &= ~0x4000;
}

bool TESPackage::IsNeverToRun() {
    return PackData.iPackFlags >> 15 & 1 ? true : false;
}

void TESPackage::SetWaiting(bool abVal) {
    if (abVal) {
        PackData.iPackFlags |= 0x10000;
        if (!TESDataHandler::QInstance().IsFormIDCreated(GetFormID()))
            AddChange(0x40000000);
    } else {
        PackData.iPackFlags &= ~0x10000;
        if (!TESDataHandler::QInstance().IsFormIDCreated(GetFormID()))
            RemoveChange(0x40000000);
    }
}

TESObjectCELL *TESPackage::GetSearchLocationCell(Actor *apActor) {
    if (GetPackageSearchLocation() == pPackLoc)
        return GetLocationCell(apActor);
    return GetSecondLocationCell(apActor);
}

const NiPoint3 TESPackage::GetSearchLocationCoord(Actor *apActor) {
    return *(GetPackageSearchLocation() == pPackLoc ? &GetLocationCoord(apActor) : &GetSecondLocationCoord(apActor));
}

const TESUseWeaponPackageData *TESPackage::GetUseWeaponPackageData() const {
    return static_cast<const TESUseWeaponPackageData *>(PackData.cPackType == 16 ? pPackData : 0);
}

const TESPatrolPackageData *TESPackage::GetPatrolPackageData() const {
    return static_cast<const TESPatrolPackageData *>(PackData.cPackType == '\r' ? pPackData : 0);
}

const TESFollowPackageData *TESPackage::GetFollowPackageData() const {
    return static_cast<const TESFollowPackageData *>(PackData.cPackType == 1 ? pPackData : 0);
}

const GuardPackageData *TESPackage::GetGuardPackageData() const {
    return static_cast<const GuardPackageData *>(PackData.cPackType == 14 ? pPackData : 0);
}

const TESEscortPackageData *TESPackage::GetEscortPackageData() const {
    return static_cast<const TESEscortPackageData *>(PackData.cPackType == 2 ? pPackData : 0);
}

bool TESPackage::IsTargetAtLocation(Actor *apActor, int aiExtraRadius) {
    if (!apActor)
        return false;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptargref(apActor->GetCurrentTarget());
    TESObjectREFR *pRef = sptargref;
    if (!pRef)
        return false;
    TESWorldSpace *ptargworld = pRef->GetWorldSpace();
    TESObjectCELL *plocintcell = pRef->GetParentCell();
    if (plocintcell && !plocintcell->GetInterior())
        plocintcell = 0;
    TESWorldSpace *plocworld = GetLocationWorld(apActor);
    TESObjectCELL *ptargintcell = GetLocationCell(apActor);
    if (ptargintcell && !ptargintcell->GetInterior())
        ptargintcell = 0;
    if (ptargintcell) {
        if (ptargintcell != plocintcell)
            return false;
    } else if (plocintcell || plocworld != ptargworld)
        return false;
    PackageLocation *pLoc = GetPackageLocation();
    bool btriggered = false;
    if (pLoc && pLoc->IsRefAtLocationTrigger(apActor, pRef, btriggered))
        return btriggered;
    unsigned int iradius = GetLocationRadius(apActor);
    bool bGoodPt = !iradius && pLoc;
    if (bGoodPt) {
        TESObjectREFR *plocRef = GetLocationReference(apActor);
        if (plocRef)
            iradius = static_cast<int>(plocRef->GetModelBoundSize());
    }
    float fradius = static_cast<int>(iradius) > 0 ? static_cast<int>(iradius) : fAIDistanceRadiusMinLocation.uValue.f;
    bool bresult = false;
    if (GetLocationCoord(apActor).CloseEnoughXY(pRef->GetLocationOnReference(), fradius))
        bresult = true;
    return bresult;
}

int TESPackage::GetEscortFollowDistance() {
    if (PackData.cPackType != 2)
        return 256;
    return static_cast<TESEscortPackageData *>(pPackData)->iFollowPackRadius;
}

bool TESPackage::IsInterruptPackage() {
    bool bflag = false;
    switch (PackData.cPackType) {
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 27:
    case 28:
    case 29:
    case 31:
    case ' ':
    case '!':
    case '"':
    case '#':
    case '$':
    case '%':
    case '&':
        bflag = true;
        break;
    case 26:
    case 30:
        break;
    }
    return bflag;
}

void TESPackage::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    if (!TESDataHandler::QInstance().IsFormIDCreated(GetFormID()))
        return;
    apSaveGameBuffer->SaveDataEndian(&PackData, 12, 1, 0);
    char csavedDataFlags = '\0';
    if (pPackLoc)
        csavedDataFlags = 1;
    if (pPackTarg)
        csavedDataFlags |= 2;
    if (pPackData)
        csavedDataFlags |= 4;
    if (1 > 8)
        apSaveGameBuffer->SaveDataEndian(&csavedDataFlags, 1, 1, 0);
    else
        apSaveGameBuffer->SaveData(&csavedDataFlags, 1, 0);
    if (pPackLoc)
        pPackLoc->SaveGame(apSaveGameBuffer);
    if (pPackTarg)
        pPackTarg->SaveGame(apSaveGameBuffer);
    if (pPackData)
        pPackData->SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(reinterpret_cast<const hkVector4f *>(&ePROCEDURE_TYPE), 4, 0);
}

bool TestHour(float aftime, int aiduration, float afcurrenttime) {
    float frealendtime = aftime + aiduration * (1.0f / 60.0f);
    if (afcurrenttime == aftime)
        return true;
    if (frealendtime >= 24.0f) {
        if (afcurrenttime > aftime || afcurrenttime < frealendtime - 24.0f) {
            if (afcurrenttime < frealendtime)
                return true;
        }
    } else if (afcurrenttime > aftime && afcurrenttime < frealendtime)
        return true;
    return false;
}

void TESPackage::SetOwnerQuest(TESQuest *apQuest) {
    pOwnerQuest = apQuest;
}

PACK_INTERRUPT_OVERRIDES TESPackage::QInterruptOverrideType() const {
    return static_cast<PACK_INTERRUPT_OVERRIDES>(PackData.cInterruptOverrideType);
}

void TESPackage::SetInterruptOverrideType(PACK_INTERRUPT_OVERRIDES aeOverride) {
    PackData.cInterruptOverrideType = aeOverride;
}

PACK_MAX_SPEED TESPackage::QMaxSpeed() const {
    return static_cast<PACK_MAX_SPEED>(PackData.ucMaxSpeed);
}

void TESPackage::SetMaxSpeed(PACK_MAX_SPEED aeSpeed) {
    PackData.ucMaxSpeed = aeSpeed;
}

TESTopicInfo *TESPackage::GetOnBeginTopicInfo(TESObjectREFR *apSpeaker) const {
    return OnBegin.GetTopicInfo(apSpeaker);
}

TESTopicInfo *TESPackage::GetOnEndTopicInfo(TESObjectREFR *apSpeaker) const {
    return OnEnd.GetTopicInfo(apSpeaker);
}

TESTopicInfo *TESPackage::GetOnChangeTopicInfo(TESObjectREFR *apSpeaker) const {
    return OnChange.GetTopicInfo(apSpeaker);
}

const char *TESPackage::GetObjectTypeName() const {
    return PackageTypeNames[PackData.cPackType];
}

TESCustomPackageData *TESPackage::GetCustomPackageData() const {
    if (PackData.cPackType != 18 && PackData.cPackType != 19)
        return 0;
    return static_cast<TESCustomPackageData *>(pPackData);
}

void TESPackage::RebuildProcedureTypeIfNecessary(TESObjectREFR *apLinkedRef) {
    if (ePROCEDURE_TYPE == PACKAGE_PROCEDURE_NONE)
        CalculateProcedureType(apLinkedRef);
}

BSContainer::ForEachResult GetObjectbyPackObjTypeFunctor::operator()(const BGSInventoryItem &arItem) {
    if (TESPackage::FormMatchesPackageObjectType(arItem.QObject(), ePackObjType)) {
        pFoundObj = arItem.QObject();
        uiCount = arItem.SumStackCounts();
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
