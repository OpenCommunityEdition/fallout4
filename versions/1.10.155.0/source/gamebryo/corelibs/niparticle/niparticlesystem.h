#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/niparticles.h"
#include "gamebryo/corelibs/nimain/nitpointerlist.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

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

class NiParticleSystem : public NiParticles {
public:
    virtual void UpdateSystem(float fTime);
    virtual void Do_UpdateSystem(float fTime);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiParticleSystem *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiParticleSystem();
public:
    NiParticleSystem(NiPSysData *pkData, bool bWorldSpace);
    NiParticleSystem(unsigned short usMaxNumParticles, bool bHasColors, bool bHasRotations, bool bWorldSpace);
    virtual NiParticleSystem *IsParticleSystem() { return this; }
    void ResetParticleSystem();
    void AddModifier(NiPSysModifier *pkModifier);
    void RemoveModifier(NiPSysModifier *);
    void RemoveModifierByName(const BSFixedString &);
    NiPSysModifier *GetModifierByName(const BSFixedString &kName);
    unsigned int GetModifierCount() const;
    NiPSysModifier *GetModifierAt(unsigned int uiIndex);
    void InitializeNewParticle(unsigned short usNewParticle, NiPoint3 *apVerts);
    bool GetWorldSpace() const;
    void SetWorldSpace(bool bWorldSpace);
    float GetLastTime() const;
    unsigned short GetMaxNumParticles() const;
    unsigned short GetNumParticles() const;
    static float GetMinBeginKeyTime(NiAVObject *);
    void SetDynamicBounds(bool bDynamicBounds);
    bool QDynamicBounds() const;
    virtual void UpdateDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags);
    virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool &bRigid);
    virtual void UpdateWorldData(NiUpdateData *);
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void SetLODEmitScale(float afScale) {
        fLODLastEmitScale = fLODEmitScale;
        fLODEmitScale = afScale;
    }

    void SetLODSizeScale(float afScale) { fLODSizeScale = afScale; }
    void SetEmitScale(float afScale) { fEmitScale = afScale; }
    float QLODEmitScale() const { return fLODEmitScale; }
    float QLODLastEmitScale() const { return fLODLastEmitScale; }
    float QLODSizeScale() const { return fLODSizeScale; }
    float QEmitScale() const { return fEmitScale; }
    void *GetModifierListHeadPos() const { return m_kModifierList.GetHeadPos(); }
    NiPSysModifier *GetNextModifier(void *&arIterator) const { return m_kModifierList.GetNext(arIterator); }
protected:
    static void FindMinBeginKeyTimeRecursive(NiAVObject *pkObject, float &fMinTime);
    void PerformSystemReset();
    void UpdateSystemTransform(NiUpdateData &arUpdateData);
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTPointerList<NiPointer<NiPSysModifier> > m_kModifierList;
    float fLODEmitScale;
    float fLODLastEmitScale;
    float fLODSizeScale;
    float fEmitScale;
    float m_fLastTime;
    bool m_bResetSystem;
    bool m_bDynamicBounds;
    bool m_bWorldSpace;
};

#include "gamebryo/corelibs/niparticle/niparticlesystem.inl"
