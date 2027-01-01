#include <intrin.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bscurrent.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundroom.h"
#include "bsmain/bsocclusionshape.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bsportal.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/idebugtext.h"
#include "bsresource/bsresourceentry.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorpackagedata.h"
#include "game/ai/actorvaluestorage.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "game/ai/custompackages/trespasspackage.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/ai/refrinteraction.h"
#include "game/dialogue/dialogueitem.h"
#include "game/magic/magiccaster.h"
#include "game/misc/bgscreatedobjectmanager.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgsloadgamesubbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bslines.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedatapatrol.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/extradata/extradataobjects.local.h"
#include "shared/extradata/mapmarkerdata.h"
#include "shared/extradata/multiboundmarkerdata.h"
#include "shared/extradata/teleportdata.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/alchemyitem.h"
#include "shared/misc/bgsanimationsequencer.h"
#include "shared/misc/bgsdecalmanager.h"
#include "shared/misc/bgsprimitive.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/ragdolldata.h"
#include "shared/misc/xgamesetting.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"
#include "shared/tesforms/gameplay/bgssoundkeywordmapping.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/bgslocationreftype.h"
#include "shared/tesforms/world/tesland.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"
#include "shared/water/bgswatercollisionmanager.h"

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
#undef BS_FILE
#define BS_FILE "..\\Shared\\ExtraData\\ExtraDataObjects.cpp"
namespace RadioManager { void RegisterRadioTransmitter(TESObjectREFR &arTransmitterRef, unsigned int auiQuestID, TESObjectREFR *apTransmitterToRepeat); }
namespace AnimationSystemUtils { void ReleaseSubGraph(const BSTSmartPointer<BSAnimationGraphManager> &arspGraphManager, BSTSmallArray<SubgraphHandle, 2> &arSubGraphHandleA); }
namespace BGSAnimationSystemUtils { bool RequestAnimationSubGraph(const Actor &arActorC, const TESRace &arRaceC, const BSAnimationGraphManager &arAnimationGraphManager, const BGSAnimationSubGraphDataSingleton::Role &areRole, const BSScrapArray<const IKeywordFormBase *> &arTargetA, const IO_TASK_PRIORITY &arePriorityC, BSTSmallArray<SubgraphHandle, 2> &arSubGraphHandleA, BSTSmallArray<SubgraphIdentifier, 2> &arSubGraphIDA, BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32> *apIdleManagerRootsA); }
namespace MiddleHighUtil { void AddActorWeaponsToTargetKeywords(const Actor &arActor, BSScrapArray<const IKeywordFormBase *> &arKeywordBaseA); }
namespace bhkUtilFunctions { bhkNPCollisionObject *FindFirstCollisionObject(NiAVObject *apObject); }
extern BSFixedString DestructionNodeNameSC;
void FreeActivateList(BSSimpleList<REF_ACTIVATE_DATA *> *);
extern BGSSaveLoadGame *pSaveLoadGame;
namespace PowerArmor { void LoadGame(Actor &); }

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

ExtraAnimGraphManager::ExtraAnimGraphManager(const BSTSmartPointer<BSAnimationGraphManager,
                                             BSTSmartPointerIntrusiveRefCount> &arspAnimGraphMgr) : BSExtraData(16),
                                             spAnimGraphMgr(arspAnimGraphMgr), fAnimatedRefMapTimer(0.0f), bForceUpdateOnce(false) {}

ExtraAnimGraphManager::~ExtraAnimGraphManager() {
    spAnimGraphMgr = 0;
}

void ExtraAnimGraphManager::SetAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager,
                                                     BSTSmartPointerIntrusiveRefCount> &arspAnimGraphMgr) {
    spAnimGraphMgr = arspAnimGraphMgr;
}

ExtraDismemberedLimbs::ExtraDismemberedLimbs() : BSExtraData(92), sLimbs(0), AppliedTo3D(0), bEaten(false), pDeathObject(0),
                                             eCauseofDeath(BGSBodyPartDefs::CAUSE_OF_DEATH_NONE),
                                             eLastHitLimb(BGSBodyPartDefs::LIMB_NONE) {}

void ExtraDismemberedLimbs::RemoveLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb, bool abRemoved) {
    for (unsigned int i = 0; i < DismemberedLimbs.QSize(); ++i) {
        if (DismemberedLimbs[i] && DismemberedLimbs[i]->cLimb == aeLimb)
            DismemberedLimbs[i]->bLimbRemoved = abRemoved;
    }
}

DismemberedLimb *ExtraDismemberedLimbs::GetDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aiIndex) const {
    unsigned int uiindex = Find(DismemberedLimbs, aiIndex, 0, [](const DismemberedLimb *apLimb, BGSBodyPartDefs::LIMB_ENUM aeLimb) -> bool {
        return apLimb && apLimb->cLimb == aeLimb;
    });
    return uiindex < DismemberedLimbs.QSize() ? DismemberedLimbs[uiindex] : nullptr;
}

bool ExtraDismemberedLimbs::GetExplodedTorso() {
    for (DismemberedLimb *&it : DismemberedLimbs) {
        if (!it->cLimb && it->bLimbExploded)
            return true;
    }
    return false;
}

bool ExtraStartingPosition::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraStartingPosition &>(arCompare).pLocation != pLocation || memcmp(&startPosition,
        &static_cast<const ExtraStartingPosition &>(arCompare).startPosition, 24);
}

ExtraCulledBone::~ExtraCulledBone() {
}

ExtraBiped::ExtraBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &aspBiped) : BSExtraData(17), spBiped(aspBiped) {}

ExtraStartingWorldOrCell::ExtraStartingWorldOrCell() : BSExtraData(72), pStartingWorldOrCell(0) {}

ExtraLight::~ExtraLight() {}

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

ExtraLock::ExtraLock(REFR_LOCK *apLock) : BSExtraData(42), pLock(apLock) {}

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

ExtraGuardedRefData::ExtraGuardedRefData() : BSExtraData(120) {}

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

ExtraLeveledCreature::ExtraLeveledCreature() : BSExtraData(45), pOriginalBase(0) {
    memset(pTemplateA, 0, 104);
}

ExtraTeleport::ExtraTeleport(DoorTeleportData *apTeleport) : BSExtraData(43), pTeleportData(apTeleport) {}

ExtraTeleport::~ExtraTeleport() {
    DoorTeleportData *pTeleportData2 = pTeleportData;
    delete pTeleportData2;
}

bool ExtraTeleport::CompareImpl(const BSExtraData &arCompare) const {
    return pTeleportData->Compare(static_cast<const ExtraTeleport &>(arCompare).pTeleportData);
}

bool ExtraTeleportName::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraTeleportName &>(arCompare).pMessage != pMessage;
}

