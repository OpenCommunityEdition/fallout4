#include <float.h>
#include <windows.h>
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsdevices/xprefsettings.h"
#include "bshavok/bhkworld.h"
#include "bsmain/iomanager.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourcearchive2.h"
#include "bsshader/bsshaderproperty.h"
#include "game/ai/actor.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/fileio/modelloader.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tes.local.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/havok/loadedareabound.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/misc/bgsgrassmanager.h"
#include "shared/misc/enums.h"
#include "shared/misc/gridarray.h"
#include "shared/misc/gridcell.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/navmeshinfo/navmeshinfomap.h"
#include "shared/sky/sky.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/world/exteriorcellloader.h"
#include "shared/tesforms/world/tesland.h"
#include "shared/tesforms/world/teslandtexture.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

namespace LoadingStatusChanged { BSTEventSource<LoadingStatusChanged::Event> &QEventSource(); }
namespace BSTextureDB { void PurgeUnusedTextures(bool abFullFlush); }
extern IOManager *pIOManager;
extern SettingT<INISettingCollection> bUseMenuLoadThreadPrefs;
namespace BGSCombinedCellGeometryDB { void SetThreadAffinityEnabled(bool aEnabled); }
namespace BSSystemFileStreamer { void SetThreadAffinityEnabled(bool aEnabled); }
namespace BSTextureStreamer { void SetThreadAffinityEnabled(bool aEnabled); }
extern SettingT<INIPrefSettingCollection> uGridsToLoad;
extern ExteriorCellLoader *pExteriorCellLoader;
extern SettingT<INISettingCollection> iExteriorBufferSize;
extern SettingT<INISettingCollection> iInteriorBufferSize;
namespace { extern BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> TransitionCellA; }
namespace { extern BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> PreloadedExtCellA; }
extern __declspec(thread) MEM_CONTEXT etMemContextS;
int BSsprintf(char *, unsigned __int64, const char *, ...);

