#include <float.h>
#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bsportalgraph.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/shadowscenenode.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/savegame/bgssaveloadgame.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/testexture.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgsmusictype.h"
#include "shared/tesforms/world/bgslargerefdata.h"
#include "shared/tesforms/world/tesclimate.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/teswaterform.h"
#include "shared/tesforms/world/tesworldspace.h"
#include "shared/tesforms/world/tesworldspace.local.h"
#include "shared/water/bgswatercollisionmanager.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\World\\TESWorldSpace.cpp"
extern BGSSaveLoadGame *pSaveLoadGame;
extern MEM_CONTEXT etMemContextS;
extern FORM_ENUM_STRING formEnumString[159];
extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace  {
extern BSSpinLock CellMapLock;
}

SettingT<INISettingCollection> iPrefetchCellBufferSize("iPrefetchCellBufferSize:General", 65536);
BGSDefaultObject WorldSpaceDLC03_DO("WorldSpaceDLC03_DO", 74, "World space for Far Harbor");

namespace {

BSSpinLock CellMapLock;
SettingT<INISettingCollection> bDisableLargeRefs("bDisableLargeRefs:General", true);

}  // namespace

SettingT<INISettingCollection> bExternalLODDataFiles("bExternalLODDataFiles:General", true);
SettingT<GameSettingCollection> fDragonLandingZoneClearRadius("fDragonLandingZoneClearRadius", 256.0f);
BSSpinLock TESWorldSpace::PersistentDataLock;
SettingT<INISettingCollection> bCheckCellOffsetsOnInit("bCheckCellOffsetsOnInit:General", false);

namespace {

FlightAvoidAreaCheckFunctor::FlightAvoidAreaCheckFunctor(const NiPoint3 &arPos, float aRadius, float &arMaxHeight) : rPos(arPos),
                                                         Radius(aRadius), rMaxHeight(arMaxHeight) {}

}  // namespace

void TESWorldSpace::InitializeData() {
    pParentWorld = 0;
    pEncounterZone = 0;
    pLocation = 0;
    cFlags = 0;
    sParentUseFlags = 0;
    cWorldFlags = 0;
    if (!IsDefaultForm())
        cFlags |= 1;
    pClimate = 0;
    pWorldWater = 0;
    pLODWater = 0;
    fLODWaterHeight = 0.0f;
    WorldMapOffsetData.fMapScale = 1.0f;
    WorldMapOffsetData.fMapOffsetX = 0.0f;
    WorldMapOffsetData.fMapOffsetY = 0.0f;
    WorldMapOffsetData.fMapOffsetZ = 0.0f;
    ClearSharableData();
    pMusicType = 0;
    pLightingTemplate = 0;
    fDefaultLandHeight = -2048.0f;
    fDefaultWaterHeight = 0.0f;
    spPortalGraph = 0;
    pMultiboundRefMap = 0;
    pRefMultiboundMap = 0;
    CanopyShadowTexture.InitializeDataComponent();
    WaterEnvMap.InitializeDataComponent();
    fNorthRotation = 0.0f;
    LvlDataCellStartX = 0;
    LvlDataCellStartY = 0;
    LvlDataCellWidthX = 0;
    LvlDataCellWidthY = 0;
    fDistantLODMult = 1.0f;
    pLvlDataCellA = 0;
}

BSPortalGraph *TESWorldSpace::GetPortalGraph() {
    return spPortalGraph;
}

void TESWorldSpace::AttachPortalGraph() {
    NiNode *a = spMultiboundNode;
    if (a)
        BSShaderManager::GetShadowSceneNode(0)->SetAt(8, a);
    NiNode *b = spPortalSharedNode;
    if (b)
        BSShaderManager::GetShadowSceneNode(0)->SetAt(9, b);
}

void TESWorldSpace::DetachPortalGraph() {
    if (spMultiboundNode)
        BSShaderManager::GetShadowSceneNode(0)->DetachChild(spMultiboundNode);
    if (spPortalSharedNode)
        BSShaderManager::GetShadowSceneNode(0)->DetachChild(spPortalSharedNode);
}

namespace {

WorldSkyCellSaveData::WorldSkyCellSaveData() : pWorld(0), uiSkyCellID(0) {}

AddSkyCellDataToArrayFunctor::AddSkyCellDataToArrayFunctor(BSScrapArray<WorldSkyCellSaveData> &arSaveDataA) : rSaveDataA(arSaveDataA) {}

}  // namespace

LargeRefDataUpdateFunc::LargeRefDataUpdateFunc(BGSLargeRefData *apData) : pData(apData) {}

