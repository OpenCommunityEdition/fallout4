#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nirotkey.h"

class NiPoint3;
class NiQuaternion;
class NiStream;

class NiLinRotKey : public NiRotKey {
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
    static void Interpolate(float fTime, const NiAnimationKey *pKey0, const NiAnimationKey *pKey1, void *pResult);
    static void InterpolateD1(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD2(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static bool Equal(const NiAnimationKey &key0, const NiAnimationKey &key1) { return NiRotKey::Equal(key0, key1); }
    static void FillDerivedVals(NiAnimationKey *pkKeys, unsigned int uiNumKeys, unsigned char ucSize);
public:
    NiLinRotKey(float, float, const NiPoint3 &);
    NiLinRotKey(float, const NiQuaternion &);
    NiLinRotKey();
};

#include "gamebryo/corelibs/nianimation/nilinrotkey.inl"