ExtraMapMarker::ExtraMapMarker(MapMarkerData *apMapData) : BSExtraData(44), pMapData(apMapData) {}

ExtraMapMarker::~ExtraMapMarker() {
    MapMarkerData *pMapData2 = pMapData;
    delete pMapData2;
}

bool ExtraMapMarker::CompareImpl(const BSExtraData &arCompare) const {
    return pMapData->Compare(static_cast<const ExtraMapMarker &>(arCompare).pMapData);
}

ExtraAction::ExtraAction() : BSExtraData(13), eAction(1), pActionRef(0) {}

ExtraAction::ExtraAction(unsigned char aFlag) : BSExtraData(13), eAction(aFlag), pActionRef(0) {}

ExtraAction::ExtraAction(TESObjectREFR *aFlag) : BSExtraData(13), eAction(1), pActionRef(aFlag) {}

ExtraAction::ExtraAction(unsigned char aFlag, TESObjectREFR *apActionRef) : BSExtraData(13), eAction(aFlag), pActionRef(apActionRef) {}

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

ExtraLockList::ExtraLockList(TESForm *apList) : BSExtraData(163), pList(apList) {}

bool ExtraLockList::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraLockList &>(arCompare).pList != pList;
}

ExtraGlobal::ExtraGlobal(TESGlobal *apGlobal) : BSExtraData(34), pGlobal(apGlobal) {}

bool ExtraGlobal::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraGlobal &>(arCompare).pGlobal != pGlobal;
}

ExtraRank::ExtraRank(int aiRank) : BSExtraData(35), iRank(aiRank) {}

bool ExtraRank::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraRank &>(arCompare).iRank != iRank;
}

ExtraCount::ExtraCount(short aiCount) : BSExtraData(36), iCount(aiCount) {}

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

ExtraHealth::ExtraHealth(float afHealth) : BSExtraData(37), fHealth(afHealth) {}

bool ExtraHealth::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraHealth &>(arCompare).fHealth != fHealth;
}

ExtraTimeLeft::ExtraTimeLeft(float afTime) : BSExtraData(39), fTime(afTime) {}

bool ExtraTimeLeft::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraTimeLeft &>(arCompare).fTime != fTime;
}

ExtraCharge::ExtraCharge(float afCharge) : BSExtraData(40), fCharge(afCharge) {}

bool ExtraCharge::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraCharge &>(arCompare).fCharge != fCharge;
}

ExtraSoul::ExtraSoul(SOUL_LEVEL aeSoul) : BSExtraData(156), cSoul(aeSoul) {}

bool ExtraSoul::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraSoul &>(arCompare).cSoul != cSoul;
}

bool ExtraScale::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraScale &>(arCompare).fScale != fScale;
}

ExtraGhost::ExtraGhost() : BSExtraData(31), bGhost(false) {}

ExtraGhost::ExtraGhost(bool abGhost) : BSExtraData(31), bGhost(abGhost) {}

ExtraShouldWear::ExtraShouldWear() : BSExtraData(150) {}

ExtraShouldWear::~ExtraShouldWear() {
}

ExtraCannotWear::ExtraCannotWear() : BSExtraData(61) {}

bool ExtraFavorite::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraFavorite &>(arCompare).cQuickkeyIndex != cQuickkeyIndex;
}

ExtraSeed::ExtraSeed(unsigned char aiSeed) : BSExtraData(48), iSeed(aiSeed) {}

bool ExtraSeed::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraSeed &>(arCompare).iSeed != iSeed;
}

ExtraPackageStartLocation::ExtraPackageStartLocation() : BSExtraData(24) {}

bool ExtraPackageStartLocation::CompareImpl(const BSExtraData &arCompare) const {
    return memcmp(&worldLoc, &static_cast<const ExtraPackageStartLocation &>(arCompare).worldLoc, 24) != 0;
}

bool ExtraReferenceHandles::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraReferenceHandles &>(arCompare).hOriginalRef != hOriginalRef
        || static_cast<const ExtraReferenceHandles &>(arCompare).hContainerRef != hContainerRef;
}

ExtraLocation::ExtraLocation(BGSLocation *apLoc) : BSExtraData(137), pLocation(apLoc) {}

bool ExtraLocation::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraLocation &>(arCompare).pLocation != pLocation;
}

ExtraMasterLocation::ExtraMasterLocation(BGSLocation *apLoc) : BSExtraData(138), pMasterLoc(apLoc) {}

ExtraMasterFileCell::ExtraMasterFileCell(TESObjectCELL *apCell) : BSExtraData(51), pMasterFileCell(apCell) {}

ExtraPackage::ExtraPackage() : BSExtraData(25), pPack(0), iindex(-1), hTarget(BSUntypedPointerHandle<21, 5>::hNull),
                           bActionComplete(false), bActivated(false), bDoneOnce(false) {}

ExtraTresPassPackage::ExtraTresPassPackage(TrespassPackage *apPack) : BSExtraData(26), pPack(apPack) {}

ExtraTresPassPackage::~ExtraTresPassPackage() {
    if (pPack) {
        pPack->SetIsCreated(true);
        delete pPack;
    }
}

ExtraPlayerCrimeList::~ExtraPlayerCrimeList() {
    BSSimpleList<Crime *> *pCrime2 = pCrime;
    delete pCrime2;
}

ExtraLeveledItem::ExtraLeveledItem(unsigned int aiLevItemFormID) : BSExtraData(46), iLevItemFormID(aiLevItemFormID) {}

ExtraOutfitItem::ExtraOutfitItem(unsigned int aiID) : BSExtraData(142), iID(aiID) {}

ExtraPersistentCell::ExtraPersistentCell() : BSExtraData(11), pPersistentCell(0) {}

ExtraPersistentCell::ExtraPersistentCell(TESObjectCELL *apCell) : BSExtraData(11), pPersistentCell(apCell) {}

ExtraPersistentCell::~ExtraPersistentCell() {
}

ExtraRagDollData::ExtraRagDollData() {
    cEtype = 20;
    pRagDollData = 0;
}

ExtraRagDollData::~ExtraRagDollData() {
    RagDollData *pRagDollData2 = pRagDollData;
    delete pRagDollData2;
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

ExtraEncounterZone::ExtraEncounterZone() : BSExtraData(112), pZone(0) {}

bool ExtraEncounterZone::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraEncounterZone &>(arCompare).pZone != pZone;
}

ExtraUsedMarkers::ExtraUsedMarkers() : BSExtraData(18) {}

bool ExtraUsedMarkers::HasUsedMarker() const {
    return UsedMarkerArray.QSize() > 0;
}

ExtraReservedMarkers::ExtraReservedMarkers() : BSExtraData(126) {}

ExtraDistantData::ExtraDistantData(const NiPoint3 &aNormal) : BSExtraData(19), LandNormal(aNormal) {}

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

