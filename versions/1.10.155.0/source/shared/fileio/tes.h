#pragma once
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "bscore/bsttuple.h"
#include "bscore/bsassert.h"
#include "shared/misc/gridcell.h"
#include <windows.h>
#include "bscore/bscoretypes.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/nibslodnodeenums.h"
#include "bsmain/queuedfiles.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "sdk/directx/include/d3dx9tex.h"
#include "shared/sharedenums.h"
#ifdef BETAVERSION
class BSTempNodeManager;
struct FileLoadData;
#endif

#undef BS_FILE
#ifdef BS_ALT_TES   // some objects found this header by another path
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\pathfinding\\navmeshinfo\\../../FileIO/TES.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\fileio\\TES.h"
#endif

class AddCellGrassTask;
class BGSKeyword;
class BGSLoadGameBuffer;
class BGSLocalizedString;
class BGSLocation;
class BGSMaterialType;
class BGSSaveGameBuffer;
class BSCullingProcess;
class BSGeometry;
class GridCellArray;
class GridDistantArray;
class INISettingCollection;
class ImageSpaceModifierInstance;
class LoadedAreaBound;
class NavMeshInfoMap;
class NiAVObject;
class NiColorA;
class NiDirectionalLight;
class NiFogProperty;
class NiNode;
class NiPoint3;
class NiTexture;
class QueuedFile;
class QueuedReference;
class Sky;
class TESActorBase;
class TESBoundObject;
class TESForm;
class TESLandTexture;
class TESObject;
class TESObjectCELL;
class TESObjectList;
class TESObjectREFR;
class TESRegion;
class TESWorldSpace;
class bhkPickData;
struct GridCell;
struct PositionPlayerEvent;
struct RunAnimationsParams;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> class SettingT;
namespace BSJobs { class JobList; }
namespace BSResource { namespace Archive2 { class StreamOpenedEvent; }}
namespace LoadingStatusChanged { struct Event; }

class AddCellGrassTask : public QueuedFile {
public:
    AddCellGrassTask(TESObjectCELL &arCell);
    static void CreateGrassLoadTaskForCell(TESObjectCELL &arCell);
    virtual void Run();
    virtual void Finish() {}
    virtual void PostProcess() {}
    virtual bool GetDescription(char *apDescription, unsigned int aiSize) const;
    void CancelGrassTask() { bCancel = true; }
protected:
    AddCellGrassTask &operator=(const AddCellGrassTask &);
    TESObjectCELL &rCell;
    int x;
    int y;
    bool bCancel;
};

namespace LoadingStatusChanged {

struct Event {
private:
    Event(const LoadingStatusChanged::Event &abisLoading);
public:
    Event(bool abisLoading) : bisLoading(abisLoading) {}
    bool QIsLoading() const { return bisLoading; }
private:
    LoadingStatusChanged::Event &operator=(const LoadingStatusChanged::Event &);
    bool bisLoading;
};

}  // namespace LoadingStatusChanged

class TES;
extern TES *tes;
extern float CELL_WIDTH_FLOAT;

// A cell is 4096 units wide: between coordinates in the world and those of cells.
inline int WorldToCellCoord(float afVal) { float fval = static_cast<float>(static_cast<int>(afVal));
    return static_cast<int>(afVal - fval < 0.0f ? fval - 1.0f : fval) >> 12;
}
inline int WorldToCellCoordInt(int aiVal) { return aiVal >> 12; }
inline float CellToWorldCoord(int aiVal) { return static_cast<float>(aiVal << 12); }
inline int CellToWorldCoordInt(int aiVal) { return aiVal << 12; }

