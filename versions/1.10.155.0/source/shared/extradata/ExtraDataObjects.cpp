#include <math.h>
#include <string.h>
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/actorpackagedata.h"
#include "game/ai/actorvaluestorage.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/ai/refrinteraction.h"
#include "game/magic/magiccaster.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgsloadgamesubbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedatapatrol.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/extradata/extradataobjects.local.h"
#include "shared/extradata/mapmarkerdata.h"
#include "shared/extradata/teleportdata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/alchemyitem.h"
#include "shared/misc/bgsanimationsequencer.h"
#include "shared/misc/ragdolldata.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/world/tesland.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"

extern BGSDefaultObject WorkshopAcousticSpaceKeyword_DO;
extern BGSDefaultObject WorkshopStackedItemParentObject;
extern SettingT<GameSettingCollection> *pLevCreaModMult[4];
namespace PowerArmor { void LoadGame(Actor &arWearer); }
extern SettingT<INISettingCollection> uiAnimationVariableCacheSizeS;
extern SettingT<GameSettingCollection> fLeveledLockMult;
extern SettingT<GameSettingCollection> iLockLevelMaxImpossible;
extern SettingT<GameSettingCollection> iLockLevelMaxAverage;
extern SettingT<GameSettingCollection> iLockLevelMaxBarred;
extern SettingT<GameSettingCollection> iLockLevelMaxChained;
extern SettingT<GameSettingCollection> iLockLevelMaxEasy;
extern SettingT<GameSettingCollection> iLockLevelMaxHard;
extern SettingT<GameSettingCollection> iLockLevelMaxInaccessible;
extern SettingT<GameSettingCollection> iLockLevelMaxTerminal;
extern SettingT<GameSettingCollection> iLockLevelMaxVeryHard;
extern BSFixedString DestructionNodeNameSC;

SettingT<GameSettingCollection> fRefTranslationAlmostDonePercentSC("fRefTranslationAlmostDonePercent", 0.9f);
SettingT<GameSettingCollection> fLeveledLockMult("fLeveledLockMult", 1.5f);

namespace {

AliasInstanceDataTranslator::AliasInstanceDataTranslator(TESObjectREFRDef::IAliasFunctor &arkFunctor) : rkFunctor(arkFunctor) {}

BSContainer::ForEachResult AliasInstanceDataTranslator::operator()(const BGSRefAliasInstanceData &arData) const {
    if (arData.pAlias)
        return rkFunctor(*arData.pAlias);
    return BSContainer::Continue;
}

}  // namespace

ExtraCulledBone::~ExtraCulledBone() {
}

LOCK_LEVEL REFR_LOCK::GetLockLevel(TESObjectREFR *apOwner) const {
    int ilevel = cBaseLevel;
    if (static_cast<unsigned char>(ilevel) != iLockLevelMaxImpossible.uValue.b && cFlags & 4) {
        unsigned short level = apOwner ? apOwner->GetCalcLevel(false) : pPlayer->GetLevel();
        ilevel += static_cast<int>(fLeveledLockMult.uValue.f) * level;
        if (ilevel > 99)
            ilevel = 99;
    }
    return NumericValueToEnum(ilevel);
}

int REFR_LOCK::GetLevel(TESObjectREFR *apOwner) const {
    int ilevel = cBaseLevel;
    if (static_cast<unsigned char>(ilevel) != iLockLevelMaxImpossible.uValue.b && cFlags & 4) {
        unsigned short referenceLevel;
        if (apOwner)
            referenceLevel = apOwner->GetCalcLevel(false);
        else
            referenceLevel = pPlayer->GetLevel();
        ilevel += static_cast<int>(fLeveledLockMult.uValue.f) * referenceLevel;
        if (ilevel > 99)
            ilevel = 99;
    }
    return ilevel;
}

void REFR_LOCK::SetLocked(bool abLocked) {
    if (abLocked) {
        cFlags |= 1;
    } else {
        cFlags &= ~0x1;
        uiNumTries = 0;
    }
}

