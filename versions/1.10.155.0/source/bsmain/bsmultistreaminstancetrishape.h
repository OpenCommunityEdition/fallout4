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
        NiPoint3 BoundCenter;  // 0x0
        NiPoint3 BoundExtent;  // 0xc
        unsigned int uiTriangleCount;  // 0x18
        unsigned int uiInstanceCount;  // 0x1c
        unsigned int uiFloatsPerInstance;  // 0x20
    };
    struct InstanceGroup {
    private:
        InstanceGroup(const BSMultiStreamInstanceTriShape::InstanceGroup &);
        InstanceGroup();
    public:
        InstanceGroup(const NiPoint3 & arCenter, const NiPoint3 & arHalfExtends, bool abVisible, unsigned int auiNumTriangles, unsigned int auiInstanceCount, BSIStream * apfInstanceData, unsigned int auiFloatsPerInstance);
        InstanceGroup(const NiPoint3 & arCenter, const NiPoint3 & arHalfExtends, bool abVisible, unsigned int auiNumTriangles, unsigned int auiInstanceCount, unsigned short * apfInstanceData, unsigned int auiFloatsPerInstance);
        ~InstanceGroup();
    private:
        const BSMultiStreamInstanceTriShape::InstanceGroup & operator=(const BSMultiStreamInstanceTriShape::InstanceGroup &);
    public:
        BSMultiBoundAABB Bound;  // 0x0
        void * pVertexStream;  // 0x40
        unsigned int uiNumTriangles;  // 0x48
        unsigned int uiInstanceCount;  // 0x4c
        bool bVisible;  // 0x50
        bool bHidden;  // 0x51
    };
    struct GroupAttachTask {
        GroupAttachTask(BSMultiStreamInstanceTriShape * apTriShape, BSMultiStreamInstanceTriShape::InstanceGroup * apInstanceGroup, BSTArray<unsigned int, BSTArrayHeapAllocator> * apHandles);
        GroupAttachTask();
        BSMultiStreamInstanceTriShape * pTriShape;  // 0x0
        BSMultiStreamInstanceTriShape::InstanceGroup * pGroup;  // 0x8
        BSTArray<unsigned int, BSTArrayHeapAllocator> * pHandles;  // 0x10
    };
    typedef BSTArrayHeapAllocator ArrayAllocType;
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSMultiStreamInstanceTriShape * pkDest, NiCloningProcess & kCloning);
private:
    BSMultiStreamInstanceTriShape(const BSMultiStreamInstanceTriShape &);
public:
    BSMultiStreamInstanceTriShape(void * apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount, const unsigned int auiMaxInstances);
    BSMultiStreamInstanceTriShape(BSTriShape * apTriShape, const unsigned int auiMaxInstances);
    BSMultiStreamInstanceTriShape();
    virtual ~BSMultiStreamInstanceTriShape();
    virtual unsigned int GetRenderableTris(unsigned int auiLODMode);
    virtual void BeginAddingInstances(unsigned int auiFloatsPerInstance);
    virtual void AddInstances(unsigned int auiInstanceCount, unsigned short * apfInstanceData);
    virtual void DoneAddingInstances(BSTArray<unsigned int, BSTArrayHeapAllocator> & arHandles);
    virtual bool GetIsAddingInstances() const;
    unsigned int AddGroup(BSIStream * apIStream);
    virtual unsigned int AddGroup(unsigned int auiInstanceCount, unsigned short * apfInstanceData, unsigned int auiFloatsPerInstance, float afBoundRadius);
    unsigned int AddGroup(const BSMultiStreamInstanceTriShape::GroupHeader & arGroupHeader, unsigned short * apfInstanceData);
    void AddGroupQueued(BSIStream * apIStream, BSTArray<unsigned int, BSTArrayHeapAllocator> & arHandles);
    void AddGroupQueued(unsigned int auiInstanceCount, unsigned short * apfInstanceData, unsigned int auiFloatsPerInstance, BSTArray<unsigned int, BSTArrayHeapAllocator> & arHandles, float afBoundRadius);
    void AddGroupQueued(const BSMultiStreamInstanceTriShape::GroupHeader & arGroupHeader, unsigned short * apfInstanceData, BSTArray<unsigned int, BSTArrayHeapAllocator> & arHandles);
    virtual void RemoveGroup(unsigned int auiIndex);
    void SaveGroup(unsigned int auiIndex, BSOStream * apOStream, unsigned int auiFloatsPerInstance, bool abEndianSwap);
    unsigned int QGroupCount() const;
    unsigned int QActiveGroupCount() const { return uiActiveGroupCount; }
    unsigned int QNumTrianglesPerInstance() const;
    unsigned int QCurrentGroupInstanceCount() const;
    unsigned int QCurrentGroupFloatPerInstance() const;
    unsigned short * QInstanceDataBuffer() const;
    virtual void OnVisible(NiCullingProcess & arCuller);
    bool CullGroups(const DirectX::XMFLOAT4 * apPlanes, const NiCamera * apCamera) const;
    unsigned int QGroupTriangleCount(unsigned int auiIndex) const;
    unsigned int GetVisibleGroupsTriangleCount() const;
    unsigned int QMaxInstancesPerGroup() const;
    static void ProcessGroupAttachQueue();
    static void RemoveFromGroupAttachQueue(BSTArray<unsigned int, BSTArrayHeapAllocator> * apTriShape);
    static void RemoveFromGroupAttachQueue(BSMultiStreamInstanceTriShape * apTriShape);
    void SetMaxFar(float afFar) { fMaxFar = afFar; }
    const BSMultiStreamInstanceTriShape::InstanceGroup * QGroup(unsigned int auiIndex) const;
    void ShowGroup(unsigned int auiIndex, bool abShow) const;
private:
    const BSMultiStreamInstanceTriShape & operator=(const BSMultiStreamInstanceTriShape &);
public:
    static const NiRTTI ms_RTTI;
    static bool bQueuedGroupAttach;
protected:
    static BSNonReentrantSpinLock AddGroupLock;
    static BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator> GroupAttachQueue;
    BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup *, BSTArrayHeapAllocator> GroupsA;  // 0x170
    unsigned int uiNumTrianglesPerInstance;  // 0x188
    unsigned int uiMaxInstancesPerGroup;  // 0x18c
    float fMaxFar;  // 0x190
    unsigned short * pfInstanceDataBuffer;  // 0x198
    unsigned int uiCurrentGroupInstanceCount;  // 0x1a0
    unsigned int uiCurrentGroupFloatsPerInstance;  // 0x1a4
    unsigned int uiActiveGroupCount;  // 0x1a8
};
