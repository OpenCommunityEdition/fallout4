#pragma once
#include "bscore/bsassert.h"
#include "bsresource/bsresourceentrydb.h"
#include "shared/distantterrain/bgsdistantobjectblock.h"
#include "shared/distantterrain/bgsdistanttreeblock.h"
#include "shared/distantterrain/bgsterrainchunk.h"
#ifdef BETAVERSION
class BSCullingProcess;
#endif

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\distantterrain\\BGSTerrainNode.h"

class BGSDistantObjectBlock;
class BGSDistantTreeBlock;
class BGSTerrainChunk;
class BGSTerrainManager;
class BGSTerrainNode;
class NiNode;
class NiPoint2;
class NiPoint3;
class TESObjectCELL;
template <class T> class BSScrapArray;
namespace BGSBtoDB { struct DBTraits; }
namespace BGSBtrDB { struct DBTraits; }
namespace BGSBttDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

class BGSTerrainNode {
public:
    enum NodeState {
        DUMMY_NODE = 1,
        LAND_NOT_LOADED,
        LAND_LOADED = 4,
        LAND_SPLIT = 8,
        LAND_NO_FILE = 16,
        LAND_MASK = 30,
        OBJECTS_NOT_LOADED = 32,
        OBJECTS_SPLIT = 64,
        OBJECTS_LOADED = 128,
        OBJECTS_NO_FILE = 256,
        OBJECTS_MASK = 480,
        TREES_NOT_LOADED = 512,
        TREES_LOADED = 0x400,
        TREES_NO_FILE = 0x800,
        TREES_MASK = 0xe00,
        CLOUDS_EXIST = 0x1000,
        NEEDS_UPDATE = 0x1000,
        NEEDS_TREE_VIS_UPDATE = 0x2000,
        INTERSECTS_LOADED_RANGE = 0x4000,
        FADE_IN = 0x8000,
        FADE_OUT_UNLOAD = 0x10000,
        FADE_OUT_SPLIT = 0x20000,
        FADE_MASK = 0x38000,
        LEVEL_4 = 0x800000,
        LEVEL_8 = 0x1000000,
        LEVEL_16 = 0x2000000,
        LEVEL_32 = 0x4000000,
        LEVEL_64 = 0x8000000,
        LEVEL_128 = 0x10000000,
        LEVEL_256 = 0x20000000,
        LEVEL_512 = 0x40000000,
        LEVEL_MASK = 0x7f800000,
        LEVEL_CALC_OFFSET = 21,
    };
    enum CONTENT_TYPE {
        NONE,
        LAND,
        OBJECTS,
        TREES = 4,
        CLOUDS = 8,
        MAP = 16,
        OBJECT_VIS = 32,
        WATER_VIS = 64,
        OBJECT_TOGGLES = 128,
        ALL = 127,
    };
    struct TerrainSettings {
        float fBlockLevel0DistanceSq;  // 0x0
        float fBlockLevel1DistanceSq;  // 0x4
        float fBlockLevel2DistanceSq;  // 0x8
        float fBlockMaximumDistanceSq;  // 0xc
        float fTreeLoadDistanceSq;  // 0x10
        float fSplitDistanceMult;  // 0x14
        unsigned int uLockedTerrainLOD;  // 0x18
        unsigned int uLockedObjectMapLOD;  // 0x1c
        unsigned int uGridsToLoad;  // 0x20
    };
    BGSTerrainNode(BGSTerrainManager * apManager, BGSTerrainNode * apParent, const short asBaseCellX, const short asBaseCellY, const unsigned int aiLevel);
    ~BGSTerrainNode();
    BGSTerrainManager *GetManager() { return pManager; }
    bool QState(const BGSTerrainNode::NodeState aeStateBit) const { return (uiNodeState & aeStateBit) != 0; }
    void SetDummyNode() {
        BSASSERT(114, uiNodeState == 0, "SetDummyNode only valid on node construction");
        uiNodeState = 1;
    }
    void SetLandState(const BGSTerrainNode::NodeState aeStateBit);
    void SetObjectState(const BGSTerrainNode::NodeState aeStateBit);
    void SetTreeState(const BGSTerrainNode::NodeState aeStateBit);
    void SetCloudState(const BGSTerrainNode::NodeState);
    void SetFadeState(const BGSTerrainNode::NodeState aeStateBit);
    void ClearState(const BGSTerrainNode::NodeState aeStateBit);
    bool QTerrainIsSplit() const { return (uiNodeState >> 3) & 1; }
    bool QIsFading() const { return (uiNodeState & 0x38000) != 0; }
    void SetNeedsUpdate(const bool abUpdate);
    void SetNeedsTreeVisUpdate(const bool abUpdate);
    bool QUseInvertedFadePattern() const { return !((uiNodeState & 0x8000) ? true : false); }
    BGSTerrainNode *QParent() { return pParent; }
    bool QHasChildren() { return pChildren != 0; }
    BGSTerrainNode *QChild(const unsigned int auiChild) {
        BSASSERT(129, auiChild < 4, "BGSTerrainNode::QChild(): Invalid Parameter.");
        return pChildren ? &pChildren[auiChild] : 0;
    }
    void Update(const NiPoint3 & aViewPos, TESObjectCELL * apCurrentCell, const unsigned int aeUpdateWhat);
    bool UpdateTerrain(const NiPoint3 & aViewPosition, const bool abNodeVisibleStrict, const bool abNodeVisibleLoose);
    bool UpdateBlocks(const NiPoint3 & aViewPosition, const bool abNodeVisibleStrict, const bool abNodeVisibleLoose, const bool abUpdateObjects, const bool abUpdateVisibility);
    bool UpdateTrees(const NiPoint3 & aViewPosition, const bool abNodeVisibleStrict, const bool abNodeVisibleLoose);
    void StartFade(const BGSTerrainNode::NodeState aeFadeState);
    void StartFadeRecurse(const BGSTerrainNode::NodeState aeFadeState);
    void UpdateFade();
    short GetX() const { return sBaseCellX; }
    short GetY() const { return sBaseCellY; }
    unsigned int GetLevel() const { return (uiNodeState >> 21) & 0x3FC; }
    void SetLevel(const unsigned int auiLevel);
    void UnloadData(BGSTerrainNode::CONTENT_TYPE aeDataToUnload);
    void UnloadDataRecurse(BGSTerrainNode::CONTENT_TYPE aeDataToUnload);
    void CheckIntersectsLoadedRange();
    bool GetPointIsInNode(const NiPoint3 & aPoint);
    BGSTerrainChunk * GetChunkForPoint(const NiPoint3 & aPoint, const bool abMapChunk);
    BGSDistantTreeBlock * GetTreeBlockForPoint(const NiPoint3 & aPoint);
    BGSTerrainNode * GetNodeForPoint(const NiPoint3 & aPoint, const unsigned int auiLevel);
    void UpdateWaterVisibility(NiNode * apWaterNode);
    void UpdateBlockVisibility();
    void SetChunk(BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtrDB::DBTraits> > &arChunk) {
        ChunkHandle = arChunk;
    }
    void SetBlock(BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits> > &arBlock) {
        BlockHandle = arBlock;
    }
    BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtrDB::DBTraits> > &QChunk() {
        return ChunkHandle;
    }
    BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits> > &QBlock() {
        return BlockHandle;
    }
    BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits> > & QMapBlock();
    BGSTerrainManager *QManager() { return pManager; }
    unsigned int QNodeNumber() { return uiNodeNumber; }
    static float DistToSquareSq(const NiPoint2 & aCenter, const float afWidth, const NiPoint2 & aPt);
    void SetMapMode();
    void LeaveMapMode();
    void LoadMapData();
    void Debug_CheckInvariants();
    void Debug_CheckCleared(const bool abMapCleared);
    void Show(bool abShow);
    bool CheckNodeIntersectsViewFrustum2D();
    static void RefreshSettings();
private:
    void CreateChildren(unsigned int aiLevel);
    void DestroyChildren();
    void GetCenter(NiPoint3 & aCenter_out);
    float GetSplitDistanceSq();
    BGSTerrainNode & operator=(const BGSTerrainNode &);
    bool ShouldSplitTerrain(const NiPoint3 & aViewPosition);
    bool ShouldSplitObjects(const NiPoint3 & aViewPosition);
    bool ShouldLoadBlock(const NiPoint3 & aViewPosition);
    bool QHasObjectLevel(const unsigned int);
    void SetHasObjectLevel(const unsigned int, const bool);
    bool ShouldLoadTrees(const NiPoint3 & aViewPosition);
    float GetRangeSq(const NiPoint3 & aViewPosition);
    bool GetInRangeSq(const NiPoint3 & aViewPosition, float afRangeSq);
    bool QHasGeometry() { return (uiNodeState & 0x7f800000) <= 0x4000000; }
    NiPoint2 GetOffsetFromParent();
    bool CheckNodeVisible(TESObjectCELL * apCurrentCell, const bool abStrict);
    bool CheckBoxOnPositiveSideOfLine(const NiPoint2 & aLine0, const NiPoint2 & aLine1, const NiPoint2 * aCorners);
    float PointNearLine2D(const NiPoint2 & aLine0, const NiPoint2 & aLine1, const NiPoint2 & aTestPoint);
    void BuildCellCache(BSScrapArray<TESObjectCELL *> & arCellCache) const;
    static const float fCellWidth;
    static BGSTerrainNode::TerrainSettings Settings;
    BGSTerrainManager * pManager;  // 0x0
    BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtrDB::DBTraits> > ChunkHandle;  // 0x8
    BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits> > BlockHandle;  // 0x10
    BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBttDB::DBTraits> > TreeHandle;  // 0x18
    BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtrDB::DBTraits> > MapChunkHandle;  // 0x20
    BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>, BSResource::EntryDB<BGSBtoDB::DBTraits> > MapBlockHandle;  // 0x28
    BGSTerrainNode * pChildren;  // 0x30
    BGSTerrainNode * pParent;  // 0x38
    unsigned int uiNodeState;  // 0x40
    unsigned int uiNodeNumber;  // 0x44
    short sBaseCellX;  // 0x48
    short sBaseCellY;  // 0x4a
    float fFade;  // 0x4c
#ifdef BETAVERSION
public:
    void AddMultiBoundDebugLines(BSCullingProcess *apCullingProcess);
#endif
};