SettingT<GameSettingCollection> sLockLevelNameEasy("sLockLevelNameEasy", "Easy");
SettingT<GameSettingCollection> sLockLevelNameAverage("sLockLevelNameAverage", "Average");
SettingT<GameSettingCollection> sLockLevelNameHard("sLockLevelNameHard", "Hard");
SettingT<GameSettingCollection> sLockLevelNameVeryHard("sLockLevelNameVeryHard", "Very Hard");
SettingT<GameSettingCollection> sLockLevelNameTerminal("sLockLevelNameTerminal", "Requires Terminal");
SettingT<GameSettingCollection> sLockLevelNameInaccessible("sLockLevelNameinaccessible", "Inaccessible");
SettingT<GameSettingCollection> sLockLevelNameImpossible("sLockLevelNameImpossible", "Requires Key");
SettingT<GameSettingCollection> sLockLevelNameBarred("sLockLevelNameBarred", "Barred");
SettingT<GameSettingCollection> sLockLevelNameChained("sLockLevelNameChained", "Chained");
SettingT<GameSettingCollection> iLockLevelMaxEasy("iLockLevelMaxEasy", 25);
SettingT<GameSettingCollection> iLockLevelMaxAverage("iLockLevelMaxAverage", 50);
SettingT<GameSettingCollection> iLockLevelMaxHard("iLockLevelMaxHard", 75);
SettingT<GameSettingCollection> iLockLevelMaxVeryHard("iLockLevelMaxVeryHard", 100);
SettingT<GameSettingCollection> iLockLevelMaxBarred("iLockLevelMaxBarred", 251);
SettingT<GameSettingCollection> iLockLevelMaxChained("iLockLevelMaxChained", 252);
SettingT<GameSettingCollection> iLockLevelMaxTerminal("iLockLevelMaxTerminal", 253);
SettingT<GameSettingCollection> iLockLevelMaxInaccessible("iLockLevelMaxInaccessible", 254);
SettingT<GameSettingCollection> iLockLevelMaxImpossible("iLockLevelMaxImpossible", 255);

bool REFR_LOCK::IsBroken() const {
    float fhasPerk = 0.0f;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::IGNORE_BROKEN_LOCK, pPlayer, &fhasPerk);
    return uiNumTries >= (fhasPerk != 0.0f ? 2 : 1);
}

bool REFR_LOCK::IsInaccessible(LOCK_LEVEL aeLevel) {
    if (!(aeLevel - 5 & 0xFFFFFFFC)) {
        if (aeLevel != LL_TERMINAL)
            return true;
    }
    return false;
}

LOCK_LEVEL REFR_LOCK::NumericValueToEnum(int aiVal) {
    if (aiVal <= iLockLevelMaxEasy.uValue.i)
        return LL_EASY;
    if (aiVal <= iLockLevelMaxAverage.uValue.i)
        return LL_AVERAGE;
    if (aiVal <= iLockLevelMaxHard.uValue.i)
        return LL_HARD;
    if (aiVal <= iLockLevelMaxVeryHard.uValue.i)
        return LL_VERYHARD;
    if (aiVal <= iLockLevelMaxBarred.uValue.i)
        return LL_BARRED;
    if (aiVal <= iLockLevelMaxChained.uValue.i)
        return LL_CHAINED;
    if (aiVal <= iLockLevelMaxTerminal.uValue.i)
        return LL_TERMINAL;
    return static_cast<LOCK_LEVEL>(aiVal <= iLockLevelMaxInaccessible.uValue.i ? 5 : 4);
}

ExtraLock::~ExtraLock() {
    REFR_LOCK *data = pLock;
    MemoryManager::Instance().Deallocate(data);
}

ExtraPackageData::~ExtraPackageData() {
    ActorPackageData *packageData = pActorPackageData;
    if (packageData)
        delete packageData;
}

ExtraGuardedRefData::~ExtraGuardedRefData() {
}

bool ExtraGuardedRefData::IsEmpty() const {
    return Guards.QEmpty();
}

void ExtraGuardedRefData::GuardInfo::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID(GuardFormID);
    apLoadGameBuffer->LoadData(&iGuardActiveTimeStamp, 8);
    apLoadGameBuffer->LoadData(&bOldStyleGuardPackage, 1);
}

bool ExtraGuardedRefData::FindGuardByFormIDFunc(const ExtraGuardedRefData::GuardInfo &arGuardArrayEntry,
    const unsigned int &arGuardFormID) {
    return arGuardArrayEntry.GuardFormID == arGuardFormID;
}

