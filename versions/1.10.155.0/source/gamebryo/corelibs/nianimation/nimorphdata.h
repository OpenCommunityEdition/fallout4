#pragma once
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niobject.h"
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
        NiPoint3 * GetTargetVerts() const;
        NiPoint3 GetTargetVert(unsigned int uiIndex) const;
        void ReplaceTargetVerts(NiPoint3 * aTargetVerts);
        void SetName(const BSFixedString & kName);
        const BSFixedString & GetName();
        void LoadBinary(NiStream & kStream, unsigned int uiNumVerts);
        void SaveBinary(NiStream & kStream, unsigned int uiNumVerts);
        void RegisterStreamables(NiStream & kStream);
        NiInterpolator * GetLegacyInterpolator();
        void SetLegacyInterpolator(NiInterpolator * pkInterp);
        float GetLegacyWeight() const;
        bool IsEqual(NiMorphData::MorphTarget * pkOther, unsigned int uiNumVerts);
    protected:
        NiPoint3 * m_aTargetVerts;  // 0x0
        BSFixedString m_kName;  // 0x8
        float m_fLegacyWeight;  // 0x10
        NiPointer<NiInterpolator> m_spLegacyInterpolator;  // 0x18
    };
    virtual const NiRTTI * GetRTTI() const;
    virtual void LoadBinary(NiStream & stream);
    virtual void LinkObject(NiStream & stream);
    virtual bool RegisterStreamables(NiStream & stream);
    virtual void SaveBinary(NiStream & stream);
    virtual bool IsEqual(NiObject * pObject);
    static NiObject * CreateObject();
    NiMorphData();
    virtual ~NiMorphData();
    unsigned int GetNumTargets() const;
    unsigned int GetNumVertsPerTarget() const;
    NiMorphData::MorphTarget * GetTargets() const;
    NiMorphData::MorphTarget * GetTarget(unsigned int uiIndex) const;
    void ReplaceTargets(NiMorphData::MorphTarget * aMorphTargets, unsigned int uiNumTargets, unsigned int uiNumVertsPerTarget);
    NiPoint3 * GetTargetVerts(unsigned int) const;
    bool GetRelativeTargets() const;
    void SetRelativeTargets(bool bRelativeTargets);
    void SetAndAdjustRelativeTargets(bool bRelativeTargets);
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiNumTargets;  // 0x10
    unsigned int m_uiNumVertsPerTarget;  // 0x14
    NiMorphData::MorphTarget * m_aMorphTargets;  // 0x18
    bool m_bRelativeTargets;  // 0x20
};
