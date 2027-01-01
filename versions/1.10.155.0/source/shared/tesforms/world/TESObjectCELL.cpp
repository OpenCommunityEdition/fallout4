#include <ctype.h>
#include <float.h>
#include <intrin.h>
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "bscore/bsassert.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstimer.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstscrapset.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bscore/win32/bsstring_win32.h"
#include "bsdevices/xprefsettings.h"
#include "bshavok/bhkautoworldmark.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bshavok/bhkworldm.h"
#include "bshavok/hknpbackfacecollisionmodifier.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/bsmultiboundroom.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsparticlesystemmanager.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsportal.h"
#include "bsmain/bsportalgraph.h"
#include "bsmain/bsscenegraph.h"
#include "bsmain/bsxflags.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceutil.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "bsshader/bspreculledobjects.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/shadowscenenode.h"
#include "bsshader/visibility/bsprecomputedvisibility.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsjobs.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/animation/bsragdollcontactlistenermodifierinterface.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/playercharacter.h"
#include "game/ai/playerregionstate.h"
#include "game/ai/processlists.h"
#include "game/misc/calendar.h"
#include "game/misc/main.h"
#include "game/misc/seendata.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectgarbage.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitlist.h"
#include "havok/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/physics/physics/dynamics/world/events/hknpeventtype.h"
#include "havok/physics/physics/dynamics/world/hknpworldcinfo.h"
#include "havok/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "shared/extradata/extradatacell.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/fileio/modelloader.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/havok/cellhfcollision.h"
#include "shared/havok/exteriorcellsingleton.h"
#include "shared/havok/focollisionlistener.h"
#include "shared/havok/ragdollfurniturelistener.h"
#include "shared/havok/testraplistener.h"
#include "shared/misc/bgsdecalmanager.h"
#include "shared/misc/bgsgrassmanager.h"
#include "shared/misc/bgsobjectvisibilitymanager.h"
#include "shared/misc/bsattachrefcontroller.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/navmesh/navmesharray.h"
#include "shared/pathfinding/obstacle/navmeshobstaclemanager.h"
#include "shared/regions/tesregion.h"
#include "shared/regions/tesregionlist.h"
#include "shared/sky/sky.h"
#include "shared/tesforms/character/bgsrelationship.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/gameplay/bgsacousticspace.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgsmusictype.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/world/bgscombinedcellgeometrydb.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/bgslightingtemplate.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesimagespace.h"
#include "shared/tesforms/world/tesland.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectcell.local.h"
#include "shared/tesforms/world/tesobjectcell_priv.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"
#include "shared/tesforms/world/tesweather.h"
#include "shared/tesforms/world/tesworldspace.h"
#include "shared/water/bgswatercollisionmanager.h"
#include "shared/water/teswater.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\World\\TESObjectCELL.cpp"
namespace BGSCombinedCellGeometryDB { void KillSDM(); }
namespace FOIslandActivationListener { void RemoveFromWorld(bhkWorld *apWorld); }
namespace { extern ExteriorCellSingleton *pExteriorCellSingleton; }
namespace CELLJobs { extern BSTArray<CELLJobs::AnimatedRefJobData> AnimatedRefJobDataA; }
extern SettingT<INISettingCollection> uDefaultCombinedObjectLevelsXY;
extern SettingT<INISettingCollection> uDefaultCombinedObjectLevelsZ;
namespace CELLJobs { extern BSTArray<AnimatedRefJobData, BSTArrayHeapAllocator> AnimatedRefJobDataA; }
extern SettingT<INISettingCollection> bAllowPluginPreCalcDataWipe;
extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace TESObjectREFR_Events { void SendCellFullyLoaded(TESObjectCELL *); }
namespace TESObjectREFR_Events { void SendCellReadyToApplyDecals(TESObjectCELL *); }
namespace TESObjectREFR_Events { void RegisterForCellReadyToApplyDecals(BSTEventSink<TESCellReadyToApplyDecalsEvent> *); }
namespace TESObjectREFR_Events { void UnregisterForCellReadyToApplyDecals(BSTEventSink<TESCellReadyToApplyDecalsEvent> *); }
extern BSTimer appTimer;
extern SettingT<INISettingCollection> bUseCombinedObjects;
extern TES *tes;
namespace BGSCombinedCellGeometryDB { BSResource::ErrorCode UpdateRequest(BSResource::RHandleType<BSResource::Entry<Data *, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> > &, NiPointer<QueuedFile> &, const TESObjectCELL *, IO_TASK_PRIORITY); }
extern const float fHk2BSScaleSC;
extern TESObjectCELL *pLastCheckedPointCell;
extern TESObjectSTAT *pPlaneMarker;
extern TESObjectSTAT *pPortalMarker;
extern SettingT<INISettingCollection> bUseAttachRefController;
extern SettingT<INISettingCollection> bDefaultCOCPlacement;
extern SettingT<INISettingCollection> fFlickeringLightDistance;
namespace HavokWorldProps {
extern const float fIntHavokWorldSizeSC;
}
namespace CELLJobs {
int QueueRef(BSPointerHandle<TESObjectREFR> ahRef, const RunAnimationsParams &arParams);
}
namespace CELLJobs {
void Queue3D(NiAVObject *ap3D, const RunAnimationsParams &arParams, bool abAllowTransformUpdates);
}
namespace CELLJobs {
void QueueFlickeringLight(BSPointerHandle<TESObjectREFR> ahRef, const RunAnimationsParams &arParams);
}
extern SettingT<INISettingCollection> iNumCellWorldExtents;
namespace FOIslandActivationListener {
void AddToWorld(bhkWorld *apWorld);
}
namespace FOIslandActivationListener {
void RemoveFromWorld(bhkWorld *apWorld);
}
extern SettingT<GameSettingCollection> fWeatherFlashDirectional;

SettingT<INISettingCollection> bUseCombinedObjects("bUseCombinedObjects:General", true);
SettingT<INISettingCollection> bAllowPluginPreCalcDataWipe("bAllowPluginPreCalcDataWipe:General", true);
SettingT<INISettingCollection> bUseMultibounds("bUseMultibounds:General", true);
SettingT<INISettingCollection> iNumCellWorldExtents("iNumCellWorldExtents:Havok", 128);
SettingT<INISettingCollection> iMinAnimatedRefDelayFrames("iMinAnimatedRefDelayFrames:Animation", 1);
SettingT<INISettingCollection> iMaxAnimatedRefDelayFrames("iMaxAnimatedRefDelayFrames:Animation", 1);
SettingT<INISettingCollection> iMaxAnimatedRefPhysicsDelayFrames("iMaxAnimatedRefPhysicsDelayFrames:Animation", 1);
SettingT<INISettingCollection> uDistantObjectExtraHideDelayMS("uDistantObjectExtraHideDelayMS:LOD", 0u);
SettingT<INISettingCollection> fFlickeringLightDistance("fFlickeringLightDistance:General", 1024.0f);
SettingT<INISettingCollection> fSmallObjectSize("fSmallObjectSize:General", 100.0f);
SettingT<INISettingCollection> bDefaultCOCPlacement("bDefaultCOCPlacement:General", false);

namespace {

BGSDefaultObject Skip3DLoadOnVertibird_DO("Skip3DLoadOnVertibird", 4,
    "Put this keyword on an object to have it skip 3D load during vertibird flights.");

BGSDefaultObject EMSystemTurfLink_DO("EMSystemTurfLink", 4, "This is the keyword used to link EMS actors to their turf.");
BGSDefaultObject HoursToRespawnCellMult_DO("HoursToRespawnCellMult_DO", 11, "Global multiplier for the iHoursToRespawnCell GameSetting");

BGSDefaultObject HoursToRespawnCellClearedMult_DO("HoursToRespawnCellClearedMult_DO", 11,
    "Global multiplier for the iHoursToRespawnCellCleared GameSetting");

}  // namespace

SettingT<GameSettingCollection> TESObjectCELL::sDefaultCellName("sDefaultCellName", "Wilderness");
SettingT<GameSettingCollection> TESObjectCELL::fSeenDataUpdateRadius("fSeenDataUpdateRadius", 1024.0f);
SettingT<GameSettingCollection> TESObjectCELL::iHoursToClearCorpses("iHoursToClearCorpses", 24);
SettingT<GameSettingCollection> TESObjectCELL::iHoursToRespawnCell("iHoursToRespawnCell", 72);
SettingT<GameSettingCollection> TESObjectCELL::iHoursToRespawnCellCleared("iHoursToRespawnCellCleared", 144);
SettingT<GameSettingCollection> TESObjectCELL::fSkyCellRefProcessDistanceMult("fSkyCellRefProcessDistanceMult", 10.0f);
SettingT<GameSettingCollection> TESObjectCELL::sDefaultInteriorCubeMapName("sDefaultCubeMap", "Cubemaps\\CaveGreenCube_e.dds");

namespace {

CollectedObjectEntry::CollectedObjectEntry(const CollectedObjectEntry &arRhs) : Key(arRhs.Key), pValue(arRhs.pValue) {}

CollectedObjectEntry::~CollectedObjectEntry() {}

const CollectedObjectEntry &CollectedObjectEntry::operator=(const CollectedObjectEntry &arRhs) {
    Key = arRhs.Key;
    pValue = arRhs.pValue;
    return *this;
}

unsigned int CollectedObjectEntry::QKey() const {
    return Key;
}

CollectedObjectData *CollectedObjectEntry::QValue() const {
    return pValue;
}

void CollectedObjectEntry::Set(unsigned int aKey, CollectedObjectData *apValue) {
    Key = aKey;
    pValue = apValue;
}

void CollectedObjectEntry::SetValue(CollectedObjectData *apValue) {
    pValue = apValue;
}

void QueueCellReference(TESObjectCELL *apCell, NiPointer<TESObjectREFR> &arspRef, IO_TASK_PRIORITY aPriority, bool aHighPriorityOnly) {
    if (arspRef->Get3D() && !arspRef->HasTemp3D()) {
        if (!TESObjectCELL::CheckRefWants3D(apCell, arspRef))
            arspRef->Set3D(0, true);
    } else if (TESObjectCELL::CheckRefWants3D(apCell, arspRef) && (!aHighPriorityOnly || arspRef->Is3DHighPriority()))
        ModelLoader::QInstance().QueueReference(arspRef, aPriority, true);
}

BSFixedString pDrawName("MaxHeightNode");
BSFixedString pMaxHeightPath("Data\\MaxHeights");
BSFixedString pVisDataPath("Data\\Vis");

}  // namespace

unsigned int TESObjectCELL::QNonOccluderCombinedObjectBit() {
    return 0x80000000;
}

namespace CELLJobs {

BSTArray<CELLJobs::AnimatedRefJobData, BSTArrayHeapAllocator> AnimatedRefJobDataA;

void RunMPS(void *apData) {
    NiUpdateData UpdateData(Main::QFrameAnimTime(), 1);
    BSParticleSystemManager::GetMasterParticleSystemManager()->UpdateChild(UpdateData, reinterpret_cast<unsigned int>(apData));
}

TransUpdateFunctor::TransUpdateFunctor(const AnimatedRefJobData &arData, NiUpdateData &arUpdateData) : rData(arData),
                                       rUpdateData(arUpdateData) {
    (*this)(arData.sp3D);
}

AnimatedRefJobData &GetJobData(unsigned int aIndex) {
    return AnimatedRefJobDataA[aIndex];
}

void FlickerngLightJob(void *apData) {
    NiPointer<TESObjectREFR> spLight;
    BSPointerHandleManagerInterface<TESObjectREFR,
        HandleManager>::GetSmartPointer((&AnimatedRefJobDataA.GetFirst())[static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(apData))].hRef, spLight);
    if (spLight) {
        TESObjectLIGH *plight = static_cast<TESObjectLIGH *>(spLight->GetObjectReference());
        REFR_LIGHT lightData;
        if (plight && spLight->GetLight(lightData))
            plight->Update(lightData, spLight, appTimer.QDeltaSeconds());
    }
}

}  // namespace CELLJobs