void ExtraFlags::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&uiFlags), 4);
    uiFlags &= ~0x2;
}

ExtraTeleport::~ExtraTeleport() {
    DoorTeleportData *data = pTeleportData;
    if (data) {
        data->~DoorTeleportData();
        MemoryManager::Instance().Deallocate(data);
    }
}

ExtraMapMarker::~ExtraMapMarker() {
    MapMarkerData *data = pMapData;
    if (data) {
        data->~MapMarkerData();
        MemoryManager::Instance().Deallocate(data);
    }
}

namespace {

OWNERSHIP_SAVE_DATA::OWNERSHIP_SAVE_DATA() : uiOwner(0), uiRefOwnerID(0), bNoCrime(false) {}

}  // namespace

SettingT<GameSettingCollection> fHealthDataValue1("fHealthDataValue1", 1.1f);
SettingT<GameSettingCollection> sHealthDataPrefixWeap1("sHealthDataPrefixWeap1", "Fine");
SettingT<GameSettingCollection> sHealthDataPrefixArmo1("sHealthDataPrefixArmo1", "Fine");
SettingT<GameSettingCollection> fHealthDataValue2("fHealthDataValue2", 1.2f);
SettingT<GameSettingCollection> sHealthDataPrefixWeap2("sHealthDataPrefixWeap2", "Very Fine");
SettingT<GameSettingCollection> sHealthDataPrefixArmo2("sHealthDataPrefixArmo2", "Very Fine");
SettingT<GameSettingCollection> fHealthDataValue3("fHealthDataValue3", 1.3f);
SettingT<GameSettingCollection> sHealthDataPrefixWeap3("sHealthDataPrefixWeap3", "Extra Fine");
SettingT<GameSettingCollection> sHealthDataPrefixArmo3("sHealthDataPrefixArmo3", "Extra Fine");
SettingT<GameSettingCollection> fHealthDataValue4("fHealthDataValue4", 1.4f);
SettingT<GameSettingCollection> sHealthDataPrefixWeap4("sHealthDataPrefixWeap4", "Super Fine");
SettingT<GameSettingCollection> sHealthDataPrefixArmo4("sHealthDataPrefixArmo4", "Super Fine");
SettingT<GameSettingCollection> fHealthDataValue5("fHealthDataValue5", 1.5f);
SettingT<GameSettingCollection> sHealthDataPrefixWeap5("sHealthDataPrefixWeap5", "Super Duper Fine");
SettingT<GameSettingCollection> sHealthDataPrefixArmo5("sHealthDataPrefixArmo5", "Super Duper Fine");
SettingT<GameSettingCollection> fHealthDataValue6("fHealthDataValue6", 1.6f);
SettingT<GameSettingCollection> sHealthDataPrefixWeap6("sHealthDataPrefixWeap6", "Ultra Fine");
SettingT<GameSettingCollection> sHealthDataPrefixArmo6("sHealthDataPrefixArmo6", "Ultra Fine");

ExtraPersistentCell::~ExtraPersistentCell() {
}

ExtraRagDollData::ExtraRagDollData() {
    cEtype = 20;
    pRagDollData = 0;
}

ExtraRagDollData::~ExtraRagDollData() {
    RagDollData *data = pRagDollData;
    if (data) {
        data->~RagDollData();
        MemoryManager::Instance().Deallocate(data);
    }
}

bool ExtraUsedMarkers::HasUsedMarker() const {
    return UsedMarkerArray.QSize() > 0;
}

void ExtraDistantData::UpdateFromLand(TESObjectLAND *apLand, const NiPoint3 &aCoord) {
    if (apLand && apLand->IsLoaded()) {
        NiPoint3 facenorm;
        NiPoint3 norm;
        if (apLand->GetLandNormal(aCoord, facenorm, norm))
            LandNormal = facenorm;
    }
}

ExtraRandomTeleportMarker::ExtraRandomTeleportMarker() {
    cEtype = 58;
    pMarker = 0;
}

bool ExtraLinkedRef::IsTransientLinkedRefKeyword(const BGSKeyword *apKeyword) {
    TESForm *a = WorkshopStackedItemParentObject.QForm();
    TESForm *b = WorkshopAcousticSpaceKeyword_DO.QForm();
    if ((a && apKeyword == a) || (b && apKeyword == b))
        return true;
    return false;
}

