#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"

class NiBlendInterpolator;
class NiBoolInterpolator;
class NiCloningProcess;
class NiFloatInterpolator;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiPSysEmitterCtlr;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiPSysEmitterCtlr : public NiPSysModifierCtlr {
protected:
    virtual void SetTargetData();
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiPSysEmitterCtlr * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    NiPSysEmitterCtlr();
public:
    NiPSysEmitterCtlr(const char * pcModifierName);
    virtual void Stop();
    virtual void Update(NiUpdateData & UpdateData);
    NiFloatInterpolator * GetBirthRateInterpolator() const;
    NiBoolInterpolator * GetEmitterActiveInterpolator() const;
    void SetBirthRateInterpolator(NiFloatInterpolator *);
    void SetEmitterActiveInterpolator(NiBoolInterpolator *);
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    virtual void ResetTimeExtrema();
    virtual unsigned short GetInterpolatorCount() const;
    virtual const char * GetInterpolatorID(unsigned short usIndex);
    virtual unsigned short GetInterpolatorIndex(const char * pcID) const;
    virtual NiInterpolator * GetInterpolator(unsigned short usIndex) const;
    virtual void SetInterpolator(NiInterpolator * pkInterpolator, unsigned short usIndex);
    virtual NiInterpolator * CreatePoseInterpolator(unsigned short usIndex);
    virtual void SynchronizePoseInterpolator(NiInterpolator *, unsigned short);
    virtual NiBlendInterpolator * CreateBlendInterpolator(unsigned short, bool, bool, float, unsigned char) const;
    virtual void ProcessClone(NiCloningProcess & kCloning);
    static unsigned short QLimitParticles();
    static void SetParticlesLimit(unsigned short asLimit);
protected:
    virtual bool InterpolatorIsCorrectType(NiInterpolator * pkInterp, unsigned short usIndex) const;
    virtual bool InterpTargetIsCorrectType(NiObjectNET * pkTarget) const;
    virtual bool TargetIsRequiredType() const;
    void EmitParticles(float fTime, float fCurTime, float fLastTime, float fEmitStart, float fEmitStop, float fBirthRate);
public:
    static const NiRTTI ms_RTTI;
protected:
    static const char * ms_pcBirthRate;
    static const char * ms_pcEmitterActive;
    static unsigned short sLimitParticlesS;
    NiPointer<NiInterpolator> m_spEmitterActiveInterpolator;  // 0x60
    NiInterpolator * m_pkLastBirthRateInterpolator;  // 0x68
    float m_fLastScaledTime;  // 0x70
    float fFracParticle;  // 0x74
    bool m_bLastActive;  // 0x78
};