namespace HavokWorldProps {

const float fIntHavokWorldSizeSC = fHk2BSScaleSC * 3250.0f;

}  // namespace HavokWorldProps

void TESObjectCELL::SetDecalsQueued(bool abQueued) {
    if (pLoadedData)
        pLoadedData->bDecalsQueued = abQueued;
}

void TESObjectCELL::CellRefLockLeave() {
    kSpinLock.Unlock();
}

void TESObjectCELL::ClearPreCalcedData() {
    if (bAllowPluginPreCalcDataWipe.Bool()) {
        ReAddCombinedObjectRefs();
        spExtraList->RemoveExtra(197);
        usVisCalcDate = 0;
        usPreCombineDate = 0;
    }
}

TESForm *TESObjectCELL::CreateDuplicateForm(bool abValue, BSTHashMap<TESForm *, TESForm *, BSTDefaultScatterTable> *apTHashMap) {
    return 0;
}

void TESObjectCELL::SetInterior(bool abVal) {
    if (abVal)
        sCellFlags |= 1;
    else
        sCellFlags &= ~0x1;
}

void TESObjectCELL::SetPublic(bool abVal) {
    if (abVal)
        sCellFlags |= 0x20;
    else
        sCellFlags &= ~0x20;
    AddChange(2);
}

void TESObjectCELL::SetTempPublic(bool abVal) {
    if (abVal)
        sCellFlags |= 0x40;
    else
        sCellFlags &= ~0x40;
    AddChange(2);
}

void TESObjectCELL::SetWarnToLeave(bool abVal) {
    if (abVal)
        sCellFlags |= 0x200;
    else
        sCellFlags &= ~0x200;
    AddChange(2);
}

void TESObjectCELL::SetFullySeen(bool abVal) {
    if (abVal)
        sCellGameFlags |= 1;
    else
        sCellGameFlags &= ~0x1;
    AddChange(2);
}

bool TESObjectCELL::GetOffLimits() {
    return (GetFormFlags() & 0x20000) ? true : false;
}

bool TESObjectCELL::PlayerFollowersCantWarpHere() const {
    return (sCellFlags & 0x2000) ? true : false;
}

void TESObjectCELL::SetPlayerFollowersCantWarpHere(bool abVal) {
    if (abVal)
        sCellFlags |= 0x2000;
    else
        sCellFlags &= ~0x2000;
}

TESObjectCELL::QUAD_HIDE_STATE TESObjectCELL::GetHideLand(unsigned int aiQuad) const {
    int eState = 0;
    if (!GetInterior() && pWorldSpace && pWorldSpace->GetNoLand()) {
        eState += 2;
    } else if (!GetInterior() && pCellData) {
        int iData = static_cast<EXTERIOR_DATA *>(pCellData)->cLandHideFlags;
        if (iData & 1 << aiQuad) {
            bool bSet = iData & 1 << static_cast<unsigned char>(aiQuad + 4) ? true : false;
            eState = bSet + 1;
        }
    }
    return static_cast<QUAD_HIDE_STATE>(eState);
}

TESObjectCELL::QUAD_HIDE_STATE TESObjectCELL::GetHideLand(const NiPoint3A &arPos) const {
    float fValue = fmodf(arPos.x, 4096.0f);
    float y = fmodf(arPos.y, 4096.0f);
    if (!(fValue > 0.0f))
        fValue += 4096.0f;
    fValue = fabsf(fValue);
    if (!(y > 0.0f))
        y += 4096.0f;
    y = fabsf(y);
    int quad = !(y >= 2048.0f) ? 0 : 2;
    quad += fValue >= 2048.0f;
    return GetHideLand(quad);
}

void TESObjectCELL::SetHideLand(unsigned int aiQuad, TESObjectCELL::QUAD_HIDE_STATE aeState) {
    if (GetInterior())
        return;
    EXTERIOR_DATA *pdata = static_cast<EXTERIOR_DATA *>(pCellData);
    if (!pdata)
        return;
    switch (aeState) {
    case QUAD_NORMAL: {
        unsigned char mask = 1 << aiQuad + 4 | 1 << aiQuad;
        pdata->cLandHideFlags &= static_cast<unsigned char>(~static_cast<int>(mask));
        return;
    }
    case QUAD_CULLED:
        pdata->cLandHideFlags = static_cast<unsigned char>(pdata->cLandHideFlags) & static_cast<unsigned char>(~(1 << aiQuad + 4)) | static_cast<unsigned char>(1 << aiQuad);
        return;
    case QUAD_MISSING: {
        unsigned char uiValue = 1 << aiQuad + 4 | 1 << aiQuad;
        pdata->cLandHideFlags |= uiValue;
        return;
    }
    default:
        return;
    }
}

const EXTERIOR_DATA *TESObjectCELL::GetExteriorData() const {
    return GetInterior() ? nullptr : pCellDataExterior;
}

INTERIOR_DATA *TESObjectCELL::GetInteriorData() {
    return !GetInterior() ? nullptr : pCellDataInterior;
}

const INTERIOR_DATA *TESObjectCELL::GetInteriorData() const {
    return !GetInterior() ? nullptr : pCellDataInterior;
}

unsigned int TESObjectCELL::GetDataAmbient() {
    const INTERIOR_DATA *pdata = GetInteriorData();
    if (pdata) {
        if (GetLightingTemplateInheritanceFlag(0x1) && pLightingTemplate)
            return pLightingTemplate->GetDataAmbient();
        else
            return pdata->iAmbient;
    }
    return 0;
}

const BGSDirectionalAmbientLightingColors *TESObjectCELL::GetDataDirectionalAmbientColors() const {
    const INTERIOR_DATA *pdata = GetInteriorData();
    if (pdata) {
        if (GetLightingTemplateInheritanceFlag(0x1) && pLightingTemplate) {
            const BGSDirectionalAmbientLightingColors *pcol = &pLightingTemplate->GetDirectionalAmbientData();
            return pcol;
        } else {
            return &pdata->DirectionalAmbientLightingColors;
        }
    }
    return nullptr;
}

void TESObjectCELL::SetDataAmbient(unsigned int aiVal) {
    if (GetInterior() && !GetUseSkyLighting()) {
        INTERIOR_DATA *pdata = GetInteriorData();
        if (pdata)
            pdata->iAmbient = aiVal;
    }
}

unsigned int TESObjectCELL::GetDataDirectional() {
    const INTERIOR_DATA *pdata = GetInteriorData();
    if (pdata) {
        if (GetLightingTemplateInheritanceFlag(0x2) && pLightingTemplate)
            return pLightingTemplate->GetDataDirectional();
        else
            return pdata->iDirectional;
    }
    return 0;
}

void TESObjectCELL::SetDataDirectional(unsigned int aiVal) {
    if (GetInterior() && !GetUseSkyLighting()) {
        INTERIOR_DATA *pdata = GetInteriorData();
        if (pdata)
            pdata->iDirectional = aiVal;
    }
}

unsigned int TESObjectCELL::GetDataFogNear() {
    const INTERIOR_DATA *pdata = GetInteriorData();
    if (pdata) {
        if (GetLightingTemplateInheritanceFlag(0x4) && pLightingTemplate)
            return pLightingTemplate->GetDataFogNear();
        return pdata->iFogColorNear;
    }
    return 0;
}

unsigned int TESObjectCELL::GetDataFogFar() {
    const INTERIOR_DATA *pdata = GetInteriorData();
    if (pdata) {
        if (GetLightingTemplateInheritanceFlag(0x4) && pLightingTemplate)
            return pLightingTemplate->GetDataFogFar();
        return pdata->iFogColorFar;
    }
    return 0;
}

unsigned int TESObjectCELL::GetDataFogHighNear() {
    const INTERIOR_DATA *pdata = GetInteriorData();
    if (pdata) {
        if (GetLightingTemplateInheritanceFlag(0x4) && pLightingTemplate)
            return pLightingTemplate->GetDataFogHighNear();
        return pdata->iFogColorHighNear;
    }
    return 0;
}

unsigned int TESObjectCELL::GetDataFogHighFar() {
    const INTERIOR_DATA *pdata = GetInteriorData();
    if (pdata) {
        if (GetLightingTemplateInheritanceFlag(0x4) && pLightingTemplate)
            return pLightingTemplate->GetDataFogHighFar();
        return pdata->iFogColorHighFar;
    }
    return 0;
}

void TESObjectCELL::GetDataFogNearColor(NiColor &acolColor) {
    unsigned int iColor = GetDataFogNear();
    acolColor.r = static_cast<unsigned char>(iColor) / 255.0f;
    acolColor.g = static_cast<unsigned char>(static_cast<unsigned short>(iColor) >> 8) / 255.0f;
    acolColor.b = static_cast<unsigned char>(iColor >> 16) / 255.0f;
    acolColor *= GetDataFogNearColorScale();
}

void TESObjectCELL::GetDataFogFarColor(NiColor &acolColor) {
    unsigned int iColor = GetDataFogFar();
    acolColor.r = static_cast<unsigned char>(iColor) / 255.0f;
    acolColor.g = static_cast<unsigned char>(static_cast<unsigned short>(iColor) >> 8) / 255.0f;
    acolColor.b = static_cast<unsigned char>(iColor >> 16) / 255.0f;
    acolColor *= GetDataFogFarColorScale();
}

void TESObjectCELL::GetDataFogHighNearColor(NiColor &acolColor) {
    unsigned int iColor = GetDataFogHighNear();
    acolColor.r = static_cast<unsigned char>(iColor) / 255.0f;
    acolColor.g = static_cast<unsigned char>(static_cast<unsigned short>(iColor) >> 8) / 255.0f;
    acolColor.b = static_cast<unsigned char>(iColor >> 16) / 255.0f;
    acolColor *= GetDataFogHighNearColorScale();
}

void TESObjectCELL::GetDataFogHighFarColor(NiColor &acolColor) {
    unsigned int iColor = GetDataFogHighFar();
    acolColor.r = static_cast<unsigned char>(iColor) / 255.0f;
    acolColor.g = static_cast<unsigned char>(static_cast<unsigned short>(iColor) >> 8) / 255.0f;
    acolColor.b = static_cast<unsigned char>(iColor >> 16) / 255.0f;
    acolColor *= GetDataFogHighFarColorScale();
}

void TESObjectCELL::SetDataFogHighNear(unsigned int aiVal) {
    if (GetInterior() && !GetUseSkyLighting()) {
        INTERIOR_DATA *pdata = GetInteriorData();
        if (pdata)
            pdata->iFogColorHighNear = aiVal;
    }
}

void TESObjectCELL::SetDataFogHighFar(unsigned int aiVal) {
    if (GetInterior() && !GetUseSkyLighting()) {
        INTERIOR_DATA *pdata = GetInteriorData();
        if (pdata)
            pdata->iFogColorHighFar = aiVal;
    }
}