ExtraEnableStateChildren::ExtraEnableStateChildren() : BSExtraData(55) {}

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

ExtraLinkedRefChildren::ExtraLinkedRefChildren() : BSExtraData(81) {}

ExtraLinkedRefChildren::~ExtraLinkedRefChildren() {}

bool ExtraLinkedRef::IsTransientLinkedRefKeyword(const BGSKeyword *apKeyword) {
    TESForm *a = WorkshopStackedItemParentObject.QForm();
    TESForm *b = WorkshopAcousticSpaceKeyword_DO.QForm();
    if ((a && apKeyword == a) || (b && apKeyword == b))
        return true;
    return false;
}

ExtraLinkedRef::ExtraLinkedRef() : BSExtraData(80), bTransientRefs(false) {}

bool ExtraLocationRefType::CompareImpl(const BSExtraData &arCompare) const {
    bool bEqual = false;
    if (LocRefTypeA.QSize() == static_cast<const ExtraLocationRefType &>(arCompare).LocRefTypeA.QSize()) {
        bEqual = true;
        for (unsigned int i = 0; i < static_cast<const ExtraLocationRefType &>(arCompare).LocRefTypeA.QSize() && bEqual; ++i)
            bEqual = static_cast<const ExtraLocationRefType &>(arCompare).LocRefTypeA[i] == LocRefTypeA[i];
    }
    return !bEqual;
}

ExtraLeveledItemBase::ExtraLeveledItemBase() {
    cEtype = 144;
    pLevItem = 0;
}

bool ExtraLeveledItemBase::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraLeveledItemBase &>(arCompare).pLevItem != pLevItem;
}

ExtraAshPileRef::ExtraAshPileRef() : BSExtraData(133) {}

REF_ACTIVATE_DATA *GetActivateDataFromList(TESObjectREFR *apRef, BSSimpleList<REF_ACTIVATE_DATA *> *apList) {
    if (!apRef)
        return 0;
    BSPointerHandle<TESObjectREFR> href = apRef->GetHandle();
    if (!apList)
        return 0;
    for (BSSimpleList<REF_ACTIVATE_DATA *> *plist = apList; plist && (plist->GetNext() || plist->GetItem()); plist = plist->GetNext()) {
        REF_ACTIVATE_DATA *pdata = plist->GetItem();
        if (pdata->hActivateRef == href)
            return pdata;
    }
    return 0;
}

const REF_ACTIVATE_DATA *GetActivateDataFromList(TESObjectREFR *apRef, const BSSimpleList<REF_ACTIVATE_DATA *> *apList) {
    if (!apRef)
        return 0;
    BSPointerHandle<TESObjectREFR> href = apRef->GetHandle();
    if (!apList)
        return 0;
    for (const BSSimpleList<REF_ACTIVATE_DATA *> *plist = apList; plist && (plist->GetNext()
        || plist->GetItem()); plist = plist->GetNext()) {
        REF_ACTIVATE_DATA *pdata = plist->GetItem();
        if (pdata->hActivateRef == href)
            return pdata;
    }
    return 0;
}

ExtraActivateRefChildren::ExtraActivateRefChildren() : BSExtraData(83), fActivateChildrenTimer(0.0f) {}

ExtraActivateRefChildren::~ExtraActivateRefChildren() {
    FreeActivateList(&ChildList);
}

ExtraActivateRef::~ExtraActivateRef() {
    FreeActivateList(&ParentList);
}

REF_ACTIVATE_DATA *ExtraActivateRef::GetData(TESObjectREFR *apRef) {
    if (apRef) {
        BSPointerHandle<TESObjectREFR> href = apRef->GetHandle();
        BSSimpleList<REF_ACTIVATE_DATA *> *plist = &ParentList;
        if (plist) {
            void *next;
            do {
                next = plist->GetNext();
                if (!next && !plist->GetItem())
                    break;
                REF_ACTIVATE_DATA *pdata = plist->GetItem();
                if (pdata->hActivateRef == href)
                    return pdata;
                plist = static_cast<BSSimpleList<REF_ACTIVATE_DATA *> *>(next);
            } while (next);
        }
    }
    return 0;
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

void ExtraReflectorRefs::ClearReferenceData() {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 2509);
    RefList.Clear(true);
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

SettingT<GameSettingCollection> fLeveledActorMultEasy("fLeveledActorMultEasy", 0.25f);
SettingT<GameSettingCollection> fLeveledActorMultMedium("fLeveledActorMultMedium", 0.5f);
SettingT<GameSettingCollection> fLeveledActorMultHard("fLeveledActorMultHard", 0.75f);
SettingT<GameSettingCollection> fLeveledActorMultVeryHard("fLeveledActorMultVeryHard", 1.0f);

ExtraLevCreaModifier::ExtraLevCreaModifier() : BSExtraData(30), eModifier(LCM_NONE) {}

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

ExtraPoison::~ExtraPoison() {
    if (pPoison) {
        if (pPoison->IsCreated() && (!pSaveLoadGame || !pSaveLoadGame->GetSaveGameLoading()))
            BGSCreatedObjectManager::QInstance().DecrementRef(pPoison);
        pPoison = 0;
    }
}

bool ExtraPoison::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraPoison &>(arCompare).pPoison != pPoison || static_cast<const ExtraPoison &>(arCompare).uiCount != uiCount;
}

AlchemyItem *ExtraPoison::QPoison() {
    return pPoison;
}

void ExtraPoison::SetPoison(AlchemyItem *apItem) {
    if (apItem != pPoison) {
        if (pPoison && pPoison->IsCreated() && (!pSaveLoadGame || !pSaveLoadGame->GetSaveGameLoading()))
            BGSCreatedObjectManager::QInstance().DecrementRef(pPoison);
        pPoison = apItem;
        if (apItem && apItem->IsCreated() && (!pSaveLoadGame || !pSaveLoadGame->GetSaveGameLoading()))
            BGSCreatedObjectManager::QInstance().IncrementRef(pPoison);
    }
}

bool ExtraEnchantment::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraEnchantment &>(arCompare).pEnchantment != pEnchantment
        || static_cast<const ExtraEnchantment &>(arCompare).usCharge != usCharge
        || static_cast<const ExtraEnchantment &>(arCompare).bRemoveOnUnequip != bRemoveOnUnequip;
}

ExtraLastFinishedSequence::ExtraLastFinishedSequence(const char *apSequenceName) : BSExtraData(64), LastSequenceName(apSequenceName) {}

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

ExtraAcousticParent::ExtraAcousticParent() : BSExtraData(188), ParentSpace(BSUntypedPointerHandle<21, 5>::hNull) {}

ExtraAcousticParent::~ExtraAcousticParent() {
}

