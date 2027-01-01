#pragma once
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"

class NiCloningProcess;
class NiCullingProcess;
class NiMeshParticleSystem;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiMeshParticleSystem : public NiParticleSystem {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiMeshParticleSystem *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiMeshParticleSystem();
public:
    NiMeshParticleSystem(unsigned short usMaxNumParticles, bool bHasColors, bool bHasRotations, bool bWorldSpace, unsigned int uiPoolSize, unsigned int uiNumGenerations, bool bFillPoolsOnLoad);
    virtual void UpdateDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags);
    virtual void OnVisible(NiCullingProcess &kCuller);
    virtual void SetSelectiveUpdateFlags(bool &, bool, bool &);
protected:
    virtual void UpdateWorldData(NiUpdateData *apData);
    virtual void UpdateWorldBound();
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
protected:
    float m_fTime;
    bool m_bUpdateControllers;
};