bool ExtraLinkedRef::LinkedRef::IsTransient() const {
    BGSKeyword *pcheck2 = pKeyword;
    TESForm *a = WorkshopStackedItemParentObject.QForm();
    TESForm *b = WorkshopAcousticSpaceKeyword_DO.QForm();
    if ((a && pcheck2 == a) || (b && pcheck2 == b))
        return true;
    return false;
}

ExtraLeveledItemBase::ExtraLeveledItemBase() {
    cEtype = 144;
    pLevItem = 0;
}

void ExtraWaterLightRefs::Copy(BSExtraData *apCopy) {
    AutoMemContext tempMemContext48(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    if (GetExtraType() == apCopy->GetExtraType()) {
        ClearReferenceData();
        for (BSSimpleList<TESObjectREFR *> *plist = &static_cast<ExtraWaterLightRefs *>(apCopy)->RefList; plist && (plist->GetNext()
            || plist->GetItem()); plist = plist->GetNext())
            AddReference(plist->GetItem());
    }
}

void ExtraWaterLightRefs::RemoveReference(TESObjectREFR *apRef) {
    AutoMemContext tempMemContext49(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    RefList.Remove(*reinterpret_cast<TESObjectREFR *const *>(&apRef), 0, 0);
}

void ExtraLitWaterRefs::Copy(BSExtraData *apCopy) {
    AutoMemContext tempMemContext56(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    if (GetExtraType() == apCopy->GetExtraType()) {
        ClearReferenceData();
        for (BSSimpleList<TESObjectREFR *> *plist = &static_cast<ExtraLitWaterRefs *>(apCopy)->RefList; plist && (plist->GetNext()
            || plist->GetItem()); plist = plist->GetNext())
            AddReference(plist->GetItem());
    }
    etMemContextS = tempMemContext56.iOldMemContext;
}

void ExtraLitWaterRefs::RemoveReference(TESObjectREFR *apRef) {
    AutoMemContext tempMemContext57(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    RefList.Remove(*reinterpret_cast<TESObjectREFR *const *>(&apRef), 0, 0);
}

SettingT<GameSettingCollection> fLeveledActorMultEasy("fLeveledActorMultEasy", 0.25f);
SettingT<GameSettingCollection> fLeveledActorMultMedium("fLeveledActorMultMedium", 0.5f);
SettingT<GameSettingCollection> fLeveledActorMultHard("fLeveledActorMultHard", 0.75f);
SettingT<GameSettingCollection> fLeveledActorMultVeryHard("fLeveledActorMultVeryHard", 1.0f);

float ExtraLevCreaModifier::GetMultiplier(LEV_CREA_MODIFIER aeModifier) {
    if (static_cast<unsigned int>(aeModifier) <= 3)
        return pLevCreaModMult[aeModifier]->uValue.f;
    return 1.0f;
}

float ExtraLevCreaModifier::GetMultiplier() const {
    LEV_CREA_MODIFIER idx = eModifier;
    if (static_cast<unsigned int>(idx) <= 3)
        return pLevCreaModMult[idx]->uValue.f;
    return 1.0f;
}

AlchemyItem *ExtraPoison::QPoison() {
    return pPoison;
}

void ExtraLastFinishedSequence::ReplaceSequenceName(const char *apSequenceName) {
    LastSequenceName << apSequenceName;
}

ExtraLastFinishedSequence::~ExtraLastFinishedSequence() {
}

ExtraSpawnContainer::~ExtraSpawnContainer() {
}

ExtraAcousticParent::~ExtraAcousticParent() {
}

ExtraEmittanceSource::~ExtraEmittanceSource() {
}

void ExtraSavedAnimation::DeleteBuffer() {
    AnimationBuffer.DeleteBuffer();
}

void ExtraSavedHavokData::DeleteBuffer() {
    HavokBuffer.DeleteBuffer();
}

int ExtraFriendHits::GetHitCount() {
    AutoMemContext tempMemContext61(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    RemoveOldHits();
    unsigned int uiValue = Hits.QSize();
    return uiValue;
}

ExtraSound::~ExtraSound() {
}

void ExtraCreatureAwakeSound::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&Data.fVolume), 4);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&Data.eState), 4);
}