BSContainer::ForEachResult LargeRefDataUpdateFunc::operator()(TESObjectREFR *apRef) const {
    if (apRef)
        pData->AddOverlapDataForRef(apRef);
    return BSContainer::Continue;
}

#ifndef BETAVERSION
bool TESWorldSpace::SetFormEditorID(const char *apString) {
    AutoMemContext memContext(MC_GAME_FORMS, true, __FILE__, __LINE__);
    cEditorID.Set(apString, 0);
    return true;
}
#endif

bool TESWorldSpace::FindInFileFast(TESFile *apFile) {
    TESWorldSpace::OFFSET_DATA *pOffsetData = GetOffsetData(apFile);
    return apFile && apFile->GetMaster() && pOffsetData && pOffsetData->iFileOffset != 0 && apFile->SetOffset(pOffsetData->iFileOffset) &&
        apFile->GetTESForm() == formEnumString[74].cFormID && apFile->GetFormData()->iFormID == GetFormID();
}

void TESWorldSpace::UnLoadCell(TESObjectCELL *apCell) {
    AutoMemContext tempMemContext(MC_GAME_CELL, true, BS_FILE, 2078);
    if (apCell) {
        TESWorldSpace *pWorld = apCell->GetWorldSpace();
        if (pWorld == this) {
            QLargeRefData().DemoteLargeRefsForCell(apCell);
            TESFile *pfile = apCell->GetFile(-1);
            if (!pfile || pfile->GetMaster()) {
                if (!TESDataHandler::QInstance().IsFormIDCreated(apCell->GetFormID()))
                    pSaveLoadGame->UnloadForm(apCell, false);
                ReleaseCell(apCell);
                delete apCell;
            }
        }
    }
}

void TESWorldSpace::FreeLoadedWorldData() {
    delete[] pMaxHeightData;
    pMaxHeightData = 0;
    TESObjectCELL *pskycell = GetSkyCell();
    if (pskycell) {
        if (tes->IsCellLoaded(pskycell, false))
            TESDataHandler::QInstance().UnloadCell(pskycell);
    }
}

TESClimate *TESWorldSpace::GetClimate() const {
    if (GetParentWorld(PU_CLIMATE))
        return GetParentWorld(PU_CLIMATE)->GetClimate();
    return pClimate;
}

void TESWorldSpace::SetClimate(TESClimate *apClimate) {
    pClimate = apClimate;
}

void TESWorldSpace::SetWaterType(TESWaterForm *apWater) {
    pWorldWater = apWater;
}

void TESWorldSpace::SetLODWaterType(TESWaterForm *apWater) {
    pLODWater = apWater;
}

float TESWorldSpace::GetDefaultLandHeight() {
    if (GetParentWorld(PU_LAND))
        return GetParentWorld(PU_LAND)->GetDefaultLandHeight();
    return fDefaultLandHeight;
}

void TESWorldSpace::SetDefaultLandHeight(float afVal) {
    fDefaultLandHeight = afVal;
}

float TESWorldSpace::GetDefaultWaterHeight() {
    if (GetParentWorld(PU_LAND))
        return GetParentWorld(PU_LAND)->GetDefaultWaterHeight();
    return fDefaultWaterHeight;
}

void TESWorldSpace::SetDefaultWaterHeight(float afVal) {
    fDefaultWaterHeight = afVal;
}

BGSMusicType *TESWorldSpace::GetMusicType() {
    return pMusicType;
}

void TESWorldSpace::SetMusicType(BGSMusicType *apType) {
    pMusicType = apType;
}

bool TESWorldSpace::GetSmallWorld() const {
    return ((cFlags & 1)) ? true : false;
}

void TESWorldSpace::SetSmallWorld(bool abVal) {
    if (abVal)
        cFlags |= 1;
    else
        cFlags &= ~0x1;
}

bool TESWorldSpace::CantTravelFrom() const {
    return (cFlags & 2) ? true : false;
}

void TESWorldSpace::SetCantTravelFrom(bool abVal) {
    if (abVal)
        cFlags |= 2;
    else
        cFlags &= ~0x2;
}

void TESWorldSpace::SetPlayerFollowersCantWarpHere(bool abVal) {
    if (abVal)
        cWorldFlags |= 1;
    else
        cWorldFlags &= ~0x1;
}

bool TESWorldSpace::GetCantWaitHere() const {
    return (GetFormFlags() & 0x80000) ? true : false;
}

