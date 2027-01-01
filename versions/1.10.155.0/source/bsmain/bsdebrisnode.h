#pragma once
#include "bsmain/bsrangenode.h"

class BSDebrisNode;
class NiCloningProcess;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;

class BSDebrisNode : public BSRangeNode {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    void CopyMembers(BSDebrisNode *pDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    static NiObject *CreateObject();
    BSDebrisNode(NiNode *);
    BSDebrisNode() {}
    static const NiRTTI ms_RTTI;
};
