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
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiPSysRotationModifier * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    NiPSysRotationModifier();
public:
    NiPSysRotationModifier(const char * pcName, float fInitialRotSpeed, float fInitialRotSpeedVar, bool bRandomRotSpeedSign, float fInitialRotAngle, float fInitialRotAngleVar, bool bRandomInitialAxis, NiPoint3 kInitialAxis);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    virtual void Initialize(NiPSysData *, unsigned short, NiPoint3 *);
    float GetInitialRotSpeed() const;
    void SetInitialRotSpeed(float fInitialRotSpeed);
    float GetInitialRotSpeedVar() const;
    void SetInitialRotSpeedVar(float fInitialRotSpeedVar);
    bool GetRandomRotSpeedSign() const;
    void SetRandomRotSpeedSign(bool);
    float GetInitialRotAngle() const;
    void SetInitialRotAngle(float fInitialRotAngle);
    float GetInitialRotAngleVar() const;
    void SetInitialRotAngleVar(float fInitialRotAngleVar);
    bool GetRandomInitialAxis() const;
    void SetRandomInitialAxis(bool);
    const NiPoint3 & GetInitialAxis() const;
    void SetInitialAxis(const NiPoint3 &);
    virtual void PostLinkObject(NiStream & kStream);
    static const NiRTTI ms_RTTI;
protected:
    float m_fInitialRotSpeed;  // 0x30
    float m_fInitialRotSpeedVar;  // 0x34
    float m_fInitialRotAngle;  // 0x38
    float m_fInitialRotAngleVar;  // 0x3c
    NiPoint3 m_kInitialAxis;  // 0x40
    bool m_bRandomInitialAxis;  // 0x4c
    bool m_bRandomRotSpeedSign;  // 0x4d
};
