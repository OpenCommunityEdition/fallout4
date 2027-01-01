#pragma once
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPSysMeshUpdateModifier;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiPSysMeshUpdateModifier : public NiPSysModifier {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysMeshUpdateModifier *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysMeshUpdateModifier();
public:
    NiPSysMeshUpdateModifier(const char *pcName);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    virtual void Initialize(NiPSysData *, unsigned short, NiPoint3 *);
    NiAVObject *GetMeshAt(unsigned int uiIndex) const;
    void SetMeshAt(unsigned int uiIndex, NiAVObject *pkMesh, NiPointer<NiAVObject> &aspAVObject);
    unsigned int GetMeshCount() const;
    virtual void ProcessClone(NiCloningProcess &kCloning);
    virtual void PostLinkObject(NiStream &kStream);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
protected:
    NiTObjectArray<NiPointer<NiAVObject> > m_kMeshes;
};

#include "gamebryo/corelibs/niparticle/nipsysmeshupdatemodifier.inl"
