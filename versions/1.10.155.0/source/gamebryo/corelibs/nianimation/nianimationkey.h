#pragma once

class NiAnimationKey;
class NiStream;

class NiAnimationKey {
public:
    enum KeyContent {
        FLOATKEY,
        POSKEY,
        ROTKEY,
        COLORKEY,
        TEXTKEY,
        BOOLKEY,
        NUMKEYCONTENTS,
    };
    enum KeyType {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES,
    };
    typedef float (*CurvatureFunction)(NiAnimationKey *, unsigned int);
    typedef void (*InterpFunction)(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    typedef void (*FillDerivedValsFunction)(NiAnimationKey *, unsigned int, unsigned char);
    typedef NiAnimationKey * (*CreateFunction)(NiStream &, unsigned int);
    typedef void (*SaveFunction)(NiStream &, NiAnimationKey *, unsigned int);
    typedef bool (*EqualFunction)(const NiAnimationKey &, const NiAnimationKey &);
    typedef void (*CopyFunction)(NiAnimationKey *, const NiAnimationKey *);
    typedef NiAnimationKey * (*ArrayFunction)(unsigned int);
    typedef void (*DeleteFunction)(NiAnimationKey *);
    typedef bool (*InsertFunction)(float, NiAnimationKey *&, unsigned int &);
    static int RegisterLoader();
    static void RegisterSupportedFunctions(NiAnimationKey::KeyContent, NiAnimationKey::KeyType);
protected:
    static NiAnimationKey * CreateFromStream(NiStream &, unsigned int);
    void LoadBinary(NiStream & stream);
    static void SaveToStream(NiStream &, NiAnimationKey *, unsigned int);
    static void SaveBinary(NiStream & stream, NiAnimationKey * pkKey);
    static void Copy(NiAnimationKey *, const NiAnimationKey *);
    static NiAnimationKey * CreateArray(unsigned int);
    static void DeleteArray(NiAnimationKey *);
    static bool Insert(float, NiAnimationKey *&, unsigned int &);
    static float ComputeMaxCurvature(NiAnimationKey *, unsigned int);
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD1(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD2(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static bool Equal(const NiAnimationKey & key0, const NiAnimationKey & key1);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char);
public:
    ~NiAnimationKey();
    void SetTime(float fTime);
    float GetTime() const;
    NiAnimationKey * GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const;
    static unsigned char GetKeySize(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType);
    static float (*GetCurvatureFunction(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType))(NiAnimationKey *, unsigned int);
    static void (*GetInterpFunction(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType))(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void (*GetInterpD1Function(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType))(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void (*GetInterpD2Function(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType))(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void (*GetFillDerivedFunction(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType))(NiAnimationKey *, unsigned int, unsigned char);
    static NiAnimationKey * (*GetCreateFunction(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType))(NiStream &, unsigned int);
    static void (*GetSaveFunction(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType))(NiStream &, NiAnimationKey *, unsigned int);
    static bool (*GetEqualFunction(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType))(const NiAnimationKey &, const NiAnimationKey &);
    static void (*GetCopyFunction(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType))(NiAnimationKey *, const NiAnimationKey *);
    static NiAnimationKey * (*GetArrayFunction(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType))(unsigned int);
    static void (*GetDeleteFunction(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType))(NiAnimationKey *);
    static bool (*GetInsertFunction(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType))(float, NiAnimationKey *&, unsigned int &);
    static void CopySequence(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType, const NiAnimationKey * pkOrigKeys, unsigned int uiOrigNumKeys, float fStartTime, float fEndTime, NiAnimationKey *& pkNewKeys, unsigned int & uiNewNumKeys);
    static void GuaranteeKeyAtStartAndEnd(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType, NiAnimationKey *& pkKeys, unsigned int & uiNumKeys, float fStartTime, float fEndTime);
protected:
    NiAnimationKey(float);
    NiAnimationKey();
    static void SetCreateFunction(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType, NiAnimationKey * (*pCreate)(NiStream &, unsigned int));
    static void SetCurvatureFunction(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType, float (*pCurve)(NiAnimationKey *, unsigned int));
    static void SetInterpFunction(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType, void (*pInterp)(float, const NiAnimationKey *, const NiAnimationKey *, void *));
    static void SetInterpD1Function(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType, void (*pInterp)(float, const NiAnimationKey *, const NiAnimationKey *, void *));
    static void SetInterpD2Function(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType, void (*pInterp)(float, const NiAnimationKey *, const NiAnimationKey *, void *));
    static void SetEqualFunction(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType, bool (*pEqual)(const NiAnimationKey &, const NiAnimationKey &));
    static void SetCopyFunction(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType, void (*pCopy)(NiAnimationKey *, const NiAnimationKey *));
    static void SetArrayFunction(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType, NiAnimationKey * (*pArray)(unsigned int));
    static void SetDeleteFunction(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType, void (*pDelete)(NiAnimationKey *));
    static void SetInsertFunction(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType, bool (*pInsert)(float, NiAnimationKey *&, unsigned int &));
    static void SetSaveFunction(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType, void (*pSave)(NiStream &, NiAnimationKey *, unsigned int));
    static void SetFillDerivedValsFunction(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType, void (*fFillDerivedVals)(NiAnimationKey *, unsigned int, unsigned char));
    static void SetKeySize(NiAnimationKey::KeyContent eContent, NiAnimationKey::KeyType eType, unsigned char ucKeySize);
public:
    static bool OkayToInsert(float fTime, const NiAnimationKey * pkKeys, unsigned int uiNumKeys, unsigned int & uiInsertAt, unsigned char ucSize);
protected:
    static NiAnimationKey * (*ms_loaders[36])(NiStream &, unsigned int);
    static float (*ms_curves[36])(NiAnimationKey *, unsigned int);
    static void (*ms_interps[36])(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void (*ms_interpd1s[36])(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void (*ms_interpd2s[36])(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static bool (*ms_equals[36])(const NiAnimationKey &, const NiAnimationKey &);
    static void (*ms_copies[36])(NiAnimationKey *, const NiAnimationKey *);
    static NiAnimationKey * (*ms_arrays[36])(unsigned int);
    static void (*ms_deletes[36])(NiAnimationKey *);
    static bool (*ms_inserts[36])(float, NiAnimationKey *&, unsigned int &);
    static void (*ms_saves[36])(NiStream &, NiAnimationKey *, unsigned int);
    static void (*ms_fillderived[36])(NiAnimationKey *, unsigned int, unsigned char);
    static unsigned char ms_keysizes[36];
    float m_fTime;  // 0x0
};
