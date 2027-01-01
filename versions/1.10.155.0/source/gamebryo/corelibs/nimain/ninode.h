#pragma once
#include "bscore/bscoremath.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

class BSFixedString;
class NiAlphaProperty;
class NiCloningProcess;
class NiCullingProcess;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;
class PerformOpFunc;
template <class T> class NiPointer;

class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject * pkChild, bool bFirstAvail);
    virtual void InsertChildAt(unsigned int i, NiAVObject * pkChild);
    virtual void DetachChild(NiAVObject * pkChild);
    virtual void DetachChild(NiAVObject * pkChild, NiPointer<NiAVObject> & aspAVObject);
    virtual void DetachChildAt(unsigned int i);
    virtual void DetachChildAt(unsigned int i, NiPointer<NiAVObject> & aspAVObject);
    virtual void SetAt(unsigned int i, NiAVObject * pkChild);
    virtual void SetAt(unsigned int i, NiAVObject * pkChild, NiPointer<NiAVObject> & aspAVObject);
    virtual void UpdateUpwardPass(NiUpdateData & arData);
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiNode * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    NiNode(unsigned int uiNumChildren);
    virtual ~NiNode();
    unsigned int GetArrayCount() const;
    unsigned int GetChildCount() const;
    void DetachAllChildren();
    virtual void PerformOp(PerformOpFunc & arOperation);
    NiAVObject * GetAt(unsigned int i) const;
    NiAVObject * GetAtChecked(unsigned int i) const;
    unsigned int GetMaxSize() const;
    void SetGrowBy(unsigned int aSize);
    unsigned int QGrowBy() const;
    void SetChildArraySize(unsigned int aiSize);
    virtual NiAVObject * GetObjectByName(const BSFixedString & kName);
    virtual void UpdateControllers(NiUpdateData & arData);
    virtual void UpdateDownwardPass(NiUpdateData & arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData & arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateRigidDownwardPass(NiUpdateData & arData, unsigned int uFlags);
    virtual void UpdateTransformAndBounds(NiUpdateData & arData);
    virtual void UpdateTransforms(NiUpdateData & arData);
    virtual void OnVisible(NiCullingProcess & kCuller);
    static bool SameTopology(NiAVObject * pkObj0, NiAVObject * pkObj1);
    void RemoveAllChildren();
    void CompactChildArray();
    virtual void SetSelectiveUpdateFlags(bool & bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool & bRigid);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    virtual void AttachProperty(NiAlphaProperty * apProp);
    virtual const NiNode * IsNode() const;
    virtual NiNode * IsNode();
    static const NiRTTI ms_RTTI;
protected:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 0x120
    BSTAtomicValue<unsigned int> DirtyState;  // 0x138
    float fMeshLODFadeAmount;  // 0x13c
};
