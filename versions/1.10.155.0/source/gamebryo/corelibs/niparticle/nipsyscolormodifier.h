#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nianimation/nicolordata.h"
#include "gamebryo/corelibs/nianimation/nicolorkey.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class NiCloningProcess;
class NiColorA;
class NiColorData;
class NiObject;
class NiPSysColorModifier;
class NiPSysData;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiPSysColorModifier : public NiPSysModifier {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysColorModifier *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysColorModifier();
public:
    NiPSysColorModifier(const char *pcName, NiColorData *pkColorData);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    NiColorData *GetColorData() const;
    void SetColorData(NiColorData *pkColorData);
    void ResetKeyTimeExtrema();
    static const NiRTTI ms_RTTI;
protected:
    NiPointer<NiColorData> m_spColorData;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
};

#include "gamebryo/corelibs/niparticle/nipsyscolormodifier.inl"
