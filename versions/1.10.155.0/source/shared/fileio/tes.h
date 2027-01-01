#pragma once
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

class AddCellGrassTask;
class BGSKeyword;
class BGSLoadGameBuffer;
class BGSLocalizedString;
class BGSLocation;
class BGSMaterialType;
class BGSSaveGameBuffer;
class BSCullingProcess;
class BSGeometry;
class BSTArrayHeapAllocator;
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
template <int T, int U> class BSUntypedPointerHandle;
namespace BSJobs { class JobList; }
namespace BSResource { namespace Archive2 { class StreamOpenedEvent; }}
namespace LoadingStatusChanged { struct Event; }

class AddCellGrassTask : public QueuedFile {
public:
    AddCellGrassTask(TESObjectCELL & arCell);
    static void CreateGrassLoadTaskForCell(TESObjectCELL & arCell);
    virtual void Run();
    virtual void Finish();
    virtual void PostProcess();
    virtual bool GetDescription(char * apDescription, unsigned int aiSize) const;
    void CancelGrassTask();
protected:
    AddCellGrassTask & operator=(const AddCellGrassTask &);
    TESObjectCELL & rCell;  // 0x60
    int x;  // 0x68
    int y;  // 0x6c
    bool bCancel;  // 0x70
};

namespace LoadingStatusChanged {

struct Event {
private:
    Event(const LoadingStatusChanged::Event & abisLoading);
public:
    Event(bool abisLoading);
    bool QIsLoading() const;
private:
    LoadingStatusChanged::Event & operator=(const LoadingStatusChanged::Event &);
    bool bisLoading;  // 0x0
};

}  // namespace LoadingStatusChanged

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
        // TODO WorldspaceForEachCellFunctor: DEPENDENT WorldspaceForEachCellFunctor(const TES::WorldspaceForEachCellFunctor<T> &)
        // TODO WorldspaceForEachCellFunctor: DEPENDENT WorldspaceForEachCellFunctor(const T &, TESObjectCELL *)
        BSContainer::ForEachResult operator()(TESForm * apForm) const;
        TES::WorldspaceForEachCellFunctor<T> & operator=(const TES::WorldspaceForEachCellFunctor<T> &);
        const T & rFunc;
        TESObjectCELL * pStartCell;
        BSContainer::ForEachResult fer;
    };
    template <class T>
    struct FilterCellByAABB {
    private:
        FilterCellByAABB(const TES::FilterCellByAABB<T> &);
    public:
        FilterCellByAABB(const NiPoint3 & arAABBMin, const NiPoint3 & arAABBMax, const T & arFunc);
        BSContainer::ForEachResult operator()(TESObjectCELL & arCell) const;
    private:
        TES::FilterCellByAABB<T> & operator=(const TES::FilterCellByAABB<T> &);
        const NiPoint3 & rAABBMin;
        const NiPoint3 & rAABBMax;
        const T & rFunc;
    };
    template <class T>
    struct FilterRefsByRadius {
    private:
        FilterRefsByRadius(const TES::FilterRefsByRadius<T> &);
        // TODO FilterRefsByRadius: void FilterRefsByRadius(const NiPoint3 &, float, const DEPENDENT &, bool, bool)
    public:
        BSContainer::ForEachResult operator()(TESObjectREFR * apRef) const;
        BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > apRef) const;
    private:
        const TES::FilterRefsByRadius<T> & operator=(const TES::FilterRefsByRadius<T> &);
        // TODO rFunc: its type differs between instantiations, such as ?
        const NiPoint3 & rCenter;
        float fRadius;
        float fRadiusSqr;
        bool bOriginOnly;
        bool bXYOnly;
    };
    class ParticleObjectCache {
    public:
        ParticleObjectCache();
        ~ParticleObjectCache();
        TES::ParticleObjectCache * QNext();
        void SetNext(TES::ParticleObjectCache * apNext);
        NiPointer<NiAVObject> spModel;  // 0x0
        NiPointer<NiAVObject> * pspClones;  // 0x8
        TES::ParticleObjectCache * pNext;  // 0x10
    };
    TES(const char * apPathname, NiNode * apRoot, NiNode * apLODLandRoot, Sky * apSky, NiNode * apLODWaterRoot);
    virtual ~TES();
    void InitVars();
    NiNode * GetRoot();
    NiNode * GetLODLandRoot();
    NiNode * GetLODWaterRoot();
    GridCell * GetGridCell(unsigned int aix, unsigned int aiy);
    NiDirectionalLight * GetLight();
    NiFogProperty * GetFog();
    TESObjectCELL * GetCurrentCell();
    GridCellArray * GetGridCellA();
    TESObjectCELL * GetSkyCell() const;
    void InitializeWater();
    void FreeWater();
    bool LoadAndBufferExterior(int aiCellX, int aiCellY, TESWorldSpace * apWorld, unsigned int aiFormID);
    bool LoadAndBufferInterior(TESObjectCELL * apInterior);
    void InitGridCells(const NiPoint3 & arPos, bool abFullreload);
    void UpdateCurrentGridCell(const NiPoint3 & arPos, bool abAllowQueue, TESObjectCELL * apNextCurrentGridCell);
    void HandleQueuedLoadedAreaShift();
    void UpdateLoadedAreaBound(bool abClearFirst);
    void ResizeGrid(unsigned int aiNewGridSize);
    void CleanUpUnusedTextures(bool abWaitForCompletion);
    void UpdateCellAnimations(BSJobs::JobList * apJobList);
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
    void ClearCellsForWorld(TESWorldSpace * apWorld);
    bool IsCoordInLoadedArea(const NiPoint3 & aCoord);
    bool IsCellInLoadedArea(TESObjectCELL * apCell, bool abIncludeQueued);
    bool IsCellLoaded(TESObjectCELL * apCell, bool abIgnorebuffered);
    void MoveInteriorCellToBufferPosition(TESObjectCELL * apCell, unsigned int auiIndex);
    void GetLoadedAreaRect(tagRECT & aOutRect, float afOffsetInside);
    TESObjectCELL * LineIntersectsLoadedCells(const NiPoint3 & aStartPt, const NiPoint3 & aEndPt, NiPoint3 & aOutputIntersectPt, float afOffsetInside);
    static bool LineVsRect(const tagRECT & aTestRect, const NiPoint3 & aStartPt, const NiPoint3 & aEndPt, NiPoint3 & aOutputIntersectPt);
    TESObjectCELL * GetInterior() const;
    void SetInterior(TESObjectCELL * apCell);
    void ClearWorldSpace();
    TESWorldSpace * GetWorldSpace() const;
    void SetWorldSpace(TESWorldSpace * apWorldSpace, bool abInitPositionVars);
    void GetSaveGridXY(tagPOINT & axy);
    void SetSaveGridXY(const tagPOINT &);
    void LoadInterior(TESObjectCELL * apNewInterior, const NiPoint3 * apPos);
    void LeaveInterior(const NiPoint3 * apPos);
    GridCell * FindFirstGridCellWithWater();
    TESObjectCELL * GetGridCellCell(int aiCellX, int aiCellY);
    GridCell * GetGridCellForCell(TESObjectCELL * apCell);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL * apCell, NiPoint3 * apPos);
    TESObjectCELL * GetCellForPoint(NiPoint3 aLocation);
    void RunReferenceMovement();
    void RunAnimations(RunAnimationsParams & arParams) const;
    void SetAtmosphere(TESObjectCELL * apCell);
    void SetTestAllCellsCallback(void (*apfnCallback)(TESObjectCELL *, void *, void *));
    void SetTestAllCellsCallbackData(void *);
    void SetTestAllCellsRegionFilter(TESRegion *);
    void TestAllCells(short aiControl, unsigned short aMode, unsigned short aCurrentSet, unsigned short aTotalSets, const char * apCellListFile, const char * apSpecifiedWorld);
    void ReportCellResults(short aControl, bool aIsInitialCall, bool aDiagnostics);
    void TestSubmergedObjects();
    bool CellTestRunning();
    bool CellTestRunning2();
    bool CellGraphicsTestRunning();
    bool CellListGraphicsTestRunning();
    bool SumbergedObjectTestRunning();
    void SetCellTestRunning(bool);
    void SetCellTestRunning2(bool);
    void RunCellTest(unsigned int aiOptions);
    void TestCell(TESObjectCELL *, unsigned int, unsigned __int64);
    void BuildCountString(NiNode * apRoot);
    int GetFaceCount(NiNode * apRoot, bool abCountculled);
    int GetLightCount(NiNode * apRoot);
    void CreateTextureImage(const char * apfilename, NiPointer<NiTexture> & aspSourceTexture, bool abNoFileOK, bool abArchiveOnly, bool abSRGB);
    void WriteTextureImage(NiTexture *, const char *, _D3DXIMAGE_FILEFORMAT);
