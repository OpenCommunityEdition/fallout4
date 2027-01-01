#pragma once
#include "gamebryo/corelibs/nimain/niparticles.h"

class NiAVObject;
class NiCloningProcess;
class NiCullingProcess;
class NiObject;
class NiParticleMeshes;
class NiParticleMeshesData;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiParticleMeshes : public NiParticles {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiParticleMeshes * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    NiParticleMeshes();
public:
    NiParticleMeshes(NiParticleMeshesData * pModelData);
    NiAVObject * GetMeshAt(unsigned int) const;
    virtual void UpdateDownwardPass(NiUpdateData & UpdateData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData & UpdateData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData & UpdateData, unsigned int uFlags);
    virtual void UpdateWorldData(NiUpdateData * apData);
    virtual void OnVisible(NiCullingProcess & kCuller);
    virtual void SetSelectiveUpdateFlags(bool &, bool, bool &);
    static const NiRTTI ms_RTTI;
protected:
    float m_fTime;  // 0x170
    bool m_bUpdateControllers;  // 0x174
};