template <class T>
int WorldToIntSectionCoord(T aVal) { return (aVal - 2048) >> 12; }
template <class T>
int IntSectionToWorldCoord(T aVal) { return (aVal << 12) + 2048; }
inline float IntSectionToWorldCoordf(int x) { return static_cast<float>(IntSectionToWorldCoord(x)); }
inline float ScaleHalfCellWidthf(int x) { return static_cast<float>(x << 11); }

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    enum PICKWORLD_NODE {
        PICKWORLD_ACTORS = 1,
        PICKWORLD_MARKERS,
        PICKWORLD_LAND = 4,
        PICKWORLD_STATIC = 8,
        PICKWORLD_ACTIVE = 16,
        PICKWORLD_ALL = 31,
    };
    enum TAC_CONTROL {
        TAC_STOP = -1,
        TAC_CONTINUE,
        TAC_ALL_STANDARD,
        TAC_INTERIORS_STANDARD,
        TAC_START_IN_CURRENT_CELL,
        TAC_ALL_SAVES,
        TAC_ALL_SAVES_AFTER_CHANGING_OBJECTS,
        TAC_ALL_RENDER_TEST,
        TAC_INTERIORS_RENDER_TEST,
        TAC_REGION_FILTER,
        TAC_ALL_FILE_USAGE,
        TAC_ALL_GRAPHICS_TEST,
        TAC_ALL_GRAPHICS_TEST_LIMITED,
    };
    enum TACMode {
        All,
        MainWorldOnly,
        OtherWorldsOnly,
        InteriorsOnly,
        SpecifiedWorldOnly,
    };
    template <class T>
    struct WorldspaceForEachCellFunctor {
        WorldspaceForEachCellFunctor(const TES::WorldspaceForEachCellFunctor<T> &arFunctor);
        WorldspaceForEachCellFunctor(const T &arFunc, TESObjectCELL *apStartCell)
            : rFunc(arFunc), pStartCell(apStartCell), fer(BSContainer::Continue) {}
        BSContainer::ForEachResult operator()(TESForm *apForm) const {
            fer = static_cast<TESWorldSpace *>(apForm)->ForEachCell(rFunc, pStartCell);
            return fer;
        }
        TES::WorldspaceForEachCellFunctor<T> &operator=(const TES::WorldspaceForEachCellFunctor<T> &);
        const T &rFunc;
        TESObjectCELL *pStartCell;
        mutable BSContainer::ForEachResult fer;
    };
    template <class T>
    struct FilterCellByAABB {
    private:
        FilterCellByAABB(const TES::FilterCellByAABB<T> &);
    public:
        FilterCellByAABB(const NiPoint3 &arAABBMin, const NiPoint3 &arAABBMax, const T &arFunc)
            : rAABBMin(arAABBMin), rAABBMax(arAABBMax), rFunc(arFunc) {}
        BSContainer::ForEachResult operator()(TESObjectCELL &arCell) const {
            float fcellX, fcellY;
            arCell.GetWorldXandY(fcellX, fcellY);
            NiPoint2 cellAABBMax(fcellX + CELL_WIDTH_FLOAT, fcellY + CELL_WIDTH_FLOAT);
            BSContainer::ForEachResult eres = BSContainer::Continue;
            if (fcellX < rAABBMax.x && cellAABBMax.x > rAABBMin.x && fcellY < rAABBMax.y && cellAABBMax.y > rAABBMin.y)
                eres = rFunc(arCell);
            return eres;
        }
    private:
        TES::FilterCellByAABB<T> &operator=(const TES::FilterCellByAABB<T> &);
        const NiPoint3 &rAABBMin;
        const NiPoint3 &rAABBMax;
        const T &rFunc;
    };
    template <class T>
    struct FilterRefsByRadius {
    private:
        FilterRefsByRadius(const TES::FilterRefsByRadius<T> &);
    public:
        FilterRefsByRadius(const NiPoint3 &arCenter, float afRadius, const T &arFunc, bool abOriginOnly, bool abXYOnly)
            : rFunc(arFunc), rCenter(arCenter), fRadius(afRadius), fRadiusSqr(afRadius * afRadius), bOriginOnly(abOriginOnly),
              bXYOnly(abXYOnly) {}
        BSContainer::ForEachResult operator()(TESObjectREFR *apRef) const {
            BSContainer::ForEachResult eres = BSContainer::Continue;
            float fdistSqr = FLT_MAX;
            if (apRef) {
                fdistSqr = bXYOnly ? (apRef->GetLocationOnReference() - NiPoint3A(rCenter)).SqrXYLength()
                                   : (apRef->GetLocationOnReference() - NiPoint3A(rCenter)).SqrLength();
            }
            if (bOriginOnly) {
                if (fdistSqr <= fRadiusSqr) {
                    NiPointer<TESObjectREFR> spref(apRef);
                    eres = rFunc(spref);
                }
            } else if (apRef) {
                float fdistTest = apRef->GetModelBoundSize() + fRadius;
                fdistTest *= fdistTest;
                if (fdistSqr <= fdistTest) {
                    NiPointer<TESObjectREFR> spref(apRef);
                    eres = rFunc(spref);
                }
            }
            return eres;
        }
        BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR> apRef) const;
    private:
        const TES::FilterRefsByRadius<T> &operator=(const TES::FilterRefsByRadius<T> &);
        const T &rFunc;
        const NiPoint3 &rCenter;
        float fRadius;
        float fRadiusSqr;
        bool bOriginOnly;
        bool bXYOnly;
    };
    class ParticleObjectCache {
    public:
        ParticleObjectCache() : spModel(0), pspClones(0), pNext(0) {}
        ~ParticleObjectCache() {
            spModel = 0;
            delete[] pspClones;
        }
        TES::ParticleObjectCache *QNext() { return pNext; }
        void SetNext(TES::ParticleObjectCache *apNext) { pNext = apNext; }
        NiPointer<NiAVObject> spModel;
        NiPointer<NiAVObject> *pspClones;
        TES::ParticleObjectCache *pNext;
    };
    TES(const char *apPathname, NiNode *apRoot, NiNode *apLODLandRoot, Sky *apSky, NiNode *apLODWaterRoot);
    virtual ~TES();
    void InitVars();
    NiNode *GetRoot() { return pObjRoot; }
    NiNode *GetLODLandRoot() { return pLODLandRoot; }
    NiNode *GetLODWaterRoot();
    GridCell *GetGridCell(unsigned int aix, unsigned int aiy) { return pGridCellA->Get(aix, aiy); }
    NiDirectionalLight *GetLight();
