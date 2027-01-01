#include <float.h>
#include <string.h>
#include <windows.h>
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsdevices/xprefsettings.h"
#include "bshavok/bhkworld.h"
#include "bshavok/bhkworldm.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bswindmodifier.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourcearchive2.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsshaderproperty.h"
#include "bssystem/bsjobs.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/bgsplayerevents.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/misc/calendar.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/distantterrain/bgsterrainmanager.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/modelloader.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tes.local.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/havok/exteriorcellsingleton.h"
#include "shared/havok/focollisionlistener.h"
#include "shared/havok/loadedareabound.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/misc/bgsgrassmanager.h"
#include "shared/misc/enums.h"
#include "shared/misc/gridarray.h"
#include "shared/misc/gridcell.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/navmeshinfo/navmeshinfomap.h"
#include "shared/sharedenums.h"
#include "shared/sky/sky.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/world/bgslightingtemplate.h"
#include "shared/tesforms/world/bgslocation.h"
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
namespace { extern BSTArray<TESObjectCELL *> TransitionCellA; }
#undef BS_FILE
#define BS_FILE "..\\Shared\\FileIO\\TES.cpp"
extern float fCellAppTime;
void UpdateManagedNodesJob(void *apData);
extern SettingT<INIPrefSettingCollection> fLODFadeOutMultActors;
extern SettingT<INIPrefSettingCollection> fLODFadeOutMultItems;
extern SettingT<INIPrefSettingCollection> fLODFadeOutMultObjects;
extern SettingT<INIPrefSettingCollection> fLODFadeOutMultSkyCell;
extern SettingT<INISettingCollection> iExteriorBufferSize;
extern SettingT<INISettingCollection> iInteriorBufferSize;
namespace { extern BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> TransitionCellA; }
namespace { extern BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> PreloadedExtCellA; }
extern __declspec(thread) MEM_CONTEXT etMemContextS;
int BSsprintf(char *, unsigned __int64, const char *, ...);
extern NiPointer<PlayerCharacter> pPlayer;

#ifdef BETAVERSION
namespace { extern bool bdisplayCollisionGeometry; }
namespace TACEvents { BSTEventSource<TACEvent> &QEventSource(); }
#endif

SettingT<INISettingCollection> bPreemptivelyUnloadCells("bPreemptivelyUnloadCells:General", false);
SettingT<INISettingCollection> iInteriorBufferSize("uInterior Cell Buffer:General", 3u);
SettingT<INISettingCollection> iNumHWThreads("iNumHWThreads:General", 4);
SettingT<INISettingCollection> bMinimizeCachedExteriors("bMinimizeCachedExteriors:General", false);
SettingT<INISettingCollection> bShowLoadingAreaMessage("bShowLoadingAreaMessage:General", false);
SettingT<INISettingCollection> sEnvReduceColor("sEnvReduceColor:Weather", "255,255,255,255");
SettingT<INISettingCollection> sLerpCloseColor("sLerpCloseColor:Weather", "255,255,255,255");
SettingT<INISettingCollection> sBumpFadeColor("sBumpFadeColor:Weather", "255,255,255,255");
SettingT<INISettingCollection> fAlphReduce("fAlphaReduce:Weather", 1.0f);
SettingT<INISettingCollection> fHavokMoveLimitMass("fMoveLimitMass:HAVOK", 95.0f);
SettingT<INISettingCollection> bAddBipedWhenKeyframed("bAddBipedWhenKeyframed:HAVOK", false);
SettingT<INISettingCollection> fMaxPickTime("fMaxPickTime:HAVOK", 0.003f);
SettingT<INISettingCollection> fMaxPickTimeVATS("fMaxPickTimeVATS:HAVOK", 0.03f);
SettingT<INISettingCollection> fMaxPickTimeDebug("fMaxPickTimeDebug:HAVOK", 0.06f);
SettingT<INISettingCollection> fMaxPickTimeDebugVATS("fMaxPickTimeDebugVATS:HAVOK", 0.6f);
SettingT<INISettingCollection> iEntityBatchRemoveRate("iEntityBatchRemoveRate:HAVOK", 100);
SettingT<GameSettingCollection> fDebrisMinExtent("fDebrisMinExtent", 2.0f);
SettingT<GameSettingCollection> fDebrisMaxVelocity("fDebrisMaxVelocity", 25.0f);
SettingT<INISettingCollection> fDistanceMultiplier("fDistanceMultiplier:LOD", 1.0f);
SettingT<INISettingCollection> fFadeOutThreshold("fFadeOutThreshold:LOD", 0.3f);
SettingT<INISettingCollection> fFadeInThreshold("fFadeInThreshold:LOD", 0.7f);
SettingT<INISettingCollection> fFadeInTime("fFadeInTime:LOD", 1.2f);
SettingT<INISettingCollection> fFadeOutTime("fFadeOutTime:LOD", 2.0f);
SettingT<INISettingCollection> fFadeToBlackFadeSeconds("fFadeToBlackFadeSeconds:Interface", 1.0f);
SettingT<INISettingCollection> fMinSecondsForLoadFadeIn("fMinSecondsForLoadFadeIn:Interface", 1.5f);
SettingT<INISettingCollection> bCheckPurgedTextureList("bCheckPurgedTextureList:General", false);
SettingT<INISettingCollection> bQueueWarnings("bQueueWarnings:General", false);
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

