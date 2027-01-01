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
    static NiAnimationKey * CreateFromStream(NiStream & stream, unsigned int uiNumKeys);
    void LoadBinary(NiStream & stream);
    static void SaveToStream(NiStream & stream, NiAnimationKey * pkKeys, unsigned int uiNumKeys);
    static void SaveBinary(NiStream & stream, NiAnimationKey * pkKey);
    static void Copy(NiAnimationKey * pkNewKey, const NiAnimationKey * pkOrigKey);
    static NiAnimationKey * CreateArray(unsigned int uiNumKeys);
    static void DeleteArray(NiAnimationKey * pkKeyArray);
    static bool Insert(float fTime, NiAnimationKey *& pkKeys, unsigned int & uiNumKeys);
    static float ComputeMaxCurvature(NiAnimationKey * pkKeys, unsigned int uiNumKeys);
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD1(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD2(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static bool Equal(const NiAnimationKey & key0, const NiAnimationKey & key1);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char);
public:
    NiBezPosKey(float, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    NiBezPosKey();
    void SetInTan(const NiPoint3 & inTan);
    void SetOutTan(const NiPoint3 & outTan);
    const NiPoint3 & GetInTan() const;
    const NiPoint3 & GetOutTan() const;
protected:
    NiPoint3 m_InTan;  // 0x10
    NiPoint3 m_OutTan;  // 0x1c
    NiPoint3 m_A;  // 0x28
    NiPoint3 m_B;  // 0x34
};
