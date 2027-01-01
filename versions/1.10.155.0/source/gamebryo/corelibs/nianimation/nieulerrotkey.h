#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"
#include "gamebryo/corelibs/nianimation/nirotkey.h"
#include <string.h>

class NiStream;

class NiEulerRotKey : public NiRotKey {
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
    static void Interpolate(float fTime, const NiAnimationKey *pkKey0, const NiAnimationKey *pkKey1, void *pkResult);
    static void InterpolateD1(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD2(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static bool Equal(const NiAnimationKey &key0, const NiAnimationKey &key1);
    static void FillDerivedVals(NiAnimationKey *pkKeys, unsigned int uiNumKeys, unsigned char ucSize);
public:
    NiEulerRotKey(NiFloatKey *, unsigned int, NiAnimationKey::KeyType, NiFloatKey *, unsigned int, NiAnimationKey::KeyType, NiFloatKey *, unsigned int, NiAnimationKey::KeyType);
    NiEulerRotKey();
    ~NiEulerRotKey();
    void Initialize(NiFloatKey *pkX, unsigned int uiNumX, NiAnimationKey::KeyType eTypeX, NiFloatKey *pkY, unsigned int uiNumY, NiAnimationKey::KeyType eTypeY, NiFloatKey *pkZ, unsigned int uiNumZ, NiAnimationKey::KeyType eTypeZ);
    void CleanUp();
    void SetKeys(unsigned char ucIndex, NiFloatKey *pkKeys);
    void SetNumKeys(unsigned char ucIndex, unsigned int uiKeys);
    void SetType(unsigned char ucIndex, NiAnimationKey::KeyType eType);
    void ReplaceKeys(unsigned char ucIndex, unsigned int uiNumKeys, NiFloatKey *pkKeys);
    NiFloatKey *GetKeys(unsigned char ucIndex) const;
    unsigned char GetKeySize(unsigned char ucIndex) const;
    unsigned int GetNumKeys(unsigned char ucIndex) const;
    NiAnimationKey::KeyType GetType(unsigned char ucIndex) const;
    void GetActiveTimeRange(float &arBegin, float &arEnd) const;
protected:
    unsigned int m_uiNumKeys[3];
    NiAnimationKey::KeyType m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey *m_apkKeys[3];
    unsigned int m_uiLastIdx[3];
};

#include "gamebryo/corelibs/nianimation/nieulerrotkey.inl"