bool ExtraAcousticParent::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraAcousticParent &>(arCompare).ParentSpace != ParentSpace;
}

ExtraEmittanceSource::ExtraEmittanceSource() : BSExtraData(99), pSource(0) {}

ExtraEmittanceSource::~ExtraEmittanceSource() {
}

bool ExtraEmittanceSource::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraEmittanceSource &>(arCompare).pSource != pSource;
}

ExtraMultiBoundRef::ExtraMultiBoundRef() : BSExtraData(96), pBoundRef(0) {}

bool ExtraMultiBoundRef::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraMultiBoundRef &>(arCompare).pBoundRef != pBoundRef;
}

ExtraMultiBoundData::ExtraMultiBoundData() : BSExtraData(95), pBound(0) {}

ExtraMultiBoundData::~ExtraMultiBoundData() {
    MultiBoundMarkerData *pMultiBoundMarkerData = pBound;
    MemoryManager::Instance().Deallocate(pMultiBoundMarkerData);
}

bool ExtraMultiBoundData::CompareImpl(const BSExtraData &arCompare) const {
    return pBound->Compare(static_cast<const ExtraMultiBoundData &>(arCompare).pBound);
}

ExtraMultiBound::ExtraMultiBound() : BSExtraData(94) {}

ExtraMultiBound::~ExtraMultiBound() {
}

ExtraOcclusionShape::ExtraOcclusionShape() : BSExtraData(109) {}

ExtraPortal::ExtraPortal() : BSExtraData(116) {}

ExtraRoom::ExtraRoom() : BSExtraData(117) {}

ExtraRoom::~ExtraRoom() {
}

ExtraItemDropper::ExtraItemDropper() : BSExtraData(56) {}

ExtraDroppedItemList::ExtraDroppedItemList() : BSExtraData(57) {}

ExtraSavedAnimation::ExtraSavedAnimation() : BSExtraData(65) {}

void ExtraSavedAnimation::DeleteBuffer() {
    AnimationBuffer.DeleteBuffer();
}

ExtraSavedHavokData::ExtraSavedHavokData() : BSExtraData(60) {}

void ExtraSavedHavokData::DeleteBuffer() {
    HavokBuffer.DeleteBuffer();
}

ExtraFriendHits::ExtraFriendHits() : BSExtraData(68) {}

int ExtraFriendHits::GetHitCount() {
    AutoMemContext tempMemContext61(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    RemoveOldHits();
    unsigned int uiValue = Hits.QSize();
    return uiValue;
}

ExtraRefractionProperty::ExtraRefractionProperty(float afRefractionPower) : BSExtraData(71), fRefractionPower(afRefractionPower) {}

ExtraEditorRef3DData::ExtraEditorRef3DData() : BSExtraData(74) {}

ExtraEditorRef3DData::~ExtraEditorRef3DData() {
    if (m_spData3D) {
        if (m_spData3D->GetParent())
            m_spData3D->GetParent()->DetachChild(m_spData3D);
        m_spData3D = 0;
    }
    if (m_spDataBound) {
        if (m_spDataBound->GetParent())
            m_spDataBound->GetParent()->DetachChild(m_spDataBound);
        m_spDataBound = 0;
    }
}

ExtraHasNoRumors::ExtraHasNoRumors(bool abVal) : BSExtraData(77), bNoRumors(abVal) {}

ExtraSound::~ExtraSound() {
}

void ExtraCreatureAwakeSound::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveData(&Data.fVolume, 4, 0);
    apSaveGameBuffer->SaveData(reinterpret_cast<const hkVector4f *>(&Data.eState), 4, 0);
}

void ExtraCreatureAwakeSound::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&Data.fVolume, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&Data.eState, 4, 4);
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

ExtraCanTalkToPlayer::ExtraCanTalkToPlayer() : BSExtraData(84), bTalk(false) {}

ExtraCanTalkToPlayer::ExtraCanTalkToPlayer(bool abTalk) : BSExtraData(84), bTalk(abTalk) {}

bool ExtraRadius::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraRadius &>(arCompare).fRadius != fRadius;
}

ExtraFactionChanges::ExtraFactionChanges() : BSExtraData(91), bRemoveCrimeFaction(false), pCrimeFaction(0) {}

ExtraFactionChanges::~ExtraFactionChanges() {
}

void ExtraFactionChanges::ExpelFromFaction(TESFaction *apFaction) {
    AutoMemContext tempMemContext63(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    if (apFaction)
        AddToFaction(apFaction, -1);
}

bool ExtraFactionChanges::SetFactionRank(TESFaction *apFaction, int aiRank) {
    unsigned int size = FactionChangesA.QSize();
    FACTION_RANK *end = 0;
    FACTION_RANK *current = end;
    if (size) {
        current = &FactionChangesA.GetFirst();
        end = &current[size];
    }
    bool bfound = false;
    for (; current != end; ++current) {
        bfound = current->pFaction == apFaction;
        if (bfound) {
            current->cRank = aiRank;
            break;
        }
    }
    return bfound;
}

void ExtraFactionChanges::AddFactionChanges(const BSTArray<FACTION_RANK> &arOther) {
    for (const FACTION_RANK &rFACTION_RANK : arOther) {
        bool bfound = false;
        for (FACTION_RANK &otherRFACTION_RANK : FactionChangesA) {
            bfound = otherRFACTION_RANK.pFaction == rFACTION_RANK.pFaction;
            if (bfound)
                otherRFACTION_RANK.cRank = rFACTION_RANK.cRank;
        }
        if (!bfound)
            FactionChangesA.Add(rFACTION_RANK);
    }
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

void ExtraPrimitive::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    delete pPrimitive;
    pPrimitive = 0;
    BGSPrimitive::PRIMITIVE_TYPE type;
    NiPoint3 radii;
    NiColorA color;
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&type), 4);
    apLoadGameBuffer->LoadData(&radii, 12);
    apLoadGameBuffer->LoadData(&color, 16);
    pPrimitive = BGSPrimitive::CreateAbstract(type, radii, color);
}

bool ExtraPrimitive::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraPrimitive &>(arCompare).pPrimitive != pPrimitive;
}

bool ExtraAmmo::CompareImpl(const BSExtraData &arCompare) const {
    return static_cast<const ExtraAmmo &>(arCompare).uiCount != uiCount;
}

ExtraSayToTopicInfo::ExtraSayToTopicInfo() : BSExtraData(113), pTopic(0), pItem(0), pExclusiveBranch(0), pSoundOutput(0), pCategory(0),
                                         fVoiceTimer(0.0f), fVoiceLengthTotal(0.0f), bVoicePaused(false), bVoiceDone(true), SoundID(0),
                                         pTalkingSequence(0) {}

