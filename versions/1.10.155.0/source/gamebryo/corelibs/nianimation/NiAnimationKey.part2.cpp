#include "f4_common.h"
#include <float.h>
#include <cmath>
#include <math.h>

// @f4 0x141c2c030
// NiAnimationKey::Equal   nianimationkey.cpp:116
namespace f4m_141c2c040 {
bool NiAnimationKey_Equal(float* a, float* b)
{
    return *a == *b;
}
}   // namespace f4m_141c2c040

// @f4 0x141c2c4a0
// NiAnimationKey::GuaranteeKeyAtStartAndEnd   nianimationkey.cpp:260
namespace f4m_141c2c4b0 {
class NiAnimationKey
{
public:
    enum KeyContent
    {
        FLOATKEY,
        POSKEY,
        ROTKEY,
        COLORKEY,
        TEXTKEY,
        BOOLKEY,
        NUMKEYCONTENTS
    };

    enum KeyType
    {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES
    };

    typedef void (*InsertFunction)(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);

    static void GuaranteeKeyAtStartAndEnd(KeyContent eContent, KeyType eType, NiAnimationKey*& pkKeys,
        unsigned int& uiNumKeys, float fStartTime, float fEndTime);

    float m_fTime;  // +0x0
};

// Per content/type insert functions and key sizes.
extern NiAnimationKey::InsertFunction NiAnimationKey_ms_inserts[];
extern unsigned char NiAnimationKey_ms_keysizes[];

class NiFloatKey : public NiAnimationKey
{
public:
    float m_fValue;  // +0x4
};

struct NiQuaternion
{
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

class NiRotKey : public NiAnimationKey
{
public:
    NiQuaternion m_quat;  // +0x4
};

class NiEulerRotKey : public NiRotKey
{
public:
    unsigned int m_uiNumKeys[3];        // +0x14
    NiAnimationKey::KeyType m_eType[3]; // +0x20
    unsigned char m_ucSizes[3];         // +0x2c
    NiFloatKey* m_apkKeys[3];           // +0x30
    unsigned int m_uiLastIdx[3];        // +0x48
};

// src: PC_PDB_2019 0x141c2c4b0
void NiAnimationKey::GuaranteeKeyAtStartAndEnd(KeyContent eContent, KeyType eType, NiAnimationKey*& pkKeys,
    unsigned int& uiNumKeys, float fStartTime, float fEndTime)
{
    if (eType == EULERKEY)
    {
        // Euler keys hold three float key arrays; fix each one up.
        NiEulerRotKey* pkEuler = (NiEulerRotKey*)pkKeys;
        for (unsigned int i = 0; i < 3; i++)
        {
            NiAnimationKey* pkERKeys = pkEuler->m_apkKeys[i];
            unsigned int uiNumERKeys = pkEuler->m_uiNumKeys[i];
            KeyType eERType = pkEuler->m_eType[i];
            if (uiNumERKeys)
            {
                GuaranteeKeyAtStartAndEnd(FLOATKEY, eERType, pkERKeys, uiNumERKeys, fStartTime, fEndTime);
            }
            pkEuler->m_apkKeys[i] = (NiFloatKey*)pkERKeys;
            pkEuler->m_uiNumKeys[i] = uiNumERKeys;
            pkEuler->m_eType[i] = eERType;
            pkEuler->m_uiLastIdx[i] = 0;
            pkEuler->m_ucSizes[i] = NiAnimationKey_ms_keysizes[FLOATKEY * NUMKEYTYPES + eERType];
        }
        return;
    }

    InsertFunction pfnInsert = NiAnimationKey_ms_inserts[eContent * NUMKEYTYPES + eType];
    if (uiNumKeys == 1 && pkKeys->m_fTime == fStartTime)
        return;

    pfnInsert(fStartTime, pkKeys, uiNumKeys);
    pfnInsert(fEndTime, pkKeys, uiNumKeys);
}
}   // namespace f4m_141c2c4b0

// @f4 0x142af1140
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af1150 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_ADDITIVE_CONSTANT_f;

void init_ISQRT_ADDITIVE_CONSTANT()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_f = result;
}
}   // namespace f4m_142af1150

// @f4 0x142af1160
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af1170 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_FACTOR_f;

void init_ISQRT_FACTOR()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_f = result;
}
}   // namespace f4m_142af1170
