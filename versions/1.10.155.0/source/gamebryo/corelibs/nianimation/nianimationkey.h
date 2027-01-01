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
    typedef NiAnimationKey *(*CreateFunction)(NiStream &, unsigned int);
    typedef void (*SaveFunction)(NiStream &, NiAnimationKey *, unsigned int);
    typedef bool (*EqualFunction)(const NiAnimationKey &, const NiAnimationKey &);
    typedef void (*CopyFunction)(NiAnimationKey *, const NiAnimationKey *);
    typedef NiAnimationKey *(*ArrayFunction)(unsigned int);
    typedef void (*DeleteFunction)(NiAnimationKey *);
    typedef bool (*InsertFunction)(float, NiAnimationKey *&, unsigned int &);
    static int RegisterLoader();
    static void RegisterSupportedFunctions(KeyContent, KeyType);
protected:
    static NiAnimationKey *CreateFromStream(NiStream &, unsigned int);
    void LoadBinary(NiStream &stream);
    static void SaveToStream(NiStream &, NiAnimationKey *, unsigned int);
    static void SaveBinary(NiStream &stream, NiAnimationKey *pkKey);
    static void Copy(NiAnimationKey *, const NiAnimationKey *);
    static NiAnimationKey *CreateArray(unsigned int);
    static void DeleteArray(NiAnimationKey *);
    static bool Insert(float, NiAnimationKey *&, unsigned int &);
    static float ComputeMaxCurvature(NiAnimationKey *, unsigned int);
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD1(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD2(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static bool Equal(const NiAnimationKey &key0, const NiAnimationKey &key1);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char);
public:
    ~NiAnimationKey();
    void SetTime(float fTime) { m_fTime = fTime; }
    float GetTime() const { return m_fTime; }
    NiAnimationKey *GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const;
    static unsigned char GetKeySize(KeyContent eContent, KeyType eType);
    static CurvatureFunction GetCurvatureFunction(KeyContent eContent, KeyType eType);
    static InterpFunction GetInterpFunction(KeyContent eContent, KeyType eType);
    static InterpFunction GetInterpD1Function(KeyContent eContent, KeyType eType);
    static InterpFunction GetInterpD2Function(KeyContent eContent, KeyType eType);
    static FillDerivedValsFunction GetFillDerivedFunction(KeyContent eContent, KeyType eType);
    static CreateFunction GetCreateFunction(KeyContent eContent, KeyType eType);
    static SaveFunction GetSaveFunction(KeyContent eContent, KeyType eType);
    static EqualFunction GetEqualFunction(KeyContent eContent, KeyType eType);
    static CopyFunction GetCopyFunction(KeyContent eContent, KeyType eType);
    static ArrayFunction GetArrayFunction(KeyContent eContent, KeyType eType);
    static DeleteFunction GetDeleteFunction(KeyContent eContent, KeyType eType);
    static InsertFunction GetInsertFunction(KeyContent eContent, KeyType eType);
    static void CopySequence(KeyContent eContent, KeyType eType, const NiAnimationKey *pkOrigKeys, unsigned int uiOrigNumKeys, float fStartTime, float fEndTime, NiAnimationKey *&pkNewKeys, unsigned int &uiNewNumKeys);
    static void GuaranteeKeyAtStartAndEnd(KeyContent eContent, KeyType eType, NiAnimationKey *&pkKeys, unsigned int &uiNumKeys, float fStartTime, float fEndTime);
protected:
    NiAnimationKey(float);
    NiAnimationKey();
    static void SetCreateFunction(KeyContent eContent, KeyType eType, CreateFunction pCreate);
    static void SetCurvatureFunction(KeyContent eContent, KeyType eType, CurvatureFunction pCurve);
    static void SetInterpFunction(KeyContent eContent, KeyType eType, InterpFunction pInterp);
    static void SetInterpD1Function(KeyContent eContent, KeyType eType, InterpFunction pInterp);
    static void SetInterpD2Function(KeyContent eContent, KeyType eType, InterpFunction pInterp);
    static void SetEqualFunction(KeyContent eContent, KeyType eType, EqualFunction pEqual);
    static void SetCopyFunction(KeyContent eContent, KeyType eType, CopyFunction pCopy);
    static void SetArrayFunction(KeyContent eContent, KeyType eType, ArrayFunction pArray);
    static void SetDeleteFunction(KeyContent eContent, KeyType eType, DeleteFunction pDelete);
    static void SetInsertFunction(KeyContent eContent, KeyType eType, InsertFunction pInsert);
    static void SetSaveFunction(KeyContent eContent, KeyType eType, SaveFunction pSave);
    static void SetFillDerivedValsFunction(KeyContent eContent, KeyType eType, FillDerivedValsFunction fFillDerivedVals);
    static void SetKeySize(KeyContent eContent, KeyType eType, unsigned char ucKeySize);
public:
    static bool OkayToInsert(float fTime, const NiAnimationKey *pkKeys, unsigned int uiNumKeys, unsigned int &uiInsertAt, unsigned char ucSize);
protected:
    static CreateFunction ms_loaders[NUMKEYCONTENTS * NUMKEYTYPES];
    static CurvatureFunction ms_curves[NUMKEYCONTENTS * NUMKEYTYPES];
    static InterpFunction ms_interps[NUMKEYCONTENTS * NUMKEYTYPES];
    static InterpFunction ms_interpd1s[NUMKEYCONTENTS * NUMKEYTYPES];
    static InterpFunction ms_interpd2s[NUMKEYCONTENTS * NUMKEYTYPES];
    static EqualFunction ms_equals[NUMKEYCONTENTS * NUMKEYTYPES];
    static CopyFunction ms_copies[NUMKEYCONTENTS * NUMKEYTYPES];
    static ArrayFunction ms_arrays[NUMKEYCONTENTS * NUMKEYTYPES];
    static DeleteFunction ms_deletes[NUMKEYCONTENTS * NUMKEYTYPES];
    static InsertFunction ms_inserts[NUMKEYCONTENTS * NUMKEYTYPES];
    static SaveFunction ms_saves[NUMKEYCONTENTS * NUMKEYTYPES];
    static FillDerivedValsFunction ms_fillderived[NUMKEYCONTENTS * NUMKEYTYPES];
    static unsigned char ms_keysizes[NUMKEYCONTENTS * NUMKEYTYPES];
    float m_fTime;
};

#include "gamebryo/corelibs/nianimation/nianimationkey.inl"
