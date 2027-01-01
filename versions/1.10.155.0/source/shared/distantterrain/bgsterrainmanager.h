#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
class BSCullingProcess;
#endif

class BGSDistantTreeBlock;
class BGSPrimitive;
class BGSTerrainChunk;
class BGSTerrainManager;
class BGSTerrainNode;
class BGSTerrainUpdateManager;
class BSTArrayHeapAllocator;
class NiCamera;
class NiNode;
class NiTexture;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
template <class T> class NiPointer;

class BGSTerrainManager {
public:
    enum UPDATE_TYPE {
        NONE,
        PARTIAL,
        FULL,
        CELL_GRID_SHIFT,
    };
    struct CullState {
        CullState() : bCullRoot(false), bCullLand(false), bCullTrees(false), bCullObjects(false), bCullInstanced(false) {}
        bool bCullRoot;  // 0x0
        bool bCullLand;  // 0x1
        bool bCullTrees;  // 0x2
        bool bCullObjects;  // 0x3
        bool bCullInstanced;  // 0x4
    };
    struct QuickCullData {
        NiPoint2 FrustNearLeft;  // 0x0
        NiPoint2 FrustFarLeft;  // 0x8
        NiPoint2 FrustNearRight;  // 0x10
        NiPoint2 FrustFarRight;  // 0x18
    };
    static BGSTerrainManager *GetActiveManager() { return pActiveManager; }
    BGSTerrainManager(TESWorldSpace * apWorld);
    ~BGSTerrainManager();
    static void SetTreeNode(NiNode *apTreeNode) { spTreeNode = apTreeNode; }
    static void SetWaterNode(NiNode *apWaterNode) { spWaterNode = apWaterNode; }
    static void DeallocateStaticNodes() {
        spTreeNode = 0;
        spLODLandRoot = 0;
        spLODObjectRoot = 0;
        spWaterNode = 0;
    }
    static bool QEnabled() { return bEnabled; }
    void Update(const NiPoint3 & aViewPos, const BGSTerrainManager::UPDATE_TYPE & aeUpdateType, bool abExteriorPreload);
    TESWorldSpace * GetWorld() { return pWorld; }
    unsigned int GetRootLevel();
    unsigned int GetMaximumLevelWithGeometry() { return iMaxLevel; }
    unsigned int GetMinimumLevel() { return iMinLevel; }
    unsigned int QSegmentedBlockLevel() { return iSegmentedBlockLevel; }
    unsigned int GetTreeLevel() { return iTreeLevel; }
    static NiNode * GetLODRoot() { return spLODRoot; }
    static NiNode * GetLODLandRoot() { return spLODLandRoot; }
    static NiNode * GetLODLandRootForLevel(const unsigned int auiLevel);
    static NiNode * GetLODObjectRoot() { return spLODObjectRoot; }
    static NiNode * GetLODObjectRootForLevel(const unsigned int auiLevel);
    static NiNode * GetTreeNode() { return spTreeNode; }
    static NiNode * GetWaterNode() { return spWaterNode; }
    bool GetHasLOD() { return pRootNode != 0; }
    BGSTerrainNode * GetRootTerrainNode() { return pRootNode; }
    void SetNeedsImmediateUpdate(const int & asCellX, const int & asCellY);
    void SetLoadedRectUpdateDelay(unsigned int aDelay) { LoadedRectUpdateDelay = aDelay; }
    NiTexture * GetDiffuseTextureForPoint(const NiPoint3 & aPoint);
    NiTexture * GetNormalTextureForPoint(const NiPoint3 & aPoint);
    BGSTerrainChunk * GetChunkForPoint(const NiPoint3 & aPoint, const bool abMapChunk);
    BGSTerrainNode * GetNodeForPoint(const NiPoint3 & aPoint, const unsigned int & auiLevel);
    static void SetLoadScreenUp(bool abValue) { bLoadScreen = abValue; }
    static bool QLoadScreenUp() { return bLoadScreen; }
    BGSDistantTreeBlock * GetTreeBlockForPoint(const NiPoint3 & aPoint);
    void UpdateTreeLOD(TESObjectCELL * apTreeRef);
    void UpdateTreeLOD(TESObjectREFR * apTreeRef);
    void UpdateMultiBoundVisibility(const NiCamera * apCamera);
    void UpdateNodeFade();
    void UnloadAll(const bool abUnloadStaticData, const bool abShutdown);
    static void Show();
    static void Hide();
    static void DisableBlockVisibility();
    static void EnableBlockVisibility();
    bool QHasLOD() { return bHasLOD; }
    bool QPendingLoads() const;
    static bool GetCurrentWorldHasLOD();
    static void KillSDM();
    static BGSTerrainUpdateManager *QUpdateManager() { return pUpdateManager; }
    void SetMapMode(bool abValue);
    bool QMapMode() { return bMapMode; }
    void LoadMap();
    void FinishAllLoads();
    void AddUpdateNode(BGSTerrainNode * apNode) { UpdateNodes.Add(apNode); }
    void AddFadeNode(BGSTerrainNode * apNode) { FadeNodeA.Add(apNode); }
    void RemoveFadeNode(BGSTerrainNode * apNode);
    unsigned int QNodeCount() const;
    unsigned int GetNextNodeNumber() const { return uiNodeCount++; }
    void LockLOD(const unsigned int &, const unsigned int &);
    void UnlockLOD();
    bool QLockedLOD() { return bLockedLOD; }
    unsigned int QLockedTerrainLOD() { return uiLockedTerrainLOD; }
    unsigned int QLockedObjectLOD();
    static void LockUpdates(const bool abLock) { bLockedUpdates = abLock; }
    static bool QLockedUpdates() { return bLockedUpdates; }
    static void EnablePrecomputedVis(const bool abEnable) { bEnablePrecompVis = abEnable; }
    static bool QPrecomputedVisEnabled() { return bEnablePrecompVis; }
    static bool QCameraAboveMaxHeight() { return bCameraAboveMaxHeight; }
    const BGSTerrainManager::QuickCullData & QQuickCullData() { return CullData; }
    void RecomputeQuickCullData(const NiCamera * apCamera);
    void SetCullState(const BGSTerrainManager::CullState & arCullState);
    BGSTerrainManager::CullState *QActiveCullState() { return bCullActive ? &ActiveCullState : 0; }
    void RestoreCullState();
    unsigned char * AllotChildNodes();
    bool QNodeIsFromBuffer(const BGSTerrainNode * apNode);
    bool QInitialUpdateDone() { return bInitialUpdateDone; }
    static TESWorldSpace * GetLODWorld(const TESObjectCELL * apCurrentCell);
    void SetClipVolume(BGSPrimitive * apVolume, const NiPoint3 & aCenter);
    static void UpdateLODLighting();
private:
    unsigned char * InitChildNodeBuffer();
    void KillChildNodeBuffer();
    void SetupActiveCullState();
    NiPoint3 GetActiveOffset();
    void RunUpdate(BGSTerrainNode * apNode, const NiPoint3 & aViewPos, TESObjectCELL * apCurrentCell, const bool abUpdateVisibility);
    void RunUpdate_CellGridShift(BGSTerrainNode * apNode, const NiPoint3 & aViewPos, TESObjectCELL * apCurrentCell);
public:
    static bool bUpgradeLODTextures;
    static bool bDegradeLODTextures;
    static bool Debug_LODLightingEnabled;
private:
    static bool bEnabled;
    static bool bLoadScreen;
    static BGSTerrainManager * pActiveManager;
    static BGSTerrainUpdateManager * pUpdateManager;
    static NiPointer<NiNode> spLODRoot;
    static NiPointer<NiNode> spTreeNode;
    static NiPointer<NiNode> spWaterNode;
    static NiPointer<NiNode> spLODLandRoot;
    static NiPointer<NiNode> spLODLandRootPerLevel[4];
    static NiPointer<NiNode> spLODObjectRoot;
    static NiPointer<NiNode> spLODObjectRootPerLevel[4];
    static unsigned int uiInstanceCount;
    static bool bEnablePrecompVis;
    static bool bCameraAboveMaxHeight;
    static bool bLockedUpdates;
    bool bMapMode;  // 0x0
    TESWorldSpace * pWorld;  // 0x8
    BGSTerrainNode * pRootNode;  // 0x10
    short sMinCellX;  // 0x18
    short sMinCellY;  // 0x1a
    unsigned int iMaxLevel;  // 0x1c
    unsigned int iMinLevel;  // 0x20
    unsigned int iRootLevel;  // 0x24
    unsigned int iSegmentedBlockLevel;  // 0x28
    unsigned int iTreeLevel;  // 0x2c
    BGSTerrainManager::CullState SavedCullState;  // 0x30
    BGSTerrainManager::CullState ActiveCullState;  // 0x35
    bool bCullActive;  // 0x3a
    bool bNeedsImmediateUpdate;  // 0x3b
    bool bInitialUpdateDone;  // 0x3c
    bool bHasLOD;  // 0x3d
    BGSTerrainManager::QuickCullData CullData;  // 0x40
    bool bStaticDataLoaded;  // 0x60
    BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator> UpdateNodes;  // 0x68
    unsigned int uiNextUpdateNode;  // 0x80
    BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator> ImmediateUpdates;  // 0x88
    BSSpinLock ImmediateUpdateLock;  // 0xa0
    bool bLockedLOD;  // 0xa8
    unsigned int uiLockedTerrainLOD;  // 0xac
    unsigned int uiLockedObjectLOD;  // 0xb0
    unsigned int uiTotalChildNodes;  // 0xb4
    unsigned char * pChildNodeBufferStart;  // 0xb8
    unsigned char * pChildNodeBufferCurr;  // 0xc0
    unsigned char * pChildNodeBufferEnd;  // 0xc8
    mutable unsigned int uiNodeCount;  // 0xd0
    unsigned int LoadedRectUpdateDelay;  // 0xd4
    NiPoint3 InteriorAdjustedOffset;  // 0xd8
    BSTArray<BGSTerrainNode *, BSTArrayHeapAllocator> FadeNodeA;  // 0xe8
#ifdef BETAVERSION
public:
    void AddMultiBoundDebugLines(BSCullingProcess *apCullingProcess);
#endif
};
