#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bsocclusionplane.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSLight;
class BSMultiBoundRoom;
class BSPortal;
class BSPortalSharedNode;
class BSTArrayHeapAllocator;
class NiCloningProcess;
class NiCullingProcess;
class NiMatrix3;
class NiObject;
class NiPoint2;
class NiPoint3;
class NiRTTI;

class BSPortalSharedNode : public NiNode {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSPortalSharedNode *, NiCloningProcess &);
    BSPortalSharedNode(BSPortal * apPortal);
    virtual ~BSPortalSharedNode();
    virtual void OnVisible(NiCullingProcess & kCuller);
    const BSTArray<BSLight *, BSTArrayHeapAllocator> & QLights() const { return kLights; }
    BSTArray<BSLight *, BSTArrayHeapAllocator> & QLights() { return kLights; }
    BSPortal * QPortal() { return pPortal; }
    static const NiRTTI ms_RTTI;
protected:
    BSTArray<BSLight *, BSTArrayHeapAllocator> kLights;  // 0x140
    BSPortal * pPortal;  // 0x158
};

class BSPortal : public BSOcclusionPlane {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSPortal *, NiCloningProcess &);
    BSPortal(const NiPoint3 & arCenter, const NiPoint2 & arHalfExtents, const NiMatrix3 & arRotation);
    BSPortal();
    bool AnyRoomsVisible() const;
    BSMultiBoundRoom * QMultiBoundRoomLeft() const { return pMultiBoundRoom[0]; }
    BSMultiBoundRoom * QMultiBoundRoomRight() const { return pMultiBoundRoom[1]; }
    void SetMultiBoundRoomLeft(BSMultiBoundRoom * apRoom) { pMultiBoundRoom[0] = apRoom; }
    void SetMultiBoundRoomRight(BSMultiBoundRoom * apRoom) { pMultiBoundRoom[1] = apRoom; }
    void SetMultiBoundRooms(BSMultiBoundRoom *, BSMultiBoundRoom *);
    BSPortalSharedNode * QSharedGeometryNode();
    void SetSharedGeometryNode(BSPortalSharedNode * apNode);
    static const NiRTTI ms_RTTI;
protected:
    BSMultiBoundRoom * pMultiBoundRoom[2];  // 0x130
    NiPointer<BSPortalSharedNode> spSharedGeometry;  // 0x140
};
