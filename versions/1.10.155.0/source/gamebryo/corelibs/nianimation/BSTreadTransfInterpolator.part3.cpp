#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141c4a3a0
// BSTreadTransfInterpolator::Update   bstreadtransfinterpolator.cpp:172
namespace f4m_141c4a3b0 {
struct NiFloatData // src: PDB 1.10.155
{
    char pad0[0x10];
    unsigned int m_uiNumKeys;  // 0x10
    void* m_pkKeys;            // 0x18
    int m_eType;               // 0x20
    unsigned char m_ucKeySize; // 0x24
};

struct NiKeyBasedInterpolator // src: PDB 1.10.155
{
    char pad0[0x10];
    float m_fLastTime; // 0x10
    char pad1[0x4];
};

struct BSTreadTransfInterpolator : NiKeyBasedInterpolator // src: PDB 1.10.155
{
    void* Links;                // 0x18
    unsigned int uiNumLinks;    // 0x20
    float fCurrLerp;            // 0x24
    float fDiffLerp;            // 0x28
    unsigned int uiLastLerpIdx; // 0x2c
    NiFloatData* spLerpData;    // 0x30
};

extern const float DAT_142c48d60;

float __fastcall NiFloatKey_GenInterp(float afTime, void* pkKeys, int eType, unsigned int numKeys, unsigned int* pLastIdx, unsigned char ucSize); // NiFloatKey::GenInterp  // src: PDB 1.10.155

// BSTreadTransfInterpolator::Update  // src: PC_PDB_2019 0x141c4a3b0
bool __fastcall BSTreadTransfInterpolator_Update(BSTreadTransfInterpolator* thisPtr, float afTime, void* pTarget, void* pValue)
{
    NiFloatData* data = thisPtr->spLerpData;
    unsigned int numKeys = data->m_uiNumKeys;
    int eType = data->m_eType;
    unsigned char ucSize = data->m_ucKeySize;
    float currentTime = afTime;
    void* keys = data->m_pkKeys;

    if (numKeys != 0)
    {
        unsigned int lastIdx = thisPtr->uiLastLerpIdx;
        float interp = NiFloatKey_GenInterp(afTime, keys, eType, numKeys, &lastIdx, ucSize);
        bool wentBack = currentTime < thisPtr->m_fLastTime;
        thisPtr->uiLastLerpIdx = lastIdx;
        float result = interp;
        if (wentBack)
        {
            float curr = thisPtr->fCurrLerp;
            if (result < curr)
                thisPtr->fDiffLerp = (DAT_142c48d60 - curr) + result;
            else
                thisPtr->fDiffLerp = result - curr;
        }
        else
        {
            thisPtr->fDiffLerp = result - thisPtr->fCurrLerp;
        }
        thisPtr->fCurrLerp = result;
    }
    thisPtr->m_fLastTime = currentTime;
    return true;
}
}   // namespace f4m_141c4a3b0

// @f4 0x142af1e50
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af1e60 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float ISQRT_ADDITIVE_CONSTANT_f;

// Dynamic initializer: the scale is the numerator over the square root of the base value.
void init_ISQRT_ADDITIVE_CONSTANT()
{
    ISQRT_ADDITIVE_CONSTANT_f = DAT_142d055b4 / sqrtf(DAT_142d055b0);
}
}   // namespace f4m_142af1e60

// @f4 0x142af1e70
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af1e80 {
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
}   // namespace f4m_142af1e80
