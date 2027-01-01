#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class NiCloningProcess;
class NiObject;
class NiPSysData;
class NiPSysEmitter;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiPSysEmitter : public NiPSysModifier {
public:
    virtual void EmitParticles(float fTime, unsigned int uiNumParticles, const float * pfAges);
    virtual void ComputeInitialPositionAndVelocity(NiPoint3 &, NiPoint3 &) = 0;
protected:
    virtual float QEmitRateMultiplier();
    virtual float QRadiusMultiplier();
public:
    virtual const NiRTTI * GetRTTI() const;
    void CopyMembers(NiPSysEmitter * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    float GetSpeed() const;
    void SetSpeed(float fSpeed);
    float GetSpeedVar() const;
    void SetSpeedVar(float);
    float GetDeclination() const;
    void SetDeclination(float fDeclination);
    float GetDeclinationVar() const;
    void SetDeclinationVar(float fDeclinationVar);
    float GetPlanarAngle() const;
    void SetPlanarAngle(float fPlanarAngle);
    float GetPlanarAngleVar() const;
    void SetPlanarAngleVar(float fPlanarAngleVar);
    NiColorA GetInitialColor() const;
    void SetInitialColor(const NiColorA &);
    float GetInitialRadius() const;
    void SetInitialRadius(float fInitialRadius);
    float GetRadiusVar() const;
    void SetRadiusVar(float);
    float GetLifeSpan() const;
    void SetLifeSpan(float fLifeSpan);
    float GetLifeSpanVar() const;
    void SetLifeSpanVar(float);
    float GetScale() const;
    void SetScale(float fScale);
protected:
    NiPSysEmitter();
    NiPSysEmitter(const char * pcName, unsigned int uiOrder, float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);
public:
    static const NiRTTI ms_RTTI;
protected:
    float fEmissionRemainder;  // 0x30
    float m_fSpeed;  // 0x34
    float m_fSpeedVar;  // 0x38
    float m_fDeclination;  // 0x3c
    float m_fDeclinationVar;  // 0x40
    float m_fPlanarAngle;  // 0x44
    float m_fPlanarAngleVar;  // 0x48
    NiColorA m_kInitialColor;  // 0x4c
    float m_fInitialRadius;  // 0x5c
    float m_fRadiusVar;  // 0x60
    float m_fLifeSpan;  // 0x64
    float m_fLifeSpanVar;  // 0x68
    float m_fScale;  // 0x6c
};
