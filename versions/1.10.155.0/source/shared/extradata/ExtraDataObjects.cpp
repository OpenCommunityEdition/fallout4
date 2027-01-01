#include <intrin.h>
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
#include "bsdevices/bsinputenablemanager.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundroom.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorpackagedata.h"
#include "game/ai/actorvaluestorage.h"
#include "game/ai/custompackages/trespasspackage.h"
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
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/package.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/extradata/extradataobjects.local.h"
#include "shared/extradata/mapmarkerdata.h"
#include "shared/extradata/multiboundmarkerdata.h"
#include "shared/extradata/teleportdata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/alchemyitem.h"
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
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/world/tesland.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"

extern BGSDefaultObject WorkshopAcousticSpaceKeyword_DO;
extern BGSDefaultObject WorkshopStackedItemParentObject;
extern SettingT<GameSettingCollection> *pLevCreaModMult[4];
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

bool ExtraStartingPosition::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraStartingPosition &>(arCompare).pLocation != pLocation || memcmp(&startPosition,
        &static_cast<const ExtraStartingPosition &>(arCompare).startPosition, 24);
}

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

bool ExtraCollisionData::CompareImpl(const BSExtraData &arCompare) const {
    if (!pCollisionData && !static_cast<const ExtraCollisionData &>(arCompare).pCollisionData)
        return false;
    if (!pCollisionData || !static_cast<const ExtraCollisionData &>(arCompare).pCollisionData)
        return true;
    if (pCollisionData->QLayer() != static_cast<const ExtraCollisionData &>(arCompare).pCollisionData->QLayer())
        return true;
    return false;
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

bool ExtraTeleport::CompareImpl(const BSExtraData &arCompare) const {
    return pTeleportData->Compare(static_cast<const ExtraTeleport &>(arCompare).pTeleportData);
}

bool ExtraTeleportName::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraTeleportName &>(arCompare).pMessage != pMessage;
}

bool ExtraMapMarker::CompareImpl(const BSExtraData &arCompare) const {
    return pMapData->Compare(static_cast<const ExtraMapMarker &>(arCompare).pMapData);
}

bool ExtraAction::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraAction &>(arCompare).eAction != eAction;
}

bool ExtraOriginalReference::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraOriginalReference &>(arCompare).hReference != hReference;
}

void ExtraOwnership::SetOwner(TESForm *apOwner) {
    if (apOwner && apOwner->IsReference()) {
        Data.pOwner = 0;
        Data.uiRefOwnerID = apOwner->GetFormID();
    } else {
        Data.pOwner = apOwner;
        Data.uiRefOwnerID = 0;
    }
}

bool ExtraOwnership::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraOwnership &>(arCompare).Data.pOwner != Data.pOwner
        || static_cast<const ExtraOwnership &>(arCompare).Data.uiRefOwnerID != Data.uiRefOwnerID
        || static_cast<const ExtraOwnership &>(arCompare).Data.bNoCrime != Data.bNoCrime;
}

namespace {

OWNERSHIP_SAVE_DATA::OWNERSHIP_SAVE_DATA() : uiOwner(0), uiRefOwnerID(0), bNoCrime(false) {}

}  // namespace

bool ExtraLockList::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraLockList &>(arCompare).pList != pList;
}

bool ExtraGlobal::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraGlobal &>(arCompare).pGlobal != pGlobal;
}

bool ExtraRank::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraRank &>(arCompare).iRank != iRank;
}

bool ExtraCount::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraCount &>(arCompare).iCount != iCount;
}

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

bool ExtraHealth::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraHealth &>(arCompare).fHealth != fHealth;
}

bool ExtraTimeLeft::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraTimeLeft &>(arCompare).fTime != fTime;
}

bool ExtraCharge::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraCharge &>(arCompare).fCharge != fCharge;
}

bool ExtraSoul::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraSoul &>(arCompare).cSoul != cSoul;
}

bool ExtraScale::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraScale &>(arCompare).fScale != fScale;
}

ExtraShouldWear::~ExtraShouldWear() {
}

bool ExtraFavorite::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraFavorite &>(arCompare).cQuickkeyIndex != cQuickkeyIndex;
}

bool ExtraSeed::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraSeed &>(arCompare).iSeed != iSeed;
}

bool ExtraPackageStartLocation::CompareImpl(const BSExtraData &arCompare) const {
    return memcmp(&worldLoc, &static_cast<const ExtraPackageStartLocation &>(arCompare).worldLoc, 24) != 0;
}

bool ExtraReferenceHandles::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraReferenceHandles &>(arCompare).hOriginalRef != hOriginalRef
        || static_cast<const ExtraReferenceHandles &>(arCompare).hContainerRef != hContainerRef;
}

