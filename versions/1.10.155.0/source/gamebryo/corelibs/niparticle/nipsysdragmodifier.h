#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPSysDragModifier;
class NiRTTI;
class NiStream;

class NiPSysDragModifier : public NiPSysModifier {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysDragModifier *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysDragModifier();
public:
    NiPSysDragModifier(const char *pcName, NiAVObject *pkDragObj, NiPoint3 kDragAxis, float fPercentage, float fRange, float fFalloff);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    NiAVObject *GetDragObj() const;
    void SetDragObj(NiAVObject *);
    const NiPoint3 &GetDragAxis() const;
    void SetDragAxis(const NiPoint3 &);
    float GetPercentage() const;
    void SetPercentage(float);
    float GetRange() const;
    void SetRange(float);
    float GetRangeFalloff() const;
    void SetRangeFalloff(float);
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
protected:
    NiAVObject *m_pkDragObj;
    NiPoint3 m_kDragAxis;
    float m_fPercentage;
    float m_fRange;
    float m_fFalloff;
};