bool ExtraCreatureAwakeSound::CompareImpl(const BSExtraData &arCompare) const {
    const ExtraCreatureAwakeSound *lhs = this;
    const BSExtraData *rhs = &arCompare;
    float rightValue = static_cast<const ExtraCreatureAwakeSound *>(rhs)->Data.fVolume;
    float leftValue = lhs->Data.fVolume;
    bool withinTolerance = leftValue > rightValue ? !(leftValue - rightValue >= 0.001f) : !(rightValue - leftValue >= 0.001f);
    if (withinTolerance && lhs->Data.eState == static_cast<const ExtraCreatureAwakeSound *>(rhs)->Data.eState)
        return false;
    return true;
}

ExtraActivateLoopSound::~ExtraActivateLoopSound() {
}

void ExtraFactionChanges::ExpelFromFaction(TESFaction *apFaction) {
    AutoMemContext tempMemContext63(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    if (apFaction)
        AddToFaction(apFaction, -1);
}

void RADIO_DATA::Copy(RADIO_DATA *apCopy) {
    if (apCopy) {
        fRadioStation = apCopy->fRadioStation;
        fMinWeakSignalRange = apCopy->fMinWeakSignalRange;
        fMaxWeakSignalRange = apCopy->fMaxWeakSignalRange;
        bIgnoreDistanceCheck = apCopy->bIgnoreDistanceCheck;
    }
}

void ExtraSayToTopicInfo::SetTopic(TESTopic *apTopic) {
    pTopic = apTopic;
}

void ExtraSayToTopicInfo::SetVoiceDone(bool abDone) {
    bVoiceDone = abDone;
}

ExtraFollowerSwimBreadcrumb::ExtraFollowerSwimBreadcrumb() {
}

ExtraFollowerSwimBreadcrumb::~ExtraFollowerSwimBreadcrumb() {
}

const ExtraFollowerSwimBreadcrumb *ExtraFollowerSwimBreadcrumbs::GetFirstCrumb() {
    return CrumbList.GetItem();
}

BGSRefAliasInstanceData::BGSRefAliasInstanceData() : pQuest(0), pAlias(0), pInstancedPackagesA(0) {}

BGSRefAliasInstanceData::BGSRefAliasInstanceData(TESQuest *apQuest, const BGSRefAlias *apAlias,
                                                 const BSTArray<TESPackage *, BSTArrayHeapAllocator> *apInstancePackagesA) :
                                                 pQuest(apQuest), pAlias(apAlias), pInstancedPackagesA(apInstancePackagesA) {}

BGSRefAliasInstanceData::~BGSRefAliasInstanceData() {}

int ExtraAliasInstanceArray::PrioritySortFunc(const BGSRefAliasInstanceData &arAlias1, const BGSRefAliasInstanceData &arAlias2) {
    unsigned char uiValue = arAlias1.pQuest->GetPriority();
    unsigned char y = arAlias2.pQuest->GetPriority();
    return y > uiValue ? 1 : y < uiValue ? -1 : 0;
}

ExtraAnimationSequencer::~ExtraAnimationSequencer() {
    BGSAnimationSequencer *data = pSequencer;
    if (data) {
        data->~BGSAnimationSequencer();
        MemoryManager::Instance().Deallocate(data);
    }
}

SettingT<GameSettingCollection> fAttachedArrowAgeMax("fAttachedArrowAgeMax", 30.0f);

DataItemTraversalFunctor::DataItemTraversalFunctor(NiAVObject *ap3DRoot) : p3DRoot(ap3DRoot) {}

BSContainer::ForEachResult DataItemTraversalFunctor::operator()(ExtraAttachedArrows3D::DataItem &arDataItem) {
    arDataItem.FinishLoadGame(p3DRoot);
    return BSContainer::Continue;
}

namespace {

TextPairParserFunc::TextPairParserFunc(const BSTArray<BSTTuple<BSFixedString, TESForm *>, BSTArrayHeapAllocator> &arArray) :
                                       rPairArray(arArray) {}

}  // namespace

void ExtraTextDisplayData::SetCustomName(const char *apName) {
    if (QCanHaveCustomName()) {
        DisplayName << apName;
        usCustomNameLength = BSstrlen(apName);
        uiOwnerInstance = 4294967294;
    }
}

ExtraPatrolRefData::~ExtraPatrolRefData() {
    Clear();
}

void ExtraPatrolRefData::Clear() {
    PatrolRefData *pPatrolRefData = pPatrolData;
    if (pPatrolRefData) {
        pPatrolRefData->~PatrolRefData();
        MemoryManager::Instance().Deallocate(pPatrolRefData);
    }
    pPatrolData = 0;
}

void ExtraRefrPath::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    ExtraRefrPath::PATH_TYPE itype;
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&StartPos), 12);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&StartTangent), 12);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&StartEuler), 12);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&GoalPos), 12);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&GoalTangent), 12);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&GoalEuler), 12);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&fSpeed), 4);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&fMaxRotSpeed), 4);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&fCurrentParameter), 4);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&itype), 4);
    eType = itype;
}

