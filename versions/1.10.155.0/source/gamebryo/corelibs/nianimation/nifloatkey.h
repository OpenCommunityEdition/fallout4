#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"

class NiFloatKey;
class NiStream;

class NiFloatKey : public NiAnimationKey {
public:
    static int RegisterLoader();
    static void RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType);
protected:
    static NiAnimationKey *CreateFromStream(NiStream &, unsigned int);
    void LoadBinary(NiStream &stream);
    static void SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys);
    static void SaveBinary(NiStream &stream, NiAnimationKey *pkKey);
    static void Copy(NiAnimationKey *, const NiAnimationKey *) {}
    static NiAnimationKey *CreateArray(unsigned int) { return 0; }
    static void DeleteArray(NiAnimationKey *) {}
    static bool Insert(float, NiAnimationKey *&, unsigned int &);
    static float ComputeMaxCurvature(NiAnimationKey *, unsigned int);
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD1(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD2(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static bool Equal(const NiAnimationKey &key0, const NiAnimationKey &key1);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char) {}
public:
    ~NiFloatKey();
    void SetValue(float);
    float GetValue() const { return m_fValue; }
    static float GenInterp(float fTime, NiFloatKey *pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned int &uiLastIdx, unsigned char ucSize);
    NiFloatKey *GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize);
    static unsigned char GetKeySize(NiAnimationKey::KeyType eType);
    static NiAnimationKey::CreateFunction GetCreateFunction(NiAnimationKey::KeyType eType);
    static NiAnimationKey::InterpFunction GetInterpFunction(NiAnimationKey::KeyType eType);
    static NiAnimationKey::EqualFunction GetEqualFunction(NiAnimationKey::KeyType eType);
    static NiAnimationKey::SaveFunction GetSaveFunction(NiAnimationKey::KeyType eType);
    static NiAnimationKey::CopyFunction GetCopyFunction(NiAnimationKey::KeyType eType);
    static NiAnimationKey::ArrayFunction GetArrayFunction(NiAnimationKey::KeyType eType);
    static NiAnimationKey::DeleteFunction GetDeleteFunction(NiAnimationKey::KeyType eType);
    static NiAnimationKey::InsertFunction GetInsertFunction(NiAnimationKey::KeyType eType);
    static NiAnimationKey::FillDerivedValsFunction GetFillDerivedFunction(NiAnimationKey::KeyType eType);
    static void SetDefault(float fDefault);
protected:
    NiFloatKey(float, float);
    NiFloatKey();
    static float GenInterpDefault(float fTime, NiFloatKey *pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned char ucSize);
    static float ms_fDefault;
    float m_fValue;
};

#include "gamebryo/corelibs/nianimation/nifloatkey.inl"