#ifdef BETAVERSION
    BSTempNodeManager *GetTempNodeManager() const { return pTempNodeManager; }
#endif
    NiFogProperty *GetFog();
    TESObjectCELL *GetCurrentCell();
    GridCellArray *GetGridCellA() { return pGridCellA; }
    TESObjectCELL *GetSkyCell() const;
    void InitializeWater();
    void FreeWater();
    bool LoadAndBufferExterior(int aiCellX, int aiCellY, TESWorldSpace *apWorld, unsigned int aiFormID);
    bool LoadAndBufferInterior(TESObjectCELL *apInterior);
    void InitGridCells(const NiPoint3 &arPos, bool abFullreload);
    void UpdateCurrentGridCell(const NiPoint3 &arPos, bool abAllowQueue, TESObjectCELL *apNextCurrentGridCell);
    void HandleQueuedLoadedAreaShift();
    void UpdateLoadedAreaBound(bool abClearFirst);
    void ResizeGrid(unsigned int aiNewGridSize);
    void CleanUpUnusedTextures(bool abWaitForCompletion);
    void UpdateCellAnimations(BSJobs::JobList *apJobList);
    void UpdateCellMainThread();
    void SyncCellActorHavok();
    void ClearAllCells(bool abBufferedonly, bool abDoNotSetInterior);
    bool ClearOldestBufferedCell();
    void ClearOldestBufferedExterior(bool abDownToQueued);
    bool HasCellToFree();
    void DetachAllCells();
    void ClearTransitionCells();
    void PurgeBufferedCells();
    unsigned int GetBufferedInteriorCount() const;
    unsigned int GetBufferedExteriorCount() const;
    void ClearCellsForWorld(TESWorldSpace *apWorld);
    bool IsCoordInLoadedArea(const NiPoint3 &aCoord);
    bool IsCellInLoadedArea(TESObjectCELL *apCell, bool abIncludeQueued);
    bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered);
    void MoveInteriorCellToBufferPosition(TESObjectCELL *apCell, unsigned int auiIndex);
    void GetLoadedAreaRect(tagRECT &aOutRect, float afOffsetInside);
    TESObjectCELL *LineIntersectsLoadedCells(const NiPoint3 &aStartPt, const NiPoint3 &aEndPt, NiPoint3 &aOutputIntersectPt,
                                             float afOffsetInside);
    static bool LineVsRect(const tagRECT &aTestRect, const NiPoint3 &aStartPt, const NiPoint3 &aEndPt, NiPoint3 &aOutputIntersectPt);
    TESObjectCELL *GetInterior() const { return pInteriorCell; }
    void SetInterior(TESObjectCELL *apCell) { pInteriorCell = apCell; }
    void ClearWorldSpace() { pWorldSpace = 0; }
    TESWorldSpace *GetWorldSpace() const;
    void SetWorldSpace(TESWorldSpace *apWorldSpace, bool abInitPositionVars);
    void GetSaveGridXY(tagPOINT &axy) {
        axy.x = iSaveGridX;
        axy.y = iSaveGridY;
    }
    void SetSaveGridXY(const tagPOINT &);
    void LoadInterior(TESObjectCELL *apNewInterior, const NiPoint3 *apPos);
    void LeaveInterior(const NiPoint3 *apPos);
    GridCell *FindFirstGridCellWithWater();
    TESObjectCELL *GetGridCellCell(int aiCellX, int aiCellY);
    GridCell *GetGridCellForCell(TESObjectCELL *apCell);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL *apCell, NiPoint3 *apPos);
    TESObjectCELL *GetCellForPoint(NiPoint3 aLocation);
    void RunReferenceMovement();
    void RunAnimations(RunAnimationsParams &arParams) const;
    void SetAtmosphere(TESObjectCELL *apCell);
    void SetTestAllCellsCallback(void (*apfnCallback)(TESObjectCELL *, void *, void *)) { pfnTACCallbackFunc = apfnCallback; }
    void SetTestAllCellsCallbackData(void *);
    void SetTestAllCellsRegionFilter(TESRegion *);
    void TestAllCells(short aiControl, unsigned short aMode, unsigned short aCurrentSet, unsigned short aTotalSets,
                      const char *apCellListFile, const char *apSpecifiedWorld);
    void ReportCellResults(short aControl, bool aIsInitialCall, bool aDiagnostics);
    void TestSubmergedObjects();
    bool CellTestRunning() { return bRunningCellTests != false || bRunningCellTests2 != false; }
    bool CellTestRunning2() { return bRunningCellTests2; }
    bool CellGraphicsTestRunning();
    bool CellListGraphicsTestRunning() { return bRunningCellListGraphicsTests; }
