#pragma once
#include <directxmath.h>
#include "bscore/bstarray.h"
#include "bsmain/bsinstancetrishape.h"
#include "bsmain/bsmultiboundaabb.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSIStream;
class BSMultiStreamInstanceTriShape;
class BSNonReentrantSpinLock;
class BSOStream;
class BSTArrayHeapAllocator;
class BSTriShape;
class NiCamera;
class NiCloningProcess;
class NiCullingProcess;
class NiObject;
class NiRTTI;

class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
    struct GroupHeader {
        NiPoint3 BoundCenter;
        NiPoint3 BoundExtent;
        unsigned int uiTriangleCount;
        unsigned int uiInstanceCount;
        unsigned int uiFloatsPerInstance;
    };
    struct InstanceGroup {
    private:
        InstanceGroup(const BSMultiStreamInstanceTriShape::InstanceGroup &);
        InstanceGroup();
    public:
        InstanceGroup(const NiPoint3 &arCenter, const NiPoint3 &arHalfExtends, bool abVisible, unsigned int auiNumTriangles, unsigned int auiInstanceCount, BSIStream *apfInstanceData, unsigned int auiFloatsPerInstance);
        InstanceGroup(const NiPoint3 &arCenter, const NiPoint3 &arHalfExtends, bool abVisible, unsigned int auiNumTriangles, unsigned int auiInstanceCount, unsigned short *apfInstanceData, unsigned int auiFloatsPerInstance);
        ~InstanceGroup();
    private:
        const BSMultiStreamInstanceTriShape::InstanceGroup & operator=(const BSMultiStreamInstanceTriShape::InstanceGroup &);
    public:
        BSMultiBoundAABB Bound;
        void *pVertexStream;
        unsigned int uiNumTriangles;
        unsigned int uiInstanceCount;
        bool bVisible;
        bool bHidden;
    };
    struct GroupAttachTask {
        GroupAttachTask(BSMultiStreamInstanceTriShape *apTriShape, BSMultiStreamInstanceTriShape::InstanceGroup *apInstanceGroup, BSTArray<unsigned int, BSTArrayHeapAllocator> *apHandles) :
            pTriShape(apTriShape),
            pGroup(apInstanceGroup),
            pHandles(apHandles) {
        }
        GroupAttachTask();
        BSMultiStreamInstanceTriShape *pTriShape;
        BSMultiStreamInstanceTriShape::InstanceGroup *pGroup;
        BSTArray<unsigned int, BSTArrayHeapAllocator> *pHandles;
    };
    typedef BSTArrayHeapAllocator ArrayAllocType;
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSMultiStreamInstanceTriShape *pkDest, NiCloningProcess &kCloning);
private:
    BSMultiStreamInstanceTriShape(const BSMultiStreamInstanceTriShape &);
public:
    BSMultiStreamInstanceTriShape(void *apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount, const unsigned int auiMaxInstances);
    BSMultiStreamInstanceTriShape(BSTriShape *apTriShape, const unsigned int auiMaxInstances);
    BSMultiStreamInstanceTriShape();
    virtual ~BSMultiStreamInstanceTriShape();
    virtual unsigned int GetRenderableTris(unsigned int auiLODMode);
    virtual void BeginAddingInstances(unsigned int auiFloatsPerInstance);
    virtual void AddInstances(unsigned int auiInstanceCount, unsigned short *apfInstanceData);
    virtual void DoneAddingInstances(BSTArray<unsigned int, BSTArrayHeapAllocator> &arHandles);
    virtual bool GetIsAddingInstances() const;
    unsigned int AddGroup(BSIStream *apIStream);
    virtual unsigned int AddGroup(unsigned int auiInstanceCount, unsigned short *apfInstanceData, unsigned int auiFloatsPerInstance, float afBoundRadius);
    unsigned int AddGroup(const BSMultiStreamInstanceTriShape::GroupHeader &arGroupHeader, unsigned short *apfInstanceData);
    void AddGroupQueued(BSIStream *apIStream, BSTArray<unsigned int, BSTArrayHeapAllocator> &arHandles);
    void AddGroupQueued(unsigned int auiInstanceCount, unsigned short *apfInstanceData, unsigned int auiFloatsPerInstance, BSTArray<unsigned int, BSTArrayHeapAllocator> &arHandles, float afBoundRadius);
    void AddGroupQueued(const BSMultiStreamInstanceTriShape::GroupHeader &arGroupHeader, unsigned short *apfInstanceData, BSTArray<unsigned int, BSTArrayHeapAllocator> &arHandles);
    virtual void RemoveGroup(unsigned int auiIndex);
    void SaveGroup(unsigned int auiIndex, BSOStream *apOStream, unsigned int auiFloatsPerInstance, bool abEndianSwap);
    unsigned int QGroupCount() const { return GroupsA.QSize(); }
    unsigned int QActiveGroupCount() const { return uiActiveGroupCount; }
    unsigned int QNumTrianglesPerInstance() const;
    unsigned int QCurrentGroupInstanceCount() const;
    unsigned int QCurrentGroupFloatPerInstance() const;
    unsigned short *QInstanceDataBuffer() const;
    virtual void OnVisible(NiCullingProcess &arCuller);
    bool CullGroups(const DirectX::XMFLOAT4 *apPlanes, const NiCamera *apCamera) const;
    unsigned int QGroupTriangleCount(unsigned int auiIndex) const { return GroupsA[auiIndex]->uiNumTriangles; }
    unsigned int GetVisibleGroupsTriangleCount() const;
    unsigned int QMaxInstancesPerGroup() const;
    static void ProcessGroupAttachQueue();
    static void RemoveFromGroupAttachQueue(BSTArray<unsigned int, BSTArrayHeapAllocator> *apTriShape);
    static void RemoveFromGroupAttachQueue(BSMultiStreamInstanceTriShape *apTriShape);
    void SetMaxFar(float afFar) { fMaxFar = afFar; }
    const BSMultiStreamInstanceTriShape::InstanceGroup *QGroup(unsigned int auiIndex) const { return GroupsA[auiIndex]; }
    void ShowGroup(unsigned int auiIndex, bool abShow) const {
        if (GroupsA[auiIndex])
            GroupsA[auiIndex]->bHidden = !abShow;
    }
private:
    const BSMultiStreamInstanceTriShape & operator=(const BSMultiStreamInstanceTriShape &);
public:
    static const NiRTTI ms_RTTI;
    static bool bQueuedGroupAttach;
protected:
    static BSNonReentrantSpinLock AddGroupLock;
    static BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator> GroupAttachQueue;
    BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup *, BSTArrayHeapAllocator> GroupsA;
    unsigned int uiNumTrianglesPerInstance;
    unsigned int uiMaxInstancesPerGroup;
    float fMaxFar;
    unsigned short *pfInstanceDataBuffer;
    unsigned int uiCurrentGroupInstanceCount;
    unsigned int uiCurrentGroupFloatsPerInstance;
    unsigned int uiActiveGroupCount;
};
