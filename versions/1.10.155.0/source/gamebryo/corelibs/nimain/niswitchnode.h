#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

class NiAVObject;
class NiCloningProcess;
class NiCullingProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiUpdateData;

class NiSwitchNode : public NiNode {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiSwitchNode *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    void SetField(unsigned short uVal, unsigned short uMask, unsigned short uPos) { m_uFlags.SetField(uVal, uMask, uPos); }
    unsigned short GetField(unsigned short uMask, unsigned short uPos) const { return m_uFlags.GetField(uMask, uPos); }
    void SetBit(bool bVal, unsigned short uMask) { m_uFlags.SetBit(bVal, uMask); }
    bool GetBit(unsigned short uMask) const { return m_uFlags.GetBit(uMask); }
public:
    NiSwitchNode();
    virtual void AttachChild(NiAVObject *pkChild, bool bFirstAvail);
    virtual void DetachChild(NiAVObject *pkChild, NiPointer<NiAVObject> &aspAVObject);
    virtual void DetachChild(NiAVObject *pkChild);
    virtual void DetachChildAt(unsigned int i, NiPointer<NiAVObject> &aspAVObject);
    virtual void DetachChildAt(unsigned int i);
    virtual void SetAt(unsigned int i, NiAVObject *pkChild, NiPointer<NiAVObject> &aspAVObject);
    virtual void SetAt(unsigned int i, NiAVObject *pkChild);
    virtual NiSwitchNode *IsSwitchNode() { return this; }
    NiAVObject *GetActiveChild() const;
    void SetIndex(int aIndex);
    int GetIndex() const { return m_iIndex; }
    void UpdateOnlyActiveChild(bool bUpdateOnlyActive);
    bool GetUpdateOnlyActiveChild() const;
    virtual void UpdateControllers(NiUpdateData &UpdateData);
    virtual void UpdateDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void OnVisible(NiCullingProcess &kCuller);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
protected:
    void SetUpdateControllers(bool bUpdateControllers);
    bool GetUpdateControllers() const;
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTFlags<unsigned short, NiSwitchNode> m_uFlags;
    int m_iIndex;
    float m_fSavedTime;
    unsigned int m_uiRevID;
    NiTPrimitiveArray<unsigned int> m_kChildRevID;

protected:
    enum {
        UPDATE_ONLY_ACTIVE_CHILD_MASK = 0x1,
        UPDATE_CONTROLLERS_MASK = 0x2,
    };
};

#include "gamebryo/corelibs/nimain/niswitchnode.inl"