void ExtraInteraction::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    RefrInteraction::LoadGame(apLoadGameBuffer);
}

void ExtraPowerArmor::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Actor *pwearer = (*apLoadGameBuffer).GetActor();
    apLoadGameBuffer->LoadFormID<TESObjectREFR, BSUntypedPointerHandle<21, 5>>(hArmorFurniture);
    apLoadGameBuffer->LoadData(reinterpret_cast<bool *>(&cState), 1);
    if (apLoadGameBuffer->GetVersion() >= 16 && apLoadGameBuffer->GetVersion() < 61) {
        unsigned char legacyMode;
        apLoadGameBuffer->LoadData(reinterpret_cast<bool *>(&legacyMode), 1);
    }
    bAllowExit = true;
    if (pwearer && cState == 2)
        PowerArmor::LoadGame(*pwearer);
}

void ExtraPowerArmor::FinishLoadGame(Actor &) {
}

void ExtraGroupConstraint::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(&iConstraintType, 4);
    apLoadGameBuffer->LoadFormID<TESObjectREFR, BSUntypedPointerHandle<21, 5>>(hEntityB);
    apLoadGameBuffer->LoadStringA(AttachNodeNameA);
    apLoadGameBuffer->LoadStringA(AttachNodeNameB);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&ConstraintOffsetA), 12);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&ConstraintOffsetB), 12);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&uiOriginalCollisionGroupB), 4);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&fDynamicMassScaleB), 4);
}

void ExtraGroupConstraint::FinishLoadGame(TESObjectREFR *apRef) {
}

void ExtraGroupConstraint::Revert(TESObjectREFR *apRef) {
}

void ExtraGroupConstraint::ConfigureConstraint(TESObjectREFR *, bool) {
}

ExtraScriptedAnimDependence::~ExtraScriptedAnimDependence() {
}

ExtraMagicCaster::~ExtraMagicCaster() {
}

bool ExtraBendableSplineParams::IsDefault() const {
    if (fabsf(Data.fSlack) <= 0.0001f && fabsf(Data.fThickness - 10.0f) <= 0.0001f && NiPoint3::ZERO.x == Data.HalfExtents.x
        && NiPoint3::ZERO.y == Data.HalfExtents.y && NiPoint3::ZERO.z == Data.HalfExtents.z && !Data.bEndDetached)
        return true;
    return false;
}

void ExtraBendableSplineParams::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveDataEndian(&Data, 24, 1, 0);
}

namespace {

int KeywordComparatorTuple(const BSTTuple<const BGSKeyword *, bool> &arTestKeyword, const BSTTuple<const BGSKeyword *,
    bool> &arStoredKeyword) {
    int icompareResult = 0;
    if (arStoredKeyword.First && arTestKeyword.First) {
        unsigned int uiValue = arStoredKeyword.First->GetFormID();
        unsigned int y = arTestKeyword.First->GetFormID();
        if (uiValue > y)
            return -1;
        if (uiValue < y)
            icompareResult = 1;
    }
    return icompareResult;
}

int KeywordComparator(const BGSKeyword *apTestKeyword, const BSTTuple<const BGSKeyword *, bool> &arStoredKeyword) {
    int icompareResult = 0;
    if (arStoredKeyword.First && apTestKeyword) {
        unsigned int a = arStoredKeyword.First->GetFormID();
        unsigned int b = apTestKeyword->GetFormID();
        if (a > b)
            return -1;
        if (a < b)
            icompareResult = 1;
    }
    return icompareResult;
}

}  // namespace