#ifdef BETAVERSION
    unsigned __int64 QCellCaptureStartTime() { return CellCaptureStartTime; }
    void SetCellCaptureStartTime(unsigned __int64 auiTime) { CellCaptureStartTime = auiTime; }
#endif
    bool SumbergedObjectTestRunning();
    void SetCellTestRunning(bool);
    void SetCellTestRunning2(bool);
    void RunCellTest(unsigned int aiOptions);
    void TestCell(TESObjectCELL *, unsigned int, unsigned __int64);
    void BuildCountString(NiNode *apRoot);
    int GetFaceCount(NiNode *apRoot, bool abCountculled);
    int GetLightCount(NiNode *apRoot);
    void CreateTextureImage(const char *apfilename, NiPointer<NiTexture> &aspSourceTexture, bool abNoFileOK, bool abArchiveOnly,
                            bool abSRGB);
    void WriteTextureImage(NiTexture *, const char *, _D3DXIMAGE_FILEFORMAT);
protected:
    void LoadGridCell(int aiGridX, int aiGridY, int aiCellX, int aiCellY);
public:
    void LoadGridCell(TESObjectCELL *apCell);
    void CancelMasterFileLoads();
    void ResumeMasterFileLoads();
    void LoadAllGrass();
    void RemoveAllGrass();
    void ClearDeadCountList();
    unsigned short GetDeadCount(TESActorBase *apObject);
    void ClearDeadCount(TESActorBase *apObject);
    void AddDeadCount(TESActorBase *apObject, unsigned short ausCount);
    void SetShowCollisionBounds(bool);
    bool GetShowCollisionBounds();
    void ShowCollisionBounds(bool, bool);
    void ShowCollisionBox(NiNode *);
    void ToggleCollisionGeometry();
    void ShowCollisionGeometry(bool aShow);
    void ShowWaterCurrentGeometry(bool abShow);
    void TogglePrimitives();
    void SaveWorld(const char *apFileName);
    void SetShowLandBorders(bool abShow);
    bool GetShowLandBorders() { return bShowLANDborders; }
    void ShowLandBorders(bool abShow);
    void ShowCellNode(int aiNode, bool abShow, bool abActiveCellsOnly);
    bool GetLandHeight(const NiPoint3 &acoord, float &afHeight);
    bool GetLandNormal(const NiPoint3 &aCoord, NiPoint3 &aNormal, NiPoint3 &aFaceNormal);
    bool GetLandColor(const NiPoint3 &acoord, NiColorA &acolor);
    BSGeometry *GetLandGeometry(const NiPoint3 &acoord);
    TESLandTexture *GetLandTexture(const NiPoint3 &aCoord);
    unsigned int GetLandMaterialType(const NiPoint3 &aCoord);
    float GetLandFrictionValue(const NiPoint3 &aCoord);
    float GetLandRestitutionValue(const NiPoint3 &aCoord);
    bool LineVsLand(const NiPoint3 &astart, const NiPoint3 &astop, NiPoint3 &acollisionPoint, float afStep);
    unsigned int GetMaterialType(const NiPoint3 &arCoord);
    BGSMaterialType *GetMaterial(const NiPoint3 &arCoord);
    bool CanAttach3D(TESObjectREFR *apRef);
    void PreCloneMove(TESObjectREFR *apRef);
    void AttachModel(TESObjectREFR *apRef, TESObjectCELL *apCell, QueuedReference *apQueuedReference, bool abMoved, NiAVObject *ap3D);
    void CleanTemp3D(TESObjectREFR *apRef);
    void UpdateGridLights();
    float GetWaterHeight(const NiPoint3 &arPos);
    Sky *GetSky() { return pSky; }
    void HideSky();
    void ShowSky();
    void UpdateSky(const NiPoint3 &aPos);
    void InitModelsToLoad(MODEL_COUNT_TYPE aeType);
    void ShowLoadingMenu(BGSLocation *apLoadLocation, bool aLoadingToInterior, bool aSimpleView);
    void HideLoadingMenu(BGSLocation *apLoadLocation, bool aSkipAutoFadeUp, float afFadeDuration, bool aForceCloseFader);
    void ShowLoadingAreaMessage(const char *apText);
    GridDistantArray *GetGridDistantArray();
    void CullMarkers(bool abDohide);
    void CullMultibounds(bool abDohide);
    void SortExteriorBuffer();
    void MoveToEndOfExteriorBuffer(TESObjectCELL *apCell);
    void RemoveCellFromExteriorBuffer(TESObjectCELL *apCell, bool abUnload);
    void RemoveCellFromInteriorBuffer(TESObjectCELL *apCell);
    void ToggleLoadFade();
    static bool ProcessVisibleBounds(NiNode *, bool);
    NiAVObject *Pick(bhkPickData &arResult, bool abHavok);
    NiAVObject *Pick(bhkPickData &arResult);
    const BGSLocalizedString &GetMapNameForLocation(const NiPoint3 &arWorldLoc, TESWorldSpace *apWorldSpace) const;
    static bool QCollisionDisableFlag() { return bCollisionDisable; }
    static void SetCollisionDisableFlag(bool abTF) { bCollisionDisable = abTF; }
    void ToggleCollision();
    void SetCollisionState(bool abState);
    void ClearPersistentRef3DInLoadedCells();
    void PreloadWorld(TESWorldSpace *apWorld, int aiCellX, int aiCellY, bool abBufferSingleCell);
    void PreloadInterior(TESObjectCELL *apCell);
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    void FinishLoadGame(BGSLoadGameBuffer *);
    void Revert(BGSLoadGameBuffer *);
    bool IsHandleInQueuedRefArray(BSPointerHandle<TESObjectREFR> ahRef);
    void InitGridCellArray(bool abInitStatics);
    void InitExteriorBuffer();
    int GetCurrentGridX() { return iCurrentGridX; }
    int GetCurrentGridY() { return iCurrentGridY; }
    void SetCurrentGridX(int aiVal) { iCurrentGridX = aiVal; }
    void SetCurrentGridY(int aiVal) { iCurrentGridY = aiVal; }
    int QSaveGridX() const;
    int QSaveGridY() const;
    unsigned int GetExteriorBufferSize() const;
    TESObjectCELL *GetExteriorBufferCellByIndex(unsigned int aiIndex) { return pExteriorBuffer[aiIndex]; }
    unsigned int GetInteriorBufferSize() const;
    TESObjectCELL *GetInteriorBufferCellByIndex(unsigned int aiIndex) { return pInteriorBuffer[aiIndex]; }
    static const BSTArray<TESObjectCELL *> &QTransitionCellA();
    static const BSTArray<TESObjectCELL *> &QPreloadedExtCellA();
    void QueueReferencesForAttachedCells();
    void UpdateFadeNodesForAttachedCells();
    void PreloadAddonNodes();
    void UnloadAddonNodes();
    void PreloadDefaultModels();
    void UnloadDefaultModels();
    void PreloadForms();
    void UnPreloadForms();
    void SetupTemporaryParticleCache();
    void AddTemporaryParticleObjectToCache(NiAVObject *apObject);
