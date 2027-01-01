#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/ninode.h"

class BGSDecalNode;
class BSTArrayHeapAllocator;
class BSTempEffect;
class NiAVObject;
class NiCloningProcess;
class NiCullingProcess;
class NiObject;
class NiRTTI;
template <class T> class NiPointer;

class BGSDecalNode : public NiNode {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess &);
    void CopyMembers(BGSDecalNode *, NiCloningProcess &);
    BGSDecalNode(NiNode * apNode, bool abSkinnedNode);
    BGSDecalNode();
    virtual ~BGSDecalNode();
    void Init();
    bool IsSkinnedDecalNode() { return bSkinnedNode; }
    void AttachChildEffect(BSTempEffect * apDecal, bool bFirstAvail);
    void RemoveTempDecals(NiAVObject * apAVObj);
    void RemoveFromDecalList(BSTempEffect * apDecal);
    void DetachChildEffect(BSTempEffect * apDecal, NiPointer<NiAVObject> & aspAVObject);
    void DetachChildEffect(BSTempEffect * apDecal);
    virtual void OnVisible(NiCullingProcess & arCuller);
    virtual void ProcessClone(NiCloningProcess &);
    void AddDecal(BSTempEffect * apDecal);
    unsigned int GetOldestSkinnedDecalCreationFrameIndex(unsigned int & arCreationFrame);
    void FadeSkinnedDecalAtIndex(unsigned int aIndex);
    const BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> & QDecalA() const { return DecalA; }
    static const NiRTTI ms_RTTI;
private:
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> DecalA;  // 0x140
    BSTArray<unsigned int, BSTArrayHeapAllocator> DecalCreationFrameA;  // 0x158
    bool bSkinnedNode;  // 0x170
};
