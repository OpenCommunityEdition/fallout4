#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"

class NiBoolKey;
class NiStream;

class NiBoolKey : public NiAnimationKey {
public:
    static int RegisterLoader();
    static void RegisterSupportedFunctions(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType);
protected:
    static NiAnimationKey *CreateFromStream(NiStream &, unsigned int);
    void LoadBinary(NiStream &stream);
    static void SaveToStream(NiStream &stream, NiAnimationKey *pkKeys, unsigned int uiNumKeys);
    static void SaveBinary(NiStream &stream, NiAnimationKey *pkKey);
    static void Copy(NiAnimationKey *, const NiAnimationKey *) {}
    static NiAnimationKey *CreateArray(unsigned int);
    static void DeleteArray(NiAnimationKey *);
    static bool Insert(float, NiAnimationKey *&, unsigned int &);
    static float ComputeMaxCurvature(NiAnimationKey *, unsigned int);
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD1(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD2(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static bool Equal(const NiAnimationKey &key0, const NiAnimationKey &key1);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char) {}
public:
    void SetBool(const bool);
    const bool GetBool() const { return m_bBool; }
    static bool GenInterp(float fTime, NiBoolKey *pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned int &uiLastIdx, unsigned char ucSize);
    NiBoolKey *GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize);
    static unsigned char GetKeySize(NiAnimationKey::KeyType eType);
    static void (*GetInterpFunction(NiAnimationKey::KeyType eType))(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void (*GetFillDerivedFunction(NiAnimationKey::KeyType eType))(NiAnimationKey *, unsigned int, unsigned char);
    static NiAnimationKey *(*GetCreateFunction(NiAnimationKey::KeyType eType))(NiStream &, unsigned int);
    static bool (*GetEqualFunction(NiAnimationKey::KeyType eType))(const NiAnimationKey &, const NiAnimationKey &);
    static void (*GetCopyFunction(NiAnimationKey::KeyType))(NiAnimationKey *, const NiAnimationKey *);
    static NiAnimationKey *(*GetArrayFunction(NiAnimationKey::KeyType))(unsigned int);
    static void (*GetDeleteFunction(NiAnimationKey::KeyType eType))(NiAnimationKey *);
    static bool (*GetInsertFunction(NiAnimationKey::KeyType))(float, NiAnimationKey *&, unsigned int &);
    static void (*GetSaveFunction(NiAnimationKey::KeyType eType))(NiStream &, NiAnimationKey *, unsigned int);
    static void SetDefault(const bool bDefault);
protected:
    NiBoolKey(float, const bool);
    NiBoolKey();
    static bool GenInterpDefault(float fTime, NiBoolKey *pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned char ucSize);
    static bool ms_bDefault;
    bool m_bBool;
};

#include "gamebryo/corelibs/nianimation/niboolkey.inl"
