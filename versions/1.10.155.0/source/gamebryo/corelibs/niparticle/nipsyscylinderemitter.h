#pragma once
#include "gamebryo/corelibs/niparticle/nipsysvolumeemitter.h"

class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysCylinderEmitter;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiTransform;

class NiPSysCylinderEmitter : public NiPSysVolumeEmitter {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysCylinderEmitter *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysCylinderEmitter();
public:
    NiPSysCylinderEmitter(const char *pcName, NiAVObject *pkEmitterObj, float fEmitterRadius, float fEmitterHeight, float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);
    float GetEmitterRadius() const;
    void SetEmitterRadius(float);
    float GetEmitterHeight() const { return m_fEmitterHeight; }
    void SetEmitterHeight(float fEmitterHeight) { m_fEmitterHeight = fEmitterHeight; }
    virtual void ProcessClone(NiCloningProcess &kCloning);
protected:
    virtual void ComputeVolumeInitialPositionAndVelocity(NiTransform &kEmitterToPSys, NiPoint3 &kPosition, NiPoint3 &kVelocity);
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
protected:
    float m_fEmitterRadius;
    float m_fEmitterHeight;
};
