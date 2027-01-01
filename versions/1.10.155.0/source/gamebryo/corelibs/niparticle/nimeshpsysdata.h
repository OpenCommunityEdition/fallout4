#pragma once
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"

class NiAVObject;
class NiCloningProcess;
class NiMeshPSysData;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;
template <class T> class NiTObjectArray;

class NiMeshPSysData : public NiPSysData {
public:
    typedef NiTObjectArray<NiPointer<NiAVObject> > NiAVObjectArray;
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiMeshPSysData *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiMeshPSysData();
public:
    NiMeshPSysData(unsigned short usMaxNumParticles, bool bHasColors, bool bHasRotations, unsigned int uiPoolSize, unsigned int uiNumGenerations, bool bFillPoolsOnLoad);
    virtual ~NiMeshPSysData();
    virtual void RemoveParticle(unsigned short usParticle);
    virtual void ResolveAddedParticles();
    NiAVObject *GetMeshAt(unsigned short usIndex) const;
    bool GetFillPoolsOnLoad();
    void SetFillPoolsOnLoad(bool bFill);
    unsigned int GetDefaultPoolsSize();
    void SetDefaultPoolsSize(unsigned int);
    NiTObjectArray<NiPointer<NiAVObject> > *GetPool(unsigned int auiPool);
    NiNode *GetContainerNode() const;
    void SetMeshAt(unsigned short usIndex, NiAVObject *pkMesh);
    virtual void SetActiveVertexCount(unsigned short usActive);
    unsigned int GetNumGenerations();
    void SetNumGenerations(unsigned int uiNumGenerations);
    int GetPoolSize(unsigned int);
    void SetPoolSize(unsigned int, unsigned int);
    int GetPoolCount(unsigned int uiGeneration);
    bool IsPoolEmpty(unsigned int);
    void EmptyPool(unsigned int);
    void FillPool(unsigned int uiGeneration, NiAVObject *pkOriginal);
    void RemoveFromPool(unsigned int uiGeneration, NiPointer<NiAVObject> &aspAVObject);
    void AddToPool(unsigned int uiGeneration, NiPointer<NiAVObject> spObject);
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
    static const unsigned int DEFAULT_POOL_SIZE;
protected:
    NiPointer<NiNode> m_spParticleMeshes;
    bool m_bFillPoolsOnLoad;
    unsigned int m_uiDefaultPoolSize;
    NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject> > *> m_kPools;
};

#include "gamebryo/corelibs/niparticle/nimeshpsysdata.inl"
