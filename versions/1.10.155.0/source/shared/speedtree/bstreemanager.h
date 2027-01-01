#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"

class BSCullingProcess;
class BSLeafAnimNode;
class BSTArrayHeapAllocator;
class BSTreeManager;
class BSTreeNode;
class INIPrefSettingCollection;
class INISettingCollection;
class NiAVObject;
class NiCamera;
class TESObjectTREE;
struct BaseTreeData;
template <class T> class NiPointer;
template <class T> class SettingT;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BSTreeManager : public BSTSingletonSDM<BSTreeManager, BSTSingletonSDMOpStaticBuffer> {
public:
    enum etTreePart {
        TREE_PART_TRUNK,
        TREE_PART_BRANCH,
        TREE_PART_LEAF,
    };
    class IQueryCullingCamera {
    public:
        virtual ~IQueryCullingCamera() {}
        virtual NiCamera * GetCamera() const = 0;
    };
    BSTreeManager();
    ~BSTreeManager();
    void SetCullingCamera(BSTreeManager::IQueryCullingCamera * apICamera);
    void AddSkinnedTree(BSTreeNode * apTreeNode);
    void AddTree(BSLeafAnimNode * apTreeNode);
    void RemoveTree(NiAVObject * apObj);
    void RemoveAllTrees();
    static int SortBranches(const NiAVObject * apOp1, const NiAVObject * apOp2);
    void Update(BSCullingProcess * apCullingProcess, bool abMenuMode);
    void UpdateTreeVisibility(BSCullingProcess * apCullingProcess);
    void UpdateTreeAnimations(float afTime);
    bool QTreesEnabled() { return bTreesEnabled; }
    void SetTreesEnabled(bool abEnableTrees);
    bool QTreeAnimationsEnabled();
    void SetTreeAnimationsEnabled(bool);
    void SetForceFullDetailINI(bool);
    void SetForceFullDetail(bool);
    bool GetForceFullDetail();
    void UpdateBranchAnimations(BSTreeNode * apTreeNode, TESObjectTREE * apTreeRef, BaseTreeData * apBaseData) const;
    const NiPoint2 & QWindDirection() const;
    float QWindDirectionInDegrees() const;
    void SetWindDirectionFromDegrees(float);
    void SetWindDirection(const NiPoint2 &arWindDir) { kWindDir = arWindDir; }
    float GetWindMagnitude() const;
    void SetWindMagnitude(float afWindStrength);
    void SetTreeFlexibility(TESObjectTREE * apBaseTree, float afValue, BSTreeManager::etTreePart aeTreePart);
    unsigned int QLoadedTreeCount() const { return kSkinnedTreeList.QSize(); }
    BSTreeNode * QTree(unsigned int aiTreeIdx) const { return kSkinnedTreeList.GetAt(aiTreeIdx); }
    float QLastUpdateTime() const { return fLastUpdateTime; }
    float QLodDist() const;
#ifdef BETAVERSION
    unsigned int QActiveTreeCount() const { return uiRenderedTreeCount; }
    unsigned int QActiveLODTreeCount() const { return uiRenderedLODTreeCount; }
    unsigned int QActiveShadowTreeCount() const { return uiRenderedShadowTreeCount; }
    unsigned int QActiveShadowLODTreeCount() const { return uiRenderedShadowLODTreeCount; }
    unsigned int QNumTreesUpdated() const { return uiNumTreesUpdated; }
    unsigned int QNumSkinnedTreesUpdated() const { return uiNumSkinnedTreesUpdated; }
#endif
protected:
    static SettingT<INISettingCollection> bEnableTrees;
    static SettingT<INISettingCollection> bEnableTreeAnimations;
    static SettingT<INISettingCollection> bForceFullDetail;
    static SettingT<INIPrefSettingCollection> bRenderSkinnedTrees;
    static SettingT<INISettingCollection> bPickSkinnedTrees;
    static SettingT<INIPrefSettingCollection> uiMaxSkinnedTreesToRender;
    bool bTreesEnabled;  // 0x1
    bool bTreeAnimationsEnabled;  // 0x2
    bool m_bForceFullDetail;  // 0x3
    BSTreeManager::IQueryCullingCamera * pICamera;  // 0x8
    BSSpinLock kSkinnedLock;  // 0x10
    BSSpinLock kTreeLock;  // 0x18
    BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator> kSkinnedTreeList;  // 0x20
    BSTArray<BSTreeNode *, BSTArrayHeapAllocator> kSortedVisibleTreeA;  // 0x38
    BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator> kTreeList;  // 0x50
    unsigned int uiNumSkinnedTreesUpdated;  // 0x68
    unsigned int uiNumTreesUpdated;  // 0x6c
    NiPoint2 kWindDir;  // 0x70
    float fWindStrength;  // 0x78
    float fLastUpdateTime;  // 0x7c
    float fLodDistSqr;  // 0x80
#ifdef BETAVERSION
    unsigned int uiRenderedTreeCount;  // 0x84
    unsigned int uiRenderedLODTreeCount;  // 0x88
    unsigned int uiRenderedShadowTreeCount;  // 0x8c
    unsigned int uiRenderedShadowLODTreeCount;  // 0x90
#endif
#ifdef BETAVERSION
public:
    void ClearRenderStats();
#endif
};