void ExtraKeywords::Copy(const ExtraKeywords &arToCopy) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> locker(KeywordLock);
    arToCopy.Overrides.CopyTo<BSTTuple<BGSKeyword const *, bool>, BSTArrayHeapAllocator>(Overrides);
}

void ExtraDirectAtTarget::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID<TESObjectREFR, BSUntypedPointerHandle<21, 5>>(hTarget);
}

void ExtraRadioReceiver::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&Data.fFrequency), 4);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&Data.fVolume), 4);
    apLoadGameBuffer->LoadData(&Data.bActive, 1);
    unsigned int iformID = 0;
    apLoadGameBuffer->LoadFormID(iformID);
    Data.pOutputOverride = dynamic_cast<BGSSoundOutput *>(TESForm::GetFormByNumericID(iformID));
}

ExtraRefWeaponSounds::~ExtraRefWeaponSounds() {
}

void ExtraActorValueStorage::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    kStorage.SaveGame(apSaveGameBuffer);
}

void ExtraActorValueStorage::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    kStorage.LoadGame(apLoadGameBuffer);
}

void ExtraActorValueStorage::Revert() {
    kStorage.Revert();
}

SettingT<GameSettingCollection> fDestructionMassHealthMult("fDestructionMassHealthMult", 4.0f);

NiAVObject *ExtraObjectBreakable::GetDestructionNode(NiAVObject &ar3d) {
    return ar3d.GetObjectByName(DestructionNodeNameSC);
}

namespace BreakableFXManager {

SettingT<INISettingCollection> fBreakableFXExpireTimeSec("fBreakableFXExpireTimeSec:Breakables", 2.5f);
SettingT<INISettingCollection> fBreakableFXStopTimeSec("fBreakableFXStopTimeSec:Breakables", 1.0f);

}  // namespace BreakableFXManager

void ExtraObjectSavedDynamicIdles::StoreSavedIdles(const BSFixedString &arProjectName, const BSTObjectArena<BSFixedString,
    BSTObjectArenaScrapAlloc, 32> &arSavedIdleA) {
    ProjectName = arProjectName;
    arSavedIdleA.CopyTo<BSTArrayHeapAllocator>(SavedIdleA);
}

void ExtraObjectSavedUnrecoverableSubgraphs::StoreSavedUnrecoverableSubgraphs(const BSTObjectArena<SubGraphData,
    BSTObjectArenaScrapAlloc, 32> &arSavedActiveButReleasedSubgraphAC, const BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc,
    32> &arLoadedButToBeReplacedBehaviorRootAC) {
    arSavedActiveButReleasedSubgraphAC.CopyTo<BSTSmallArrayHeapAllocator<112>>(SavedActiveButReleasedSubgraphA);
    arLoadedButToBeReplacedBehaviorRootAC.CopyTo<BSTSmallArrayHeapAllocator<112>>(SavedLoadedButToBeReplacedSubgraphA);
}

void ExtraObjectSavedUnrecoverableSubgraphs::StoreSavedActiveButReleasedSubgraphHandles(const BSTObjectArena<SubgraphHandle,
    BSTObjectArenaScrapAlloc, 32> &arSavedActiveButReleasedSubgraphHandleAC) {
    arSavedActiveButReleasedSubgraphHandleAC.CopyTo<BSTSmallArrayHeapAllocator<8>>(SavedActiveButReleasedSubgraphHandleA);
}

unsigned int ExtraAnimGraphPreload::GetGraphVariableCacheSize() const {
    return uiAnimationVariableCacheSizeS.uValue.i;
}

void ExtraEssentialProtected::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&Essential, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&Protected, 1, 1);
}

void ExtraEssentialProtected::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveDataEndian(&Essential, 1, 1, 0);
    apSaveGameBuffer->SaveDataEndian(&Protected, 1, 1, 0);
}

void ExtraInvestedGold::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&Amount), 4);
}

void ExtraVoiceType::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveFormID(pVoiceType->GetFormID(), 0);
}

void ExtraVoiceType::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    unsigned int iformID = 0;
    apLoadGameBuffer->LoadFormID(iformID);
    pVoiceType = reinterpret_cast<BGSVoiceType *>(dynamic_cast<::BGSVoiceType *>(TESForm::GetFormByNumericID(iformID)));
}
