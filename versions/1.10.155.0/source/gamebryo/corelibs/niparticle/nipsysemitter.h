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
    virtual void EmitParticles(float fTime, unsigned int uiNumParticles, const float *pfAges);
    virtual void ComputeInitialPositionAndVelocity(NiPoint3 &, NiPoint3 &) = 0;
protected:
    virtual float QEmitRateMultiplier() { return 1.0f; }
    virtual float QRadiusMultiplier() { return 1.0f; }
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiPSysEmitter *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    float GetSpeed() const { return m_fSpeed; }
    void SetSpeed(float fSpeed) { m_fSpeed = fSpeed; }
    float GetSpeedVar() const;
    void SetSpeedVar(float);
    float GetDeclination() const { return m_fDeclination; }
    void SetDeclination(float fDeclination) { m_fDeclination = fDeclination; }
    float GetDeclinationVar() const { return m_fDeclinationVar; }
    void SetDeclinationVar(float fDeclinationVar) { m_fDeclinationVar = fDeclinationVar; }
    float GetPlanarAngle() const { return m_fPlanarAngle; }
    void SetPlanarAngle(float fPlanarAngle) { m_fPlanarAngle = fPlanarAngle; }
    float GetPlanarAngleVar() const { return m_fPlanarAngleVar; }
    void SetPlanarAngleVar(float fPlanarAngleVar) { m_fPlanarAngleVar = fPlanarAngleVar; }
    NiColorA GetInitialColor() const;
    void SetInitialColor(const NiColorA &);
    float GetInitialRadius() const { return m_fInitialRadius; }
    void SetInitialRadius(float fInitialRadius) { m_fInitialRadius = fInitialRadius; }
    float GetRadiusVar() const;
    void SetRadiusVar(float);
    float GetLifeSpan() const { return m_fLifeSpan; }
    void SetLifeSpan(float fLifeSpan) { m_fLifeSpan = fLifeSpan; }
    float GetLifeSpanVar() const;
    void SetLifeSpanVar(float);
    float GetScale() const { return m_fScale; }
    void SetScale(float fScale) { m_fScale = fScale; }
protected:
    NiPSysEmitter();
    NiPSysEmitter(const char *pcName, unsigned int uiOrder, float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);
public:
    static const NiRTTI ms_RTTI;
protected:
    float fEmissionRemainder;
    float m_fSpeed;
    float m_fSpeedVar;
    float m_fDeclination;
    float m_fDeclinationVar;
    float m_fPlanarAngle;
    float m_fPlanarAngleVar;
    NiColorA m_kInitialColor;
    float m_fInitialRadius;
    float m_fRadiusVar;
    float m_fLifeSpan;
    float m_fLifeSpanVar;
    float m_fScale;
};