namespace TACEvents {

#ifdef BETAVERSION
void RegisterForEvent(BSTEventSink<TACEvent> *apSink) {
    AutoMemContext memContext(MC_DEBUG_SYSTEM, true, BS_FILE, 462);
    QEventSource().RegisterSink(apSink);
}

void UnregisterForEvent(BSTEventSink<TACEvent> *apSink) {
    QEventSource().UnregisterSink(apSink);
}
#endif

}  // namespace TACEvents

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

BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> TransitionCellA;
BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> PreloadedExtCellA;

}  // namespace

void TES::InitFadeOutMultipliers() {
    PlayerCharacter *holder = pPlayer;
    float fmult = fLODFadeOutMultActors.uValue.f;
    float distant = fLODFadeOutMultItems.uValue.f;
    BSFadeNode::SetFadeOutMultiplier(LOD_MULT_ITEMS, distant);
    if (holder) {
        BGSLocation *source = holder->QCurrentLocation();
        if (source) {
            float multiplier = source->QActorFadeMult();
            if (multiplier != 0.0f)
                fmult *= multiplier;
        }
    }
    float common = fLODFadeOutMultObjects.uValue.f;
    BSFadeNode::SetFadeOutMultiplier(LOD_MULT_ACTORS, fmult);
    BSFadeNode::SetFadeOutMultiplier(LOD_MULT_NONE, common);
    BSFadeNode::SetFadeOutMultiplier(LOD_MULT_OBJECTS, common);
    BSFadeNode::SetFadeOutMultiplier(LOD_MULT_TREES, common);
    BSFadeNode::SetFadeOutMultiplier(LOD_MULT_LANDSCAPE, common);
    BSFadeNode::SetFadeOutMultiplier(LOD_MULT_RENDEREDMENU, common);
    BSFadeNode::SetFadeOutMultiplier(LOD_MULT_SKY_CELL, fLODFadeOutMultSkyCell.uValue.f);
    BGSGrassManager::QInstance().UpdateGrassRadius();
}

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

bool TES::LoadAndBufferExterior(int aiCellX, int aiCellY, TESWorldSpace *apWorld, unsigned int aiFormID) {
    if (apWorld) {
        TESObjectCELL *pcell = apWorld->LoadCell(aiCellX, aiCellY);
        if (!pcell)
            return false;
        if (pcell->GetLoaded() || pcell->GetAttached())
            return false;
        if (aiFormID) {
            TESObjectCELL *table = pcell;
            table->SetFormID(aiFormID, true);
        }
        bool bretval = true;
        pcell->AttachModels(bretval);
        if (!pcell->GetLand()->LoadVertices(bretval, bretval))
            bretval = false;
        NiPoint2 extents = pcell->GetLand()->GetMinMaxLandHeight();
        pcell->SetHasWater(extents.x < pcell->GetExteriorWaterHeight());
        if (pcell->GetInterior())
            AddToInteriorBuffer(pcell);
        else
            AddToExteriorBuffer(pcell);
        pcell->SetState(TESObjectCELL::CS_LOADED);
        return bretval;
    }
    return false;
}