protected:
    void LoadGridCell(int aiGridX, int aiGridY, int aiCellX, int aiCellY);
public:
    void LoadGridCell(TESObjectCELL * apCell);
    void CancelMasterFileLoads();
    void ResumeMasterFileLoads();
    void LoadAllGrass();
    void RemoveAllGrass();
    void ClearDeadCountList();
    unsigned short GetDeadCount(TESActorBase * apObject);
    void ClearDeadCount(TESActorBase * apObject);
    void AddDeadCount(TESActorBase * apObject, unsigned short ausCount);
    void SetShowCollisionBounds(bool);
    bool GetShowCollisionBounds();
    void ShowCollisionBounds(bool, bool);
    void ShowCollisionBox(NiNode *);
    void ToggleCollisionGeometry();
    void ShowCollisionGeometry(bool aShow);
    void ShowWaterCurrentGeometry(bool abShow);
    void TogglePrimitives();
    void SaveWorld(const char * apFileName);
    void SetShowLandBorders(bool abShow);
    bool GetShowLandBorders();
    void ShowLandBorders(bool abShow);
    void ShowCellNode(int aiNode, bool abShow, bool abActiveCellsOnly);
    bool GetLandHeight(const NiPoint3 & acoord, float & afHeight);
    bool GetLandNormal(const NiPoint3 & aCoord, NiPoint3 & aNormal, NiPoint3 & aFaceNormal);
    bool GetLandColor(const NiPoint3 & acoord, NiColorA & acolor);
    BSGeometry * GetLandGeometry(const NiPoint3 & acoord);
    TESLandTexture * GetLandTexture(const NiPoint3 & aCoord);
    unsigned int GetLandMaterialType(const NiPoint3 & aCoord);
    float GetLandFrictionValue(const NiPoint3 & aCoord);
    float GetLandRestitutionValue(const NiPoint3 & aCoord);
    bool LineVsLand(const NiPoint3 & astart, const NiPoint3 & astop, NiPoint3 & acollisionPoint, float afStep);
    unsigned int GetMaterialType(const NiPoint3 & arCoord);
    BGSMaterialType * GetMaterial(const NiPoint3 & arCoord);
    bool CanAttach3D(TESObjectREFR * apRef);
    void PreCloneMove(TESObjectREFR * apRef);
    void AttachModel(TESObjectREFR * apRef, TESObjectCELL * apCell, QueuedReference * apQueuedReference, bool abMoved, NiAVObject * ap3D);
    void CleanTemp3D(TESObjectREFR * apRef);
    void UpdateGridLights();
    float GetWaterHeight(const NiPoint3 & arPos);
    Sky * GetSky();
    void HideSky();
    void ShowSky();
    void UpdateSky(const NiPoint3 & aPos);
    void InitModelsToLoad(MODEL_COUNT_TYPE aeType);
    void ShowLoadingMenu(BGSLocation * apLoadLocation, bool aLoadingToInterior, bool aSimpleView);
    void HideLoadingMenu(BGSLocation * apLoadLocation, bool aSkipAutoFadeUp, float afFadeDuration, bool aForceCloseFader);
    void ShowLoadingAreaMessage(const char * apText);
    GridDistantArray * GetGridDistantArray();
    void CullMarkers(bool abDohide);
    void CullMultibounds(bool abDohide);
    void SortExteriorBuffer();
    void MoveToEndOfExteriorBuffer(TESObjectCELL * apCell);
    void RemoveCellFromExteriorBuffer(TESObjectCELL * apCell, bool abUnload);
    void RemoveCellFromInteriorBuffer(TESObjectCELL * apCell);
    void ToggleLoadFade();
    static bool ProcessVisibleBounds(NiNode *, bool);
    NiAVObject * Pick(bhkPickData & arResult, bool abHavok);
    NiAVObject * Pick(bhkPickData & arResult);
    const BGSLocalizedString & GetMapNameForLocation(const NiPoint3 & arWorldLoc, TESWorldSpace * apWorldSpace) const;
    static bool QCollisionDisableFlag();
    static void SetCollisionDisableFlag(bool abTF);
    void ToggleCollision();
    void SetCollisionState(bool abState);
    void ClearPersistentRef3DInLoadedCells();
    void PreloadWorld(TESWorldSpace * apWorld, int aiCellX, int aiCellY, bool abBufferSingleCell);
    void PreloadInterior(TESObjectCELL * apCell);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void FinishLoadGame(BGSLoadGameBuffer *);
    void Revert(BGSLoadGameBuffer *);
    bool IsHandleInQueuedRefArray(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void InitGridCellArray(bool abInitStatics);
    void InitExteriorBuffer();
    int GetCurrentGridX();
    int GetCurrentGridY();
    void SetCurrentGridX(int aiVal);
    void SetCurrentGridY(int aiVal);
    int QSaveGridX() const;
    int QSaveGridY() const;
    unsigned int GetExteriorBufferSize() const;
    TESObjectCELL * GetExteriorBufferCellByIndex(unsigned int aiIndex);
    unsigned int GetInteriorBufferSize() const;
    TESObjectCELL * GetInteriorBufferCellByIndex(unsigned int aiIndex);
    static const BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> & QTransitionCellA();
    static const BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> & QPreloadedExtCellA();
    void QueueReferencesForAttachedCells();
    void UpdateFadeNodesForAttachedCells();
    void PreloadAddonNodes();
    void UnloadAddonNodes();
    void PreloadDefaultModels();
    void UnloadDefaultModels();
    void PreloadForms();
    void UnPreloadForms();
    void SetupTemporaryParticleCache();
    void AddTemporaryParticleObjectToCache(NiAVObject * apObject);
    unsigned int GetUnusedCachedParticleObject(NiAVObject * apModel, NiPointer<NiAVObject> & arInstance);
    void CleanupTemporaryParticleCache();
    static bool GetSelectivePurgeUnusedOnFastTravel();
    void SetAllowUnusedPurge(bool abAllow);
    bool GetAllowUnusedPurge();
    NavMeshInfoMap * GetNavMeshInfoMap();
    void SetNavMeshInfoMap(NavMeshInfoMap * apNavMeshInfoMap);
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > * GetActiveImageSpaceModifierList();
    static void InitSDM();
    static void KillSDM();
    static void ClearOptimizationData();
    void UpdateMultiBoundVisibility(BSCullingProcess * apCullingProcess);
    void ResetAllMultiBoundNodes(BSCullingProcess * apCullingProcess, bool abLandscape, bool abRooms);
    void AddMultiBoundsToDebugLines(BSCullingProcess * apCullingProcess);
    void SetForceUpdateMultiBoundExterior(bool);
    static void RangedNodeVisibilityChangedCB(NiNode * apNode, bool abVisible);
    static unsigned int RecursiveGetVertexCount(NiNode * apNode, bool abCountCulled);
    static ENUM_LOD_MULT GetLODMult(TESObject * apObj);
    void InitDistantTextureBlending();
    void ActivateAllSubmergedReferencesIslands();
    void IncrementPlaceableWaterCount();
    void DecrementPlaceableWaterCount();
    unsigned int QPlaceableWaterCount();
    static void InitFadeOutMultipliers();
    static bool QLoadingMenuOpen();
    static bool QLoadingMenuDisabled();
    static void DisableLoadingMenu(bool abDisable);
    virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::StreamOpenedEvent &, BSTEventSource<BSResource::Archive2::StreamOpenedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent &, BSTEventSource<PositionPlayerEvent> *);
    bool FindClosestReferenceOfBaseObjectWithinRadius(const TESBoundObject & arBaseObject, const NiPoint3 & arCenter, float afRadius, NiPointer<TESObjectREFR> & aspOutRef) const;
    bool FindRandomReferenceOfBaseObjectWithinRadius(const TESBoundObject & arBaseObject, const NiPoint3 & arCenter, float afRadius, NiPointer<TESObjectREFR> & aspOutRef) const;
    bool CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius(const BSScrapArray<TESBoundObject *> & arBaseObjectsA, const NiPoint3 & arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> > & arOutRefsA) const;
    bool CollectAllReferencesWithKeywordsWithinRadius(const BSScrapArray<BGSKeyword *> & arKeywordA, const NiPoint3 & arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> > & arOutRefsA) const;
    bool FindClosestReferenceOfAnyBaseObjectOfSetWithinRadius(const BSScrapArray<TESBoundObject *> & arBaseObjectsA, const NiPoint3 & arCenter, float afRadius, NiPointer<TESObjectREFR> & aspOutRef) const;
    bool FindRandomReferenceOfAnyBaseObjectOfSetWithinRadius(const BSScrapArray<TESBoundObject *> & arBaseObjectsA, const NiPoint3 & arCenter, float afRadius, NiPointer<TESObjectREFR> & aspOutRef) const;
    bool FindClosestReferenceWithKeywordsWithinRadius(const BSScrapArray<BGSKeyword *> & arKeywordA, const NiPoint3 & arCenter, float afRadius, NiPointer<TESObjectREFR> & aspOutRef) const;
    const NiPointer<LoadedAreaBound> & QLoadedAreaBound() const;