bool TESWorldSpace::GetHasBorderRegion() const {
    return (cFlags & 4) ? true : false;
}

void TESWorldSpace::SetHasBorderRegion(bool abVal) {
    if (abVal)
        cFlags |= 4;
    else
        cFlags &= ~0x4;
}

bool TESWorldSpace::GetNoLODWater() const {
    return (cFlags & 8) ? true : false;
}

void TESWorldSpace::SetNoLODWater(bool abVal) {
    if (abVal)
        cFlags |= 8;
    else
        cFlags &= ~0x8;
}

void TESWorldSpace::SetNoLand(bool abVal) {
    if (abVal)
        cFlags |= 0x10;
    else
        cFlags &= ~0x10;
}

void TESWorldSpace::SetNoSky(bool abVal) {
    if (abVal)
        cFlags |= 0x20;
    else
        cFlags &= ~0x20;
}

bool TESWorldSpace::GetNoGrass() const {
    return cFlags >> 7 != 0;
}

void TESWorldSpace::SetNoGrass(bool abVal) {
    if (abVal)
        cFlags |= 0x80;
    else
        cFlags &= ~0x80;
}

void TESWorldSpace::SetParentUseFlag(TESWorldSpace::PARENT_USE_FLAG aeFlag, bool abVal) {
    if (aeFlag >= 0 && aeFlag < PU_COUNT) {
        unsigned char cmask = 1 << aeFlag;
        if (abVal)
            sParentUseFlags |= cmask;
        else
            sParentUseFlags &= ~cmask;
    }
}

bool TESWorldSpace::GetParentUseFlag(TESWorldSpace::PARENT_USE_FLAG aeFlag) const {
    if (aeFlag >= 0 && aeFlag < PU_COUNT) {
        unsigned char cmask = 1 << aeFlag;
        if (sParentUseFlags & cmask)
            return true;
        else
            return false;
    }
    return true;
}

TESWorldSpace *TESWorldSpace::GetParentWorld(TESWorldSpace::PARENT_USE_FLAG aeFlags) const {
    if (pParentWorld) {
        if (!GetParentUseFlag(aeFlags))
            return nullptr;
    }
    return pParentWorld;
}

TESWorldSpace *TESWorldSpace::GetParentWorldSimple() const {
    return pParentWorld;
}

void TESWorldSpace::SetParentWorld(TESWorldSpace *apWorld) {
    pParentWorld = apWorld;
    if (!apWorld)
        sParentUseFlags = 0;
}

WORLD_MAP_DATA *TESWorldSpace::GetWorldMapData() {
    if (GetParentWorld(PU_MAP))
        return GetParentWorld(PU_MAP)->GetWorldMapData();
    return &WorldMapData;
}

bool TESWorldSpace::GetHideMapMarkers() {
    return 0.0f == WorldMapOffsetData.fMapOffsetX && 0.0f == WorldMapOffsetData.fMapOffsetY && 0.0f == WorldMapOffsetData.fMapOffsetZ &&
        -1.0f == WorldMapOffsetData.fMapScale;
}

const char *TESWorldSpace::GetWorldMapTextureName() {
    if (GetParentWorld(PU_MAP))
        return GetParentWorld(PU_MAP)->TextureName.QString();
    return TextureName.QString();
}

void TESWorldSpace::ReleaseCell(TESObjectCELL *apCell) {
    AutoMemContext tempMemContext(MC_GAME_WORLD, true, BS_FILE, 3090);

    if (apCell && !apCell->GetInterior()) {
        int icellx;
        int icelly;
        apCell->GetDataXandY(icellx, icelly);
        int ikey = (static_cast<short>(icellx) << 16) | static_cast<unsigned short>(icelly);

        BSAutoLock<BSSpinLock> lock(CellMapLock);
        auto isCell = [apCell](int, TESObjectCELL *apMapCell) -> bool { return apMapCell == apCell; };
        if (CellMap.ConditionalRemoveAt(ikey, isCell))
            apCell->SetWorldSpace(nullptr);
    }
}

void TESWorldSpace::ClearMultiBoundRefs() {
    AutoMemContext tempMemContext(MC_GAME_WORLD, true, BS_FILE, 3202);

    auto clearRefList = [](unsigned int, BSSimpleList<TESObjectREFR *> *apList) -> BSContainer::ForEachResult {
        if (apList) {
            apList->RemoveAll();
            delete apList;
        }
        return BSContainer::Continue;
    };
    OverlappedMultiboundMap.ClearEach(clearRefList, true);
}