ExtraSayToTopicInfo::ExtraSayToTopicInfo(DialogueItem *apItem, const BGSSoundOutput *apOutput, const BGSSoundCategory *apCategory) :
                                         BSExtraData(113), pTopic(0), pItem(apItem), pExclusiveBranch(0), pSoundOutput(apOutput),
                                         pCategory(apCategory), fVoiceTimer(0.0f), fVoiceLengthTotal(0.0f), bVoicePaused(false),
                                         bVoiceDone(true), SoundID(0), pTalkingSequence(0) {}

void ExtraSayToTopicInfo::SetTopic(TESTopic *apTopic) {
    pTopic = apTopic;
}

void ExtraSayToTopicInfo::SetVoiceDone(bool abDone) {
    bVoiceDone = abDone;
}

ExtraIgnoredBySandbox::ExtraIgnoredBySandbox() : BSExtraData(124) {}

ExtraPatrolRefInUseData::ExtraPatrolRefInUseData(TESObjectREFR *apUser) : BSExtraData(132) {
    if (apUser)
        User = apUser->GetFormID();
    else
        User = 0;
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

ExtraFollowerSwimBreadcrumbs::ExtraFollowerSwimBreadcrumbs() : BSExtraData(135), eLeaderState(BREADCRUMB_STATE_INVALID),
                                                           LeaderLocation(NiPoint3::ZERO), LeaderNavMeshID(0) {}

const ExtraFollowerSwimBreadcrumb *ExtraFollowerSwimBreadcrumbs::GetFirstCrumb() {
    return CrumbList.GetItem();
}

BGSRefAliasInstanceData::BGSRefAliasInstanceData() : pQuest(0), pAlias(0), pInstancedPackagesA(0) {}

BGSRefAliasInstanceData::BGSRefAliasInstanceData(TESQuest *apQuest, const BGSRefAlias *apAlias,
                                                 const BSTArray<TESPackage *, BSTArrayHeapAllocator> *apInstancePackagesA) :
                                                 pQuest(apQuest), pAlias(apAlias), pInstancedPackagesA(apInstancePackagesA) {}

BGSRefAliasInstanceData::~BGSRefAliasInstanceData() {}

ExtraAliasInstanceArray::ExtraAliasInstanceArray() : BSExtraData(136) {}

int ExtraAliasInstanceArray::PrioritySortFunc(const BGSRefAliasInstanceData &arAlias1, const BGSRefAliasInstanceData &arAlias2) {
    unsigned char uiValue = arAlias1.pQuest->GetPriority();
    unsigned char y = arAlias2.pQuest->GetPriority();
    return y > uiValue ? 1 : y < uiValue ? -1 : 0;
}

void ExtraAliasInstanceArray::RemoveAlias(const BGSRefAlias *apAlias) {
    AutoMemContext tempMemContext69(MC_GAME_EXTRADATA, true, __FILE__, __LINE__);

    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autolock(AliasArrayLock);
    pAliasArrayA.ConditionalRemove([apAlias](const BGSRefAliasInstanceData &arData, bool &arbRemove) -> BSContainer::ForEachResult {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        if (arData.pAlias == apAlias) {
            arbRemove = true;
            eresult = BSContainer::Stop;
        }
        return eresult;
    });
}

void ExtraAliasInstanceArray::PrinttoDebugtxtPackageList(IDebugText *apDebugText) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autolock(AliasArrayLock);
    for (BGSRefAliasInstanceData &rData : pAliasArrayA) {
        const char *pAliasName = rData.pAlias->QName().QString();
        apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Quest: %s(Alias: %s) Package List ", rData.pQuest->GetFormEditorID(), pAliasName);
        if (rData.pInstancedPackagesA) {
            for (unsigned int j = 0; j < rData.pInstancedPackagesA->QSize(); ++j) {
                TESPackage *pcompare = (&rData.pInstancedPackagesA->GetFirst())[j];
                if (pcompare)
                    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Pack %s", pcompare->GetFormEditorID());
            }
        }
    }
}

void BGSRefAliasInstanceData::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 3786);
    apLoadGameBuffer->LoadFormID(pQuest);
    unsigned int iid = 0;
    apLoadGameBuffer->LoadData(&iid, 4);
    if (pQuest)
        pAlias = static_cast<const BGSRefAlias *>(pQuest->GetAlias(iid));
    if (pAlias)
        pInstancedPackagesA = const_cast<BGSRefAlias *>(pAlias)->QAliasPackageArray();
}

void ExtraAliasInstanceArray::FinishLoadGame(TESObjectREFR *apRef) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autolock(AliasArrayLock);
    if (apRef) {
        for (unsigned int i = 0; i < pAliasArrayA.QSize(); ++i) {
            BGSRefAliasInstanceData data = pAliasArrayA[i];
            if ((data.pAlias->QDataAlias() || data.pQuest->IsAliasedRef(data.pAlias->QID(), apRef->GetHandle()))
                && (data.pQuest->QEnabled() || BGSStoryTeller::QInstance().GetIsQuestStarted(data.pQuest))) {
                if (apRef->QExtra().HasExtra(EXTRA_RADIO_DATA))
                    RadioManager::RegisterRadioTransmitter(*apRef, data.pQuest->GetFormID(), 0);
            } else {
                const_cast<BGSRefAlias *>(data.pAlias)->RemoveFromRef(apRef->GetHandle());
                --i;
            }
        }
    }
}

BSSpinLock ExtraPromotedRef::Lock;

ExtraPromotedRef::ExtraPromotedRef() : BSExtraData(140) {}

bool ExtraPromotedRef::IsOwner(TESForm *apOwner) const {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 3983);
    BSAutoLock<BSSpinLock> lock(Lock);
    int index = -1;
    for (unsigned int i = 0; i < PromotedRefOwners.QSize() && index == -1; ++i) {
        if ((&PromotedRefOwners.GetFirst())[i] == apOwner)
            index = i;
    }
    return index != -1;
}

BSSpinLock ExtraLargeRefOwnerCells::Lock;