float TESObjectCELL::GetDataFogNearColorScale() {
    const INTERIOR_DATA *pdata = GetInteriorData();
    if (pdata) {
        if (GetLightingTemplateInheritanceFlag(0x4) && pLightingTemplate)
            return pLightingTemplate->GetDataFogNearColorScale();
        return pdata->fFogNearColorScale;
    }
    return 0.0f;
}

float TESObjectCELL::GetDataFogFarColorScale() {
    const INTERIOR_DATA *pdata = GetInteriorData();
    if (pdata) {
        if (GetLightingTemplateInheritanceFlag(0x4) && pLightingTemplate)
            return pLightingTemplate->GetDataFogFarColorScale();
        return pdata->fFogFarColorScale;
    }
    return 0.0f;
}

float TESObjectCELL::GetDataFogHighNearColorScale() {
    const INTERIOR_DATA *pdata = GetInteriorData();
    if (pdata) {
        if (GetLightingTemplateInheritanceFlag(0x4) && pLightingTemplate)
            return pLightingTemplate->GetDataFogHighNearColorScale();
        return pdata->fFogHighNearColorScale;
    }
    return 0.0f;
}

float TESObjectCELL::GetDataFogHighFarColorScale() {
    const INTERIOR_DATA *pdata = GetInteriorData();
    if (pdata) {
        if (GetLightingTemplateInheritanceFlag(0x4) && pLightingTemplate)
            return pLightingTemplate->GetDataFogHighFarColorScale();
        return pdata->fFogHighFarColorScale;
    }
    return 0.0f;
}

void TESObjectCELL::SetDataFogNearColorScale(float afValue) {
    if (GetInterior() && !GetUseSkyLighting()) {
        INTERIOR_DATA *pdata = GetInteriorData();
        if (pdata)
            pdata->fFogNearColorScale = afValue;
    }
}

void TESObjectCELL::SetDataFogFarColorScale(float afValue) {
    if (GetInterior() && !GetUseSkyLighting()) {
        INTERIOR_DATA *pdata = GetInteriorData();
        if (pdata)
            pdata->fFogFarColorScale = afValue;
    }
}

void TESObjectCELL::SetDataFogHighNearColorScale(float afValue) {
    if (GetInterior() && !GetUseSkyLighting()) {
        INTERIOR_DATA *pdata = GetInteriorData();
        if (pdata)
            pdata->fFogHighNearColorScale = afValue;
    }
}

void TESObjectCELL::SetDataFogHighFarColorScale(float afValue) {
    if (GetInterior() && !GetUseSkyLighting()) {
        INTERIOR_DATA *pdata = GetInteriorData();
        if (pdata)
            pdata->fFogHighFarColorScale = afValue;
    }
}

int TESObjectCELL::GetDataX() const {
    const EXTERIOR_DATA *pdata = GetExteriorData();
    return pdata ? pdata->iCellX : 0;
}

int TESObjectCELL::GetDataY() const {
    const EXTERIOR_DATA *pdata = GetExteriorData();
    return pdata ? pdata->iCellY : 0;
}

void TESObjectCELL::GetDataXandY(int &arX, int &arY) const {
    const EXTERIOR_DATA *pdata = GetExteriorData();
    if (pdata) {
        arX = pdata->iCellX;
        arY = pdata->iCellY;
    } else {
        arX = 0;
        arY = 0;
    }
}

float TESObjectCELL::GetWorldX() const {
    const EXTERIOR_DATA *pdata = GetExteriorData();
    return pdata ? pdata->fWorldX : 0.0f;
}

float TESObjectCELL::GetWorldY() const {
    const EXTERIOR_DATA *pdata = GetExteriorData();
    return pdata ? pdata->fWorldY : 0.0f;
}

void TESObjectCELL::GetWorldXandY(float &arX, float &arY) const {
    const EXTERIOR_DATA *pdata = GetExteriorData();
    if (pdata) {
        arX = pdata->fWorldX;
        arY = pdata->fWorldY;
    } else {
        arX = 0.0f;
        arY = 0.0f;
    }
}

void TESObjectCELL::SetDataCoord(int aiX, int aiY) {
    if (GetInterior())
        return;
    EXTERIOR_DATA *pdata = static_cast<EXTERIOR_DATA *>(pCellData);
    if (!pdata)
        return;
    pdata->iCellX = aiX;
    pdata->iCellY = aiY;
    pdata->fWorldX = CellToWorldCoord(aiX);
    pdata->fWorldY = CellToWorldCoord(aiY);
}

BSPortalGraph *TESObjectCELL::GetPortalGraph() const {
    if (pLoadedData && pLoadedData->spPortalGraph)
        return pLoadedData->spPortalGraph;
    return GetWorldSpace() ? GetWorldSpace()->GetPortalGraph() : nullptr;
}

void TESObjectCELL::SetPortalGraph(BSPortalGraph *apPortalGraph) {
    pLoadedData->spPortalGraph = apPortalGraph;
}

BSPortalGraph *TESObjectCELL::CreatePortalGraph() {
    AutoMemContext tempMemContext(MC_RENDER_SYSTEM, true, BS_FILE, 3995);

    if (!pLoadedData->spPortalGraph) {
        if (GetInterior()) {
            pLoadedData->spPortalGraph = new BSPortalGraph();
            pLoadedData->spPortalGraph->SetWorldID(GetFormID());
        } else {
            pWorldSpace->CreatePortalGraph();
            pLoadedData->spPortalGraph = nullptr;
        }
    }
    return pLoadedData->spPortalGraph;
}

BSTHashMap<BSPointerHandle<TESObjectREFR>, NiPointer<BSMultiBoundNode> > *TESObjectCELL::GetMultiboundRefMap() {
    return GetInterior() ? &pLoadedData->MultiboundRefMap : pWorldSpace->QMultiboundRefMap();
}

BSTHashMap<BSMultiBoundNode *, BSPointerHandle<TESObjectREFR> > *TESObjectCELL::GetRefMultiboundMap() {
    return GetInterior() ? &pLoadedData->RefMultiboundMap : pWorldSpace->QRefMultiboundMap();
}

NiNode *TESObjectCELL::Get3D() const {
    NiNode *p3D = nullptr;
    if (pLoadedData)
        p3D = pLoadedData->spCell3D;
    return p3D;
}

void TESObjectCELL::Clear3D() {
    AutoMemContext tempMemContext(MC_GAME_CELL, true, BS_FILE, 4446);

    bhkWorld *pw = QExtra().GetbhkWorld();
    if (pw)
        FOIslandActivationListener::RemoveFromWorld(pw);

    SetState(CS_UNLOADING);
    FreeLoadedData();
    FreeCellHfCollision();
    BSRagdollContactListenerModifierInterface::QInstance().ProcessQueue();
    QExtra().SetbhkWorld(nullptr);

    ClearQueuedRefCount();
    ClearCriticalQueuedRefCount();
    ClearQueuedDistantRefCount();
    UnloadVisibilityData();

    SetState(CS_NOTLOADED);
    bCellDetached = false;
}

void TESObjectCELL::FreeCellHfCollision() {
    CellHfCollision *pcollision = GetCellHfCollision();
    if (pcollision)
        NiObjectGarbage::Add(pcollision);
}

TESGlobal *TESObjectCELL::GetOwnershipGlobal() const {
    return spExtraList->GetGlobal();
}

int TESObjectCELL::GetOwnershipRank() {
    int iRank = spExtraList->GetRank();
    return iRank == -1 ? 0 : iRank;
}

void TESObjectCELL::SetLockList(TESForm *apList) {
    spExtraList->SetLockList(apList);
}