FindClosestLandingZoneFunctor::FindClosestLandingZoneFunctor(const NiPoint3 &arStartLocation) : StartLocation(arStartLocation),
                                                             fClosestLandMarkerDistanceSquared(FLT_MAX), pClosestLandMarker(0),
                                                             fClosestCrashMarkerDistanceSquared(FLT_MAX), pClosestCrashMarker(0) {}

TESObjectREFR *FindClosestLandingZoneFunctor::QClosestLandMarker() const {
    return pClosestLandMarker;
}

TESObjectREFR *FindClosestLandingZoneFunctor::QClosestCrashMarker() const {
    return pClosestCrashMarker;
}

float FindClosestLandingZoneFunctor::QClosestLandMarkerDistanceSquared() const {
    return fClosestLandMarkerDistanceSquared;
}

float FindClosestLandingZoneFunctor::QClosestCrashMarkerDistanceSquared() const {
    return fClosestCrashMarkerDistanceSquared;
}

FindClosestPerchFunctor::FindClosestPerchFunctor(const NiPoint3 &arStartLocation) : StartLocation(arStartLocation),
                                                 fClosestPerchDistanceSquared(FLT_MAX), pClosestPerch(0) {}

TESObjectREFR *FindClosestPerchFunctor::QClosestPerch() const {
    return pClosestPerch;
}

void TESWorldSpace::AddPersistentRef(TESObjectREFR *apRef) {
    if (apRef) {
        if (!apRef->GetTemporary()) {
            TESObjectCELL *pcell = CreatePersistentCell();
            TESObjectCELL *current = apRef->QExtra().GetPersistentCell();
            if (current != pcell)
                pcell->AddReference(apRef, false);
        }
    }
}

void TESWorldSpace::RemovePersistentRef(TESObjectREFR *apRef) {
    if (apRef && pPersistentCell)
        pPersistentCell->RemoveReference(apRef);
}

TESObjectCELL *TESWorldSpace::GetPersistentCell() const {
    return pPersistentCell;
}

TESObjectCELL *TESWorldSpace::CreatePersistentCell() {
    AutoMemContext memContext(MC_GAME_CELL, true, BS_FILE, 3629);
    if (!pPersistentCell) {
        TESObjectCELL *pCELL = new TESObjectCELL;
        pCELL->SetPersistentCell(true);
        pCELL->CreateCellData();
        AddCell(pCELL);
    }
    return pPersistentCell;
}

void TESWorldSpace::AssignPersistentRefsToCells() {
    if (pPersistentCell)
        pPersistentCell->AssignPersistentRefsToCellsInWorld(this);
}

namespace {

AddMapMarkersFunctor::AddMapMarkersFunctor(TESWorldSpace *apParent,
                                           BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >,
                                           BSTArrayHeapAllocator> &arBuiltList) : pParent(apParent), rBuiltList(arBuiltList) {}

AddMapMarkersScrapFunctor::AddMapMarkersScrapFunctor(TESWorldSpace *apParent,
                                                     BSScrapArray<BSPointerHandle<TESObjectREFR,
                                                     BSUntypedPointerHandle<21, 5> > > &arBuiltList) : pParent(apParent),
                                                     rBuiltList(arBuiltList) {}

}  // namespace

void TESWorldSpace::AddMapMarkersToList(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >,
                                        BSTArrayHeapAllocator> &arOutArray) {
    if (pPersistentCell)
        pPersistentCell->AddMapMarkersToList(arOutArray);
}

void TESWorldSpace::AddMapMarkersToList(BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > &arOutArray) {
    if (pPersistentCell)
        pPersistentCell->AddMapMarkersToList(arOutArray);
}

unsigned int TESWorldSpace::GetCellCount() const {
    return CellMap.QSize();
}

bool TESWorldSpace::IsParentForm() {
    return true;
}

void TESWorldSpace::AdjustMapMarkerCoord(NiPoint3 &aMapCoord, bool abInverse) {
    if (abInverse) {
        aMapCoord.x -= WorldMapOffsetData.fMapOffsetX;
        aMapCoord.y -= WorldMapOffsetData.fMapOffsetY;
        aMapCoord.z -= WorldMapOffsetData.fMapOffsetZ;
    }
    float fScale = GetWorldMapScale();
    if (fScale != 1.0f && fScale != 0.0f) {
        NiPoint3 diff(MinimumCoords.x + MaximumCoords.x, MinimumCoords.y + MaximumCoords.y, 0.0f);
        diff.x *= 0.5f;
        diff.y *= 0.5f;
        NiPoint3 center = aMapCoord - diff;
        float fFactor;
        if (abInverse)
            fFactor = 1.0f / fScale;
        else
            fFactor = fScale;
        center *= fFactor;
        aMapCoord.x = diff.x + center.x;
        aMapCoord.y = diff.y + center.y;
        aMapCoord.z = diff.z + center.z;
    }
    if (!abInverse) {
        aMapCoord.x += WorldMapOffsetData.fMapOffsetX;
        aMapCoord.y += WorldMapOffsetData.fMapOffsetY;
        aMapCoord.z += WorldMapOffsetData.fMapOffsetZ;
    }
}