SettingT<INISettingCollection> iNumHWThreads("iNumHWThreads:General", 4);
SettingT<INISettingCollection> fFadeToBlackFadeSeconds("fFadeToBlackFadeSeconds:Interface", 1.0f);
SettingT<INISettingCollection> fMinSecondsForLoadFadeIn("fMinSecondsForLoadFadeIn:Interface", 1.5f);
SettingT<INISettingCollection> bUseMultiThreadedTrees("bUseMultiThreadedTrees:BackgroundLoad", true);
SettingT<INISettingCollection> TES::bSelectivePurgeUnusedOnFastTravel("bSelectivePurgeUnusedOnFastTravel:BackgroundLoad", false);
SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed("fCharacterControllerMultipleStepSpeed", 25.0f);
SettingT<GameSettingCollection> fGetMaterialPickHeightOffset("fGetMaterialPickHeightOffset", 64.0f);
SettingT<INISettingCollection> sLanguage("sLanguage:General", "en");
SettingT<INISettingCollection> sFailureMessage("sFailureMessage:LANGUAGE", "Something is broken");
SettingT<INISettingCollection> sSysUtil_Retry("sSysUtil_Retry:LANGUAGE", "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_AutoSaveWarning("sSysUtil_AutoSaveWarning:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_GameDataInsufficientSpace("sSysUtil_GameDataInsufficientSpace:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_GameDataCorrupt("sSysUtil_GameDataCorrupt:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_SaveDataCreateNew("sSysUtil_SaveDataCreateNew:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_SaveDataInsufficientSpace("sSysUtil_SaveDataInsufficientSpace:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_SaveDataOwnershipWarning("sSysUtil_SaveDataOwnershipWarning:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_DiscEject("sSysUtil_DiscEject:LANGUAGE", "No Default string.  Must be loaded from INIFile");
SettingT<INISettingCollection> sSysUtil_DirtyDisc("sSysUtil_DirtyDisc:LANGUAGE", "No Default string.  Must be loaded from INIFile");
SettingT<INISettingCollection> sSysUtil_AwardsLoading("sSysUtil_AwardsLoading:LANGUAGE", "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_AwardsInstalling("sSysUtil_AwardsInstalling:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_AwardsReinstalling("sSysUtil_AwardsReinstalling:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_AwardsConfiguring("sSysUtil_AwardsConfiguring:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_AwardsUpdating("sSysUtil_AwardsUpdating:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_NPDRMInstalling("sSysUtil_NPDRMInstalling:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> sSysUtil_GameContentInstalling("sSysUtil_GameContentInstalling:LANGUAGE",
    "No Default string.  Must be loaded from INIFile");

SettingT<INISettingCollection> bTrackFileLoading("bTrackFileLoading:Archive", false);
SettingT<INISettingCollection> bWriteTACOutputToFile("bWriteTACOutputToFile:Debug", false);
SettingT<INISettingCollection> uiCellFrameCaptureMinTime("uiCellFrameCaptureMinTime:General", 25000u);
SettingT<INISettingCollection> uiWaitCellReadyTime("uiWaitCellReadyTime:General", 5000u);
SettingT<INIPrefSettingCollection> fLODFadeOutMultActors("fLODFadeOutMultActors:LOD", 6.0f);
SettingT<INIPrefSettingCollection> fLODFadeOutMultItems("fLODFadeOutMultItems:LOD", 2.5f);
SettingT<INIPrefSettingCollection> fLODFadeOutMultObjects("fLODFadeOutMultObjects:LOD", 4.5f);
SettingT<INIPrefSettingCollection> fLODFadeOutMultSkyCell("fLODFadeOutMultSkyCell:LOD", 1.0f);
SettingT<INISettingCollection> bUseMenuLoadThreadPrefs("bUseMenuLoadThreadPrefs:General", true);
SettingT<INISettingCollection> bCommitTexturesOnMenuLoad("bCommitTexturesOnMenuLoad:General", false);
SettingT<INISettingCollection> bUseMenuLoadCellPreload("bUseMenuLoadCellPreload:General", true);
SettingT<INISettingCollection> bAllowClearOldestBufferedExterior("bAllowClearOldestBufferedExterior:General", true);
SettingT<INISettingCollection> bOnlyQueueCellsWhenRefsLoaded("bOnlyQueueCellsWhenRefsLoaded:General", false);

namespace CellAttachDetachEventSource {

void RegisterSink(BSTEventSink<CellAttachDetachEvent> &arSink) {
    BSTSingletonImplicit<CellAttachDetachEventSourceSingleton>::QInstance().Source.RegisterSink(&arSink);
}

void UnregisterSink(BSTEventSink<CellAttachDetachEvent> &arSink) {
    BSTSingletonImplicit<CellAttachDetachEventSourceSingleton>::QInstance().Source.UnregisterSink(&arSink);
}

void NotifyCellAttachDetach(const CellAttachDetachEvent &arEvt) {
    BSTSingletonImplicit<CellAttachDetachEventSourceSingleton>::QInstance().Source.Notify(arEvt);
}

}  // namespace CellAttachDetachEventSource

SettingT<INISettingCollection> iLargeIntRefCount("iLargeIntRefCount:General", 1000);

namespace LoadingStatusChanged {

void RegisterForEvent(BSTEventSink<Event> *apSink) {
    AutoMemContext tempMemContext51(MC_DEBUG_SYSTEM, false, __FILE__, __LINE__);
    QEventSource().RegisterSink(apSink);
}

void UnregisterForEvent(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace LoadingStatusChanged

namespace {

OptimizationData::OptimizationData() : pNext(0), pGetLandTexLastTex(0), iGetLandTexLastX(0x7FFFFFFF), iGetLandTexLastY(0x7FFFFFFF) {}

void OptimizationData::Reset() {
    pGetLandTexLastTex = 0;
    iGetLandTexLastX = 0x7FFFFFFF;
    iGetLandTexLastY = 0x7FFFFFFF;
}

}  // namespace

TESObjectCELL *TES::GetSkyCell() const {
    if (pWorldSpace)
        return pWorldSpace->GetSkyCell();
    return 0;
}

void TES::InitVars() {
    iCurrentGridX = 0x7FFFFFFF;
    iCurrentGridY = 0x7FFFFFFF;
    iCurrentQueuedX = 0x7FFFFFFF;
    iCurrentQueuedY = 0x7FFFFFFF;
    iSaveGridX = 0x7FFFFFFF;
    iSaveGridY = 0x7FFFFFFF;
}

namespace {

SetCullMarkersFunctor::SetCullMarkersFunctor(bool abCull) : bCull(abCull) {}

SetCullMarkersMultiBoundFunctor::SetCullMarkersMultiBoundFunctor(bool abCull, const TESObjectSTAT *apBoundMarker) :
                                                                 pBoundMarker(apBoundMarker), bCull(abCull) {}

BSContainer::ForEachResult SetCullMarkersMultiBoundFunctor::operator()(NiPointer<TESObjectREFR> &aspRef) const {
    if (aspRef && aspRef->Get3D() && aspRef->GetObjectReference() == pBoundMarker)
        aspRef->Get3D()->SetAppCulled(bCull);
    return BSContainer::Continue;
}

}  // namespace

void TES::GetLoadedAreaRect(tagRECT &aOutRect, float afOffsetInside) {
    int startingCellY = static_cast<unsigned int>(uGridsToLoad.uValue.i) >> 1;
    int ioffsetInside = iCurrentGridX - startingCellY;
    int endingCellY = iCurrentGridY - startingCellY;
    int endingCellX = iCurrentGridX + startingCellY;
    int iMaxY = iCurrentGridY + startingCellY;
    int iOffset = static_cast<int>(afOffsetInside);
    aOutRect.left = (ioffsetInside << 12) + iOffset;
    aOutRect.bottom = (endingCellY << 12) + iOffset;
    aOutRect.right = (endingCellX + 1 << 12) - iOffset;
    aOutRect.top = (iMaxY + 1 << 12) - iOffset;
}

TESObjectCELL *TES::LineIntersectsLoadedCells(const NiPoint3 &aStartPt, const NiPoint3 &aEndPt, NiPoint3 &aOutputIntersectPt,
    float afOffsetInside) {
    if (tes->pInteriorCell)
        return 0;
    int ioffsetInside = static_cast<int>(afOffsetInside);
    int half = static_cast<unsigned int>(uGridsToLoad.uValue.i) >> 1;
    tagRECT loadedRect;
    loadedRect.left = (iCurrentGridX - half << 12) + ioffsetInside;
    loadedRect.bottom = (iCurrentGridY - half << 12) + ioffsetInside;
    loadedRect.right = (half + 1 + iCurrentGridX << 12) - ioffsetInside;
    loadedRect.top = (half + 1 + iCurrentGridY << 12) - ioffsetInside;
    TESObjectCELL *pIntersectCell = 0;
    if (LineVsRect(loadedRect, aStartPt, aEndPt, aOutputIntersectPt))
        pIntersectCell = TESDataHandler::QInstance().GetCellFromWorldCoord(aOutputIntersectPt.x, aOutputIntersectPt.y, pWorldSpace, false);
    return pIntersectCell;
}

TESObjectCELL *TES::GetGridCellCell(int aiCellX, int aiCellY) {
    int igridX = uGridsToLoad.uValue.i;
    unsigned int half = static_cast<unsigned int>(igridX) >> 1;
    int igridY = half - iCurrentGridX + aiCellX;
    int cy = half - iCurrentGridY + aiCellY;
    TESObjectCELL *pcell = 0;
    if (igridY < igridX && cy < igridX && igridY >= 0 && cy >= 0) {
        pcell = pGridCellA->Get(igridY, cy)->pCell;
        if (pcell)
            return pcell;
    }
    if (pWorldSpace)
        pcell = TESDataHandler::QInstance().GetCellFromCellCoord(static_cast<short>(aiCellX), static_cast<short>(aiCellY), pWorldSpace,
            false);
    return pcell;
}

GridCell *TES::GetGridCellForCell(TESObjectCELL *apCell) {
    if (apCell && !apCell->GetInterior()) {
        int igridX;
        int iy;
        apCell->GetDataXandY(igridX, iy);
        int ix = pInteriorCell ? iSaveGridX : iCurrentGridX;
        int igridY = uGridsToLoad.uValue.i;
        unsigned int radius = static_cast<unsigned int>(igridY) / 2;
        int iValue = radius - ix + igridX;
        int y = radius - (pInteriorCell ? iSaveGridY : iCurrentGridY) + iy;
        if (iValue < igridY && y < igridY && iValue >= 0 && y >= 0)
            return pGridCellA->Get(iValue, y);
    }
    return 0;
}

void TES::LoadGridCell(TESObjectCELL *apCell) {
    if (apCell->GetInterior())
        return;
    int igridX;
    int icellx;
    apCell->GetDataXandY(igridX, icellx);
    int icelly = uGridsToLoad.uValue.i;
    unsigned int radius = static_cast<unsigned int>(icelly) / 2;
    int igridY = radius - iCurrentGridX + igridX;
    int iy = radius - iCurrentGridY + icellx;
    if (igridY >= 0 && igridY < icelly && iy >= 0 && iy < icelly) {
        int ix;
        int updatedY;
        apCell->GetDataXandY(ix, updatedY);
        LoadGridCell(igridY, iy, ix, updatedY);
    }
}

void TES::CleanTemp3D(TESObjectREFR *apRef) {
    if (apRef->GetVisibleDistant() && apRef->Get3D() && apRef->HasTemp3D()) {
        NiAVObject *pGet3D = apRef->Get3D();
        if (pGet3D->GetParent())
            pGet3D->GetParent()->DetachChild(apRef->Get3D());
        apRef->Set3DSimple(0, true);
        apRef->SetHasTemp3D(false);
    }
}

void TES::PreCloneMove(TESObjectREFR *apRef) {
    if (apRef) {
        TESObjectREFR *pREFR = apRef->GetFormTypeAsChar() == 65 ? apRef : 0;
        if (pREFR && static_cast<Actor *>(pREFR)->GetDesiredProcessLevel() <= PROCESS_TYPE_MIDDLE_HIGH) {
            bool bResult;
            static_cast<Actor *>(pREFR)->ChangeProcessLevel(bResult, false, false);
        }
    }
}

void TES::CleanUpUnusedTextures(bool abWaitForCompletion) {
    if (bAllowUnusedPurge || abWaitForCompletion)
        BSTextureDB::PurgeUnusedTextures(false);
}

void TES::UpdateLoadedAreaBound(bool abClearFirst) {
    if (abClearFirst)
        spLoadedAreaBound->Clear();
    TESObjectCELL *object = pInteriorCell;
    if (!object) {
        if (iCurrentGridX == 0x7FFFFFFF || iCurrentGridY == 0x7FFFFFFF)
            object = 0;
        else
            object = GetGridCellCell(iCurrentGridX, iCurrentGridY);
    }
    spLoadedAreaBound->Update(object, pGridCellA);
}

void TES::CancelMasterFileLoads() {
    pExteriorCellLoader->CancelAllCellLoads();
    BGSDynamicPersistenceManager::QInstance().Pause();
}

void TES::ResumeMasterFileLoads() {
    BGSDynamicPersistenceManager::QInstance().Resume();
}

bool TES::AllCellsInGridLoaded() {
    return AllCellsInGridLoaded(pWorldSpace, iCurrentGridX, iCurrentGridY);
}

void TES::DetachGridCells() {
    if (!&TESDataHandler::QInstance())
        return;
    GridCellArray *pGridCellArray = pGridCellA;
    pGridCellArray->EnableQueuedCellAttachDetach(false);
    pGridCellA->DetachAll();
    TESObjectLAND::ClearLandShaderBuffers();
    pGridCellArray->EnableQueuedCellAttachDetach(true);
}

unsigned int TES::GetExteriorBufferSize() const {
    return iExteriorBufferSize.Int();
}

unsigned int TES::GetInteriorBufferSize() const {
    return iInteriorBufferSize.Int();
}

void TES::DetachAllCells() {
    if (&TESDataHandler::QInstance()) {
        GridCellArray *object = pGridCellA;
        object->EnableQueuedCellAttachDetach(false);
        pGridCellA->DetachAll();
        TESObjectLAND::ClearLandShaderBuffers();
        object->EnableQueuedCellAttachDetach(true);
    }
    if (pInteriorCell)
        pInteriorCell->Detach(true, false);
}

void TES::AddToBuffer(TESObjectCELL *apCell) {
    if (!apCell)
        return;
    if (apCell->GetInterior())
        AddToInteriorBuffer(apCell);
    else
        AddToExteriorBuffer(apCell);
}

bool TES::IsBuffered(TESObjectCELL *apCell) {
    if (apCell) {
        if (apCell->GetInterior())
            return IsInteriorBuffered(apCell);
        return IsExteriorBuffered(apCell);
    }
    return false;
}

const BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> &TES::QTransitionCellA() {
    return TransitionCellA;
}

const BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> &TES::QPreloadedExtCellA() {
    return PreloadedExtCellA;
}

void TES::HideSky() {
    if (pSky)
        pSky->GetRoot()->SetAppCulled(true);
}

void TES::ShowSky() {
    if (pSky)
        pSky->GetRoot()->SetAppCulled(false);
}

void TES::UpdateSky(const NiPoint3 &aPos) {}

BSEventNotifyControl TES::ProcessEvent(const BSResource::Archive2::StreamOpenedEvent &arEvent,
    BSTEventSource<BSResource::Archive2::StreamOpenedEvent> *) {
    return Continue;
}

void TES::SetShowLandBorders(bool abShow) {
    bShowLANDborders = abShow;
}

void TES::ShowLandBorders(bool abShow) {
    if (bShowLANDborders != abShow) {
        bShowLANDborders = abShow;
        if (&TESDataHandler::QInstance() && !pInteriorCell)
            pGridCellA->ShowLandBorders(abShow);
    }
}

TESObjectCELL *TES::GetCurrentCell() {
    TESObjectCELL *c = pInteriorCell;
    if (c)
        return c;
    if (iCurrentGridX != 0x7FFFFFFF && iCurrentGridY != 0x7FFFFFFF)
        return GetGridCellCell(iCurrentGridX, iCurrentGridY);
    return 0;
}

unsigned int TES::GetLandMaterialType(const NiPoint3 &aCoord) {
    TESLandTexture *pLandTexture = GetLandTexture(aCoord);
    if (pLandTexture)
        return pLandTexture->GetHavokMaterialType();
    return 0;
}

float TES::GetLandFrictionValue(const NiPoint3 &aCoord) {
    TESLandTexture *ptex = GetLandTexture(aCoord);
    if (ptex)
        return ptex->GetHavokFrictionValue();
    return 0.3f;
}

float TES::GetLandRestitutionValue(const NiPoint3 &aCoord) {
    TESLandTexture *ptex = GetLandTexture(aCoord);
    if (ptex)
        return ptex->GetHavokRestitutionValue();
    return 0.3f;
}

BGSMaterialType *TES::GetMaterial(const NiPoint3 &arCoord) {
    unsigned int ematerial = GetMaterialType(arCoord);
    if (ematerial)
        return BGSMaterialType::GetMaterialFromID(ematerial);
    return 0;
}

void TES::ShowLoadingAreaMessage(const char *apText) {}

TESWorldSpace *TES::GetWorldSpace() const {
    return pWorldSpace;
}

NiAVObject *TES::Pick(bhkPickData &arResult) {
    TESObjectCELL *pcell = GetInterior();
    if (!pcell) {
        int iValue = static_cast<unsigned int>(uGridsToLoad.uValue.i) >> 1;
        pcell = pGridCellA->Get(iValue, iValue)->pCell;
        if (!pcell)
            return 0;
    }
    return pcell->Pick(arResult);
}

NiAVObject *TES::Pick(bhkPickData &arResult, bool abHavok) {
    TESObjectCELL *pcell = GetInterior();
    if (!pcell) {
        int iValue = static_cast<unsigned int>(uGridsToLoad.uValue.i) >> 1;
        pcell = pGridCellA->Get(iValue, iValue)->pCell;
        if (!pcell)
            return 0;
    }
    return pcell->Pick(arResult);
}

void TES::PreloadInterior(TESObjectCELL *apCell) {
    if (!apCell)
        return;
    pExteriorCellLoader->QueueCellLoad(apCell, 0, 0, 0, true, IO_TASK_PRIORITY_VERY_LOW, false);
}

void TES::InitGridCellArray(bool abInitStatics) {
    if (pGridCellA)
        delete pGridCellA;
    GridCellArray *created = new GridCellArray;
    pGridCellA = created;
    created->Init(abInitStatics);
}

namespace {

RunCellTestFunctor::RunCellTestFunctor(unsigned __int64 auiCellTestStartTime, unsigned int auiOptions) :
                                       uiCellTestStartTime(auiCellTestStartTime), uiOptions(auiOptions) {}

}  // namespace

void TES::UnloadAddonNodes() {
    spPreloadedAddonNodes = 0;
}

void TES::UnPreloadForms() {
    spPreloadedForms = 0;
}

void TES::UnloadDefaultModels() {
    spPreloadedDefaultModels = 0;
    BloodDecalPreload1 = 0;
}

void TES::SetAllowUnusedPurge(bool abAllow) {
    bAllowUnusedPurge = abAllow;
}

NavMeshInfoMap *TES::GetNavMeshInfoMap() {
    if (!pNavMeshInfoMap) {
        AutoMemContext memContext(MC_NM_METADATA, true, __FILE__, __LINE__);
        pNavMeshInfoMap = new NavMeshInfoMap;
    }
    return pNavMeshInfoMap;
}

void TES::SetNavMeshInfoMap(NavMeshInfoMap *apNavMeshInfoMap) {
    if (pNavMeshInfoMap) {
        AutoMemContext memContext(MC_NM_METADATA, true, __FILE__, __LINE__);
        delete pNavMeshInfoMap;
    }
    pNavMeshInfoMap = apNavMeshInfoMap;
}

void TES::SetHideLandBlendPassForGridCell(int aiGridX, int aiGridY, bool abFlag) {
    GridCell *pGet = pGridCellA->Get(aiGridX, aiGridY);
    if (pGet && pGet->pCell) {
        for (int i = 0; i < 4; ++i) {
            BSGeometry *pGeometry = pGet->pCell->GetLand()->GetGeometry(i);
            if (pGeometry)
                pGeometry->QShaderProperty()->SetFlag(46, !abFlag);
        }
    }
}

void TES::InitDistantTextureBlending() {
    unsigned int x = 0;
    if (uGridsToLoad.uValue.i) {
        do {
            unsigned int y = 0;
            if (uGridsToLoad.uValue.i) {
                do {
                    TESObjectCELL *pcell = pGridCellA->Get(x, y)->pCell;
                    if (pcell) {
                        TESObjectLAND *pland = pcell->GetLand();
                        if (pland && pland->HasVertices())
                            pcell->GetLand()->InitDistantTextureBlending();
                    }
                    ++y;
                } while (y < uGridsToLoad.uValue.i);
            }
            ++x;
        } while (x < uGridsToLoad.uValue.i);
    }
}

void TES::ActivateAllSubmergedReferencesIslands() {
    TES *state = this;
    TESObjectCELL *pobjcell = state->pInteriorCell;
    if (pobjcell) {
        pobjcell->ActivateAllSubmergedReferencesIslands();
        return;
    }
    for (int row = 0; static_cast<unsigned int>(row) < uGridsToLoad.uValue.i; ++row) {
        for (int column = 0; static_cast<unsigned int>(column) < uGridsToLoad.uValue.i; ++column) {
            GridCellArray *grid = state->pGridCellA;
            TESObjectCELL *gridCell = grid->Get(row, column)->pCell;
            if (gridCell)
                gridCell->ActivateAllSubmergedReferencesIslands();
        }
    }
}

void TES::IncrementPlaceableWaterCount() {
    ++iPlaceableWaterCount;
}

void TES::DecrementPlaceableWaterCount() {
    --iPlaceableWaterCount;
}

unsigned int TES::QPlaceableWaterCount() {
    return iPlaceableWaterCount;
}

void AddCellGrassTask::Run() {
    BGSGrassManager::QInstance().AddCellGrass(rCell, &bCancel);
}

bool AddCellGrassTask::GetDescription(char *apDescription, unsigned int aiSize) const {
    if (bCancel)
        BSsprintf(apDescription, aiSize, "AddCellGrass (CANCELED) [%i, %i]", x, y);
    else
        BSsprintf(apDescription, aiSize, "AddCellGrass (%i, %i) [%i, %i]", rCell.GetDataX(), rCell.GetDataY(), x, y);
    return false;
}

namespace {

CollectReferences::CollectReferences(BSScrapArray<NiPointer<TESObjectREFR> > &arOutArray) : rOutArray(arOutArray) {}

BSContainer::ForEachResult CollectReferences::operator()(const NiPointer<TESObjectREFR> &aspRef) const {
    rOutArray.Add(aspRef);
    return BSContainer::Continue;
}

FindClosestReference::FindClosestReference(const NiPoint3 &arCenter, NiPointer<TESObjectREFR> &aspOutRef) : Center(arCenter),
                                           fClosestDistSqr(FLT_MAX), rspClosestRef(aspOutRef) {}

}  // namespace

AddCellGrassTask::AddCellGrassTask(TESObjectCELL &arCell) : QueuedFile(IO_TASK_PRIORITY_LOW, 0, true), rCell(arCell), bCancel(false) {
    arCell.GetDataXandY(x, y);
}

void TES::SetMenuLoadThreadPrefs(bool aMenuLoadThreadPrefs) {
    if (bUseMenuLoadThreadPrefs.uValue.b) {
        bool threadAffinityEnabled = !aMenuLoadThreadPrefs;
        BSSystemFileStreamer::SetThreadAffinityEnabled(threadAffinityEnabled);
        BSTextureStreamer::SetThreadAffinityEnabled(threadAffinityEnabled);
        BGSCombinedCellGeometryDB::SetThreadAffinityEnabled(threadAffinityEnabled);
        pIOManager->SetThreadAffinityEnabled(threadAffinityEnabled);
        ModelLoader::QInstance().SetThreadAffinityEnabled(threadAffinityEnabled);
    }
}