ExtraAnimationSequencer::~ExtraAnimationSequencer() {
    BGSAnimationSequencer *pSequencer2 = pSequencer;
    delete pSequencer2;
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

ExtraRoomRefData::ExtraRoomRefData() : BSExtraData(119), pData(0) {}

ExtraRoomRefData::ExtraRoomRefData(RoomRefData *apData) : BSExtraData(119), pData(apData) {}

void ExtraAttachedArrows3D::Add(NiAVObject *ap3D, BGSProjectile *apSource) {
    if (DataArray[usNextStorage].ReplaceWith(ap3D, apSource)) {
        ++usOldestStorage;
        if (usOldestStorage == DataArray.QSize())
            usOldestStorage = 0;
    }
    ++usNextStorage;
    if (usNextStorage == DataArray.QSize())
        usNextStorage = 0;
}

SettingT<GameSettingCollection> fAttachedArrowAgeMax("fAttachedArrowAgeMax", 30.0f);

void ExtraAttachedArrows3D::DataItem::FadeOut() {
    NiAVObject *pObject = spArrow3D;
    if (pObject) {
        unsigned __int64 flags = pObject->QFlags();
        if (pObject->QTopFadeNode()) {
            NiAVObject *fadeNode = pObject->IsFadeNode();
            if (fadeNode) {
                fadeNode->SetFlags(fadeNode->QFlags() & ~0x8000);
                fadeNode->SetFlags(fadeNode->QFlags() | 0x4000000000);
            }
        }
    }
}

DataItemTraversalFunctor::DataItemTraversalFunctor(NiAVObject *ap3DRoot) : p3DRoot(ap3DRoot) {}

BSContainer::ForEachResult DataItemTraversalFunctor::operator()(ExtraAttachedArrows3D::DataItem &arDataItem) {
    arDataItem.FinishLoadGame(p3DRoot);
    return BSContainer::Continue;
}

void ExtraAttachedArrows3D::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    unsigned int uiLoadVariableSizedValue = apLoadGameBuffer->LoadVariableSizedValue();
    DataArray.SetSize(uiLoadVariableSizedValue);
    for (unsigned int i = 0; i < uiLoadVariableSizedValue; ++i)
        DataArray[i].LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&usNextStorage, 2, 2);
    apLoadGameBuffer->LoadDataEndian(&usOldestStorage, 2, 2);
}

bool ExtraAttachedArrows3D::DataItem::GetTreeIndex(NiAVObject *ap3DRoot, unsigned short &arusIndex) const {
    bool bfound = false;
    if (spArrow3D && ap3DRoot) {
        bhkNPCollisionObject *pcol = bhkUtilFunctions::FindFirstCollisionObject(spArrow3D->GetParent());
        int iindex = GetCollisionObjectIndexInSceneGraph(ap3DRoot, pcol, true, true, true);
        bfound = iindex >= 0;
        arusIndex = iindex;
    }
    return bfound;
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

void ExtraTextDisplayData::ClearCachedName() {
    DisplayName = BSFixedStringCS::QEmptyString();
}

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

ExtraDecalGroup::ExtraDecalGroup() : BSExtraData(162), pDecalGroup(0) {}

ExtraDecalGroup::~ExtraDecalGroup() {
    BGSDecalGroup *pDecalGroup2 = pDecalGroup;
    delete pDecalGroup2;
}

ExtraRefrPath::ExtraRefrPath() : BSExtraData(161), fCurrentParameter(0.0f) {}

ExtraPatrolRefData::~ExtraPatrolRefData() {
    Clear();
}

void ExtraPatrolRefData::Clear() {
    PatrolRefData *pPatrolData2 = pPatrolData;
    delete pPatrolData2;
    pPatrolData = 0;
}

ExtraInteraction::ExtraInteraction(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> &arspInteraction) :
                                   BSExtraData(169) {
    BSASSERT(0x1437, arspInteraction != 0, "ExtraInteraction: Null interaction assigned to extra data.");
    InteractionsA.Add(arspInteraction);
}

void ExtraInteraction::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    if (InteractionsA.QSize() > 0)
        InteractionsA[0]->SaveGame(apSaveGameBuffer);
}

void ExtraInteraction::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    RefrInteraction::LoadGame(apLoadGameBuffer);
}

void ExtraInteraction::FinishLoadGame(Actor *apActor) {
    if (InteractionsA.QSize() > 0) {
        BSTSmartPointer<RefrInteraction> spinteraction(InteractionsA.GetFirst().GetPtr());
        if (apActor && spinteraction) {
            if (apActor->GetActorHandle() == spinteraction->QActorHandle())
                spinteraction->FinishLoadGame();
        }
    }
}

ExtraPowerArmor::ExtraPowerArmor() : BSExtraData(187), hArmorFurniture(BSUntypedPointerHandle<21, 5>::hNull),
                                 uiArmorFurnitureCollisionGroup(0xFFFFFFFF), pArmorRace(0), cState(0), bAllowExit(true) {}

void ExtraPowerArmor::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Actor *pActor = apLoadGameBuffer->GetActor();
    BSASSERT(0x1497, pActor != 0, "ExtraPowerArmor being loaded without an associated actor; something is very wrong here");
    apLoadGameBuffer->LoadFormID(hArmorFurniture);
    apLoadGameBuffer->LoadDataEndian(&cState, 1, 1);
    if (apLoadGameBuffer->GetVersion() >= 16 && apLoadGameBuffer->GetVersion() < 61) {
        int iValue;
        apLoadGameBuffer->LoadDataEndian(&iValue, 1, 1);
    }
    bAllowExit = true;
    if (pActor && cState == 2)
        PowerArmor::LoadGame(*pActor);
}

void ExtraPowerArmor::FinishLoadGame(Actor &) {
}

ExtraPowerArmorPreload::ExtraPowerArmorPreload() : BSExtraData(205), bPostProcessed(false) {}

ExtraPowerArmorPreload::~ExtraPowerArmorPreload() {
    spPreloadedPowerArmorData = 0;
}

ExtraWaterData::ExtraWaterData(BGSWaterCollisionManager::BGSWaterUpdateI *apWater) : BSExtraData(170), spWater(apWater), pCurrentArray(0) {}

ExtraWaterData::~ExtraWaterData() {
    BSCurrent::ActionArray *pCurrentArray2 = pCurrentArray;
    delete pCurrentArray2;
}

bool ExtraWaterCurrentZoneData::CompareImpl(const BSExtraData &arCompare) const {
    return kAngularVelocity.x != static_cast<const ExtraWaterCurrentZoneData &>(arCompare).kAngularVelocity.x
        || kAngularVelocity.y != static_cast<const ExtraWaterCurrentZoneData &>(arCompare).kAngularVelocity.y
        || kAngularVelocity.z != static_cast<const ExtraWaterCurrentZoneData &>(arCompare).kAngularVelocity.z
        || kLinearVelocity.x != static_cast<const ExtraWaterCurrentZoneData &>(arCompare).kLinearVelocity.x
        || kLinearVelocity.y != static_cast<const ExtraWaterCurrentZoneData &>(arCompare).kLinearVelocity.y
        || kLinearVelocity.z != static_cast<const ExtraWaterCurrentZoneData &>(arCompare).kLinearVelocity.z;
}

ExtraGroupConstraint::ExtraGroupConstraint() : BSExtraData(174), iConstraintType(0), hEntityB(BSUntypedPointerHandle<21, 5>::hNull),
                                           ConstraintOffsetA(NiPoint3::ZERO), ConstraintOffsetB(NiPoint3::ZERO),
                                           uiOriginalCollisionGroupB(0), fDynamicMassScaleB(1.0f) {}