namespace {

IsActorInListFunctor::IsActorInListFunctor(TESActorBase *apBase) : bInList(false), pActorBase(apBase) {}

BSContainer::ForEachResult IsActorInListFunctor::operator()(TESForm *apForm) {
    if (apForm == pActorBase) {
        bInList = true;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

}  // namespace

unsigned int TESObjectCELL::GetDetachTime() {
    return spExtraList->GetDetachTime();
}

void TESObjectCELL::SetCellOwnership(TESForm *pform) {
    spExtraList->SetOwnership(pform, false);
    AddChange(8);
}

BGSEncounterZone *TESObjectCELL::GetEncounterZone() const {
    return pLoadedData ? pLoadedData->pEncounterZone : CalculateEncounterZone();
}

void TESObjectCELL::SetEncounterZone(BGSEncounterZone *apZone) {
    spExtraList->SetEncounterZone(apZone);
}

void TESObjectCELL::SetDetachTime() {
    SetDetachTime(Calendar::QInstance().GetHoursPassed(), false);
}

bool TESObjectCELL::IsActorBaseCellOwner(TESActorBase *apActorBase) {
    int iRank = spExtraList->GetRank();
    return CheckOwnership(apActorBase, GetOwner(), iRank == -1 ? 0 : iRank);
}

bool TESObjectCELL::CheckOwnership(TESActorBase *apActorBase, TESForm *apOwner, int aiRank) {
    bool bretval = false;
    bool bResult = apOwner && apActorBase;
    if (bResult) {
        if (apOwner->IsActorBase()) {
            if (apOwner == apActorBase || (apActorBase == pPlayer->GetActorBase()
                && BGSRelationship::GetRelationshipFavorPointsValue(pPlayer->GetNPC(), static_cast<const TESNPC *>(apOwner)) > 0))
                bretval = true;
        } else if (apOwner->GetFormTypeAsChar() == FACT_ID) {
            if (apActorBase->GetFactionRank(static_cast<const TESFaction *>(apOwner), apActorBase->GetFormID() == 7) >= aiRank) {
                bretval = true;
            } else if (apActorBase == pPlayer->GetActorBase()
                && pPlayer->GetOwnerFactionFriendshipValue(static_cast<TESFaction *>(apOwner)) > 0)
                bretval = true;
        }
    }
    return bretval;
}

void TESObjectCELL::SetLand(TESObjectLAND *apLand) {
    if ((sCellFlags & 1) == 0 && pCellLand != apLand) {
        AutoMemContext memContext(MC_GAME_TERRAIN, true, BS_FILE, 4916);
        delete pCellLand;
        pCellLand = apLand;
    }
}

void TESObjectCELL::ReleaseLand() {
    pCellLand = 0;
}

TESRegionList *TESObjectCELL::GetRegionList(bool abCreateIfNotFound) {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, BS_FILE, 4938);
    if (GetInterior())
        return 0;
    TESRegionList *plist = spExtraList->GetRegionList();
    bool bResult = !plist && abCreateIfNotFound;
    if (bResult) {
        plist = new TESRegionList(false);
        spExtraList->SetRegionList(plist);
    }
    return plist;
}

void TESObjectCELL::SetRegionList(TESRegionList *apList) {
    AutoMemContext memContext(MC_GAME_FORMS, true, __FILE__, __LINE__);
    if ((sCellFlags & 1) == 0) {
        TESRegionList *pRegionList = spExtraList->GetRegionList();
        if (pRegionList != apList) {
            if (pRegionList) {
                pRegionList->Clear();
                delete pRegionList;
            }
            spExtraList->SetRegionList(apList);
        }
    }
}

float TESObjectCELL::GetExteriorWaterHeight() {
    float fheight = -FLT_MAX;
    if (HasWater() && !GetInterior()) {
        if (fWaterHeight < static_cast<float>(INT_MAX))
            fheight = fWaterHeight;
        else if (pWorldSpace)
            fheight = pWorldSpace->GetDefaultWaterHeight();
    }
    return fheight;
}

bool TESObjectCELL::GetWaterHeight(const NiPoint3 &arPos, float &arHeight, BSPointerHandle<TESObjectREFR> *aphOutWaterRef) {
    NiPoint3 startingPos(arPos);

    if (GetInterior() && !HasWater()) {
        arHeight = -FLT_MAX;
        return false;
    }

    arHeight = GetExteriorWaterHeight();

    bool bhitWater = false;
    if (pLoadedData)
        bhitWater = GetWaterHeightForLoadedData(pLoadedData, GetbhkWorld(), startingPos, arHeight, aphOutWaterRef);

    if (!bhitWater) {
        // The water of another cell can reach into this one.
        tes->ForEachLoadedCell([&](TESObjectCELL &arCell) -> BSContainer::ForEachResult {
            if (&arCell != this) {
                if (arCell.pLoadedData)
                    bhitWater = GetWaterHeightForLoadedData(arCell.pLoadedData, arCell.GetbhkWorld(), startingPos, arHeight, aphOutWaterRef);
            }
            return bhitWater ? BSContainer::Stop : BSContainer::Continue;
        });
    }
    return bhitWater;
}

BGSMusicType *TESObjectCELL::GetMusicType() {
    BSAutoLock<BSSpinLock> lock(kSpinLock);

    BGSMusicType *pmusic = QExtra().GetMusicType();
    if (!pmusic) {
        BGSLocation *plocation = GetLocation();
        if (plocation)
            pmusic = plocation->GetMusicType();
    }

    if (!pmusic && !GetInterior()) {
        pmusic = PlayerRegionState::QInstance().QLastKnownRegionMusic();
        if (!pmusic && pWorldSpace)
            pmusic = pWorldSpace->GetMusicType();
    }

    return pmusic;
}

void TESObjectCELL::SetMusicType(BGSMusicType *apType) {
    spExtraList->SetMusicType(apType);
}

void TESObjectCELL::SetAcousticSpace(BGSAcousticSpace *apSpace) {
    spExtraList->SetAcousticSpace(apSpace);
}

BGSAcousticSpace *TESObjectCELL::GetAcousticSpace() {
    return spExtraList->GetAcousticSpace();
}

TESRegion *TESObjectCELL::GetSkyRegion() const {
    if ((sCellFlags & 1) != 0)
        return spExtraList->GetSkyRegion();
    return 0;
}

TESImageSpace *TESObjectCELL::GetImageSpace() const {
    return spExtraList->GetImageSpace();
}

void TESObjectCELL::SetImageSpace(TESImageSpace *apImageSpace) {
    spExtraList->SetImageSpace(apImageSpace);
}

namespace {

void RemoveFromAlwaysRender(NiAVObject *const apChild, BSPortalGraph *const apPortalGraph) {
    apPortalGraph->DetachAlwaysRenderChild(apChild);
}

void AttachTo(TESObjectCELL *const apCell, TESObjectREFR *const apRef, NiNode *const apNewParent, NiAVObject *const apChild,
              BSPortalGraph *const apPortalGraph) {
    if (apChild->GetParent() != apNewParent) {
        RemoveFromAlwaysRender(apChild, apPortalGraph);
        TESObjectCELL::QueueAttachChild(apRef, apNewParent, false);
    }
}

bool CheckRefAgainstBound(const TESObjectREFR *const apRef,
                          const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > &aspBoundRef,
                          const NiPointer<BSMultiBoundNode> &aspBoundNode) {
    BSMultiBound *pbound = aspBoundNode->QMultiBound();
    bool bret = false;
    if (pbound)
        bret = bret || apRef->QBoundInsideMultibound(pbound);
    return bret;
}

}  // namespace

bool TESObjectCELL::AttemptMultiboundRefMapAttach(TESObjectREFR *apRef, NiAVObject *apRef3D, bool aFindMultibound,
                                                  bool aForceRoomTest, bool aMultipleRoomTest,
                                                  BSTScrapSet<BSPointerHandle<TESObjectREFR> > &arMultiboundsExamined,
                                                  bool &arFoundRoom) {
    bool foundAttach = false;
    GetMultiboundRefMap()->ForEach([&](const BSPointerHandle<TESObjectREFR> &ahBoundRef,
                                       const NiPointer<BSMultiBoundNode> &aspBoundNode) -> BSContainer::ForEachResult {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spboundRef(ahBoundRef);
        if (spboundRef && aspBoundNode && !arMultiboundsExamined.GetIsElement(ahBoundRef)) {
            if (!aForceRoomTest || aFindMultibound || aspBoundNode->GetMultiBoundRoom()) {
                if (!aForceRoomTest && CheckRefAgainstBound(apRef, spboundRef, aspBoundNode)) {
                    BSMultiBoundNode *pboundNode = apRef->GetParentCell()->GetMultiBoundNode(ahBoundRef);
                    if (pboundNode) {
                        AttachTo(apRef->GetParentCell(), apRef, pboundNode, apRef3D, GetPortalGraph());
                        foundAttach = true;
                        apRef->SetMultiBoundRef(spboundRef);
                    }
                } else if (aspBoundNode->GetMultiBoundRoom()) {
                    foundAttach = AttachObjectToRoom(apRef, apRef3D, spboundRef, arFoundRoom, aMultipleRoomTest);
                }
            }
        }
        return foundAttach ? BSContainer::Stop : BSContainer::Continue;
    });
    return foundAttach;
}

void TESObjectCELL::ChangeProcessLevel(bool abChangeLevel, bool abForceLastSeenTime) {
    if (&TESDataHandler::QInstance() && !TESDataHandler::QInstance().GetClearingData())
        ProcessLists::QInstance().ChangeProcessLevel(this, abChangeLevel, abForceLastSeenTime);
}

void TESObjectCELL::ProcessActorsAnimPose() {
    CellRefLockEnter();
    ProcessLists::QInstance().ProcessActorsAnimationPose(this);
    kSpinLock.Unlock();
}

namespace {

PickRandomTeleportDoorInSpaceFunctor::PickRandomTeleportDoorInSpaceFunctor(TESForm *apTargetSpace,
                                                                           BSScrapArray<TESObjectREFR *> &arDoorA) :
                                                                           pTargetSpace(apTargetSpace), DoorA(arDoorA) {}

}  // namespace

bhkWorld *TESObjectCELL::GetbhkWorld() const {
    return GetInterior() ? QExtra().GetbhkWorld() : ExteriorCellSingleton::QInstance().QExteriorWorld();
}

void TESObjectCELL::GetCOCPlacementInfo(NiPoint3 &aOutPos, NiPoint3 &aOutRot, bool abAllowCellLoad) {
    float fworldX;
    float fworldY;
    GetWorldXandY(fworldX, fworldY);

    aOutPos = NiPoint3(fworldX + 2048.0f, fworldY + 2048.0f, 0.0f);
    aOutRot = NiPoint3::ZERO;
    if (!GetInterior())
        GetLand()->GetLandHeight(aOutPos, aOutPos.z);

    if (!bDefaultCOCPlacement.Bool() || GetInterior()) {
        if (abAllowCellLoad)
            LoadAllTempData();
        DetermineCOCPlacement(aOutPos, aOutRot);
    }
}

namespace {

BuildTeleportDoorsA::BuildTeleportDoorsA(const NiPoint3 &aPoint1, float afRadius1, const NiPoint3 &aPoint2, float afRadius2,
                                         bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData,
                                         BSScrapArray<TESObjectREFR *> &arTeleportDoorA, const NiTList<TESObjectCELL *> &arCheckedCells,
                                         float &afExtDoorDist, TESWorldSpace *apExtWorld, NiPoint3 &aExtCoord) : Point1(aPoint1),
                                         Point2(aPoint2), fRadius1(afRadius1), fRadius2(afRadius2), fExtDoorDist(afExtDoorDist),
                                         pExtWorld(apExtWorld), ExtCoord(aExtCoord), pfnEnumFunc(apfnEnumFunc), iEnumData(aiEnumData),
                                         bStopEnum(false), TeleportDoorA(arTeleportDoorA), CheckedCells(arCheckedCells) {}

bool BuildTeleportDoorsA::QStop() const {
    return bStopEnum;
}

TESWorldSpace *BuildTeleportDoorsA::QExteriorWorld() const {
    return pExtWorld;
}

}  // namespace

BGSLocation *TESObjectCELL::GetLocation() {
    BGSLocation *plocation = nullptr;
    BGSEncounterZone *pzone = GetEncounterZone();
    if (pzone && pzone != BGSEncounterZone::GetNoZone())
        plocation = pzone->QLocation();
    if (!plocation) {
        plocation = QExtra().GetLocation();
        if (!plocation && !GetInterior() && pWorldSpace)
            plocation = pWorldSpace->GetLocation();
    }
    return plocation;
}

void TESObjectCELL::SetWorldSpace(TESWorldSpace *apWorld) {
    if ((sCellFlags & 1) == 0)
        pWorldSpace = apWorld;
}

void TESObjectCELL::SetTempDataOffset(TESFile *apFile, unsigned int auiOffset) {
    if ((sCellFlags & 1) != 0) {
        TESFile *pThreadSafeParent = apFile->GetThreadSafeParent();
        if ((pThreadSafeParent ? pThreadSafeParent : apFile) == GetFile(0))
            iTempDataOffset = auiOffset;
        else
            apFile->SetTempOffsetForCell(this, auiOffset);
    }
}

unsigned int TESObjectCELL::GetInteriorOffset(TESFile *apFile) {
    unsigned int uiValue = 0;
    if (GetInterior()) {
        TESFile *pthreadSafeParent = apFile->GetThreadSafeParent();
        if ((pthreadSafeParent ? pthreadSafeParent : apFile) == GetFile(0)) {
            if (GetInterior() && pCellData)
                uiValue = static_cast<INTERIOR_DATA *>(pCellData)->iInteriorOffset;
        } else {
            uiValue = apFile->GetInteriorOffsetForCell(this);
        }
    }
    return uiValue;
}

void TESObjectCELL::SetInteriorOffset(TESFile *apFile, unsigned int auiOffset) {
    if (!GetInterior())
        return;
    TESFile *pthreadSafeParent = apFile->GetThreadSafeParent();
    if ((pthreadSafeParent ? pthreadSafeParent : apFile) == GetFile(0)) {
        if (GetInterior() && pCellData)
            static_cast<INTERIOR_DATA *>(pCellData)->iInteriorOffset = auiOffset;
    } else {
        apFile->SetInteriorOffsetForCell(this, auiOffset);
    }
}

unsigned int TESObjectCELL::GetHoursToClearCorpses() {
    return iHoursToClearCorpses.Int();
}

void TESObjectCELL::GetLocalMapTexturePath(BSStringT<char, -1, DynamicMemoryManagementPol> &aString) {
    char ppath[260];
    TESFile *pfile = GetFile(0);
    if (pfile) {
        BSsprintf(ppath, 260, "%s%s", ".\\Data\\Textures\\Maps\\", pfile->GetFilename());
        ppath[BSstrlen(ppath) - 4] = '\0';
        BSstrcat(ppath, 260, "\\");
    } else {
        BSsprintf(ppath, 260, ".\\Data\\Textures\\Maps\\");
    }
    aString.Set(ppath, 0);
}

void TESObjectCELL::GetExteriorLocalMapTextureName(BSString &aString) {
    char pfilename[260];
    if (!GetInterior()) {
        GetLocalMapTexturePath(aString);

        TESWorldSpace *pworld = GetWorldSpace();
        BSsprintf(pfilename, sizeof(pfilename), "%s.%02i.%02i.dds", pworld ? pworld->GetFormEditorID() : "NONE", GetDataX(), GetDataY());
        aString += pfilename;
    }
}

void TESObjectCELL::GetInteriorLocalMapTextureName(BSStringT<char, -1, DynamicMemoryManagementPol> &aString) {
    if (GetInterior()) {
        GetLocalMapTexturePath(aString);
        char pfilename[260];
        BSsprintf(pfilename, 260, "%s.dds", GetFormEditorID());
        aString += pfilename;
    }
}

float GetDistanceBetweenPoints(float afX1, float afY1, float afX2, float afY2) {
    return sqrtf((afY1 - afY2) * (afY1 - afY2) + (afX1 - afX2) * (afX1 - afX2));
}

float TESObjectCELL::GetDistanceFromPoint(const NiPoint3 &aPos) {
    float flowX;
    float flowY;
    if (!GetInterior() && pCellData) {
        flowX = static_cast<EXTERIOR_DATA *>(pCellData)->fWorldX;
        flowY = static_cast<EXTERIOR_DATA *>(pCellData)->fWorldY;
    } else {
        flowX = 0.0f;
        flowY = 0.0f;
    }
    float fhiY = flowX + 4096.0f;
    float fhiX = flowY + 4096.0f;
    if (aPos.x < flowX) {
        if (aPos.y > fhiX) {
            float fydfff = aPos.x - flowX;
            float fxdfff = aPos.y - fhiX;
            return sqrtf(fydfff * fydfff + fxdfff * fxdfff);
        } else if (aPos.y < flowY) {
            float dx = aPos.x - flowX;
            float dy = aPos.y - flowY;
            return sqrtf(dx * dx + dy * dy);
        } else {
            return flowX - aPos.x;
        }
    } else if (aPos.x > fhiY) {
        if (aPos.y > fhiX) {
            float fValue = aPos.x - fhiY;
            float otherDy = aPos.y - fhiX;
            return sqrtf(fValue * fValue + otherDy * otherDy);
        } else if (aPos.y < flowY) {
            float otherDx = aPos.x - fhiY;
            float newDy = aPos.y - flowY;
            return sqrtf(otherDx * otherDx + newDy * newDy);
        } else {
            return flowX - aPos.x;
        }
    } else if (aPos.y > fhiX) {
        return aPos.y - fhiX;
    } else if (aPos.y < flowY)
        return flowY - aPos.y;
    else
        return 0.0f;
}

void TESObjectCELL::GetVisibilityFilename(char *apOutBuffer, unsigned int auiBufferSize) const {
    if (apOutBuffer && auiBufferSize) {
        TESFile *pfile = GetFile(0);
        if (pfile && !QNoPreVis())
            BSsprintf(apOutBuffer, auiBufferSize, "Data\\Vis\\%s\\%08X.uvd", pfile->GetFilename(), GetRootVisibilityCellID() & 0xffffff);
        else
            *apOutBuffer = '\0';
    }
}

void TESObjectCELL::LoadAndAttachVisibilityData() {
    if (!BSResource::QAvailable(hVisibilityData)) {
        char pfilename[260];
        GetVisibilityFilename(pfilename, sizeof(pfilename));
        if (*pfilename)
            BSPrecomputedVisibility::BSVisDB::Demand(pfilename, hVisibilityData);
    }

    if (HasPrecomputedVisibilityData())
        BSPrecomputedVisibility::MultiCellVisibilityData::QInstance().AddCellVisibilityData(GetFormID(), hVisibilityData->QData());
}

void TESObjectCELL::UnloadVisibilityData() {
    hVisibilityData = nullptr;
}

void TESObjectCELL::ClearOptimizationDataForCell(TESObjectCELL *apCell) {
    if (apCell) {
        pLastCheckedPointCell = apCell == pLastCheckedPointCell ? nullptr : pLastCheckedPointCell;
        if (TESWaterSystem::QInstance().GetLastWaterCell() == apCell)
            TESWaterSystem::QInstance().SetLastWaterCell(nullptr);
    }
}

bool TESObjectCELL::CheckNeedLootBag() {
    return false;
}

bool TESObjectCELL::GetHasTempData() {
    return sCellFlags & 0x10 ? true : false;
}

void TESObjectCELL::SetHasTempData(bool abVal) {
    if (abVal)
        sCellFlags |= 0x10;
    else
        sCellFlags &= ~0x10;
}

namespace {

BSSpinLock SetLowestLock;

}  // namespace

bool TESObjectCELL::GetLowestProcessMiddleLow() {
    return spExtraList->GetExtraData(9) != 0;
}

#ifndef BETAVERSION
bool TESObjectCELL::SetFormEditorID(const char *apString) {
    AutoMemContext memContext(MC_GAME_FORMS, true, __FILE__, __LINE__);
    if (strlen(apString) != 0)
        spExtraList->SetEditorID(apString);
    return true;
}
#endif

bool TESObjectCELL::GetPersistentCell() const {
    return (GetFormFlags() & 0x400) ? true : false;
}

void TESObjectCELL::GetFormDetailedString(char *apDest, unsigned int auiSize) const {
    if (GetInterior()) {
        unsigned int cellID = GetFormID();
        BSsprintf(apDest, auiSize, "'%s' (%08X)", GetFormEditorID(), cellID);
    } else {
        TESWorldSpace *pworld = pWorldSpace;
        if (pworld) {
            unsigned int worldID = pworld->GetFormID();
            int gridY;
            if (pCellData)
                gridY = static_cast<EXTERIOR_DATA *>(pCellData)->iCellY;
            else
                gridY = 0;
            int gridX;
            if (pCellData)
                gridX = static_cast<EXTERIOR_DATA *>(pCellData)->iCellX;
            else
                gridX = 0;
            bool persistent = CheckFormFlags(0x400);
            unsigned int uiValue = GetFormID();
            BSsprintf(apDest, auiSize, "%s'%s' (%08X) (%i, %i) in WorldSpace '%s' (%08X)", persistent ? "Persistent cell " : "",
                GetFormEditorID(), uiValue, gridX, gridY, pworld->GetFormEditorID(), worldID);
        } else {
            unsigned int otherCellID = GetFormID();
            BSsprintf(apDest, auiSize, "'%s' (%08X) Invalid WorldSpace", GetFormEditorID(), otherCellID);
        }
    }
}

void TESObjectCELL::UpdateAllRefsLoaded() {
    if (pLoadedData && (!pLoadedData->bRefsFullyLoaded || pLoadedData->bDecalsQueued)) {
        if (pLoadedData->iQueuedRefCount == 0 && pLoadedData->iCriticalQueuedRefCount == 0 &&
            pLoadedData->CombinedObjectsAttached.Get() != 0 && pLoadedData->RefsAttachedDelay == 0) {
            if (!pLoadedData->bRefsFullyLoaded)
                TESObjectREFR_Events::SendCellFullyLoaded(this);
            if (pLoadedData->bDecalsQueued)
                TESObjectREFR_Events::SendCellReadyToApplyDecals(this);
            pLoadedData->bRefsFullyLoaded = true;
            pLoadedData->bDecalsQueued = false;
        } else if (pLoadedData->RefsAttachedDelay != 0)
            --pLoadedData->RefsAttachedDelay;
    }
}

bool TESObjectCELL::GetAllRefsLoaded() const {
    return pLoadedData ? pLoadedData->bRefsFullyLoaded : false;
}

void TESObjectCELL::SetAllRefsLoaded() {
    if (pLoadedData)
        pLoadedData->bRefsFullyLoaded = true;
}

int TESObjectCELL::GetQueuedRefCount() const {
    return pLoadedData ? pLoadedData->iQueuedRefCount : 0;
}

void TESObjectCELL::ClearQueuedRefCount() {
    if (pLoadedData)
        pLoadedData->iQueuedRefCount = 0;
}

void TESObjectCELL::IncQueuedRefCount() {
    BSAtomicIncrement(pLoadedData->iQueuedRefCount);
}

void TESObjectCELL::DecQueuedRefCount() {
    if (pLoadedData) {
        BSAtomicDecrement(pLoadedData->iQueuedRefCount);
        if (pLoadedData->iQueuedRefCount < 0)
            pLoadedData->iQueuedRefCount = 0;
    }
}

int TESObjectCELL::GetQueuedDistantRefCount() const {
    return pLoadedData ? pLoadedData->iQueuedDistantRefCount : 0;
}

void TESObjectCELL::ClearQueuedDistantRefCount() {
    if (pLoadedData)
        pLoadedData->iQueuedDistantRefCount = 0;
}

void TESObjectCELL::DecQueuedDistantRefCount(TESObjectREFR *apRef) {
    TESObjectCELL *pcell = this;
    while (pcell->pLoadedData) {
        if (pcell->IsSkyCell()) {
            pcell = pcell->GetWorldSpace()->GetCellFromWorldCoord(apRef->GetLocationOnReference());
            if (!pcell || pcell->cCellState != 8)
                return;
        } else {
            BSAtomicDecrement(pcell->pLoadedData->iQueuedDistantRefCount);
            if (pcell->pLoadedData->iQueuedDistantRefCount < 0)
                pcell->pLoadedData->iQueuedDistantRefCount = 0;
            if (!pcell->pLoadedData->iQueuedDistantRefCount)
                pcell->pLoadedData->uiVisibleDistantFadeInTime = static_cast<unsigned int>(1000.0f * BSFadeNode::QFadeInTime()) + appTimer.QTimeMS();
            return;
        }
    }
}

int TESObjectCELL::GetCriticalQueuedRefCount() const {
    return pLoadedData ? pLoadedData->iCriticalQueuedRefCount : 0;
}

void TESObjectCELL::ClearCriticalQueuedRefCount() {
    if (pLoadedData)
        pLoadedData->iCriticalQueuedRefCount = 0;
}

void TESObjectCELL::IncCriticalQueuedRefCount() {
    BSAtomicIncrement(pLoadedData->iCriticalQueuedRefCount);
}

void TESObjectCELL::DecCriticalQueuedRefCount() {
    if (pLoadedData) {
        BSAtomicDecrement(pLoadedData->iCriticalQueuedRefCount);
        if (pLoadedData->iCriticalQueuedRefCount < 0)
            pLoadedData->iCriticalQueuedRefCount = 0;
    }
}

namespace {

DecalApplier::DecalApplier() {
    TESObjectREFR_Events::RegisterForCellReadyToApplyDecals(this);
}

DecalApplier::~DecalApplier() {
    TESObjectREFR_Events::UnregisterForCellReadyToApplyDecals(this);
}

BSEventNotifyControl DecalApplier::ProcessEvent(const TESCellReadyToApplyDecalsEvent &arCellReadyToApplyDecalsEvent,
                                                BSTEventSource<TESCellReadyToApplyDecalsEvent> *apTEventSource) {
    if (arCellReadyToApplyDecalsEvent.pCell)
        arCellReadyToApplyDecalsEvent.pCell->UpdateAllDecals();
    return Continue;
}

DecalApplier CellDecalApplier;

}  // namespace

void TESObjectCELL::AttachToPortalGraph() {
    BSPortalGraph *pportalgraph = GetPortalGraph();
    BSASSERT(10333, pportalgraph, "Attaching cell to portal graph with no portal graph set");

    pportalgraph->AttachQAlwaysRenderChild(ActorNode());
    pportalgraph->AttachQAlwaysRenderChild(BSShaderManager::GetShadowSceneNode(0)->GetAtChecked(ShadowSceneNode::SSN_CHILDNODE_MPS));

    if (GetWorldSpace() && GetWorldSpace()->GetFixedWorld()) {
        for (unsigned int i = 0; i < 4; ++i)
            pportalgraph->AttachQAlwaysRenderChild(GetLandNode(i));
    }

    pportalgraph->AttachQAlwaysRenderChild(DynamicNode());
#ifdef BETAVERSION
    pportalgraph->AttachQAlwaysRenderChild(MarkerNode());
#endif

    if (GetInterior())
        GetChildNode(CN_PORTAL)->AttachChild(pportalgraph->QPortalNodeRoot(), true);

    pportalgraph->AddUnboundNode(StaticNode());

    ForEachAttachedTransitionCell([pportalgraph](NiPointer<NiNode> aspNode) -> BSContainer::ForEachResult {
        if (aspNode) {
            pportalgraph->AttachQAlwaysRenderChild(aspNode);
            BSPrecomputedVisibility::MultiCellVisibilityData::QInstance().RegisterDynamicObject(aspNode);
        }
        return BSContainer::Continue;
    });
}

void TESObjectCELL::SetupCellHfCollision() {
    bhkWorldM *pWorldM;
    if (GetInterior())
        pWorldM = static_cast<bhkWorldM *>(spExtraList->GetbhkWorld());
    else
        pWorldM = ExteriorCellSingleton::QInstance().QExteriorWorld();
    CellHfCollision *phfCollision = spExtraList->GetCellHfCollision();
    bool b = pWorldM && phfCollision;
    if (b) {
        MEM_CONTEXT eValue = etMemContextS;
        etMemContextS = MC_HAVOK_SHAPE;
        phfCollision->Add(pWorldM);
        etMemContextS = eValue;
    }
}

void TESObjectCELL::RunReferenceMovement(BSScrapArray<NiPointer<TESObjectREFR> > &arOutRefsToMoveToNewSpacesA) {
    if (GetAttached() && pLoadedData) {
        float fdeltaTime = appTimer.QDeltaSeconds();

        pLoadedData->MovingRefs.ConditionalRemove([&](const BSPointerHandle<TESObjectREFR> &href, bool &abRemove) -> BSContainer::ForEachResult {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(href);
            if (spref && spref->GetParentCell() == this) {
                ExtraRefrPath *pextra = static_cast<ExtraRefrPath *>(spref->QExtra().GetExtraData(EXTRA_REFR_PATH));
                bool doneMoving = false;
                if (pextra) {
                    NiPoint3 prevRefPos = spref->GetLocationOnReference();
                    NiPoint3 newRefPos = prevRefPos;
                    NiPoint3 prevRefEuler = spref->GetAngleOnReference();
                    NiPoint3 newRefEuler = prevRefEuler;
                    bool balmostDoneMoving = false;
                    doneMoving = pextra->ComputeNextPosition(prevRefEuler, fdeltaTime, newRefPos, newRefEuler, balmostDoneMoving);

                    spref->SetLocationOnReference(newRefPos);
                    if (!spref->QIsPlayer())
                        spref->SetAngleOnReference(newRefEuler);

                    if (balmostDoneMoving)
                        TESObjectREFR_Events::SendTranslationEvent(spref, TESObjectREFRTranslationEvent::REFR_TRANSLATION_ALMOST_DONE);

                    if (doneMoving) {
                        spref->QExtra().RemoveExtra(EXTRA_REFR_PATH);
                        abRemove = true;
                        spref->Update3DPosition(false);
                        TESObjectREFR_Events::SendTranslationEvent(spref, TESObjectREFRTranslationEvent::REFR_TRANSLATION_SUCCESS);

                        bhkAutoWorldMark writeMark(GetbhkWorld(), bhkAutoWorldMark::Write);
                        BSVisit::TraverseScenegraphNPCollision(spref->Get3D(), [](bhkNPCollisionObject *apColObj) -> BSVisit::BSVisitControl {
                            apColObj->SetVelocity(hkVector4f::getZero(), hkVector4f::getZero());
                            return BSVisit::Continue;
                        });
                    }
                }
                spref->Update3DPosition(doneMoving);

                if (!GetInterior() && pWorldSpace && !IsSkyCell()) {
                    TESObjectCELL *pshouldBeCell = GetWorldSpace()->GetCellFromWorldCoord(spref->GetLocationOnReference());
                    if (pshouldBeCell != this)
                        arOutRefsToMoveToNewSpacesA.Add(spref);
                }
            } else {
                abRemove = true;
            }
            return BSContainer::Continue;
        }, true);
    }
}

void TESObjectCELL::RunAnimations(const RunAnimationsParams &arParams) const {
    if (GetAttached()) {
        if (pLoadedData) {
            BSASSERT(10930, arParams.pAnimJobList, "Null Animation Update JobList.");
            BSASSERT(10931, arParams.pPostRenderJobList, "Null PostRender JobList.");

            // References that hang on another one are updated after it.
            struct AttachedRefData {
                AttachedRefData(LOADED_CELL_DATA::AnimatedRefObject *apRef, const TESObjectREFR *apParentRef) : pRef(apRef), pParentRef(apParentRef) {}
                LOADED_CELL_DATA::AnimatedRefObject *pRef;
                const TESObjectREFR *pParentRef;
            };
            BSScrapArray<AttachedRefData> attachedRefA;
            attachedRefA.SetAllocSize(32);

            pLoadedData->AnimatedRefA.ConditionalRemove([&](LOADED_CELL_DATA::AnimatedRefObject &arAnimatedRef, bool &arRemove) -> BSContainer::ForEachResult {
                --arAnimatedRef.NumSkipFrames;
                if (arAnimatedRef.NumSkipFrames <= 0) {
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(arAnimatedRef.rHandle);
                    arRemove = !spref;
                    if (!arRemove) {
                        if (spref && spref->GetObjectReference()->GetFormType() != TREE_ID) {
                            if (spref->GetLoadedDataFlag(LOADED_DATA_REF_ATTACHED) && bUseAttachRefController.Bool()) {
                                BSAttachRefController *pcontroller = static_cast<BSAttachRefController *>(
                                        spref->Get3D()->GetController(&BSAttachRefController::ms_RTTI));
                                if (pcontroller)
                                    attachedRefA.Add(AttachedRefData(&arAnimatedRef, pcontroller->QParentRef()));
                            } else {
                                arAnimatedRef.NumSkipFrames = CELLJobs::QueueRef(arAnimatedRef.rHandle, arParams);
                            }
                        }
                    }
                }
                return BSContainer::Continue;
            }, true);

            NiNode *pdynamic = DynamicNode();
            if (pdynamic) {
                pdynamic->ForEachChild([&](NiAVObject *apObject) -> BSContainer::ForEachResult {
                    TESObjectREFR *pref = reinterpret_cast<TESObjectREFR *>(apObject->QUserData());
                    if (!pref || !pref->IsProjectile())
                        CELLJobs::Queue3D(apObject, arParams, true);
                    return BSContainer::Continue;
                });
            }

            while (attachedRefA.QSize() > 0) {
                arParams.pAnimJobList->InsertSyncPoint(BSJobs::SYNC_SIGNAL);
                arParams.pAnimJobList->InsertSyncPoint(BSJobs::SYNC_SYNCHRONIZE);
                arParams.pPostRenderJobList->InsertSyncPoint(BSJobs::SYNC_SIGNAL);
                arParams.pPostRenderJobList->InsertSyncPoint(BSJobs::SYNC_SYNCHRONIZE);

                attachedRefA.ConditionalRemove([&](AttachedRefData &arData, bool &arRemove) -> BSContainer::ForEachResult {
                    arRemove = true;
                    if (arData.pParentRef->GetLoadedDataFlag(LOADED_DATA_REF_ATTACHED)) {
                        BSAttachRefController *pcontroller = static_cast<BSAttachRefController *>(
                                arData.pParentRef->Get3D()->GetController(&BSAttachRefController::ms_RTTI));
                        if (pcontroller) {
                            arData.pParentRef = pcontroller->QParentRef();
                            arRemove = false;
                        }
                    } else {
                        arData.pRef->NumSkipFrames = CELLJobs::QueueRef(arData.pRef->rHandle, arParams);
                    }
                    return BSContainer::Continue;
                }, true);
            }

            if (!pLoadedData->FlickeringLightA.QEmpty()) {
                const NiPoint3 &playerLoc = pPlayer->GetLocationOnReference();
                float flightDistSq = fFlickeringLightDistance.Float() * fFlickeringLightDistance.Float();
                pLoadedData->FlickeringLightA.ConditionalRemove([&](const BSPointerHandle<TESObjectREFR> &arHandle, bool &arRemove) -> BSContainer::ForEachResult {
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(arHandle);
                    arRemove = !spref;
                    if (!arRemove) {
                        const NiPoint3 diff = spref->GetLocationOnReference() - playerLoc;
                        if (diff.SqrLength() < flightDistSq)
                            CELLJobs::QueueFlickeringLight(arHandle, arParams);
                    }
                    return BSContainer::Continue;
                }, true);
            }
        }
    }
}

NiAVObject *TESObjectCELL::Pick(bhkPickData &arResult) {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, true, BS_FILE, 11079);
    bhkWorld *pw;
    if (GetInterior())
        pw = spExtraList->GetbhkWorld();
    else
        pw = ExteriorCellSingleton::QInstance().QExteriorWorld();
    bool b = pw && pw->PickObject(arResult);
    if (b) {
        if ((arResult.QResult().m_hitBodyInfo.m_shapeCollisionFilterInfo.val() & 0x7F) == 17) {
            NiNode *p3D = 0;
            if (pLoadedData)
                p3D = pLoadedData->spCell3D;
            return p3D;
        }
        return arResult.GetNiAVObject();
    }
    return 0;
}

