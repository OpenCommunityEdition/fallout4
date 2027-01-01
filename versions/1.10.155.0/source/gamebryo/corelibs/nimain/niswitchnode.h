#pragma once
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
template <class T> class NiPointer;

class NiSwitchNode : public NiNode {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiSwitchNode * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    void SetField(unsigned short, unsigned short, unsigned short);
    unsigned short GetField(unsigned short, unsigned short) const;
    void SetBit(bool bVal, unsigned short uMask);
    bool GetBit(unsigned short uMask) const;
public:
    NiSwitchNode();
    virtual void AttachChild(NiAVObject * pkChild, bool bFirstAvail);
    virtual void DetachChild(NiAVObject * pkChild, NiPointer<NiAVObject> & aspAVObject);
    virtual void DetachChild(NiAVObject * pkChild);
    virtual void DetachChildAt(unsigned int i, NiPointer<NiAVObject> & aspAVObject);
    virtual void DetachChildAt(unsigned int i);
    virtual void SetAt(unsigned int i, NiAVObject * pkChild, NiPointer<NiAVObject> & aspAVObject);
    virtual void SetAt(unsigned int i, NiAVObject * pkChild);
    virtual NiSwitchNode * IsSwitchNode();
    NiAVObject * GetActiveChild() const;
    void SetIndex(int aIndex);
    int GetIndex() const;
    void UpdateOnlyActiveChild(bool bUpdateOnlyActive);
    bool GetUpdateOnlyActiveChild() const;
    virtual void UpdateControllers(NiUpdateData & UpdateData);
    virtual void UpdateDownwardPass(NiUpdateData & UpdateData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData & UpdateData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData & UpdateData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void OnVisible(NiCullingProcess & kCuller);
protected:
    void SetUpdateControllers(bool bUpdateControllers);
    bool GetUpdateControllers() const;
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTFlags<unsigned short, NiSwitchNode> m_uFlags;  // 0x140
    int m_iIndex;  // 0x144
    float m_fSavedTime;  // 0x148
    unsigned int m_uiRevID;  // 0x14c
    NiTPrimitiveArray<unsigned int> m_kChildRevID;  // 0x150
};
