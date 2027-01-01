#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class BSPSysScaleModifier;
class BSTableCurve;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPoint3;
class NiRTTI;
class NiStream;

class BSPSysScaleModifier : public NiPSysModifier {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSPSysScaleModifier *pkDest, NiCloningProcess &kCloning);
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
    BSPSysScaleModifier();
public:
    BSPSysScaleModifier(const char *pcName, BSTableCurve *apTableCurve);
    virtual ~BSPSysScaleModifier();
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    static const NiRTTI ms_RTTI;
protected:
    NiPointer<BSTableCurve> spTableCurve;
};
