#pragma once
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPSysGrowFadeModifier;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiPSysGrowFadeModifier : public NiPSysModifier {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiPSysGrowFadeModifier * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    NiPSysGrowFadeModifier();
public:
    NiPSysGrowFadeModifier(const char * pcName, float fGrowTime, unsigned short usGrowGeneration, float fFadeTime, unsigned short usFadeGeneration, float fBaseScale);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    float GetGrowTime() const;
    void SetGrowTime(float);
    unsigned short GetGrowGeneration() const;
    void SetGrowGeneration(unsigned short);
    float GetFadeTime() const;
    void SetFadeTime(float);
    unsigned short GetFadeGeneration() const;
    void SetFadeGeneration(unsigned short);
    static const NiRTTI ms_RTTI;
protected:
    float m_fGrowTime;  // 0x30
    unsigned short m_usGrowGeneration;  // 0x34
    float m_fFadeTime;  // 0x38
    unsigned short m_usFadeGeneration;  // 0x3c
    float m_fBaseScale;  // 0x40
};
