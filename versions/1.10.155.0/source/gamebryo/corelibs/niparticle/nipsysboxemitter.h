#pragma once
#include "gamebryo/corelibs/niparticle/nipsysvolumeemitter.h"

class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysBoxEmitter;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiTransform;

class NiPSysBoxEmitter : public NiPSysVolumeEmitter {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysBoxEmitter *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysBoxEmitter();
public:
    NiPSysBoxEmitter(const char *pcName, NiAVObject *pkEmitterObj, float fEmitterWidth, float fEmitterHeight, float fEmitterDepth, float fSpeed, float fSpeedVar, float fDeclination, float fDeclinationVar, float fPlanarAngle, float fPlanarAngleVar, NiColorA kInitialColor, float fInitialRadius, float fLifeSpan, float fLifeSpanVar, float fRadiusVar);
    float GetEmitterWidth() const;
    void SetEmitterWidth(float);
    float GetEmitterHeight() const;
    void SetEmitterHeight(float);
    float GetEmitterDepth() const;
    void SetEmitterDepth(float);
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
    float m_fEmitterWidth;
    float m_fEmitterHeight;
    float m_fEmitterDepth;
};