void TESObjectCELL::UpdateHavokCamera(NiCamera *apCamera) {}

void TESObjectCELL::UpdateExteriorWorld(float) {
    if (ExteriorCellSingleton::QInstance().QExteriorWorld())
        ExteriorCellSingleton::QInstance().QExteriorWorld()->Update(0.0f);
}

bool TESObjectCELL::GetLandHeight(const NiPoint3 &arPos, float &arHeight) {
    TESObjectLAND *pLand = GetLand();
    if (pLand)
        return pLand->GetLandHeight(arPos, arHeight);
    arHeight = 0.0f;
    return false;
}

bool TESObjectCELL::IsParentForm() {
    return true;
}

bool TESObjectCELL::IsFormTypeChild(unsigned char aeType) {
    return static_cast<unsigned char>(aeType - 64) <= 9 || static_cast<unsigned char>(aeType - 75) <= 1;
}

bool TESObjectCELL::IsFormTypeCellChild(unsigned char aeType) {
    return static_cast<unsigned char>(aeType - 64) <= 9 || static_cast<unsigned char>(aeType - 75) <= 1;
}

bool TESObjectCELL::CheckSaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    bool bsave = TESForm::CheckSaveGame(apSaveGameBuffer);

    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_CELL_SEENDATA) && !GetSeenData())
        apSaveGameBuffer->RemoveChange(CHANGE_CELL_SEENDATA);

    return bsave;
}

