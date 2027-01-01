#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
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

class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject *pkChild, bool bFirstAvail);
    virtual void InsertChildAt(unsigned int i, NiAVObject *pkChild);
    virtual void DetachChild(NiAVObject *pkChild);
    virtual void DetachChild(NiAVObject *pkChild, NiPointer<NiAVObject> &aspAVObject);
    virtual void DetachChildAt(unsigned int i);
    virtual void DetachChildAt(unsigned int i, NiPointer<NiAVObject> &aspAVObject);
    virtual void SetAt(unsigned int i, NiAVObject *pkChild);
    virtual void SetAt(unsigned int i, NiAVObject *pkChild, NiPointer<NiAVObject> &aspAVObject);
    virtual void UpdateUpwardPass(NiUpdateData &arData);
#ifdef BETAVERSION
    virtual bool IsCombined() { return false; }
#endif
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiNode *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiNode(unsigned int uiNumChildren = 0);
    virtual ~NiNode();
    unsigned int GetArrayCount() const;
    unsigned int GetChildCount() const;
    void DetachAllChildren();
    virtual void PerformOp(PerformOpFunc &arOperation);
    NiAVObject *GetAt(unsigned int i) const;
    NiAVObject *GetAtChecked(unsigned int i) const;
    unsigned int GetMaxSize() const { return m_kChildren.GetAllocatedSize(); }
    void SetGrowBy(unsigned int aSize) { m_kChildren.SetGrowBy(aSize); }
    unsigned int QGrowBy() const { return m_kChildren.GetGrowBy(); }
    void SetChildArraySize(unsigned int aiSize) { m_kChildren.SetSize(aiSize); }
    virtual NiAVObject *GetObjectByName(const BSFixedString &kName);
    virtual void UpdateControllers(NiUpdateData &arData);
    virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateRigidDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateTransformAndBounds(NiUpdateData &arData);
    virtual void UpdateTransforms(NiUpdateData &arData);
    virtual void OnVisible(NiCullingProcess &kCuller);
    static bool SameTopology(NiAVObject *pkObj0, NiAVObject *pkObj1);
    void RemoveAllChildren() {
        m_kChildren.RemoveAll();
        SetScenegraphChange();
    }
    void CompactChildArray();

    // Calls the functor for each child until it returns Stop.
    template <class Functor>
    BSContainer::ForEachResult ForEachChild(const Functor &aFunctor) const;

    virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool &bRigid);
    virtual void ProcessClone(NiCloningProcess &kCloning);
    virtual void AttachProperty(NiAlphaProperty *apProp);
    virtual const NiNode *IsNode() const { return this; }
    virtual NiNode *IsNode() { return this; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
protected:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    BSTAtomicValue<unsigned int> DirtyState;
    float fMeshLODFadeAmount;
};

#include "gamebryo/corelibs/nimain/ninode.inl"
