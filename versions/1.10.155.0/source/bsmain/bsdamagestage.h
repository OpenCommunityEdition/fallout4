#pragma once
#include "bsmain/bsrangenode.h"

class BSDamageStage;
class NiCloningProcess;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class BSDamageStage : public BSRangeNode {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    void CopyMembers(BSDamageStage *pDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    static NiObject *CreateObject();
    BSDamageStage(NiNode *);
    BSDamageStage() {}
    virtual void UpdateDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags);
    static const NiRTTI ms_RTTI;
};
