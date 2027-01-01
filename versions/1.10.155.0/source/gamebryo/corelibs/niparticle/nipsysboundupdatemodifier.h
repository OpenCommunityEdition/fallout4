#pragma once
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

class BSStripPSysData;
class NiBound;
class NiCloningProcess;
class NiColorA;
class NiMeshPSysData;
class NiObject;
class NiPSysBoundUpdateModifier;
class NiPSysData;
class NiParticleSystem;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiPSysBoundUpdateModifier : public NiPSysModifier {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysBoundUpdateModifier *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysBoundUpdateModifier();
public:
    NiPSysBoundUpdateModifier(const char *pcName, short sUpdateSkip);
    virtual ~NiPSysBoundUpdateModifier();
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    short GetUpdateSkip() const;
    void SetUpdateSkip(short sUpdateSkip);
    void ResetUpdateSkipBounds();
    virtual void SetSystemPointer(NiParticleSystem *pkTarget);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
protected:
    void UpdateMeshBounds(float, NiMeshPSysData *);
    void UpdateStripBounds(float, BSStripPSysData *, NiPoint3 *);
public:
    static const NiRTTI ms_RTTI;
protected:
    short m_sUpdateSkip;
    unsigned short m_usUpdateCount;
    NiBound *m_pkSkipBounds;
};

#include "gamebryo/corelibs/niparticle/nipsysboundupdatemodifier.inl"