bool ExtraLocation::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraLocation &>(arCompare).pLocation != pLocation;
}

ExtraTresPassPackage::~ExtraTresPassPackage() {
    if (pPack) {
        pPack->SetIsCreated(true);
        delete pPack;
    }
}

ExtraPersistentCell::~ExtraPersistentCell() {
}

ExtraRagDollData::ExtraRagDollData() {
    cEtype = 20;
    pRagDollData = 0;
}

bool ExtraRagDollData::CompareImpl(const BSExtraData &arCompare) const {
    RagDollData *leftEntry = pRagDollData;
    if (!leftEntry) {
        if (static_cast<const ExtraRagDollData &>(arCompare).pRagDollData != leftEntry)
            return true;
    } else if (leftEntry->Compare(static_cast<const ExtraRagDollData &>(arCompare).pRagDollData))
        return true;
    return false;
}

bool ExtraEncounterZone::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraEncounterZone &>(arCompare).pZone != pZone;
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

bool ExtraEnableStateParent::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraEnableStateParent &>(arCompare).hParent != hParent
        || static_cast<const ExtraEnableStateParent &>(arCompare).cFlags != cFlags;
}

bool ExtraAttachRef::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraAttachRef &>(arCompare).hAttachRef != hAttachRef;
}

ExtraRandomTeleportMarker::ExtraRandomTeleportMarker() {
    cEtype = 58;
    pMarker = 0;
}

bool ExtraRandomTeleportMarker::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraRandomTeleportMarker &>(arCompare).pMarker != pMarker;
}

bool ExtraLinkedRef::IsTransientLinkedRefKeyword(const BGSKeyword *apKeyword) {
    TESForm *a = WorkshopStackedItemParentObject.QForm();
    TESForm *b = WorkshopAcousticSpaceKeyword_DO.QForm();
    if ((a && apKeyword == a) || (b && apKeyword == b))
        return true;
    return false;
}

ExtraLeveledItemBase::ExtraLeveledItemBase() {
    cEtype = 144;
    pLevItem = 0;
}

bool ExtraLeveledItemBase::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraLeveledItemBase &>(arCompare).pLevItem != pLevItem;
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

bool ExtraLevCreaModifier::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraLevCreaModifier &>(arCompare).eModifier != eModifier;
}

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

bool ExtraPoison::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraPoison &>(arCompare).pPoison != pPoison || static_cast<const ExtraPoison &>(arCompare).uiCount != uiCount;
}

AlchemyItem *ExtraPoison::QPoison() {
    return pPoison;
}

bool ExtraEnchantment::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraEnchantment &>(arCompare).pEnchantment != pEnchantment
        || static_cast<const ExtraEnchantment &>(arCompare).usCharge != usCharge
        || static_cast<const ExtraEnchantment &>(arCompare).bRemoveOnUnequip != bRemoveOnUnequip;
}

void ExtraLastFinishedSequence::ReplaceSequenceName(const char *apSequenceName) {
    LastSequenceName << apSequenceName;
}

ExtraLastFinishedSequence::~ExtraLastFinishedSequence() {
}

bool ExtraLastFinishedSequence::CompareImpl(const BSExtraData &arCompare) const {
    return operator!=(static_cast<const ExtraLastFinishedSequence &>(arCompare).LastSequenceName, LastSequenceName);
}

bool ExtraUniqueID::CompareImpl(const BSExtraData &arCompare) const {
    bool bretVal = false;
    if (static_cast<const ExtraUniqueID &>(arCompare).usUniqueID != usUniqueID)
        return true;
    if (static_cast<const ExtraUniqueID &>(arCompare).uiBaseID != uiBaseID)
        bretVal = true;
    return bretVal;
}

ExtraSpawnContainer::~ExtraSpawnContainer() {
}

bool ExtraSpawnContainer::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraSpawnContainer &>(arCompare).hContainer != hContainer;
}

ExtraAcousticParent::~ExtraAcousticParent() {
}

bool ExtraAcousticParent::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraAcousticParent &>(arCompare).ParentSpace != ParentSpace;
}

ExtraEmittanceSource::~ExtraEmittanceSource() {
}

bool ExtraEmittanceSource::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraEmittanceSource &>(arCompare).pSource != pSource;
}

bool ExtraMultiBoundRef::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraMultiBoundRef &>(arCompare).pBoundRef != pBoundRef;
}

ExtraMultiBoundData::~ExtraMultiBoundData() {
    MultiBoundMarkerData *pMultiBoundMarkerData = pBound;
    MemoryManager::Instance().Deallocate(pMultiBoundMarkerData);
}

bool ExtraMultiBoundData::CompareImpl(const BSExtraData &arCompare) const {
    return pBound->Compare(static_cast<const ExtraMultiBoundData &>(arCompare).pBound);
}

