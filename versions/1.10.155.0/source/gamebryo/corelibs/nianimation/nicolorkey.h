#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nimain/nicolor.h"

class NiColorKey;
class NiStream;

class NiColorKey : public NiAnimationKey {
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
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char);
public:
    ~NiColorKey();
    void SetColor(const NiColorA &);
    const NiColorA &GetColor() const { return m_Color; }
    static NiColorA GenInterp(float fTime, NiColorKey *pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned int &uiLastIdx, unsigned char ucSize);
    NiColorKey *GetKeyAt(unsigned int uiIndex, unsigned char ucSize);
    static unsigned char GetKeySize(NiAnimationKey::KeyType eType);
    static void (*GetInterpFunction(NiAnimationKey::KeyType eType))(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static NiAnimationKey *(*GetCreateFunction(NiAnimationKey::KeyType eType))(NiStream &, unsigned int);
    static void (*GetSaveFunction(NiAnimationKey::KeyType eType))(NiStream &, NiAnimationKey *, unsigned int);
    static bool (*GetEqualFunction(NiAnimationKey::KeyType eType))(const NiAnimationKey &, const NiAnimationKey &);
    static void (*GetCopyFunction(NiAnimationKey::KeyType))(NiAnimationKey *, const NiAnimationKey *);
    static NiAnimationKey *(*GetArrayFunction(NiAnimationKey::KeyType))(unsigned int);
    static void (*GetDeleteFunction(NiAnimationKey::KeyType eType))(NiAnimationKey *);
    static bool (*GetInsertFunction(NiAnimationKey::KeyType))(float, NiAnimationKey *&, unsigned int &);
    static void SetDefault(const NiColorA &);
protected:
    NiColorKey(float, const NiColorA &);
    NiColorKey();
    static NiColorA GenInterpDefault(float fTime, NiColorKey *pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned char ucSize);
    static NiColorA ms_kDefault;
    NiColorA m_Color;
};

#include "gamebryo/corelibs/nianimation/nicolorkey.inl"
