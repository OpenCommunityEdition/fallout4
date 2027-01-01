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
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysGravityModifier *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysGravityModifier();
public:
    NiPSysGravityModifier(const char *pcName, NiAVObject *pkGravityObj, NiPoint3 kGravityAxis, float fDecay, float fStrength, ForceType eType, float fTurbulence, float fScale);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    NiAVObject *GetGravityObj() const { return m_pkGravityObj; }
    void SetGravityObj(NiAVObject *);
    const NiPoint3 &GetGravityAxis() const;
    void SetGravityAxis(const NiPoint3 &);
    float GetDecay() const;
    void SetDecay(float);
    float GetStrength() const { return m_fStrength; }
    void SetStrength(float fStrength) { m_fStrength = fStrength; }
    ForceType GetType() const;
    void SetType(ForceType);
    float GetTurbulence();
    void SetTurbulence(float);
    float GetTurbulenceScale();
    void SetTurbulenceScale(float);
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    bool GetWorldAligned() { return m_bWorldAligned; }
    void SetWorldAligned(bool);
    static const NiRTTI ms_RTTI;
protected:
    NiAVObject *m_pkGravityObj;
    NiPoint3 m_kGravityAxis;
    float m_fDecay;
    float m_fStrength;
    ForceType m_eType;
    float m_fTurbulence;
    float m_fScale;
    bool m_bWorldAligned;
};