ExtraMultiBound::~ExtraMultiBound() {
}

ExtraRoom::~ExtraRoom() {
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

bool ExtraRadius::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraRadius &>(arCompare).fRadius != fRadius;
}

ExtraFactionChanges::~ExtraFactionChanges() {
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

bool ExtraCombatStyle::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraCombatStyle &>(arCompare).pCombatStyle != pCombatStyle;
}

bool ExtraPrimitive::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraPrimitive &>(arCompare).pPrimitive != pPrimitive;
}

bool ExtraAmmo::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraAmmo &>(arCompare).uiCount != uiCount;
}

void ExtraSayToTopicInfo::SetTopic(TESTopic *apTopic) {
    pTopic = apTopic;
}

void ExtraSayToTopicInfo::SetVoiceDone(bool abDone) {
    bVoiceDone = abDone;
}

bool ExtraPatrolRefInUseData::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraPatrolRefInUseData &>(arCompare).User != User;
}

bool ExtraOcclusionPlaneRefData::CompareImpl(const BSExtraData &arCompare) const {
    if (!pData && !static_cast<const ExtraOcclusionPlaneRefData &>(arCompare).pData)
        return false;
    if (!pData || !static_cast<const ExtraOcclusionPlaneRefData &>(arCompare).pData)
        return true;
    OcclusionPlaneLinkedRefData *lhs = pData;
    OcclusionPlaneLinkedRefData *rhs = static_cast<const ExtraOcclusionPlaneRefData &>(arCompare).pData;
    for (__int64 i = 0; i < 4; ++i) {
        if (lhs->hLinkedRefs[i] != rhs->hLinkedRefs[i])
            return true;
    }
    return false;
}

bool ExtraPortalRefData::CompareImpl(const BSExtraData &arCompare) const {
    bool differ = false;
    if (!pData && !static_cast<const ExtraPortalRefData &>(arCompare).pData)
        return differ;
    if (!pData || !static_cast<const ExtraPortalRefData &>(arCompare).pData)
        return true;
    for (int i = 0; i < 2; ++i) {
        if (pData->hLinkedRefs[i] != static_cast<const ExtraPortalRefData &>(arCompare).pData->hLinkedRefs[i])
            return true;
    }
    return differ;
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

bool ExtraSceneData::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraSceneData &>(arCompare).pScene != pScene;
}

bool ExtraHeadTrackingWeight::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraHeadTrackingWeight &>(arCompare).fWeight != fWeight;
}

bool ExtraFavorCost::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraFavorCost &>(arCompare).fCost != fCost;
}

SettingT<GameSettingCollection> fAttachedArrowAgeMax("fAttachedArrowAgeMax", 30.0f);

DataItemTraversalFunctor::DataItemTraversalFunctor(NiAVObject *ap3DRoot) : p3DRoot(ap3DRoot) {}

BSContainer::ForEachResult DataItemTraversalFunctor::operator()(ExtraAttachedArrows3D::DataItem &arDataItem) {
    arDataItem.FinishLoadGame(p3DRoot);
    return BSContainer::Continue;
}

bool ExtraAlphaCutoff::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraAlphaCutoff &>(arCompare).ucCutoff != ucCutoff
        || static_cast<const ExtraAlphaCutoff &>(arCompare).ucOriginalCutoff != ucOriginalCutoff;
}

bool ExtraHorse::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraHorse &>(arCompare).hHorseRef != hHorseRef;
}

bool ExtraForcedTarget::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraForcedTarget &>(arCompare).hTarget != hTarget;
}

bool ExtraForcedLandingMarker::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraForcedLandingMarker &>(arCompare).hLandingMarker != hLandingMarker;
}

bool ExtraModRank::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraModRank &>(arCompare).uiRank != uiRank;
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

bool ExtraTextDisplayData::CompareImpl(const BSExtraData &arCompare) const {
    return operator!=(static_cast<const ExtraTextDisplayData &>(arCompare).DisplayName, DisplayName);
}

ExtraPatrolRefData::~ExtraPatrolRefData() {
    Clear();
}

void ExtraInteraction::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    RefrInteraction::LoadGame(apLoadGameBuffer);
}

void ExtraPowerArmor::FinishLoadGame(Actor &) {
}

