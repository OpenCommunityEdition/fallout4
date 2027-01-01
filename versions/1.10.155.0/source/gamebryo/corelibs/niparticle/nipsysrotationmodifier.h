#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPSysRotationModifier;
class NiRTTI;
class NiStream;

class NiPSysRotationModifier : public NiPSysModifier {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysRotationModifier *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysRotationModifier();
public:
    NiPSysRotationModifier(const char *pcName, float fInitialRotSpeed, float fInitialRotSpeedVar, bool bRandomRotSpeedSign, float fInitialRotAngle, float fInitialRotAngleVar, bool bRandomInitialAxis, NiPoint3 kInitialAxis);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    virtual void Initialize(NiPSysData *, unsigned short, NiPoint3 *);
    float GetInitialRotSpeed() const { return m_fInitialRotSpeed; }
    void SetInitialRotSpeed(float fInitialRotSpeed) { m_fInitialRotSpeed = fInitialRotSpeed; }
    float GetInitialRotSpeedVar() const { return m_fInitialRotSpeedVar; }
    void SetInitialRotSpeedVar(float fInitialRotSpeedVar) { m_fInitialRotSpeedVar = fInitialRotSpeedVar; }
    bool GetRandomRotSpeedSign() const;
    void SetRandomRotSpeedSign(bool);
    float GetInitialRotAngle() const { return m_fInitialRotAngle; }
    void SetInitialRotAngle(float fInitialRotAngle) { m_fInitialRotAngle = fInitialRotAngle; }
    float GetInitialRotAngleVar() const { return m_fInitialRotAngleVar; }
    void SetInitialRotAngleVar(float fInitialRotAngleVar) { m_fInitialRotAngleVar = fInitialRotAngleVar; }
    bool GetRandomInitialAxis() const;
    void SetRandomInitialAxis(bool);
    const NiPoint3 &GetInitialAxis() const;
    void SetInitialAxis(const NiPoint3 &);
    virtual void PostLinkObject(NiStream &kStream);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
protected:
    float m_fInitialRotSpeed;
    float m_fInitialRotSpeedVar;
    float m_fInitialRotAngle;
    float m_fInitialRotAngleVar;
    NiPoint3 m_kInitialAxis;
    bool m_bRandomInitialAxis;
    bool m_bRandomRotSpeedSign;
};