void TESObjectCELL::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    TESForm::SaveGame(apSaveGameBuffer);
    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_CELL_FLAGS)) {
        unsigned short stempCellFlags = sCellFlags & 0x2264;
        stempCellFlags |= sCellGameFlags;
        apSaveGameBuffer->SaveData(&stempCellFlags, sizeof(stempCellFlags), 0);
    }

    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_CELL_SEENDATA))
        GetSeenData()->SaveGame(apSaveGameBuffer);

    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_CELL_FULLNAME)) {
        const char *pfullname = GetFullName();
        apSaveGameBuffer->SaveString(pfullname, 0);
    }

    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_CELL_OWNERSHIP)) {
        TESForm *powner = GetOwner();
        apSaveGameBuffer->SaveFormID(powner, 0);
    }
}

float TESObjectCELL::GetNorthRotation() {
    if ((sCellFlags & 1) != 0)
        return spExtraList->GetNorthRotation();
    return pWorldSpace->GetNorthRotation();
}

SeenData *TESObjectCELL::GetSeenData() const {
    return spExtraList->GetSeenData();
}

void TESObjectCELL::ClearSeenData() {
    spExtraList->SetSeenData(0);
    sCellGameFlags &= ~0x1;
    RemoveChange(-2147483648);
}

IntSeenData *TESObjectCELL::GetIntSeenSection(char acSectionX, char acSectionY, bool abCreate) {
    AutoMemContext tempMemContext(MC_GAME_CELL, false, __FILE__, __LINE__);
    IntSeenData *pdata = 0;
    if (GetInterior()) {
        pdata = dynamic_cast<IntSeenData *>(spExtraList->GetSeenData());
        IntSeenData *pprev = 0;
        while (pdata && (pdata->cSectionX != acSectionX || pdata->cSectionY != acSectionY)) {
            pprev = pdata;
            pdata = pdata->pNextSection;
        }
        if (!pdata && abCreate) {
            if (pprev) {
                pdata = new IntSeenData(acSectionX, acSectionY);
                pprev->pNextSection = pdata;
            } else {
                pdata = new IntSeenData(acSectionX, acSectionY);
                spExtraList->SetSeenData(pdata);
                AddChange(-2147483648);
            }
        }
    }
    return pdata;
}

