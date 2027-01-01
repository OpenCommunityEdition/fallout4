#pragma once
#include "gamebryo/corelibs/nimain/niparticles.h"
#include "gamebryo/corelibs/nimain/nitpointerlist.h"

class BSFixedString;
class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiPSysData;
class NiPSysModifier;
class NiParticleSystem;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiUpdateData;
template <class T> class NiPointer;

class NiParticleSystem : public NiParticles {
public:
    virtual void UpdateSystem(float fTime);
    virtual void Do_UpdateSystem(float fTime);
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiParticleSystem * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    NiParticleSystem();
public:
    NiParticleSystem(NiPSysData * pkData, bool bWorldSpace);
    NiParticleSystem(unsigned short usMaxNumParticles, bool bHasColors, bool bHasRotations, bool bWorldSpace);
    virtual NiParticleSystem * IsParticleSystem();
    void ResetParticleSystem();
    void AddModifier(NiPSysModifier * pkModifier);
    void RemoveModifier(NiPSysModifier *);
    void RemoveModifierByName(const BSFixedString &);
    NiPSysModifier * GetModifierByName(const BSFixedString & kName);
    unsigned int GetModifierCount() const;
    NiPSysModifier * GetModifierAt(unsigned int uiIndex);
    void InitializeNewParticle(unsigned short usNewParticle, NiPoint3 * apVerts);
    bool GetWorldSpace() const;
    void SetWorldSpace(bool bWorldSpace);
    float GetLastTime() const;
    unsigned short GetMaxNumParticles() const;
    unsigned short GetNumParticles() const;
    static float GetMinBeginKeyTime(NiAVObject *);
    void SetDynamicBounds(bool bDynamicBounds);
    bool QDynamicBounds() const;
    virtual void UpdateDownwardPass(NiUpdateData & UpdateData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData & UpdateData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData & UpdateData, unsigned int uFlags);
    virtual void SetSelectiveUpdateFlags(bool & bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool & bRigid);
    virtual void UpdateWorldData(NiUpdateData *);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    void SetLODEmitScale(float afScale);
    void SetLODSizeScale(float afScale);
    void SetEmitScale(float afScale);
    float QLODEmitScale() const;
    float QLODLastEmitScale() const;
    float QLODSizeScale() const;
    float QEmitScale() const;
    void * GetModifierListHeadPos() const;
    NiPSysModifier * GetNextModifier(void *& arIterator) const;
protected:
    static void FindMinBeginKeyTimeRecursive(NiAVObject * pkObject, float & fMinTime);
    void PerformSystemReset();
    void UpdateSystemTransform(NiUpdateData & arUpdateData);
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTPointerList<NiPointer<NiPSysModifier> > m_kModifierList;  // 0x170
    float fLODEmitScale;  // 0x188
    float fLODLastEmitScale;  // 0x18c
    float fLODSizeScale;  // 0x190
    float fEmitScale;  // 0x194
    float m_fLastTime;  // 0x198
    bool m_bResetSystem;  // 0x19c
    bool m_bDynamicBounds;  // 0x19d
    bool m_bWorldSpace;  // 0x19e
};