ExtraGroupConstraint::ExtraGroupConstraint(int aiConstraintType,
                                           BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahEntityB,
                                           const BSFixedString &arAttachNodeNameA, const BSFixedString &arAttachNodeNameB,
                                           const NiPoint3 &arConstraintOffsetA, const NiPoint3 &arConstraintOffsetB,
                                           unsigned int auiOriginalCollisionGroupB, float afDynamicMassScaleB) : BSExtraData(174),
                                           iConstraintType(aiConstraintType), hEntityB(ahEntityB), AttachNodeNameA(arAttachNodeNameA),
                                           AttachNodeNameB(arAttachNodeNameB), ConstraintOffsetA(arConstraintOffsetA),
                                           ConstraintOffsetB(arConstraintOffsetB), uiOriginalCollisionGroupB(auiOriginalCollisionGroupB),
                                           fDynamicMassScaleB(afDynamicMassScaleB) {}

void ExtraGroupConstraint::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&iConstraintType, 4, 4);
    apLoadGameBuffer->LoadFormID(hEntityB);
    apLoadGameBuffer->LoadStringA(AttachNodeNameA);
    apLoadGameBuffer->LoadStringA(AttachNodeNameB);
    apLoadGameBuffer->LoadDataEndian(&ConstraintOffsetA, 12, 4);
    apLoadGameBuffer->LoadDataEndian(&ConstraintOffsetB, 12, 4);
    apLoadGameBuffer->LoadDataEndian(&uiOriginalCollisionGroupB, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fDynamicMassScaleB, 4, 4);
}

void ExtraGroupConstraint::FinishLoadGame(TESObjectREFR *apRef) {
}

void ExtraGroupConstraint::Revert(TESObjectREFR *apRef) {
}

void ExtraGroupConstraint::ConfigureConstraint(TESObjectREFR *, bool) {
}

ExtraCellGrassData::ExtraCellGrassData() : BSExtraData(167) {}

ExtraScriptedAnimDependence::ExtraScriptedAnimDependence() : BSExtraData(175) {}

ExtraScriptedAnimDependence::~ExtraScriptedAnimDependence() {
}

ExtraRaceData::ExtraRaceData() : BSExtraData(177) {}

ExtraRaceData::~ExtraRaceData() {
    spPreloadedRaceData = 0;
}

ExtraMagicCaster::ExtraMagicCaster() : BSExtraData(49) {}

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

ExtraInstanceData::ExtraInstanceData() : BSExtraData(186), pBase(0) {}

ExtraInstanceData::ExtraInstanceData(const TESBoundObject *apBase, TBO_InstanceData *apData) : BSExtraData(186), pBase(apBase),
                                     spData(apData) {}

void ExtraInstanceData::Copy(const ExtraInstanceData *apCopy) {
    pBase = apCopy->pBase;
    spData = apCopy->spData;
}

ExtraInputEnableLayer::ExtraInputEnableLayer() : BSExtraData(189) {}

void ExtraInputEnableLayer::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    unsigned int uilayerID = !pLayer.GetPtr() ? 0xFFFFFFFF : pLayer->QLayerID();
    if (4 == 4)
        apSaveGameBuffer->SaveData(&uilayerID, 4, 0);
    else
        apSaveGameBuffer->SaveData(reinterpret_cast<const hkVector4f *>(&uilayerID), 4, 0);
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

ExtraDirectAtTarget::ExtraDirectAtTarget() : BSExtraData(195) {}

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

void ExtraRadioReceiver::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveData(&Data.fFrequency, 4, 0);
    apSaveGameBuffer->SaveData(&Data.fVolume, 4, 0);
    apSaveGameBuffer->SaveData(&Data.bActive, 1, 0);
    apSaveGameBuffer->SaveFormID(Data.pOutputOverride ? Data.pOutputOverride->GetFormID() : 0, 0);
}

void ExtraRadioReceiver::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&Data.fFrequency, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&Data.fVolume, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&Data.bActive, 1, 1);
    unsigned int uiValue = 0;
    apLoadGameBuffer->LoadFormID(uiValue);
    Data.pOutputOverride = dynamic_cast<BGSSoundOutput *>(TESForm::GetFormByNumericID(uiValue));
}

bool ExtraRadioReceiver::CompareImpl(const BSExtraData &arCompare) const {
    return !(Data == static_cast<const ExtraRadioReceiver &>(arCompare).Data);
}

void ExtraRadioRepeater::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID(TransmitterToRepeat);
    apLoadGameBuffer->LoadDataEndian(&InnerRadius, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&OuterRadius, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&UnlimitedRange, 1, 1);
}

bool ExtraRadioRepeater::CompareImpl(const BSExtraData &arCompare) const {
    return TransmitterToRepeat != static_cast<const ExtraRadioRepeater &>(arCompare).TransmitterToRepeat
        || InnerRadius != static_cast<const ExtraRadioRepeater &>(arCompare).InnerRadius
        || OuterRadius != static_cast<const ExtraRadioRepeater &>(arCompare).OuterRadius
        || UnlimitedRange != static_cast<const ExtraRadioRepeater &>(arCompare).UnlimitedRange;
}

bool ExtraAnimSounds::CompareImpl(const BSExtraData &arCompare) const {
    const ExtraAnimSounds *pcomp = static_cast<const ExtraAnimSounds *>(&arCompare);
    bool bdifferent = SoundsMap.QSize() != pcomp->SoundsMap.QSize();
    if (!bdifferent) {
        SoundsMap.ForEach([&](const BSFixedString &aKey, const SoundDataSmartPtr &aspMyData) -> BSContainer::ForEachResult {
            SoundDataSmartPtr spotherData;
            bdifferent = !pcomp->SoundsMap.GetAt(aKey, spotherData) || *aspMyData != *spotherData;
            return bdifferent ? BSContainer::Stop : BSContainer::Continue;
        });
    }
    return bdifferent;
}

ExtraRefWeaponSounds::ExtraRefWeaponSounds(const BGSSoundKeywordMapping &arMapping) : BSExtraData(210), pMapping(&arMapping) {}

ExtraRefWeaponSounds::~ExtraRefWeaponSounds() {
}

void ExtraCulledBone::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator> *pTArray = &CulledBoneA;
    unsigned int uiValue = pTArray ? CulledBoneA.QSize() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiValue);
    for (unsigned int i = 0; i < uiValue; ++i)
        apSaveGameBuffer->SaveString((*pTArray)[i].First.QString(), 0);
}