bool TESObjectCELL::IsRefListLocked() {
    return kSpinLock.IsLocked();
}

void TESObjectCELL::UpdateFadeNodes() {
    CellRefLockEnter();

    for (int i = ReferencesA.QSize() - 1; i >= 0; --i) {
        NiPointer<TESObjectREFR> spref = ReferencesA[i];
        if (spref) {
            NiAVObject *p3D = spref->TESObjectREFR::Get3D();
            BSFadeNode *pfade = p3D ? p3D->IsTopFadeNode() : nullptr;
            if (pfade)
                pfade->TurnFadeNodeOn();
        }
    }

    ForEachCombinedObjectRoot([](NiAVObject *apObject) -> BSContainer::ForEachResult {
        BSFadeNode *pfade = apObject ? apObject->IsTopFadeNode() : nullptr;
        if (pfade)
            pfade->TurnFadeNodeOn();
        return BSContainer::Continue;
    });

    CellRefLockLeave();
}

NavMeshArray *TESObjectCELL::GetNavMeshArray() {
    return pNavMeshes;
}

void TESObjectCELL::CullChildrenOfMultibounds(bool abCull, TESObjectCELL::CELL_CULL_NODE aeAsProxyForNode) {
    auto fnShowHideRef = [&](TESObjectREFR *apRef) {
        switch (aeAsProxyForNode) {
        case CCN_DYNAMIC: {
            TESForm *pform = apRef->GetObjectReference();
            if (pform->GetFormType() != LIGH_ID && !apRef->IsMarker() && !apRef->QExtra().GetPrimitive()) {
                if (pform != pPlaneMarker)
                    apRef->Get3D()->SetAppCulled(abCull);
            }
            break;
        }
        case CCN_ACTOR:
            if (apRef->IsActor())
                apRef->Get3D()->SetAppCulled(abCull);
            break;
        }
    };

    NiNode *pnode = GetChildNode(CN_MULTIBOUND);
    if (pnode) {
        for (unsigned int i = 0; i < pnode->GetArrayCount(); ++i) {
            NiAVObject *pavobj = pnode->GetAt(i);
            if (pavobj) {
                BSASSERT(12690, pavobj->IsMultiBoundNode() || NiIsExactKindOf(BSMultiBoundRoom, pavobj),
                         "Child of multiboundnode Node is not a multiboundnode");
                NiNode *pmultiBound = static_cast<NiNode *>(pavobj);
                for (unsigned int j = 0; j < pmultiBound->GetArrayCount(); ++j) {
                    NiAVObject *pchild = pmultiBound->GetAt(j);
                    if (pchild) {
                        NiPointer<TESObjectREFR> spref = TESObjectREFR::FindReferenceFor3D(pchild);
                        if (spref)
                            fnShowHideRef(spref);
                    }
                }
            }
        }
    }

    pnode = GetChildNode(CN_PORTAL);
    if (pnode && pnode->GetChildCount()) {
        NiAVObject *pfirst = pnode->GetAtChecked(0);
        NiNode *pshared = pfirst ? pfirst->IsNode() : nullptr;
        if (pshared) {
            pshared->ForEachChild([&](NiAVObject *apChild) -> BSContainer::ForEachResult {
                if (apChild && apChild->IsNode()) {
                    apChild->IsNode()->ForEachChild([&](NiAVObject *apChild) -> BSContainer::ForEachResult {
                        NiPointer<TESObjectREFR> spref = TESObjectREFR::FindReferenceFor3D(apChild);
                        if (spref)
                            fnShowHideRef(spref);
                        return BSContainer::Continue;
                    });
                }
                return BSContainer::Continue;
            });
        }
    }

    BSPortalGraph *pportalgraph = BSShaderManager::GetShadowSceneNode(0)->QPortalGraph();
    if (pportalgraph) {
        pportalgraph->ForEachAlwaysRenderChild([&](NiAVObject *apChild) -> BSContainer::ForEachResult {
            NiPointer<TESObjectREFR> spref = TESObjectREFR::FindReferenceFor3D(apChild);
            if (spref)
                fnShowHideRef(spref);
            return BSContainer::Continue;
        });
    }
}

TESObjectCELL::RENDER_DATA::RENDER_DATA() : uiGeometryCount(1200), uiTriangleCount(800000), uiNewRenderPassCount(100), uiActiveLights(15),
                                        uiTotalTime(0xFFFFFFFFFFFFFFFF), uiAccumulateTime(8) {}

TESObjectCELL::RENDER_TEST_DATA::RENDER_TEST_DATA() {
    Thresholds.uiGeometryCount = 1200;
    Thresholds.uiTriangleCount = 800000;
    Thresholds.uiNewRenderPassCount = 100;
    Thresholds.uiActiveLights = 15;
    Thresholds.uiTotalTime = 0xFFFFFFFFFFFFFFFF;
    Thresholds.uiAccumulateTime = 8;
    pFailureCallbackFunc = TESObjectCELL::DefaultRenderTestCallback;
    pFailureCallbackData = 0;
}

namespace {

TestRefs::TestRefs(TESObjectCELL *apCell, TESObjectCELL::RENDER_TEST_DATA *apTestData) : pCell(apCell), pTestData(apTestData),
                   bSuccess(true) {}

bool TestRefs::QSuccess() const {
    return bSuccess;
}

}  // namespace

void TESObjectCELL::DefaultRenderTestCallback(TESObjectCELL::RENDER_FAILURE_DATA *apRENDER_FAILURE_DATA, void *apBuffer) {
    SaveRenderFailureData(apRENDER_FAILURE_DATA);
}

BGSLightingTemplate *TESObjectCELL::GetLightingTemplate() const {
    return pLightingTemplate;
}

void TESObjectCELL::SetLightingTemplate(BGSLightingTemplate *apTemplate) {
    pLightingTemplate = apTemplate;
}

void TESObjectCELL::SetLightingTemplateInheritanceFlag(unsigned int aiFlag, bool abVal) {
    INTERIOR_DATA *pdata = GetInteriorData();
    if (pdata) {
        if (abVal)
            pdata->uiLightingTemplateInheritanceFlags |= aiFlag;
        else
            pdata->uiLightingTemplateInheritanceFlags &= ~aiFlag;
    }
}

bool TESObjectCELL::GetLightingTemplateInheritanceFlag(unsigned int aiFlag) const {
    const INTERIOR_DATA *pdata = GetInteriorData();
    return pdata && (pdata->uiLightingTemplateInheritanceFlags & aiFlag);
}

unsigned int TESObjectCELL::GetLightingTemplateInheritanceFlags() {
    if (GetInterior()) {
        if (pCellData)
            return static_cast<INTERIOR_DATA *>(pCellData)->uiLightingTemplateInheritanceFlags;
    }
    return 0;
}

void TESObjectCELL::AddDecal(DECAL_CREATION_DATA &arDecalData, bool abForceAdd) {
    if (!arDecalData.pParentCell)
        arDecalData.pParentCell = this;
    BGSDecalManager::QInstance().AddDecal(arDecalData, abForceAdd, 0);
}

void TESObjectCELL::QueueGrassData() {
    if (pCellLand && pLoadedData) {
        if (BGSGrassManager::QInstance().bSavingData) {
            bool bResult = false;
            BGSGrassManager::QInstance().AddCellGrass(*this, &bResult);
        } else {
            AddCellGrassTask::CreateGrassLoadTaskForCell(*this);
        }
    }
}

bool TESObjectCELL::LoadGrassData() {
    return spExtraList->HasExtra(178);
}

void TESObjectCELL::ShowGrass(bool abShow) {
    if (pLoadedData && pLoadedData->bGrassIsShown != abShow) {
        pLoadedData->bGrassIsShown = abShow;
        BGSGrassManager::QInstance().ShowCellGrass(*this, abShow);
    }
}

void TESObjectCELL::CullNonMarkerNodeMarkers(bool abCull) {
    for (int i = ReferencesA.QSize() - 1; i >= 0; --i) {
        NiPointer<TESObjectREFR> spref = ReferencesA[i];
        if (spref)
            spref->CullChildMarkers(abCull);
    }
}

// The data begin with the lowest height of the cell.
float TESObjectCELL::GetMaxHeightBase() const {
    return !GetInterior() && GetExteriorData()->pMaxHeightData ? *reinterpret_cast<const float *>(GetExteriorData()->pMaxHeightData) : 0.0f;
}

const unsigned char *TESObjectCELL::GetMaxHeightDeltas() const {
    return !GetInterior() && GetExteriorData()->pMaxHeightData ? GetExteriorData()->pMaxHeightData + sizeof(float) : nullptr;
}

bool TESObjectCELL::QHasMaxHeightData() const {
    bool bret = !GetInterior();
    if (bret)
        bret = GetExteriorData()->pMaxHeightData != nullptr;
    return bret;
}