protected:
    bool AllCellsInGridLoaded();
public:
    bool AllCellsInGridLoaded(TESWorldSpace * apWorldSpace, int aiGridX, int aiGridY);
    void SetMenuLoadThreadPrefs(bool aMenuLoadThreadPrefs);
protected:
    void CullGridCells(bool, const NiPoint3 *);
    void ReloadGridCells(bool abFullreload);
    void GridArrayLoad();
    void DetachGridCells();
    bool IsTransitionCellBuffered(TESObjectCELL & arCell);
    void AddToTransitionCellBuffer(TESObjectCELL & arCell);
    bool IsExtCellPreloaded(TESObjectCELL & arCell);
    void AddToPreloadedExtCellBuffer(TESObjectCELL & arCell);
    bool IsBuffered(TESObjectCELL * apCell);
    bool IsInteriorBuffered(TESObjectCELL * apCell);
    void AddToBuffer(TESObjectCELL * apCell);
    void AddToInteriorBuffer(TESObjectCELL * apCell);
    unsigned int FreeInteriorBuffer(bool abBufferedonly);
    bool IsExteriorBuffered(TESObjectCELL * apCell);
    void AddToExteriorBuffer(TESObjectCELL * apCell);
    unsigned int FreeExteriorBuffer(bool abBufferedonly, TESWorldSpace * apWorldSpace);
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
    GridDistantArray * pGridDistantA;  // 0x10
    GridCellArray * pGridCellA;  // 0x18
    NiNode * pObjRoot;  // 0x20
    NiNode * pLODLandRoot;  // 0x28
    NiNode * pObjLODWaterRoot;  // 0x30
    NiDirectionalLight * pObjLight;  // 0x38
    NiFogProperty * pObjFog;  // 0x40
    int iCurrentGridX;  // 0x48
    int iCurrentGridY;  // 0x4c
    int iCurrentQueuedX;  // 0x50
    int iCurrentQueuedY;  // 0x54
    TESObjectCELL * pInteriorCell;  // 0x58
    TESObjectCELL ** pInteriorBuffer;  // 0x60
    TESObjectCELL ** pExteriorBuffer;  // 0x68
    unsigned int iTempInteriorBufferSize;  // 0x70
    unsigned int iTempExteriorBufferSize;  // 0x74
    int iSaveGridX;  // 0x78
    int iSaveGridY;  // 0x7c
    void (*pfnTACCallbackFunc)(TESObjectCELL *, void *, void *);  // 0x80
    void * pTACCallbackData;  // 0x88
    TESRegion * pTACRegionFilter;  // 0x90
    Sky * pSky;  // 0x98
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;  // 0xa0
    unsigned int iTotalToLoad;  // 0xb0
    unsigned int iLoaded;  // 0xb4
    unsigned __int64 CellCaptureStartTime;  // 0xb8
    bool bDisablePercentageUpdate;  // 0xc0
    bool bShowLANDborders;  // 0xc1
    bool bFadeWhenLoading;  // 0xc2
    bool bForceUpdateMultiBoundExterior;  // 0xc3
    bool bCollisionBoxes;  // 0xc4
    bool bRunningCellTests;  // 0xc5
    bool bRunningCellTests2;  // 0xc6
    bool bRunningGraphicsTests;  // 0xc7
    bool bRunningCellListGraphicsTests;  // 0xc8
    bool bRunningSubmergedObjectTest;  // 0xc9
    bool bAllowUnusedPurge;  // 0xca
    float fCell_delta_x;  // 0xcc
    float fCell_delta_y;  // 0xd0
    TESWorldSpace * pWorldSpace;  // 0xd8
    BSTArray<BSTTuple<TESActorBase *, unsigned short>, BSTArrayHeapAllocator> DeadCount;  // 0xe0
    NiPointer<QueuedFile> spPreloadedAddonNodes;  // 0xf8
    NiPointer<NiTexture> BloodDecalPreload1;  // 0x100
    NiPointer<QueuedFile> spPreloadedForms;  // 0x108
    NiPointer<QueuedFile> spPreloadedDefaultModels;  // 0x110
    TES::ParticleObjectCache * pParticleCacheHead;  // 0x118
    unsigned int iPlaceableWaterCount;  // 0x120
    NavMeshInfoMap * pNavMeshInfoMap;  // 0x128
    NiPointer<LoadedAreaBound> spLoadedAreaBound;  // 0x130
};
