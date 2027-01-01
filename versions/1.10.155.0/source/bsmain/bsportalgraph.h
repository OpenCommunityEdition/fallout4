#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bsmain/bscompoundfrustum.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitpointerlist.h"

class BSFixedString;
class BSMultiBoundRoom;
class BSOcclusionShape;
class BSPortal;
class BSPortalGraph;
class BSPortalGraphEntry;
class BSPortalSharedNode;
class BSTArrayHeapAllocator;
class NiAVObject;
template <class T, class U> struct BSTDefaultScatterTable;

class BSPortalGraphEntry : public NiRefObject {
public:
    enum PGE_ROOTVIS {
        PGE_ROOTVIS_FRUSTUM,
        PGE_ROOTVIS_SPHERE,
        PGE_ROOTVIS_HEMISPHERE,
    };
    typedef BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> MultiBoundRoomList;
private:
    BSPortalGraphEntry(const BSPortalGraphEntry &);
public:
    BSPortalGraphEntry();
    virtual ~BSPortalGraphEntry();
    void SetRoomRoot(BSMultiBoundRoom *apRoom);
    BSMultiBoundRoom *QRoomRoot() { return spMultiBoundRoomRoot; }
    const BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> &QRoomAccumList() { return lMultiBoundRoomAccumList; }
    void ResetRoomAccumList();
    void AddRoomToAccumList(BSMultiBoundRoom *apRoom);
    void SetVisibility(BSPortalSharedNode *apRoom, BSCompoundFrustum *apCompoundFrustum) { AddVisibilityToMap(apRoom, apCompoundFrustum); }
    void SetVisibility(BSMultiBoundRoom *apRoom, BSCompoundFrustum *apCompoundFrustum) { AddVisibilityToMap(apRoom, apCompoundFrustum); }
    BSCompoundFrustum *GetVisibility(const BSPortalSharedNode *apRoom) const { return GetVisibilityFromMap(apRoom); }
    BSCompoundFrustum *GetVisibility(const BSMultiBoundRoom *apRoom) const { return GetVisibilityFromMap(apRoom); }
    void RemoveVisibility(BSPortalSharedNode *);
    void RemoveVisibility(BSMultiBoundRoom *);
    void ClearVisibility();
    BSCompoundFrustum *QUnboundCompoundFrustum() { return &kCompoundFrustum; }
    bool QVisibleUnboundSpace() const { return bVisibleUnboundSpace; }
    void SetVisibleUnboundSpace(bool abVisible) { bVisibleUnboundSpace = abVisible; }
    bool QEnableAccumulation() const { return bEnableAccumulation; }
    void SetEnableAccumulation(bool abEnable) { bEnableAccumulation = abEnable; }
    BSPortalGraphEntry::PGE_ROOTVIS QRootVisibilityType();
    void SetRootVisibilityType(BSPortalGraphEntry::PGE_ROOTVIS);
    BSPortalGraph *QPortalGraph() { return pPortalGraph; }
    void SetPortalGraph(BSPortalGraph *apPortalGraph);
    bool GetHasSharedVisibleRoom(BSPortalGraphEntry *apEntry) const;
    unsigned int QWorldID() const { return uiWorldID; }
    void SetWorldID(unsigned int auiWorldID) { uiWorldID = auiWorldID; }
protected:
    void AddVisibilityToMap(void *apSpace, BSCompoundFrustum *apCompoundFrustum);
    BSCompoundFrustum *GetVisibilityFromMap(const void *apSpace) const;
    void RemoveVisibilityFromMap(void *apSpace);
private:
    BSPortalGraphEntry & operator=(const BSPortalGraphEntry &);
protected:
    BSPortalGraph *pPortalGraph;
    BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> lMultiBoundRoomAccumList;
    NiPointer<BSMultiBoundRoom> spMultiBoundRoomRoot;
    BSTHashMap<const void *, BSCompoundFrustum *, BSTDefaultScatterTable> kVisibilityMap;
    BSCompoundFrustum kCompoundFrustum;
    bool bVisibleUnboundSpace;
    bool bEnableAccumulation;
    BSPortalGraphEntry::PGE_ROOTVIS kRootVisibilityType;
    unsigned int uiWorldID;
};

class BSPortalGraph : public NiRefObject {
public:
    typedef NiTPointerList<BSOcclusionShape *> OccluderList;
    typedef NiTPointerList<BSPortal *> PortalList;
private:
    BSPortalGraph(const BSPortalGraph &);
public:
    BSPortalGraph();
    virtual ~BSPortalGraph();
    void AddOccluder(BSOcclusionShape *apOccluder);
    void RemoveOccluder(BSOcclusionShape *apOccluder);
    void RemoveAllOccluders();
    void AddRoom(BSMultiBoundRoom *apRoom);
    void RemoveRoom(BSMultiBoundRoom *apRoom);
    void AddPortal(BSPortal *apPortal);
    void RemovePortal(BSPortal *apPortal);
    void AttachAlwaysRenderChild(NiAVObject *pkChild);
    void DetachAlwaysRenderChild(NiAVObject *pkChild);
    void RemoveAllAlwaysRenderChildren();
    NiAVObject *GetAlwaysRenderAt(unsigned int i) const;
    unsigned int GetAlwaysRenderArrayCount() const;
    NiAVObject *GetAlwaysRenderObjectByName(const BSFixedString &aName);
    void AttachQAlwaysRenderChild(NiAVObject *pkChild);
    void DetachQAlwaysRenderChild(NiAVObject *pkChild);
    void ProcessQueue();
    void ProcessQueuedRemovals();
    void UpdateEntryVisibility(BSPortalGraphEntry *);
    NiTPointerList<BSOcclusionShape *> &QOccluderList() { return lOccluderList; }
    NiTPointerList<BSPortal *> &QPortalList() { return lPortalList; }
    const BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> &QRooms() { return lMultiBoundRoomList; }
    void SetPortalNodeRoot(NiNode *apNode) { spPortalNodeRoot = apNode; }
    NiNode *QPortalNodeRoot() { return spPortalNodeRoot; }
    void AddUnboundNode(NiNode *apNode);
    void RemoveUnboundNode(NiNode *apNode);
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> &QUnboundNodes() { return kUnboundNodes; }
    const BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *QAlwaysRenderArray() const { return &m_kAlwaysRenderChildren; }
    template <class Functor>
    BSContainer::ForEachResult ForEachAlwaysRenderChild(const Functor &functor) {
        return m_kAlwaysRenderChildren.ForEach(functor);
    }
    unsigned int QWorldID() const { return uiWorldID; }
    void SetWorldID(unsigned int auiWorldID) { uiWorldID = auiWorldID; }
    bool IsCompatibleEntry(BSPortalGraphEntry *apEntry);
private:
    BSPortalGraph & operator=(const BSPortalGraph &);
    void AttachSafeQAlwaysRenderChild(NiAVObject *pkChild);
    void DetachSafeQAlwaysRenderChild(NiAVObject *pkChild);
protected:
    NiTPointerList<BSOcclusionShape *> lOccluderList;
    NiTPointerList<BSPortal *> lPortalList;
    BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> lMultiBoundRoomList;
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> m_kAlwaysRenderChildren;
    NiPointer<NiNode> spPortalNodeRoot;
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kAttachAlwaysRenderQueue;
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kDetachAlwaysRenderQueue;
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> kUnboundNodes;
    unsigned int uiWorldID;
#ifdef BETAVERSION
public:
    void OutputToFile(BSPortalGraphEntry *apPGEntry);
#endif
};
