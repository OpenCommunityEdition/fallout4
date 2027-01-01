#pragma once
#include "bscore/bstarray.h"
#include "bsshader/bsleafanimnode.h"

class BSMultiBoundNode;
class BSTArrayHeapAllocator;
class BSTreeNode;
class INIPrefSettingCollection;
class NiAVObject;
class NiCloningProcess;
class NiCullingProcess;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;
template <class T> class SettingT;

class BSTreeNode : public BSLeafAnimNode {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSTreeNode * pDest, NiCloningProcess & arCloneData);
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    BSTreeNode(NiNode * apNode);
    BSTreeNode();
    virtual ~BSTreeNode();
    virtual void OnVisible(NiCullingProcess & arCuller);
    void KillSkinnedTreeData();
    virtual BSTreeNode * IsTreeNode() { return this; }
    BSMultiBoundNode * GetMultiBoundNode();
    virtual void ProcessClone(NiCloningProcess & arCloneData);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
private:
    void FindBones(NiAVObject * apAVObj);
public:
    static const NiRTTI ms_RTTI;
#ifdef BETAVERSION
    static bool bTreesEnabled;
#endif
    static SettingT<INIPrefSettingCollection> fTreesMidLODSwitchDist;
    static SettingT<INIPrefSettingCollection> fLeafAnimDampenDistStart;
    static SettingT<INIPrefSettingCollection> fLeafAnimDampenDistEnd;
    static bool bPickSkinnedTrees;
    static bool bRenderSkinnedTrees;
    float fDistanceBetweenLODTrees;  // 0x1e0
    unsigned int uiBranchAnimationRangeStart;  // 0x1e4
    unsigned int uiNumBranchesToAnimate;  // 0x1e8
    BSTArray<NiAVObject *, BSTArrayHeapAllocator> kTrunkBones;  // 0x1f0
    BSTArray<NiAVObject *, BSTArrayHeapAllocator> kBranchBones;  // 0x208
};
