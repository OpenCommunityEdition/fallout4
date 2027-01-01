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
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysBombModifier *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysBombModifier();
public:
    NiPSysBombModifier(const char *pcName, NiAVObject *pkBombObj, NiPoint3 kBombAxis, float fDecay, float fDeltaV, DecayType eDecayType, SymmType eSymmType);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    NiAVObject *GetBombObj() const;
    void SetBombObj(NiAVObject *);
    const NiPoint3 &GetBombAxis() const;
    void SetBombAxis(const NiPoint3 &);
    float GetDecay() const;
    void SetDecay(float);
    float GetDeltaV() const;
    void SetDeltaV(float);
    DecayType GetDecayType() const;
    void SetDecayType(DecayType);
    SymmType GetSymmType() const;
    void SetSymmType(SymmType);
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
protected:
    NiAVObject *m_pkBombObj;
    NiPoint3 m_kBombAxis;
    float m_fDecay;
    float m_fDeltaV;
    DecayType m_eDecayType;
    SymmType m_eSymmType;
};