void ExtraCulledBone::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    unsigned int uiLoadVariableSizedValue = apLoadGameBuffer->LoadVariableSizedValue();
    CulledBoneA.SetSize(uiLoadVariableSizedValue);
    for (unsigned int i = 0; i < uiLoadVariableSizedValue; ++i)
        apLoadGameBuffer->LoadStringA(CulledBoneA[i].First);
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

namespace ExtraObjectBreakableNS {

BSFixedString DestructionNodeNameSC("DestructionNode");

}  // namespace ExtraObjectBreakableNS

bool ExtraObjectBreakable::ContainsBreakableData(NiAVObject &ar3d) {
    return ar3d.GetObjectByName(DestructionNodeNameSC) != 0;
}

NiAVObject *ExtraObjectBreakable::GetDestructionNode(NiAVObject &ar3d) {
    return ar3d.GetObjectByName(DestructionNodeNameSC);
}

namespace BreakableFXManager {

SettingT<INISettingCollection> fBreakableFXExpireTimeSec("fBreakableFXExpireTimeSec:Breakables", 2.5f);
SettingT<INISettingCollection> fBreakableFXStopTimeSec("fBreakableFXStopTimeSec:Breakables", 1.0f);
BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator> ActiveBreakableFXA;

}  // namespace BreakableFXManager

bool ExtraObjectBreakable::CompareImpl(const BSExtraData &arCompare) const {
    ArrayEqualFunctor<float, float> compare;
    return CompareArrays(static_cast<const ExtraObjectBreakable &>(arCompare).BodyHealthA, BodyHealthA, compare);
}

void ExtraObjectBreakable::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    unsigned int saveGameArrayCount = &BodyHealthA ? BodyHealthA.QSize() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(saveGameArrayCount);
    for (unsigned int arrayLoop = 0; arrayLoop < saveGameArrayCount; ++arrayLoop)
        apSaveGameBuffer->SaveData(&(&BodyHealthA.GetFirst())[arrayLoop], 4, 0);
}

void ExtraObjectBreakable::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    unsigned int saveGameArrayCount = apLoadGameBuffer->LoadVariableSizedValue();
    BodyHealthA.SetSize(saveGameArrayCount);
    for (unsigned int arrayLoop = 0; arrayLoop < saveGameArrayCount; ++arrayLoop)
        apLoadGameBuffer->LoadData(&(&BodyHealthA.GetFirst())[arrayLoop], 4);
}

void ExtraObjectBreakable::FinishLoadGame(TESObjectREFR &arRefr) {
    NiAVObject *pGet3D = arRefr.Get3D();
    if (pGet3D)
        AttachBodiesBasedOnHealth(*pGet3D);
}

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

void ExtraIgnoredAttractKeywords::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    unsigned int saveGameArrayCount = &IgnoredKeywordsA ? IgnoredKeywordsA.QSize() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(saveGameArrayCount);
    for (unsigned int arrayLoop = 0; arrayLoop < saveGameArrayCount; ++arrayLoop)
        apSaveGameBuffer->SaveFormID(IgnoredKeywordsA[arrayLoop], 0);
}

void ExtraIgnoredAttractKeywords::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    unsigned int uiLoadVariableSizedValue = apLoadGameBuffer->LoadVariableSizedValue();
    IgnoredKeywordsA.SetSize(uiLoadVariableSizedValue);
    for (unsigned int i = 0; i < uiLoadVariableSizedValue; ++i) {
        const BGSKeyword **pValue = &IgnoredKeywordsA[0];
        unsigned int uiValue = 0;
        apLoadGameBuffer->LoadFormID(uiValue);
        pValue[i] = dynamic_cast<BGSKeyword *>(TESForm::GetFormByNumericID(uiValue));
    }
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

void ExtraAnimGraphPreload::ReleaseInitialSubgraphs() {
    if (bTaskCompleted) {
        BSTSmartPointer<BSAnimationGraphManager> spanimGraphMgr;
        if (GetAnimationGraphManager(spanimGraphMgr)) {
            AnimationSystemUtils::ReleaseSubGraph(spanimGraphMgr, SubGraphHandleA.GetFirst());
            AnimationSystemUtils::ReleaseSubGraph(spanimGraphMgr, (&SubGraphHandleA.GetFirst())[2]);
        }
    }
}

void ExtraAnimGraphPreload::ReleaseFurnitureSubgraph() {
    if (bTaskCompleted) {
        BSTSmartPointer<BSAnimationGraphManager> spanimGraphMgr;
        if (GetAnimationGraphManager(spanimGraphMgr))
            AnimationSystemUtils::ReleaseSubGraph(spanimGraphMgr, (&SubGraphHandleA.GetFirst())[5]);
    }
}

void ExtraAnimGraphPreload::ReloadWeaponGraph(Actor &arActor) {
    if (bTaskCompleted) {
        BSTSmartPointer<BSAnimationGraphManager> spanimGraphMgr;
        if (GetAnimationGraphManager(spanimGraphMgr)) {
            AnimationSystemUtils::ReleaseSubGraph(spanimGraphMgr, SubGraphHandleA[2]);
            BSScrapArray<const IKeywordFormBase *> keywordBaseA(2);
            MiddleHighUtil::AddActorWeaponsToTargetKeywords(arActor, keywordBaseA);
            IO_TASK_PRIORITY priority = IO_TASK_PRIORITY_MID;
            BGSAnimationSubGraphDataSingleton::Role role = BGSAnimationSubGraphDataSingleton::SGR_WEAPON;
            BGSAnimationSystemUtils::RequestAnimationSubGraph(arActor, *pRace, *spanimGraphMgr, role, keywordBaseA, priority,
                SubGraphHandleA[2], WeaponSubGraphID, &WeaponIdleManagerRootsA);
        }
    }
}

void ExtraEssentialProtected::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&Essential, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&Protected, 1, 1);
}

void ExtraEssentialProtected::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveDataEndian(&Essential, 1, 1, 0);
    apSaveGameBuffer->SaveDataEndian(&Protected, 1, 1, 0);
}

void ExtraPowerLinks::Load(TESFile *apFile) {
    if (apFile->GetTESChunk() == XPLK_ID) {
        Element element;
        if (apFile->GetChunkSize() != 8)
            apFile->GetChunkData(&element, 4);
        else
            apFile->GetChunkData(&element, 8);
        PowerLinksA.Add(element);
    }
}

void ExtraPowerLinks::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    unsigned int saveGameArrayCount = &PowerLinksA ? PowerLinksA.QSize() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(saveGameArrayCount);
    for (unsigned int arrayLoop = 0; arrayLoop < saveGameArrayCount; ++arrayLoop) {
        Element *items = &PowerLinksA.GetFirst();
        apSaveGameBuffer->SaveFormID(items[arrayLoop].FormID, 0);
        apSaveGameBuffer->SaveData(&items[arrayLoop].LinkType, 4, 0);
    }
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
