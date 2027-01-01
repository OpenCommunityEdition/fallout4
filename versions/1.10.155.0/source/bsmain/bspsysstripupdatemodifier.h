#pragma once
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class BSPSysStripUpdateModifier;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPoint3;
class NiRTTI;
class NiStream;

class BSPSysStripUpdateModifier : public NiPSysModifier {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSPSysStripUpdateModifier *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static NiObject *CreateObject();
protected:
    BSPSysStripUpdateModifier();
public:
    BSPSysStripUpdateModifier(const char *apName, float afUpdateDeltaTime);
    virtual ~BSPSysStripUpdateModifier();
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    virtual void Initialize(NiPSysData *, unsigned short, NiPoint3 *);
    static const NiRTTI ms_RTTI;
protected:
    float fUpdateDeltaTime;
};
