#pragma once
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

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
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiPSysBoundUpdateModifier * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    NiPSysBoundUpdateModifier();
public:
    NiPSysBoundUpdateModifier(const char * pcName, short sUpdateSkip);
    virtual ~NiPSysBoundUpdateModifier();
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    short GetUpdateSkip() const;
    void SetUpdateSkip(short sUpdateSkip);
    void ResetUpdateSkipBounds();
    virtual void SetSystemPointer(NiParticleSystem * pkTarget);
protected:
    void UpdateMeshBounds(float, NiMeshPSysData *);
    void UpdateStripBounds(float, BSStripPSysData *, NiPoint3 *);
public:
    static const NiRTTI ms_RTTI;
protected:
    short m_sUpdateSkip;  // 0x30
    unsigned short m_usUpdateCount;  // 0x32
    NiBound * m_pkSkipBounds;  // 0x38
};
