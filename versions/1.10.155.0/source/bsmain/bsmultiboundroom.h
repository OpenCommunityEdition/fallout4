#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/bsmultiboundshape.h"
#include "gamebryo/corelibs/nimain/nitpointerlist.h"

class BSLight;
class BSMultiBound;
class BSMultiBoundRoom;
class BSOcclusionShape;
class BSPortal;
class BSTArrayHeapAllocator;
class NiBound;
class NiCloningProcess;
class NiCullingProcess;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiUpdateData;
template <class T> class NiPointer;

class BSMultiBoundRoom : public BSMultiBoundNode {
public:
    typedef NiTPointerList<BSPortal *> PortalList;
    typedef NiTPointerList<BSOcclusionShape *> OccluderList;
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSMultiBoundRoom *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *pkObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pStrings);
#endif
    static NiObject *CreateObject();
    BSMultiBoundRoom();
    virtual ~BSMultiBoundRoom();
    virtual void OnVisible(NiCullingProcess &kCuller);
    void OnOrderedVisible(NiCullingProcess &);
    NiTPointerList<BSPortal *> &QPortalList() { return kPortalList; }
    virtual BSMultiBoundRoom *GetMultiBoundRoom();
    void AddOccluder(BSOcclusionShape *apOccluder);
    void RemoveOccluder(BSOcclusionShape *apOccluder);
    void RemoveAllOccluders();
    const NiTPointerList<BSOcclusionShape *> &GetOccluders() { return lOccluderList; }
    void AddJoinedMultiBound(BSMultiBound *apJoinedShape);
    virtual bool QPointWithin(const NiPoint3 &aPoint);
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const BSMultiBound &aTargetBound);
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const NiBound &aTargetBound);
    virtual void UpdateWorldBound();
    virtual void UpdateDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags);
    NiTPointerList<NiPointer<BSMultiBound> > &QJoinedMultiBoundList() { return kJoinedMultiBoundList; }
    const BSTArray<BSLight *, BSTArrayHeapAllocator> &QLights() const { return kLights; }
    BSTArray<BSLight *, BSTArrayHeapAllocator> &QLights() { return kLights; }
    void SetCullResult(BSMultiBoundShape::BSMBCullResult);
    void ResetCullResult();
    static const NiRTTI ms_RTTI;
protected:
    NiTPointerList<BSPortal *> kPortalList;
    NiTPointerList<BSOcclusionShape *> lOccluderList;
    NiTPointerList<NiPointer<BSMultiBound> > kJoinedMultiBoundList;
    BSTArray<BSLight *, BSTArrayHeapAllocator> kLights;
};
