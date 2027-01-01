#pragma once
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"

class BSStripParticleSystem;
class NiCloningProcess;
class NiCullingProcess;
class NiObject;
class NiRTTI;
class NiStream;

class BSStripParticleSystem : public NiParticleSystem {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSStripParticleSystem *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    BSStripParticleSystem();
public:
    BSStripParticleSystem(unsigned short usMaxNumParticles, bool bHasColors, unsigned short usMaxNumSegments, float afStartCapSize, float afEndCapSize, bool abDoZPrePass, bool bWorldSpace);
    virtual void OnVisible(NiCullingProcess &kCuller);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
};
