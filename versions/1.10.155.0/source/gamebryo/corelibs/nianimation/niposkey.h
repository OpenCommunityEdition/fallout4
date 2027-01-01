#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiPosKey;
class NiStream;

class NiPosKey : public NiAnimationKey {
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
    static float ComputeMaxCurvature(NiAnimationKey *, unsigned int) { return 0.0f; }
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD1(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD2(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static bool Equal(const NiAnimationKey &key0, const NiAnimationKey &key1);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char) {}
public:
    ~NiPosKey();
    void SetPos(const NiPoint3 &);
    const NiPoint3 &GetPos() const { return m_Pos; }
    static NiPoint3 GenInterp(float fTime, NiPosKey *pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned int &uiLastIdx, unsigned char ucSize);
    static void CoordinateFrame(float fTime, NiPosKey *pKey0, NiPosKey *pKey1, NiAnimationKey::KeyType eType, NiPoint3 &tangent, NiPoint3 &normal, NiPoint3 &binormal, float &curvature);
    static void SetMaxCurvatureSampleSize(int);
    static float GetMaxCurvatureSampleDelta() { return ms_fSampleDelta; }
    NiPosKey *GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize);
    static unsigned char GetKeySize(NiAnimationKey::KeyType eType);
    static NiAnimationKey *(*GetCreateFunction(NiAnimationKey::KeyType eType))(NiStream &, unsigned int);
    static float (*GetCurvatureFunction(NiAnimationKey::KeyType eType))(NiAnimationKey *, unsigned int);
    static void (*GetInterpFunction(NiAnimationKey::KeyType eType))(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void (*GetInterpD1Function(NiAnimationKey::KeyType eType))(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void (*GetInterpD2Function(NiAnimationKey::KeyType eType))(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static bool (*GetEqualFunction(NiAnimationKey::KeyType eType))(const NiAnimationKey &, const NiAnimationKey &);
    static void (*GetSaveFunction(NiAnimationKey::KeyType eType))(NiStream &, NiAnimationKey *, unsigned int);
    static void (*GetCopyFunction(NiAnimationKey::KeyType))(NiAnimationKey *, const NiAnimationKey *);
    static NiAnimationKey *(*GetArrayFunction(NiAnimationKey::KeyType))(unsigned int);
    static void (*GetDeleteFunction(NiAnimationKey::KeyType eType))(NiAnimationKey *);
    static bool (*GetInsertFunction(NiAnimationKey::KeyType))(float, NiAnimationKey *&, unsigned int &);
    static void (*GetFillDerivedFunction(NiAnimationKey::KeyType eType))(NiAnimationKey *, unsigned int, unsigned char);
    static void SetDefault(const NiPoint3 &kDefault);
protected:
    NiPosKey(float, const NiPoint3 &);
    NiPosKey();
    static NiPoint3 GenInterpDefault(float fTime, NiPosKey *pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned char ucSize);
    static int ms_iSampleSize;
    static float ms_fSampleDelta;
    static NiPoint3 ms_kDefault;
    NiPoint3 m_Pos;
};

#include "gamebryo/corelibs/nianimation/niposkey.inl"