namespace {

BSFixedString pLowMaxHeightPath("Data\\MaxHeights");
BSFixedString pLowDrawName("LowMaxHeightNode");

}  // namespace

void TESWorldSpace::ReleaseLowResMaxHeightData() {
    delete[] pMaxHeightData;
    pMaxHeightData = 0;
}

void TESWorldSpace::GetMinimumCellCoord(int &arOutCellX, int &arOutCellY) {
    arOutCellX = static_cast<int>(MinimumCoords.x - static_cast<float>(static_cast<int>(MinimumCoords.x)) < 0.0f ?
        static_cast<float>(static_cast<int>(MinimumCoords.x)) - 1.0f : static_cast<float>(static_cast<int>(MinimumCoords.x))) >> 12;
    arOutCellY = static_cast<int>(MinimumCoords.y - static_cast<float>(static_cast<int>(MinimumCoords.y)) < 0.0f ?
        static_cast<float>(static_cast<int>(MinimumCoords.y)) - 1.0f : static_cast<float>(static_cast<int>(MinimumCoords.y))) >> 12;
}

void TESWorldSpace::GetMaximumCellCoord(int &arOutCellX, int &arOutCellY) {
    arOutCellX = static_cast<int>(MaximumCoords.x - static_cast<float>(static_cast<int>(MaximumCoords.x)) < 0.0f ?
        static_cast<float>(static_cast<int>(MaximumCoords.x)) - 1.0f : static_cast<float>(static_cast<int>(MaximumCoords.x))) >> 12;
    arOutCellY = static_cast<int>(MaximumCoords.y - static_cast<float>(static_cast<int>(MaximumCoords.y)) < 0.0f ?
        static_cast<float>(static_cast<int>(MaximumCoords.y)) - 1.0f : static_cast<float>(static_cast<int>(MaximumCoords.y))) >> 12;
}

namespace {

SettingT<GameSettingCollection> uDefaultLevelZone01min("uDefaultLevelZone01min", 1u);
SettingT<GameSettingCollection> uDefaultLevelZone01max("uDefaultLevelZone01max", 9u);
SettingT<GameSettingCollection> uDefaultLevelZone02min("uDefaultLevelZone02min", 10u);
SettingT<GameSettingCollection> uDefaultLevelZone02max("uDefaultLevelZone02max", 14u);
SettingT<GameSettingCollection> uDefaultLevelZone03min("uDefaultLevelZone03min", 15u);
SettingT<GameSettingCollection> uDefaultLevelZone03max("uDefaultLevelZone03max", 19u);
SettingT<GameSettingCollection> uDefaultLevelZone04min("uDefaultLevelZone04min", 20u);
SettingT<GameSettingCollection> uDefaultLevelZone04max("uDefaultLevelZone04max", 24u);
SettingT<GameSettingCollection> uDefaultLevelZone05min("uDefaultLevelZone05min", 25u);
SettingT<GameSettingCollection> uDefaultLevelZone05max("uDefaultLevelZone05max", 29u);
SettingT<GameSettingCollection> uDefaultLevelZone06min("uDefaultLevelZone06min", 30u);
SettingT<GameSettingCollection> uDefaultLevelZone06max("uDefaultLevelZone06max", 34u);
SettingT<GameSettingCollection> uDefaultLevelZone07min("uDefaultLevelZone07min", 35u);
SettingT<GameSettingCollection> uDefaultLevelZone07max("uDefaultLevelZone07max", 39u);
SettingT<GameSettingCollection> uDefaultLevelZone08min("uDefaultLevelZone08min", 40u);
SettingT<GameSettingCollection> uDefaultLevelZone08max("uDefaultLevelZone08max", 44u);
SettingT<GameSettingCollection> uDefaultLevelZone09min("uDefaultLevelZone09min", 45u);
SettingT<GameSettingCollection> uDefaultLevelZone09max("uDefaultLevelZone09max", 999u);

}  // namespace
