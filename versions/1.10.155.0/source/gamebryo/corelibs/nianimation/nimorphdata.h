#pragma once
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiInterpolator;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiMorphData : public NiObject {
public:
    class MorphTarget {
    public:
        MorphTarget();
        ~MorphTarget();
        NiPoint3 *GetTargetVerts() const { return m_aTargetVerts; }
        NiPoint3 GetTargetVert(unsigned int uiIndex) const;
        void ReplaceTargetVerts(NiPoint3 *aTargetVerts);
        void SetName(const BSFixedString &kName);
        const BSFixedString &GetName();
        void LoadBinary(NiStream &kStream, unsigned int uiNumVerts);
        void SaveBinary(NiStream &kStream, unsigned int uiNumVerts);
        void RegisterStreamables(NiStream &kStream);
        NiInterpolator *GetLegacyInterpolator();
        void SetLegacyInterpolator(NiInterpolator *pkInterp);
        float GetLegacyWeight() const;
        bool IsEqual(MorphTarget *pkOther, unsigned int uiNumVerts);
    protected:
        NiPoint3 *m_aTargetVerts;
        BSFixedString m_kName;
        float m_fLegacyWeight;
        NiPointer<NiInterpolator> m_spLegacyInterpolator;
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &stream);
    virtual void LinkObject(NiStream &stream);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &stream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
    NiMorphData();
    virtual ~NiMorphData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    unsigned int GetNumTargets() const;
    unsigned int GetNumVertsPerTarget() const;
    MorphTarget *GetTargets() const;
    MorphTarget *GetTarget(unsigned int uiIndex) const;
    void ReplaceTargets(MorphTarget *aMorphTargets, unsigned int uiNumTargets, unsigned int uiNumVertsPerTarget);
    NiPoint3 *GetTargetVerts(unsigned int) const;
    bool GetRelativeTargets() const;
    void SetRelativeTargets(bool bRelativeTargets) { m_bRelativeTargets = bRelativeTargets; }
    void SetAndAdjustRelativeTargets(bool bRelativeTargets);
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiNumTargets;
    unsigned int m_uiNumVertsPerTarget;
    MorphTarget *m_aMorphTargets;
    bool m_bRelativeTargets;
};

#include "gamebryo/corelibs/nianimation/nimorphdata.inl"
