#pragma once
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiAVObject;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;

class NiParticleMeshesData : public NiParticlesData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiParticleMeshesData();
    virtual ~NiParticleMeshesData();
    NiAVObject *GetMeshAt(unsigned int) const;
    void SetMeshAt(unsigned short usIndex, NiAVObject *pkMesh);
    virtual void SetActiveVertexCount(unsigned short usActive);
    virtual void RemoveParticle(unsigned short usParticle);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    NiNode *GetContainerNode() const;
    void UpdateParticles();
    static const NiRTTI ms_RTTI;
protected:
    NiPointer<NiNode> m_spParticleMeshes;
};

#include "gamebryo/corelibs/nimain/niparticlemeshesdata.inl"
