#pragma once
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiAVObject;
class NiAVObjectPalette;
class NiCloningProcess;
class NiColorA;
class NiLookAtInterpolator;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiQuaternion;
class NiRTTI;
class NiStream;

class NiLookAtInterpolator : public NiInterpolator {
public:
    enum Axis {
        X,
        Y,
        Z,
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiLookAtInterpolator *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    void SetField(unsigned short uVal, unsigned short uMask, unsigned short uPos) { m_uFlags.SetField(uVal, uMask, uPos); }
    unsigned short GetField(unsigned short uMask, unsigned short uPos) const { return m_uFlags.GetField(uMask, uPos); }
    void SetBit(bool bVal, unsigned short uMask) { m_uFlags.SetBit(bVal, uMask); }
    bool GetBit(unsigned short uMask) const { return m_uFlags.GetBit(uMask); }
public:
    NiLookAtInterpolator(NiAVObject *pkLookAt, Axis eAxis, bool bFlip);
    virtual ~NiLookAtInterpolator();
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuaternion &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiColorA &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiPoint3 &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, float &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, bool &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);
    virtual bool IsTransformValueSupported() const;
    NiAVObject *GetLookAt() const { return m_pkLookAt; }
    void SetLookAt(NiAVObject *pkLookAt);
    bool GetFlip() const;
    void SetFlip(bool bFlip);
    Axis GetAxis() const;
    void SetAxis(Axis eAxis);
    NiInterpolator *GetTranslateInterpolator() { return m_aspInterpolators[0]; }
    void SetTranslateInterpolator(NiInterpolator *pkInterp);
    NiInterpolator *GetRollInterpolator() { return m_aspInterpolators[1]; }
    void SetRollInterpolator(NiInterpolator *pkInterp);
    NiInterpolator *GetScaleInterpolator() { return m_aspInterpolators[2]; }
    void SetScaleInterpolator(NiInterpolator *pkInterp);
    virtual void Collapse();
    virtual void ProcessClone(NiCloningProcess &kCloning);
    virtual bool ResolveDependencies(NiAVObjectPalette *pkPalette);
    virtual bool SetUpDependencies();
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    virtual NiInterpolator *GetSequenceInterpolator(float aStartTime, float aEndTime);
    virtual bool AlwaysUpdate() const;
private:
    void SetLookAtName(const BSFixedString &kName);
    virtual void GetActiveTimeRangeImpl(float &arBegin, float &arEnd) const;
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
private:
#endif
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTFlags<unsigned short, NiLookAtInterpolator> m_uFlags;
private:
    NiAVObject *m_pkLookAt;
    BSFixedString m_kLookAtName;
    NiQuatTransform m_kTransformValue;
    NiPointer<NiInterpolator> m_aspInterpolators[3];

protected:
    enum {
        FLIP_MASK = 0x1,
        AXIS_MASK = 0x6,
        AXIS_POS = 1,
    };
};

#include "gamebryo/corelibs/nianimation/nilookatinterpolator.inl"
