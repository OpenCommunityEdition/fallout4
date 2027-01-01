#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niposkey.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiStream;

class NiBezPosKey : public NiPosKey {
public:
    static int RegisterLoader();
    static void RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType);
protected:
    static NiAnimationKey *CreateFromStream(NiStream &stream, unsigned int uiNumKeys);
    void LoadBinary(NiStream &stream);
    static void SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys);
    static void SaveBinary(NiStream &stream, NiAnimationKey *pkKey);
    static void Copy(NiAnimationKey *pkNewKey, const NiAnimationKey *pkOrigKey);
    static NiAnimationKey *CreateArray(unsigned int uiNumKeys);
    static void DeleteArray(NiAnimationKey *pkKeyArray);
    static bool Insert(float fTime, NiAnimationKey *&pkKeys, unsigned int &uiNumKeys);
    static float ComputeMaxCurvature(NiAnimationKey *pkKeys, unsigned int uiNumKeys);
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD1(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD2(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static bool Equal(const NiAnimationKey &key0, const NiAnimationKey &key1);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char);
public:
    NiBezPosKey(float, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    NiBezPosKey();
    void SetInTan(const NiPoint3 &inTan) {
        m_InTan.x = inTan.x;
        m_InTan.y = inTan.y;
        m_InTan.z = inTan.z;
    }
    void SetOutTan(const NiPoint3 &outTan) {
        m_OutTan.x = outTan.x;
        m_OutTan.y = outTan.y;
        m_OutTan.z = outTan.z;
    }
    const NiPoint3 &GetInTan() const { return m_InTan; }
    const NiPoint3 &GetOutTan() const { return m_OutTan; }
protected:
    NiPoint3 m_InTan;
    NiPoint3 m_OutTan;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

#include "gamebryo/corelibs/nianimation/nibezposkey.inl"
