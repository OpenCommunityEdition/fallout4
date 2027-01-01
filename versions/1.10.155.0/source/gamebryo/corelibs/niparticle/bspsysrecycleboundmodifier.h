#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class BSFixedString;
class BSPSysRecycleBoundModifier;
class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiRTTI;
class NiStream;

class BSPSysRecycleBoundModifier : public NiPSysModifier {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSPSysRecycleBoundModifier *apDest, NiCloningProcess &arCloning);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    static NiObject *CreateObject();
    BSPSysRecycleBoundModifier();
    virtual ~BSPSysRecycleBoundModifier();
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    void SetBoundObject(NiAVObject *apBound);
    void SetBoundOffset(const NiPoint3 &);
    void SetBoundExtents(const NiPoint3 &);
    virtual void ProcessClone(NiCloningProcess &arCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
    static const BSFixedString ModifierTagS;
private:
    NiPoint3 BoundOffset;
    NiPoint3 BoundExtents;
    NiPointer<NiAVObject> spBound;
};
