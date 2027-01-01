#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysBombModifier;
class NiPSysData;
class NiRTTI;
class NiStream;

class NiPSysBombModifier : public NiPSysModifier {
public:
    enum DecayType {
        NONE,
        LINEAR,
        EXPONENTIAL,
    };
    enum SymmType {
        SPHERICAL,
        CYLINDRICAL,
        PLANAR,
    };
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiPSysBombModifier * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    NiPSysBombModifier();
public:
    NiPSysBombModifier(const char * pcName, NiAVObject * pkBombObj, NiPoint3 kBombAxis, float fDecay, float fDeltaV, NiPSysBombModifier::DecayType eDecayType, NiPSysBombModifier::SymmType eSymmType);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    NiAVObject * GetBombObj() const;
    void SetBombObj(NiAVObject *);
    const NiPoint3 & GetBombAxis() const;
    void SetBombAxis(const NiPoint3 &);
    float GetDecay() const;
    void SetDecay(float);
    float GetDeltaV() const;
    void SetDeltaV(float);
    NiPSysBombModifier::DecayType GetDecayType() const;
    void SetDecayType(NiPSysBombModifier::DecayType);
    NiPSysBombModifier::SymmType GetSymmType() const;
    void SetSymmType(NiPSysBombModifier::SymmType);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    static const NiRTTI ms_RTTI;
protected:
    NiAVObject * m_pkBombObj;  // 0x30
    NiPoint3 m_kBombAxis;  // 0x38
    float m_fDecay;  // 0x44
    float m_fDeltaV;  // 0x48
    NiPSysBombModifier::DecayType m_eDecayType;  // 0x4c
    NiPSysBombModifier::SymmType m_eSymmType;  // 0x50
};
