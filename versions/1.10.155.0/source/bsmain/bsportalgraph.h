#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bsmain/bscompoundfrustum.h"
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
class NiNode;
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
    BSMultiBoundRoom *QRoomRoot();
    const BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> &QRoomAccumList();
    void ResetRoomAccumList();
    void AddRoomToAccumList(BSMultiBoundRoom *apRoom);
    void SetVisibility(BSPortalSharedNode *apRoom, BSCompoundFrustum *apCompoundFrustum);
    void SetVisibility(BSMultiBoundRoom *apRoom, BSCompoundFrustum *apCompoundFrustum);
    BSCompoundFrustum *GetVisibility(const BSPortalSharedNode *apRoom) const;
    BSCompoundFrustum *GetVisibility(const BSMultiBoundRoom *apRoom) const;
    void RemoveVisibility(BSPortalSharedNode *);
    void RemoveVisibility(BSMultiBoundRoom *);
    void ClearVisibility();
    BSCompoundFrustum *QUnboundCompoundFrustum();
    bool QVisibleUnboundSpace() const;
    void SetVisibleUnboundSpace(bool abVisible);
    bool QEnableAccumulation() const;
    void SetEnableAccumulation(bool abEnable);
    BSPortalGraphEntry::PGE_ROOTVIS QRootVisibilityType();
    void SetRootVisibilityType(BSPortalGraphEntry::PGE_ROOTVIS);
    BSPortalGraph *QPortalGraph();
    void SetPortalGraph(BSPortalGraph *apPortalGraph);
    bool GetHasSharedVisibleRoom(BSPortalGraphEntry *apEntry) const;
    unsigned int QWorldID() const;
    void SetWorldID(unsigned int auiWorldID);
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
    NiTPointerList<BSOcclusionShape *> &QOccluderList();
    NiTPointerList<BSPortal *> &QPortalList();
    const BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> &QRooms();
    void SetPortalNodeRoot(NiNode *apNode);
    NiNode *QPortalNodeRoot();
    void AddUnboundNode(NiNode *apNode);
    void RemoveUnboundNode(NiNode *apNode);
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> &QUnboundNodes();
    const BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> *QAlwaysRenderArray() const;
    unsigned int QWorldID() const;
    void SetWorldID(unsigned int auiWorldID);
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
};