GridCell *TES::FindFirstGridCellWithWater() {
    GridCell *pwatergrid = 0;
    int half = static_cast<unsigned int>(uGridsToLoad.uValue.i) / 2;
    for (unsigned int istepcount = 0; istepcount < half; ++istepcount) {
        if (!istepcount) {
            GridCell *pcheck = pGridCellA->Get(half, half);
            if (pcheck && pcheck->pCell && pcheck->pCell->HasWater())
                pwatergrid = pcheck;
        } else {
            unsigned int istep = half - istepcount;
            unsigned int ibottom = half + istepcount;
            for (unsigned int itop = istep; itop <= ibottom; ++itop) {
                GridCell *cell = pGridCellA->Get(itop, ibottom);
                if (cell && cell->pCell && cell->pCell->HasWater()) {
                    pwatergrid = cell;
                    break;
                }
                cell = pGridCellA->Get(itop, istep);
                if (cell && cell->pCell && cell->pCell->HasWater()) {
                    pwatergrid = cell;
                    break;
                }
            }
            if (!pwatergrid) {
                for (unsigned int ix = istep + 1; ix < ibottom; ++ix) {
                    GridCell *pGridCell = pGridCellA->Get(istep, ix);
                    if (pGridCell && pGridCell->pCell && pGridCell->pCell->HasWater()) {
                        pwatergrid = pGridCell;
                        break;
                    }
                    pGridCell = pGridCellA->Get(ibottom, ix);
                    if (pGridCell && pGridCell->pCell && pGridCell->pCell->HasWater()) {
                        pwatergrid = pGridCell;
                        break;
                    }
                }
            }
        }
        if (pwatergrid)
            break;
    }
    return pwatergrid;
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

void TES::UpdateGridLights() {
    for (int iValue = 0; static_cast<unsigned int>(iValue) < uGridsToLoad.uValue.i; ++iValue) {
        for (int y = 0; static_cast<unsigned int>(y) < uGridsToLoad.uValue.i; ++y) {
            TESObjectCELL *pskycell = pGridCellA->Get(iValue, y)->pCell;
            if (pskycell && pskycell->GetAttached())
                pskycell->AttachLights(true);
        }
    }
    if (pWorldSpace) {
        TESObjectCELL *pcell = pWorldSpace->GetSkyCell();
        if (pcell && pcell->GetAttached())
            pcell->AttachLights(true);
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

void TES::UpdateCellAnimations(BSJobs::JobList *apJobList) {
    MemoryManager::Instance().GetThreadScrapHeap()->SetKeepPages();
    TESObjectCELL *pcell = GetInterior();
    if (pcell) {
        BSWindModifier::SetWind(0.0f, 0.0f);
        pcell->UpdateManagedNodes(fCellAppTime);
    } else {
        BSWindModifier::SetWind(pSky->GetWindSpeed(), pSky->GetWindAngle());
        pGridCellA->UpdateManagedNodes(fCellAppTime, apJobList);
        if (pWorldSpace) {
            TESObjectCELL *pskycell = pWorldSpace->GetSkyCell();
            if (pskycell) {
                if (apJobList)
                    apJobList->AddJob(UpdateManagedNodesJob, pskycell, 0);
                else
                    pskycell->UpdateManagedNodes(fCellAppTime);
            }
        }
    }
    FOCollisionListener::QInstance().DealObjectDamage();
    MemoryManager::Instance().GetThreadScrapHeap()->ClearKeepPages();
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

void TES::ClearTransitionCells() {
    for (TESObjectCELL *pcell : TransitionCellA) {
        pcell->QExtra().RemoveExtra(EXTRA_CELL_TRANSCOUNT);
        TESDataHandler::QInstance().UnloadCell(pcell);
    }
    TransitionCellA.Clear(true);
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

void TES::SetAtmosphere(TESObjectCELL *apCell) {
    if (!GetSky()->GetMode())
        return;
    int mode = 3;
    if (apCell && apCell->GetInterior()) {
        if (!apCell->GetShowSky()) {
            mode = 1;
        } else if (!apCell->GetUseSkyLighting())
            mode = 2;
    }
    bool bhidesky = false;
    BGSLightingTemplate *poverride = 0;
    if (mode == 3 && pWorldSpace) {
        bhidesky = pWorldSpace->GetNoSky();
        poverride = pWorldSpace->QLightingTemplate();
        if (poverride) {
            if (bhidesky)
                mode = 1;
            else
                mode = 2;
        }
    }
    GetSky()->SetHideSky(bhidesky);
    GetSky()->SetExtLightingTemplate(poverride);
    GetSky()->SetMode(static_cast<Sky::SKY_MODE>(mode));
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

#ifdef BETAVERSION
void TES::ToggleCollisionGeometry() {
    bool bBdisplayCollisionGeometry = bdisplayCollisionGeometry;
    bdisplayCollisionGeometry = !bBdisplayCollisionGeometry;
    ShowCollisionGeometry(!bBdisplayCollisionGeometry);
}

void TES::ShowWaterCurrentGeometry(bool abShow) {
    if (pInteriorCell)
        pInteriorCell->ShowWaterCurrentGeometry(abShow);
    else
        pGridCellA->ShowWaterCurrentGeometry(abShow);
}
#endif

void TES::SaveWorld(const char *apFileName) {
    if (!apFileName)
        return;
    char pfileName[260];
    pfileName[0] = '\0';
    memset(&pfileName[1], 0, 259);
    bhkWorld *pw;
    TESObjectCELL *pcell = tes->GetInterior();
    if (pcell)
        pw = pcell->GetbhkWorld();
    else
        pw = ExteriorCellSingleton::QInstance().QExteriorWorld();
    if (pw) {
        BSstrcpy(pfileName, 260, apFileName);
        BSstrcat(pfileName, 260, ".hkx");
        pw->SaveSnapshot(pfileName);
    }
}

void TES::SetCollisionState(bool abState) {
    TESObjectCELL *pcell = tes->GetInterior();
    bhkWorld *pw;
    if (pcell)
        pw = pcell->GetbhkWorld();
    else
        pw = ExteriorCellSingleton::QInstance().QExteriorWorld();
    if (pw)
        pw->SetEnabled(!abState);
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

void TES::InitModelsToLoad(MODEL_COUNT_TYPE aeType) {
    short icellX = uGridsToLoad.uValue.i;
    short icellY = static_cast<short>(iCurrentGridX) - static_cast<short>(static_cast<unsigned int>(uGridsToLoad.uValue.i) >> 1);
    short x = static_cast<short>(iCurrentGridY) - static_cast<short>(static_cast<unsigned int>(uGridsToLoad.uValue.i) >> 1);
    for (short y = 0; y < icellX; ++y) {
        for (short sY = 0; sY < icellX; ++sY) {
            switch (aeType) {
            case MODEL_COUNT_PRELOAD:
                if (pGridCellA->GetAttached(y, sY))
                    continue;
                break;
            case MODEL_COUNT_NO_GRID_CELL:
                if (pGridCellA->Get(y, sY))
                    continue;
                break;
            }
            if (pWorldSpace && !pWorldSpace->LoadCell(icellY + y, x + sY))
                TESDataHandler::QInstance().GetCellFromCellCoord(icellY + y, x + sY, pWorldSpace, true);
        }
    }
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

void TES::ClearDeadCountList() {
    AutoMemContext tempMemContext(MC_GAME_MISC, true, BS_FILE, 8003);
    DeadCount.Clear(true);
}

void TES::ClearDeadCount(TESActorBase *apObject) {
    DeadCount.ConditionalRemove([&](const BSTTuple<TESActorBase *, unsigned short> &arEntry, bool &arRemove) -> BSContainer::ForEachResult {
        arRemove = arEntry.First == apObject;
        return arRemove ? BSContainer::Stop : BSContainer::Continue;
    }, true);
}

void TES::PreloadInterior(TESObjectCELL *apCell) {
    if (!apCell)
        return;
    pExteriorCellLoader->QueueCellLoad(apCell, 0, 0, 0, true, IO_TASK_PRIORITY_VERY_LOW, false);
}

namespace {

BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> LoadedQueuedRefArray;

}  // namespace

void TES::InitGridCellArray(bool abInitStatics) {
    if (pGridCellA)
        delete pGridCellA;
    GridCellArray *created = new GridCellArray;
    pGridCellA = created;
    created->Init(abInitStatics);
}

void TES::QueueReferencesForAttachedCells() {
    if (!&TESDataHandler::QInstance())
        return;
    bool bResult = pInteriorCell && pInteriorCell->GetAttached();
    if (bResult)
        pInteriorCell->QueueReferences(false);
    for (int iValue = 0; static_cast<unsigned int>(iValue) < uGridsToLoad.uValue.i; ++iValue) {
        for (int y = 0; static_cast<unsigned int>(y) < uGridsToLoad.uValue.i; ++y) {
            TESObjectCELL *pskycell = pGridCellA->Get(iValue, y)->pCell;
            if (pskycell && pskycell->GetAttached())
                pskycell->QueueReferences(false);
        }
    }
    if (pWorldSpace) {
        TESObjectCELL *pcell = pWorldSpace->GetSkyCell();
        if (pcell && pcell->GetAttached())
            pcell->QueueReferences(false);
    }
    for (TESObjectCELL *object : TransitionCellA)
        object->QueueReferences(false);
}

void TES::UpdateFadeNodesForAttachedCells() {
    if (&TESDataHandler::QInstance()) {
        TESObjectCELL *pskycell = pInteriorCell;
        if (pskycell && pskycell->GetAttached())
            pskycell->UpdateFadeNodes();
        int uGrids = uGridsToLoad.uValue.i;
        for (unsigned int x = 0; x < uGrids; ++x) {
            unsigned int y = 0;
            if (uGrids) {
                do {
                    TESObjectCELL *pcell = pGridCellA->Get(x, y)->pCell;
                    if (pcell && pcell->GetAttached())
                        pcell->UpdateFadeNodes();
                    uGrids = uGridsToLoad.uValue.i;
                    ++y;
                } while (y < uGrids);
            }
        }
        TESWorldSpace *pWorldSpace = this->pWorldSpace;
        if (pWorldSpace) {
            TESObjectCELL *pSkyCell = pWorldSpace->GetSkyCell();
            if (pSkyCell && pSkyCell->GetAttached())
                pSkyCell->UpdateFadeNodes();
        }
    }
}

namespace {

RunCellTestFunctor::RunCellTestFunctor(unsigned __int64 auiCellTestStartTime, unsigned int auiOptions) :
                                       uiCellTestStartTime(auiCellTestStartTime), uiOptions(auiOptions) {}

}  // namespace

void TES::TestCell(TESObjectCELL *apCELL, unsigned int auiValue, unsigned __int64 aiValue) {
    if (apCELL) {
        GetTickCount64();
        pPlayer->CenterOnCell(0, apCELL);
        pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_VERY_LOW);
        GetTickCount64();
        GetTickCount64();
        Calendar::QInstance().Update(120.0f);
        ProcessLists::QInstance().ChangeProcessLevelTempList();
        ProcessLists::QInstance().UpdateProcessLists();
        ProcessLists::QInstance().ChangeProcessLevelTempList();
        ProcessLists::QInstance().ProcessInitPackageLocationsQueue();
        ProcessLists::QInstance().ProcessInitAnimPositionQueue();
        ProcessLists::QInstance().ProcessSyncPositionQueue();
    }
}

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
        AutoMemContext memContext(MC_NM_METADATA, true, BS_FILE, 8833);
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

void TES::HideUnneededLandPasses() {
    TESWorldSpace *pWorldSpace = this->pWorldSpace;
    if (pWorldSpace && pWorldSpace->GetTerrainManager(false)->QHasLOD() && uGridsToLoad.uValue.i == 5) {
        GridCellArray *pGridCellArray = pGridCellA;
        unsigned int x = 0;
        unsigned int y = pGridCellArray->GetDimension();
        if (y) {
            do {
                unsigned int uiValue = 0;
                if (y) {
                    do {
                        bool bsetting = false;
                        if (bLODFadeInProgress) {
                            if (x == 2 && uiValue == x)
                                bsetting = true;
                        } else {
                            bsetting = pLandPassMaskA[x][uiValue];
                        }
                        GridCell *pgcell = pGridCellArray->Get(x, uiValue);
                        GridCell *pGridCell = pgcell;
                        if (pgcell && pGridCell->pCell) {
                            for (int i = 0; i < 4; ++i) {
                                TESObjectLAND *pObjectLAND = pGridCell->pCell->GetLand();
                                BSGeometry *pgeom = pObjectLAND->GetGeometry(i);
                                if (pgeom)
                                    static_cast<BSShaderProperty *>(pgeom->QProperty(1))->SetFlag(0x2E, !bsetting);
                            }
                        }
                        pGridCellArray = pGridCellA;
                        ++uiValue;
                    } while (uiValue < pGridCellArray->GetDimension());
                }
                pGridCellArray = pGridCellA;
                ++x;
                y = pGridCellArray->GetDimension();
            } while (x < y);
        }
    }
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

BSEventNotifyControl TES::ProcessEvent(const PositionPlayerEvent &arEvent, BSTEventSource<PositionPlayerEvent> *) {
    switch (arEvent.QType()) {
    case PositionPlayerEvent::POST_POSITION_PLAYER:
        if (bUseMenuLoadThreadPrefs.uValue.b) {
            BSSystemFileStreamer::SetThreadAffinityEnabled(true);
            BSTextureStreamer::SetThreadAffinityEnabled(true);
            BGSCombinedCellGeometryDB::SetThreadAffinityEnabled(true);
            pIOManager->SetThreadAffinityEnabled(true);
            ModelLoader::QInstance().SetThreadAffinityEnabled(true);
        }
        BGSDynamicPersistenceManager::QInstance().Resume();
        break;
    case PositionPlayerEvent::PRE_POSITION_PLAYER:
        if (bUseMenuLoadThreadPrefs.uValue.b) {
            BSSystemFileStreamer::SetThreadAffinityEnabled(false);
            BSTextureStreamer::SetThreadAffinityEnabled(false);
            BGSCombinedCellGeometryDB::SetThreadAffinityEnabled(false);
            pIOManager->SetThreadAffinityEnabled(false);
            ModelLoader::QInstance().SetThreadAffinityEnabled(false);
        }
        pExteriorCellLoader->CancelAllCellLoads();
        BGSDynamicPersistenceManager::QInstance().Pause();
        break;
    }
    return Continue;
}

void AddCellGrassTask::CreateGrassLoadTaskForCell(TESObjectCELL &arCell) {
    NiPointer<AddCellGrassTask> sptask;
    arCell.QExtra().GetAddGrassTask(sptask);
    if (!sptask) {
        AutoMemContext tempMemContext(MC_RENDER_GRASS, true, BS_FILE, 10471);
        sptask = new AddCellGrassTask(arCell);
        arCell.SetAddGrassTask(sptask);
        arCell.GetLand()->PreloadGrassData(sptask);
        pIOManager->AddTask(sptask);
    }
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