bool ExtraWaterCurrentZoneData::CompareImpl(const BSExtraData &arCompare) const {
    return kAngularVelocity.x != static_cast<const ExtraWaterCurrentZoneData &>(arCompare).kAngularVelocity.x
        || kAngularVelocity.y != static_cast<const ExtraWaterCurrentZoneData &>(arCompare).kAngularVelocity.y
        || kAngularVelocity.z != static_cast<const ExtraWaterCurrentZoneData &>(arCompare).kAngularVelocity.z
        || kLinearVelocity.x != static_cast<const ExtraWaterCurrentZoneData &>(arCompare).kLinearVelocity.x
        || kLinearVelocity.y != static_cast<const ExtraWaterCurrentZoneData &>(arCompare).kLinearVelocity.y
        || kLinearVelocity.z != static_cast<const ExtraWaterCurrentZoneData &>(arCompare).kLinearVelocity.z;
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

ExtraBendableSplineParams::ParamData_Untilv13::ParamData_Untilv13() {
    fSlack = 0.0f;
    fThickness = 10.0f;
    HalfExtents = NiPoint3::ZERO;
}

bool ExtraBendableSplineParams::CompareImpl(const BSExtraData &arCompare) const {
    return Data.fSlack != static_cast<const ExtraBendableSplineParams &>(arCompare).Data.fSlack
        || Data.fThickness != static_cast<const ExtraBendableSplineParams &>(arCompare).Data.fThickness
        || Data.HalfExtents.x != static_cast<const ExtraBendableSplineParams &>(arCompare).Data.HalfExtents.x
        || Data.HalfExtents.y != static_cast<const ExtraBendableSplineParams &>(arCompare).Data.HalfExtents.y
        || Data.HalfExtents.z != static_cast<const ExtraBendableSplineParams &>(arCompare).Data.HalfExtents.z
        || Data.bEndDetached != static_cast<const ExtraBendableSplineParams &>(arCompare).Data.bEndDetached;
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

bool ExtraMaterialSwap::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraMaterialSwap &>(arCompare).pSwap != pSwap;
}

bool ExtraInputEnableLayer::CompareImpl(const BSExtraData &arCompare) const {
    BSInputEnableLayer *lhsForm = pLayer.GetPtr();
    if (lhsForm) {
        BSInputEnableLayer *rhsForm = static_cast<const ExtraInputEnableLayer &>(arCompare).pLayer.GetPtr();
        if (rhsForm) {
            if (lhsForm->QLayerID() == rhsForm->QLayerID())
                return false;
        }
    }
    return true;
}

void ExtraDirectAtTarget::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID<TESObjectREFR, BSUntypedPointerHandle<21, 5>>(hTarget);
}

bool ExtraProjectedDecalData::CompareImpl(const BSExtraData &arCompare) const {
    return memcmp(&Data, &static_cast<const ExtraProjectedDecalData &>(arCompare).Data, 8) != 0;
}

bool ExtraRangedDistOverride::CompareImpl(const BSExtraData &arCompare) const {
    return fMaxDistance != static_cast<const ExtraRangedDistOverride &>(arCompare).fMaxDistance
        || fMinDistance != static_cast<const ExtraRangedDistOverride &>(arCompare).fMinDistance;
}

bool ExtraSoundOutputOverride::CompareImpl(const BSExtraData &arCompare) const {
    return pOutputModel != static_cast<const ExtraSoundOutputOverride &>(arCompare).pOutputModel;
}

bool ExtraRadioReceiver::CompareImpl(const BSExtraData &arCompare) const {
    return !(Data == static_cast<const ExtraRadioReceiver &>(arCompare).Data);
}

bool ExtraRadioRepeater::CompareImpl(const BSExtraData &arCompare) const {
    return TransmitterToRepeat != static_cast<const ExtraRadioRepeater &>(arCompare).TransmitterToRepeat
        || InnerRadius != static_cast<const ExtraRadioRepeater &>(arCompare).InnerRadius
        || OuterRadius != static_cast<const ExtraRadioRepeater &>(arCompare).OuterRadius
        || UnlimitedRange != static_cast<const ExtraRadioRepeater &>(arCompare).UnlimitedRange;
}

ExtraRefWeaponSounds::~ExtraRefWeaponSounds() {
}

void ExtraActorValueStorage::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    kStorage.SaveGame(apSaveGameBuffer);
}

void ExtraActorValueStorage::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    kStorage.LoadGame(apLoadGameBuffer);
}

bool ExtraActorValueStorage::CompareImpl(const BSExtraData &arCompare) const {
    return kStorage.Compare(static_cast<const ExtraActorValueStorage &>(arCompare).kStorage);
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

bool ExtraInteriorLODWorldspace::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraInteriorLODWorldspace &>(arCompare).pWorldSpace != pWorldSpace
        || static_cast<const ExtraInteriorLODWorldspace &>(arCompare).kOffset.x != kOffset.x
        || static_cast<const ExtraInteriorLODWorldspace &>(arCompare).kOffset.y != kOffset.y
        || static_cast<const ExtraInteriorLODWorldspace &>(arCompare).kOffset.z != kOffset.z;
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
