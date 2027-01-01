#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niposkey.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiStream;

class NiTCBPosKey : public NiPosKey {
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
    static void Interpolate(float fTime, const NiAnimationKey *pKey0, const NiAnimationKey *pKey1, void *pResult);
    static void InterpolateD1(float fTime, const NiAnimationKey *pKey0, const NiAnimationKey *pKey1, void *pResult);
    static void InterpolateD2(float fTime, const NiAnimationKey *pKey0, const NiAnimationKey *pKey1, void *pResult);
    static bool Equal(const NiAnimationKey &key0, const NiAnimationKey &key1);
    static void FillDerivedVals(NiAnimationKey *pkKeys, unsigned int uiNumKeys, unsigned char ucSize);
public:
    NiTCBPosKey(float, const NiPoint3 &, float, float, float);
    NiTCBPosKey();
    void SetTension(float);
    void SetContinuity(float);
    void SetBias(float);
    float GetTension() const;
    float GetContinuity() const;
    float GetBias() const;
    void CalculateDVals(const NiPoint3 &ptSub1, const NiPoint3 &ptPlus1, float fPreLen, float fNextLen);
protected:
    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    NiPoint3 m_DS;
    NiPoint3 m_DD;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

#include "gamebryo/corelibs/nianimation/nitcbposkey.inl"
