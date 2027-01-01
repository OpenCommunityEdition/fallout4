#pragma once
#include "gamebryo/corelibs/nimain/ninode.h"

class BSClearZNode;
class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSClearZNode : public NiNode {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSClearZNode * pDest, NiCloningProcess & arCloneData);
    BSClearZNode();
    virtual ~BSClearZNode();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void SetFarClip(bool, float);
    void SetNearClip(bool, float);
    static const NiRTTI ms_RTTI;
protected:
    bool bChangeFarClip;  // 0x140
    bool bChangeNearClip;  // 0x141
    float fFarClip;  // 0x144
    float fNearClip;  // 0x148
};
