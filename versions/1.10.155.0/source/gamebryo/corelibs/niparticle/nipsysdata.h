#pragma once
#include "gamebryo/corelibs/nimain/niparticlesdata.h"

class NiCloningProcess;
class NiObject;
class NiPSysData;
class NiParticleInfo;
class NiRTTI;
class NiStream;

class NiPSysData : public NiParticlesData {
public:
    virtual unsigned short AddParticle();
    virtual void ResolveAddedParticles();
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysData *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysData();
public:
    NiPSysData(unsigned short, bool, bool);
    virtual ~NiPSysData();
    const NiParticleInfo *GetParticleInfo() const;
    NiParticleInfo *GetParticleInfo();
    void Replace(NiParticleInfo *pkParticleInfo);
    const float *GetRotationSpeeds() const;
    float *GetRotationSpeeds();
    void ReplaceRotationSpeeds(float *pfRotationSpeeds);
    virtual void RemoveParticle(unsigned short usParticle);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void ClearAllParticles();
    unsigned short GetMaxNumParticles() const { return m_usVertices; }
    unsigned short GetNumParticles() const { return m_usActive; }
    void SetData(NiParticleInfo *);
    void SetRotationSpeedsData(float *);
    static const NiRTTI ms_RTTI;
    static const unsigned short INVALID_PARTICLE = 0xffff;
protected:
    NiParticleInfo *m_pkParticleInfo;
    float *m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

#include "gamebryo/corelibs/niparticle/nipsysdata.inl"