#ifdef BETAVERSION
    void AddTempDebugObject(NiAVObject *apObject, float afTime);
#endif
    unsigned int GetUnusedCachedParticleObject(NiAVObject *apModel, NiPointer<NiAVObject> &arInstance);
    void CleanupTemporaryParticleCache();
    static bool GetSelectivePurgeUnusedOnFastTravel() { return bSelectivePurgeUnusedOnFastTravel.Bool(); }
    void SetAllowUnusedPurge(bool abAllow);
    bool GetAllowUnusedPurge() { return bAllowUnusedPurge; }
    NavMeshInfoMap *GetNavMeshInfoMap();
    void SetNavMeshInfoMap(NavMeshInfoMap *apNavMeshInfoMap);
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > *GetActiveImageSpaceModifierList() { return &listActiveImageSpaceModifiers; }
    static void InitSDM();
    static void KillSDM();
    static void ClearOptimizationData();
    void UpdateMultiBoundVisibility(BSCullingProcess *apCullingProcess);
    void ResetAllMultiBoundNodes(BSCullingProcess *apCullingProcess, bool abLandscape, bool abRooms);
    void AddMultiBoundsToDebugLines(BSCullingProcess *apCullingProcess);
    void SetForceUpdateMultiBoundExterior(bool);
    static void RangedNodeVisibilityChangedCB(NiNode *apNode, bool abVisible);
    static unsigned int RecursiveGetVertexCount(NiNode *apNode, bool abCountCulled);
    static ENUM_LOD_MULT GetLODMult(TESObject *apObj);
    void InitDistantTextureBlending();
    void ActivateAllSubmergedReferencesIslands();
    void IncrementPlaceableWaterCount();
    void DecrementPlaceableWaterCount();
    unsigned int QPlaceableWaterCount();
    static void InitFadeOutMultipliers();
    static bool QLoadingMenuOpen() { return bLoadingMenuOpen; }
    static bool QLoadingMenuDisabled();
    static void DisableLoadingMenu(bool abDisable) { bLoadingMenuDisabled = abDisable; }
    virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::StreamOpenedEvent &,
                                              BSTEventSource<BSResource::Archive2::StreamOpenedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent &, BSTEventSource<PositionPlayerEvent> *);
    bool FindClosestReferenceOfBaseObjectWithinRadius(const TESBoundObject &arBaseObject, const NiPoint3 &arCenter, float afRadius,
                                                      NiPointer<TESObjectREFR> &aspOutRef) const;
    bool FindRandomReferenceOfBaseObjectWithinRadius(const TESBoundObject &arBaseObject, const NiPoint3 &arCenter, float afRadius,
                                                     NiPointer<TESObjectREFR> &aspOutRef) const;
    bool CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius(const BSScrapArray<TESBoundObject *> &arBaseObjectsA,
                                                              const NiPoint3 &arCenter, float afRadius,
                                                              BSScrapArray<NiPointer<TESObjectREFR> > &arOutRefsA) const;
    bool CollectAllReferencesWithKeywordsWithinRadius(const BSScrapArray<BGSKeyword *> &arKeywordA, const NiPoint3 &arCenter,
                                                      float afRadius, BSScrapArray<NiPointer<TESObjectREFR> > &arOutRefsA) const;
    bool FindClosestReferenceOfAnyBaseObjectOfSetWithinRadius(const BSScrapArray<TESBoundObject *> &arBaseObjectsA,
                                                              const NiPoint3 &arCenter, float afRadius,
                                                              NiPointer<TESObjectREFR> &aspOutRef) const;
    bool FindRandomReferenceOfAnyBaseObjectOfSetWithinRadius(const BSScrapArray<TESBoundObject *> &arBaseObjectsA, const NiPoint3 &arCenter,
                                                             float afRadius, NiPointer<TESObjectREFR> &aspOutRef) const;
    bool FindClosestReferenceWithKeywordsWithinRadius(const BSScrapArray<BGSKeyword *> &arKeywordA, const NiPoint3 &arCenter,
                                                      float afRadius, NiPointer<TESObjectREFR> &aspOutRef) const;
    const NiPointer<LoadedAreaBound> &QLoadedAreaBound() const { return spLoadedAreaBound; }
