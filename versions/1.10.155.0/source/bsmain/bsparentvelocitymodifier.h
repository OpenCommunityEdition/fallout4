#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class BSParentVelocityModifier;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiRTTI;
class NiStream;

class BSParentVelocityModifier : public NiPSysModifier {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(BSParentVelocityModifier *apDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    static NiObject *CreateObject();
    BSParentVelocityModifier(const char *pcName);
    BSParentVelocityModifier();
    void SetPercentage(float afDamping) { fDamping = afDamping; }
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    virtual void Initialize(NiPSysData *apData, unsigned short aiNewParticle, NiPoint3 *apVerts);
    virtual void HandleReset();
    static const NiRTTI ms_RTTI;
    static const char *pName;
    float fLastTimeDelta;
    float fTimeLast;
    float fDamping;
    NiPoint3 pntLast;
    NiPoint3 velLast;
};