void TESObjectCELL::LoadedVisibleDistantRef(TESObjectREFR *apRef) {
    BSFadeNode *pfade = apRef->Get3D()->IsTopFadeNode();
    if (pfade)
        pfade->SetFadeAmount(0.0f);
}

bool TESObjectCELL::QReadyToHideLOD() {
    return pLoadedData && appTimer.QTimeMS() > pLoadedData->uiVisibleDistantFadeInTime && pLoadedData->CombinedObjectsAttached.Get() != 0;
}

void TESObjectCELL::ForEachDecalRef(TESObjectCELL::IDecalRefFunctor &arFunctor) const {
    if (pLoadedData)
        pLoadedData->DecalRefsA.ForEach(arFunctor);
}

void TESObjectCELL::SetAddGrassTask(AddCellGrassTask *apAddGrassTask) {
    spExtraList->SetAddGrassTask(apAddGrassTask);
}

TESObjectCELL::IDecalRefFunctor::~IDecalRefFunctor() {}

NiPoint3 TESObjectCELL::GetAutoWaterLinearVelocity() {
    NiPoint3 kPoint;
    kPoint = NiPoint3::ZERO;
    spExtraList->GetWaterCurrentLinearVelocity(kPoint);
    return kPoint;
}

NiPoint3 TESObjectCELL::GetAutoWaterRotationalVelocity() {
    NiPoint3 kPoint;
    kPoint = NiPoint3::ZERO;
    spExtraList->GetWaterCurrentAngularVelocity(kPoint);
    return kPoint;
}

void TESObjectCELL::SetWaterObjectsDisabled(bool abDisabled) {
    if (spAutoWater)
        spAutoWater->SetDisabled(abDisabled);

    WaterSet.ForEach([abDisabled](const BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI> &arspWater) -> BSContainer::ForEachResult {
        arspWater->SetDisabled(abDisabled);
        return BSContainer::Continue;
    });
}

void TESObjectCELL::RemoveAutoWaterFromWaterCollisionManager() {
    if (spAutoWater)
        spAutoWater->RemoveFromList();
}

void TESObjectCELL::SetAutoWater(BGSWaterCollisionManager::AutoWater *apWater) {
    spAutoWater = apWater;
}

BGSWaterCollisionManager::AutoWater *TESObjectCELL::QAutoWater() const {
    return spAutoWater.GetPtr();
}

void TESObjectCELL::ClearWaterObjects() {
    if (spAutoWater) {
        spAutoWater->RemoveFromList();
        spAutoWater = nullptr;
    }
    WaterSet.Clear(false);
}

const BSTSet<TESObjectREFR *> *TESObjectCELL::GetCombinedRefSet() const {
    if (bUseCombinedObjects.Bool()) {
        const ExtraCombinedRefs *pcombinedRefExtra =
                static_cast<const ExtraCombinedRefs *>(QExtra().GetExtraData(EXTRA_CELL_COMBINEDREFS));
        if (pcombinedRefExtra)
            return &pcombinedRefExtra->CombinedRefSet;
    }
    return nullptr;
}

bool TESObjectCELL::HasAttachedCombinedObjects() const {
    return pLoadedData ? pLoadedData->CombinedObjectsAttached != 0 : false;
}

void TESObjectCELL::QueueCombinedObjectArt() {
    bool bBool = bUseCombinedObjects.Bool();
    AutoMemContext memContext(MC_GAME_CELL, true, __FILE__, __LINE__);
    if (bBool)
        BGSCombinedCellGeometryDB::UpdateRequest(pLoadedData->hCombinedGeometry, pLoadedData->spCombinedGeometryTask, this,
            (sCellFlags & 1) != 0 || tes->GetInterior() ? IO_TASK_PRIORITY_MID : IO_TASK_PRIORITY_VERY_HIGH);
    if (!pLoadedData->hCombinedGeometry)
        pLoadedData->CombinedObjectsAttached = 1;
}

void TESObjectCELL::DetachCombinedObjectArt() {
    if (pLoadedData) {
        UnregisterCombinedObjectVisibility();

        bhkWorld *pw = GetbhkWorld();
        BSPortalGraph *pportalGraph = GetPortalGraph();
        bhkAutoWorldMark writeMark(pw, bhkAutoWorldMark::Write);
        for (NiPointer<NiNode> spnode : GetLoadedData()->PreCombinedA) {
            if (spnode) {
                if (spnode->GetParent())
                    spnode->GetParent()->DetachChild(spnode);
                else if (pportalGraph)
                    pportalGraph->DetachAlwaysRenderChild(spnode);

                if (pw) {
                    bhkWorld::RemoveObjects(spnode, true, false);
                    BSVisit::TraverseScenegraphNPCollision(spnode, [](bhkNPCollisionObject *apColObj) -> BSVisit::BSVisitControl {
                        apColObj->ReleaseSystemInstance();
                        return BSVisit::Continue;
                    });
                }
            }
        }

        GetLoadedData()->PreCombinedA.Clear(true);
        if (pw && GetLoadedData()->spCombinedStaticCollision) {
            bhkWorld::RemoveObjects(GetLoadedData()->spCombinedStaticCollision, true, false);
            BSVisit::TraverseScenegraphNPCollision(GetLoadedData()->spCombinedStaticCollision,
                                                   [](bhkNPCollisionObject *apColObj) -> BSVisit::BSVisitControl {
                apColObj->ReleaseSystemInstance();
                return BSVisit::Continue;
            });
        }

        GetLoadedData()->spCombinedGeometryTask = nullptr;
        GetLoadedData()->hCombinedGeometry = nullptr;
        GetLoadedData()->CombinedObjectsAttached = 0;

        ForEachCombinedRef([](TESObjectREFR &arRef) -> BSContainer::ForEachResult {
            BGSObjectVisibilityManager::QInstance().RemoveReference(arRef);
            return BSContainer::Continue;
        });
    }
}

void TESObjectCELL::ReAddCombinedObjectRefs() {
    ExtraCombinedRefs *pcombined = static_cast<ExtraCombinedRefs *>(QExtra().GetExtraData(EXTRA_CELL_COMBINEDREFS));
    if (pcombined) {
        // The cell of a reference forgets its combined objects when one is added: keep the map aside meanwhile.
        BSTHashMap<unsigned int, unsigned int> localset(pcombined->CombinedRefIDMap.QSize());
        localset.Swap(pcombined->CombinedRefIDMap);

        pcombined->CombinedRefSet.ForEach([](TESObjectREFR *apRef) -> BSContainer::ForEachResult {
            if (apRef && apRef->GetParentCell())
                apRef->GetParentCell()->AddReference(apRef, false);
            return BSContainer::Continue;
        });
        pcombined->CombinedRefSet.Clear(false);

        pcombined->CombinedRefIDMap.Swap(localset);
    }
}

void TESObjectCELL::AddAttachedTransitionCell(NiNode *apNode) {
    if (pLoadedData && apNode)
        pLoadedData->AttachedTransitionCellA.Add(apNode);
}

void TESObjectCELL::FillNodeToPortalGraphRefMap(BSTScrapHashMap<NiNode *, TESObjectREFR *> &arNodeToPortalGraphRefMap) {
    ForEachReference([&](TESObjectREFR *apRef) -> BSContainer::ForEachResult {
        if (apRef->Get3D()) {
            if (apRef->IsMultiBoundRef()) {
                NiPointer<BSMultiBoundNode> spboundNode;
                GetMultiboundRefMap()->GetAt(apRef->GetHandle(), spboundNode);
                if (spboundNode)
                    arNodeToPortalGraphRefMap.SetAt(spboundNode, apRef);
            } else if (apRef->GetObjectReference() == pPortalMarker) {
                BSPortal *pportal = apRef->QExtra().GetPortal();
                if (pportal->QSharedGeometryNode())
                    arNodeToPortalGraphRefMap.SetAt(pportal->QSharedGeometryNode(), apRef);
            }
        }
        return BSContainer::Continue;
    });
}

SettingT<INISettingCollection> uDefaultCombinedObjectLevelsXY("uDefaultCombinedObjectLevelsXY:General", 2u);
SettingT<INISettingCollection> uDefaultCombinedObjectLevelsZ("uDefaultCombinedObjectLevelsZ:General", 4u);

unsigned int TESObjectCELL::GetCombinedObjectLevelsXY() const {
    if ((sCellFlags & 1) == 0) {
        if (uDefaultCombinedObjectLevelsXY.UInt() > 5)
            return 5;
        return uDefaultCombinedObjectLevelsXY.UInt() < 1 ? 1 : uDefaultCombinedObjectLevelsXY.UInt();
    }
    return 0;
}

unsigned int TESObjectCELL::GetCombinedObjectLevelsZ() const {
    if ((sCellFlags & 1) == 0) {
        if (uDefaultCombinedObjectLevelsZ.UInt() > 5)
            return 5;
        return uDefaultCombinedObjectLevelsZ.UInt() < 1 ? 1 : uDefaultCombinedObjectLevelsZ.UInt();
    }
    return 0;
}

bool TESObjectCELL::HasPrecomputedVisibilityData() const {
    return BSResource::QAvailable(hVisibilityData) && hVisibilityData->QData();
}

void TESObjectCELL::RegisterCombinedObjectVisibility() {
    if (tes->IsCellLoaded(this, true) && !pLoadedData->bCombinedObjectsRegistered && !pLoadedData->PreCombinedA.QEmpty()) {
        const int icellX = GetDataX();
        const int icellY = GetDataY();
        unsigned int uicombinedObjectIndex = 0;

        pLoadedData->PreCombinedA.ForEach([&](NiPointer<NiNode> &arNode) -> BSContainer::ForEachResult {
            if (arNode->IsTopFadeNode()) {
                const unsigned int uivisibilityID =
                        BSPrecomputedVisibility::GetCombinedInstanceID(icellX, icellY, uicombinedObjectIndex);
                ++uicombinedObjectIndex;
                BSPreCulledObjects::UpdateIDto3DMap(uivisibilityID, arNode);
            }
            return BSContainer::Continue;
        });
        pLoadedData->bCombinedObjectsRegistered = true;
    }
}

void TESObjectCELL::UnregisterCombinedObjectVisibility() {
    if (pLoadedData && pLoadedData->bCombinedObjectsRegistered && !pLoadedData->PreCombinedA.QEmpty()) {
        const int icellX = GetDataX();
        const int icellY = GetDataY();
        unsigned int uicombinedObjectIndex = 0;

        pLoadedData->PreCombinedA.ForEach([&](NiPointer<NiNode> &arNode) -> BSContainer::ForEachResult {
            if (arNode->IsTopFadeNode()) {
                const unsigned int uivisibilityID =
                        BSPrecomputedVisibility::GetCombinedInstanceID(icellX, icellY, uicombinedObjectIndex);
                ++uicombinedObjectIndex;
                BSPreCulledObjects::UpdateIDto3DMap(uivisibilityID, nullptr);
            }
            return BSContainer::Continue;
        });
        pLoadedData->bCombinedObjectsRegistered = false;
    }
}

void TESObjectCELL::KillStatics() {
    AutoMemContext tempMemContext(MC_GAME_CELL, true, BS_FILE, 15858);
    FOIslandActivationListener::RemoveFromWorld(ExteriorCellSingleton::QInstance().QExteriorWorld());
    BGSCombinedCellGeometryDB::KillSDM();
    delete pExteriorCellSingleton;
    pExteriorCellSingleton = 0;
}
