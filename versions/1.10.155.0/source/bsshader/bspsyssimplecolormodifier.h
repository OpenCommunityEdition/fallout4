#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class BSPSysSimpleColorModifier;
class NiCloningProcess;
class NiObject;
class NiPSysData;
class NiParticleSystem;
class NiPoint3;
class NiRTTI;
class NiStream;

class BSPSysSimpleColorModifier : public NiPSysModifier {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSPSysSimpleColorModifier * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    BSPSysSimpleColorModifier();
public:
    BSPSysSimpleColorModifier(const char * pcName, NiColorA & akColor1, NiColorA & akColor2, NiColorA & akColor3, float afFadeInPct, float afFadeOutPct, float afColor1EndPct, float afColor2StartPct, float afColor2EndPct, float afColor3StartPct);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    void SetColor1(const NiColorA &);
    const NiColorA & GetColor1() const;
    void SetColor2(const NiColorA &);
    const NiColorA & GetColor2() const;
    void SetColor3(const NiColorA &);
    const NiColorA & GetColor3() const;
    void SetFadeInPct(float);
    float GetFadeInPct() const;
    void SetFadeOutPct(float);
    float GetFadeOutPct() const;
    void SetColor1EndPct(float);
    float GetColor1EndPct() const;
    void SetColor2StartPct(float);
    float GetColor2StartPct() const;
    void SetColor2EndPct(float);
    float GetColor2EndPct() const;
    void SetColor3StartPct(float);
    float GetColor3StartPct() const;
    virtual void SetSystemPointer(NiParticleSystem * apTarget);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
protected:
    void EnsureUniqueMaterials();
public:
    static const NiRTTI ms_RTTI;
protected:
    NiColorA kColor1;  // 0x30
    NiColorA kColor2;  // 0x40
    NiColorA kColor3;  // 0x50
    float fFadeInPct;  // 0x60
    float fFadeOutPct;  // 0x64
    float fColor1EndPct;  // 0x68
    float fColor2StartPct;  // 0x6c
    float fColor2EndPct;  // 0x70
    float fColor3StartPct;  // 0x74
    bool bSetupSystem;  // 0x78
};
