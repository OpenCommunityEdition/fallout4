#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niposkey.h"

class NiPoint3;
class NiStream;

class NiStepPosKey : public NiPosKey {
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
    static float ComputeMaxCurvature(NiAnimationKey *, unsigned int);
    static void Interpolate(float fTime, const NiAnimationKey *pkKey0, const NiAnimationKey *pkKey1, void *pvResult);
    static void InterpolateD1(float fTime, const NiAnimationKey *pKey0, const NiAnimationKey *pKey1, void *pResult);
    static void InterpolateD2(float fTime, const NiAnimationKey *pKey0, const NiAnimationKey *pKey1, void *pResult);
    static bool Equal(const NiAnimationKey &key0, const NiAnimationKey &key1) { return NiPosKey::Equal(key0, key1); }
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char) {}
public:
    NiStepPosKey(float, const NiPoint3 &);
    NiStepPosKey();
};

#include "gamebryo/corelibs/nianimation/nistepposkey.inl"
