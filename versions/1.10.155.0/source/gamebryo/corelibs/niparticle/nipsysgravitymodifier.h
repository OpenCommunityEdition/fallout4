#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPSysGravityModifier;
class NiRTTI;
class NiStream;

class NiPSysGravityModifier : public NiPSysModifier {
public:
    enum ForceType {
        FORCE_PLANAR,
        FORCE_SPHERICAL,
    };
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiPSysGravityModifier * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    NiPSysGravityModifier();
public:
    NiPSysGravityModifier(const char * pcName, NiAVObject * pkGravityObj, NiPoint3 kGravityAxis, float fDecay, float fStrength, NiPSysGravityModifier::ForceType eType, float fTurbulence, float fScale);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    NiAVObject * GetGravityObj() const;
    void SetGravityObj(NiAVObject *);
    const NiPoint3 & GetGravityAxis() const;
    void SetGravityAxis(const NiPoint3 &);
    float GetDecay() const;
    void SetDecay(float);
    float GetStrength() const;
    void SetStrength(float fStrength);
    NiPSysGravityModifier::ForceType GetType() const;
    void SetType(NiPSysGravityModifier::ForceType);
    float GetTurbulence();
    void SetTurbulence(float);
    float GetTurbulenceScale();
    void SetTurbulenceScale(float);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    bool GetWorldAligned();
    void SetWorldAligned(bool);
    static const NiRTTI ms_RTTI;
protected:
    NiAVObject * m_pkGravityObj;  // 0x30
    NiPoint3 m_kGravityAxis;  // 0x38
    float m_fDecay;  // 0x44
    float m_fStrength;  // 0x48
    NiPSysGravityModifier::ForceType m_eType;  // 0x4c
    float m_fTurbulence;  // 0x50
    float m_fScale;  // 0x54
    bool m_bWorldAligned;  // 0x58
};