protected:
    bool AllCellsInGridLoaded();
public:
    bool AllCellsInGridLoaded(TESWorldSpace *apWorldSpace, int aiGridX, int aiGridY);
    void SetMenuLoadThreadPrefs(bool aMenuLoadThreadPrefs);
protected:
    void CullGridCells(bool, const NiPoint3 *);
    void ReloadGridCells(bool abFullreload);
    void GridArrayLoad();
    void DetachGridCells();
    bool IsTransitionCellBuffered(TESObjectCELL &arCell);
    void AddToTransitionCellBuffer(TESObjectCELL &arCell);
    bool IsExtCellPreloaded(TESObjectCELL &arCell);
    void AddToPreloadedExtCellBuffer(TESObjectCELL &arCell);
    bool IsBuffered(TESObjectCELL *apCell);
    bool IsInteriorBuffered(TESObjectCELL *apCell);

public:
    // Calls arFunc(cell) for the interior, or for the attached cells of the grid and the sky cell.
    template <class Functor>
    BSContainer::ForEachResult ForEachLoadedCell(const Functor &arFunc, TESObjectCELL *apStartCell = 0) const {
        BSContainer::ForEachResult result = BSContainer::Continue;
        if (tes->GetInterior()) {
            result = arFunc(*tes->GetInterior());
        } else {
            result = pGridCellA->ForEachAttachedCell(arFunc, apStartCell);
            if (result == BSContainer::Continue) {
                TESObjectCELL *pskyCell = GetSkyCell();
                if (pskyCell && pskyCell->GetAttached())
                    result = arFunc(*pskyCell);
            }
        }
        return result;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachBufferedCell(const Functor &arFunc) const {
        for (unsigned int i = 0; i < GetInteriorBufferSize(); ++i) {
            if (pInteriorBuffer[i])
                arFunc(pInteriorBuffer[i]);
        }
        for (unsigned int i = 0; i < GetExteriorBufferSize(); ++i) {
            if (pExteriorBuffer[i])
                arFunc(pExteriorBuffer[i]);
        }
        return BSContainer::Continue;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachInteriorCell(const Functor &arFunc, TESObjectCELL *apStartInt) {
        return TESDataHandler::QInstance().ForEachInteriorCell(arFunc, apStartInt);
    }

    // Every cell there is: the interiors, then those of every world, or only those of a world.
    template <class Functor>
    BSContainer::ForEachResult ForEachCell(const Functor &arFunc, TESObjectCELL *apStartCell, TESWorldSpace *apStartWorld) {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        if (!apStartWorld) {
            BSASSERT(609, !apStartCell || apStartCell->GetInterior(), "Passing exterior start cell without passing its world");
            eresult = ForEachInteriorCell(arFunc, apStartCell);
        }
        if (eresult == BSContainer::Continue) {
            WorldspaceForEachCellFunctor<Functor> func(arFunc, apStartCell);
            TESDataHandler::QInstance().ForEachFormOfType(WRLD_ID, func);
            eresult = func.fer;
        }
        return eresult;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const Functor &arFunc, const NiPoint3 &arAABBCenter,
                                                                float afHalfWidth) const {
        if (tes->GetInterior())
            return arFunc(*tes->GetInterior());

        NiPoint3 cellMax(arAABBCenter.x + afHalfWidth, arAABBCenter.y + afHalfWidth, 0.0f);
        NiPoint3 cellMin(arAABBCenter.x - afHalfWidth, arAABBCenter.y - afHalfWidth, 0.0f);
        BSContainer::ForEachResult eres = pGridCellA->ForEachAttachedCell(FilterCellByAABB<Functor>(cellMin, cellMax, arFunc));
        if (eres == BSContainer::Continue)
            eres = arFunc(GetSkyCell());
        return eres;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachLoadedCell(const Functor &arFunctor, const NiPoint3 &arLocation, float afDistance) const {
        if (pInteriorCell)
            return arFunctor(*pInteriorCell);

        BSTPoint2<int> locationCoord(WorldToCellCoord(arLocation.x), WorldToCellCoord(arLocation.y));
        return pGridCellA->ForEachAttachedCell([&](TESObjectCELL &arCell) -> BSContainer::ForEachResult {
            BSTPoint2<int> cellCoord(arCell.GetDataX(), arCell.GetDataY());
            NiPoint3 cellClosestPoint(cellCoord.x > locationCoord.x   ? CellToWorldCoord(cellCoord.x)
                                      : cellCoord.x < locationCoord.x ? CellToWorldCoord(cellCoord.x + 1)
                                                                      : arLocation.x,
                                      cellCoord.y > locationCoord.y   ? CellToWorldCoord(cellCoord.y)
                                      : cellCoord.y < locationCoord.y ? CellToWorldCoord(cellCoord.y + 1)
                                                                      : arLocation.y,
                                      0.0f);
            float fdistanceSquared = (cellClosestPoint - arLocation).SqrXYLength();
            return fdistanceSquared <= afDistance * afDistance ? arFunctor(arCell) : BSContainer::Continue;
        });
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachLoadedReference(const Functor &arFunc, TESObjectCELL *apStartCell = 0) const {
        ForEachReferenceFunc<Functor> func(arFunc);
        return ForEachLoadedCell(func, apStartCell);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachReference(const Functor &arFunc, TESObjectCELL *apStartCell, TESWorldSpace *apStartWorld) {
        ForEachReferenceFunc<Functor> func(arFunc);
        return ForEachCell(func, apStartCell, apStartWorld);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachLoadedReferenceWithinRadius(const Functor &arFunc, const NiPoint3 &arCenter, float afRadius,
                                                                  bool abOriginOnly, bool abXYOnly) const {
        FilterRefsByRadius<Functor> filterRef(arCenter, afRadius, arFunc, abOriginOnly, abXYOnly);
        ForEachReferenceFunc<FilterRefsByRadius<Functor> > func(filterRef);
        return ForEachLoadedCellOverlappingAABB(func, arCenter, afRadius);
    }

protected:
    void AddToBuffer(TESObjectCELL *apCell);
    void AddToInteriorBuffer(TESObjectCELL *apCell);
    unsigned int FreeInteriorBuffer(bool abBufferedonly);
    bool IsExteriorBuffered(TESObjectCELL *apCell);
    void AddToExteriorBuffer(TESObjectCELL *apCell);
    unsigned int FreeExteriorBuffer(bool abBufferedonly, TESWorldSpace *apWorldSpace);
    void AddCollideObject(TESObjectList *);
    void UpdateEdgeCellVisibility();
    void HideUnneededLandPasses();
    void SetHideLandBlendPassForGridCell(int aiGridX, int aiGridY, bool abFlag);
    static bool bCollisionDisable;
    static bool bAllowRefDynamicHavok;
    static SettingT<INISettingCollection> bSelectivePurgeUnusedOnFastTravel;
    static const bool pLandPassMaskA[5][5];
    static bool bLODFadeInProgress;
    static bool bLoadingMenuOpen;
    static bool bLoadingMenuDisabled;
    GridDistantArray *pGridDistantA;
    GridCellArray *pGridCellA;
    NiNode *pObjRoot;
    NiNode *pLODLandRoot;
    NiNode *pObjLODWaterRoot;
#ifdef BETAVERSION
    BSTempNodeManager *pTempNodeManager;
#endif
    NiDirectionalLight *pObjLight;
    NiFogProperty *pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL *pInteriorCell;
    TESObjectCELL **pInteriorBuffer;
    TESObjectCELL **pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void (*pfnTACCallbackFunc)(TESObjectCELL *, void *, void *);
    void *pTACCallbackData;
    TESRegion *pTACRegionFilter;
    Sky *pSky;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace *pWorldSpace;
    BSTArray<BSTTuple<TESActorBase *, unsigned short> > DeadCount;
    NiPointer<QueuedFile> spPreloadedAddonNodes;
    NiPointer<NiTexture> BloodDecalPreload1;
    NiPointer<QueuedFile> spPreloadedForms;
    NiPointer<QueuedFile> spPreloadedDefaultModels;
    TES::ParticleObjectCache *pParticleCacheHead;
    unsigned int iPlaceableWaterCount;
    NavMeshInfoMap *pNavMeshInfoMap;
#ifdef BETAVERSION
    BSTArray<FileLoadData> *pTrackFileLoadingArray;
#endif
    NiPointer<LoadedAreaBound> spLoadedAreaBound;
#ifdef BETAVERSION
public:
    void StartFileLoadTracking();
    void EndFileLoadTracking();
    void OutputFileLoadTrackingData(char *apCellName, unsigned int aiCellID);
#endif
};

#ifdef BETAVERSION
namespace TACEvents {

enum TAC_EVENT_TYPE {
    TET_COMPLETED,
    TET_COUNT,
};

}  // namespace TACEvents
#endif

#ifdef BETAVERSION
namespace TACEvents {

struct TACEvent {
private:
    TACEvent(const TACEvents::TACEvent &aeType);
public:
    TACEvent(TACEvents::TAC_EVENT_TYPE aeType) :
        eType(aeType) {
        BSASSERT(199, aeType < TACEvents::TET_COUNT, "TACEvents: Invalid event type.");
    }
    TACEvents::TAC_EVENT_TYPE QType() const { return eType; }
private:
    TACEvents::TACEvent &operator=(const TACEvents::TACEvent &);
    TACEvents::TAC_EVENT_TYPE eType;
};

}  // namespace TACEvents
#endif
