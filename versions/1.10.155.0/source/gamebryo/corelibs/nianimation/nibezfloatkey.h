#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"

class NiStream;

class NiBezFloatKey : public NiFloatKey {
public:
    static int RegisterLoader();
    static void RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType);
protected:
    static NiAnimationKey * CreateFromStream(NiStream & stream, unsigned int uiNumKeys);
    void LoadBinary(NiStream & stream);
    static void SaveToStream(NiStream & stream, NiAnimationKey * pkKeys, unsigned int uiNumKeys);
    static void SaveBinary(NiStream & stream, NiAnimationKey * pkKey);
    static void Copy(NiAnimationKey * pkNewKey, const NiAnimationKey * pkOrigKey);
    static NiAnimationKey * CreateArray(unsigned int uiNumKeys);
    static void DeleteArray(NiAnimationKey * pkKeyArray);
    static bool Insert(float fTime, NiAnimationKey *& pkKeys, unsigned int & uiNumKeys);
    static float ComputeMaxCurvature(NiAnimationKey *, unsigned int);
    static void Interpolate(float fTime, const NiAnimationKey * pKey0, const NiAnimationKey * pKey1, void * pResult);
    static void InterpolateD1(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD2(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static bool Equal(const NiAnimationKey & key0, const NiAnimationKey & key1);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char);
public:
    NiBezFloatKey(float, float, float, float);
    NiBezFloatKey();
    void SetInTan(float fInTan);
    void SetOutTan(float fOutTan);
    float GetInTan() const;
    float GetOutTan() const;
protected:
    float m_fInTan;  // 0x8
    float m_fOutTan;  // 0xc
};
