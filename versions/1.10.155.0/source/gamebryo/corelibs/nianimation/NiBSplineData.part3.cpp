#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "NiRefObject.h"
#include <stddef.h>
#include <float.h>

// @f4 0x141c35230
// NiBSplineData::LoadBinary   nibsplinedata.cpp:210
namespace f4m_141c35240 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t, uint64_t, uint64_t);
void NiObject_LoadBinary();
uint64_t NiMalloc(uint64_t);

void NiBSplineData_LoadBinary(int64_t argument1,int64_t argument2)

{
  int64_t *value1;
  int64_t value2;
  uint64_t value3;
  
  NiObject_LoadBinary();
  value1 = *(int64_t **)(argument2 + 0x398);
  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x20), (uint64_t)(4));
  value1[1] = value1[1] + value2;
  if (*(uint32_t *)(argument1 + 0x20) != 0) {
    value3 = NiMalloc((uint64_t)((uint64_t)*(uint32_t *)(argument1 + 0x20) << 2));
    *(uint64_t *)(argument1 + 0x10) = value3;
    value1 = *(int64_t **)(argument2 + 0x398);
    value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(value3), (uint64_t)((uint64_t)*(uint32_t *)(argument1 + 0x20) << 2));
    value1[1] = value1[1] + value2;
  }
  value1 = *(int64_t **)(argument2 + 0x398);
  value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x24), (uint64_t)(4));
  value1[1] = value1[1] + value2;
  if (*(uint32_t *)(argument1 + 0x24) != 0) {
    value3 = NiMalloc((uint64_t)((uint64_t)*(uint32_t *)(argument1 + 0x24) * 2));
    *(uint64_t *)(argument1 + 0x18) = value3;
    value1 = *(int64_t **)(argument2 + 0x398);
    value2 = (*reinterpret_cast<const StoredCallback4*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(value3), (uint64_t)((uint64_t)*(uint32_t *)(argument1 + 0x24) * 2));
    value1[1] = value1[1] + value2;
  }
  return;
}
}   // namespace f4m_141c35240

// @f4 0x141c357b0
// NiBSplineData::GetValueDegree3   nibsplinedata.cpp:142
namespace f4m_141c357c0 {
// Cubic B-spline basis: the weights of the four control points around one time.
class CubicSplineBasis
{
public:
    void ComputeBasisWeights(float t, int& minIndex, int& maxIndex);

    int quantity;
    float values[4];
};

class NiBSplineBasisData;
CubicSplineBasis* NiBSplineBasisData_GetDegree3Basis(NiBSplineBasisData* basisData);

// B-spline control point data (an NiObject): control point floats after the ref count.
class NiBSplineData
{
public:
    void* vtable;
    unsigned int refCount;
    float* controlPoints;
};

// Evaluates a degree 3 B-spline of `dimension` floats at time t into out.
// handle is the offset of this curve's control points in the shared float array.
void NiBSplineData_GetValueDegree3(NiBSplineData* self, float t, float* out, unsigned int dimension,
                   NiBSplineBasisData* basisData, unsigned int handle)
{
    int minIndex = 0;
    int maxIndex = 0;
    CubicSplineBasis* basis = NiBSplineBasisData_GetDegree3Basis(basisData);
    basis->ComputeBasisWeights(t, minIndex, maxIndex);

    const float* src = self->controlPoints + handle + minIndex * dimension;
    float weight = basis->values[0];
    for (unsigned int i = 0; i < dimension; ++i)
        out[i] = weight * *src++;

    for (int k = minIndex + 1, j = 1; k <= maxIndex; ++k, ++j)
    {
        weight = basis->values[j];
        for (unsigned int i = 0; i < dimension; ++i)
            out[i] += weight * *src++;
    }
}
}   // namespace f4m_141c357c0

// @f4 0x141c359c0
// NiBSplineData::GetCompactedValueDegree3   nibsplinedata.cpp:170
namespace f4m_141c359d0 {
// src: Gamebryo 2.6 CoreLibs/NiAnimation/NiBSplineData.cpp:166, NiBSplineBasis.inl:162
// src: PC_PDB_2019 0x141c359d0 (NiBSplineData::GetCompactedValueDegree3)
// src: PC_PDB_2019 0x141c35d40 (NiBSplineBasis<float, 3>::Compute)

class NiObject : public NiRefObject
{
public:
};

template <class REAL, int DEGREE>
class NiBSplineBasis
{
public:
    inline void Compute(REAL fTime, int& iMin, int& iMax) const;
    inline REAL GetValue(int i) const { return m_afValue[i]; }

private:
    int m_iQuantity;
    mutable REAL m_afValue[DEGREE + 1];
    mutable REAL m_fLastTime;
    mutable int m_iMin;
    mutable int m_iMax;
};

// @f4-second-body 0x141c35d40
template <>
inline void NiBSplineBasis<float, 3>::Compute(float fTime, int& iMin, int& iMax) const
{
    int iQm3 = m_iQuantity - 3;
    int i;

    if (fTime == m_fLastTime)
    {
        iMin = m_iMin;
        iMax = m_iMax;
        return;
    }
    m_fLastTime = fTime;

    if (fTime < 1.0f)
    {
        i = 3 + (int)(fTime * (float)iQm3);
    }
    else
    {
        i = m_iQuantity - 1;
    }

    m_iMin = iMin = i - 3;
    m_iMax = iMax = i;

    float fQm3 = (float)iQm3;
    float fT = fQm3 * fTime;

    const float fOneThird = 1.0f / 3.0f;

    if (m_iQuantity >= 7)
    {
        int iQm2 = iQm3 + 1, iQm1 = iQm2 + 1;

        float fG0 = (i > 5 ? (float)(i - 5) : 0.0f);
        float fG1 = (i > 4 ? (float)(i - 4) : 0.0f);
        float fG2 = (float)(i - 3);
        float fG3 = (float)(i - 2);
        float fG4 = (i < iQm2 ? (float)(i - 1) : (float)iQm3);
        float fG5 = (i < iQm3 ? (float)i : (float)iQm3);

        float fInvG3mG1 = (i == 3 ? 1.0f : 0.5f);
        float fInvG4mG2 = (i == iQm1 ? 1.0f : 0.5f);
        float fInvG3mG0 = (i == 3 ? 1.0f : (i == 4 ? 0.5f : fOneThird));
        float fInvG4mG1 = (i == 3 || i == iQm1 ? 0.5f : fOneThird);
        float fInvG5mG2 = (i == iQm1 ? 1.0f : (i == iQm2 ? 0.5f : fOneThird));

        float fTmG0 = fT - fG0;
        float fTmG1 = fT - fG1;
        float fTmG2 = fT - fG2;
        float fG3mT = fG3 - fT;
        float fG4mT = fG4 - fT;
        float fG5mT = fG5 - fT;

        float fExpr0 = fG3mT * fInvG3mG1;
        float fExpr1 = fTmG2 * fInvG4mG2;
        float fExpr2 = fInvG3mG0 * fG3mT * fExpr0;
        float fExpr3 = fInvG4mG1 * (fTmG1 * fExpr0 + fG4mT * fExpr1);
        float fExpr4 = fInvG5mG2 * fTmG2 * fExpr1;

        m_afValue[0] = fG3mT * fExpr2;
        m_afValue[1] = fTmG0 * fExpr2 + fG4mT * fExpr3;
        m_afValue[2] = fTmG1 * fExpr3 + fG5mT * fExpr4;
        m_afValue[3] = fTmG2 * fExpr4;
        return;
    }

    if (m_iQuantity == 6)
    {
        if (i == 3)
        {
            float f1mT = 1.0f - fT;
            float f2mT = 2.0f - fT;
            float f3mT = 3.0f - fT;
            float fHalfT = 0.5f * fT;
            float f1mTSqr = f1mT * f1mT;
            float fExpr0 = 0.5f * (fT * f1mT + f2mT * fHalfT);
            float fExpr1 = fOneThird * fT * fHalfT;

            m_afValue[0] = f1mT * f1mTSqr;
            m_afValue[1] = fT * f1mTSqr + f2mT * fExpr0;
            m_afValue[2] = fT * fExpr0 + f3mT * fExpr1;
            m_afValue[3] = fT * fExpr1;
        }
        else if (i == 4)
        {
            float fTm1 = fT - 1.0f;
            float f2mT = 2.0f - fT;
            float f3mT = 3.0f - fT;
            float fHalfT = 0.5f * fT;
            float f1mHalfT = 1.0f - fHalfT;
            float fHalfTm1 = 0.5f * fTm1;
            float f1mHalfTSqr = f1mHalfT * f1mHalfT;
            float fExpr = fOneThird * (fT * f1mHalfT + f3mT * fHalfTm1);
            float fHalfTm1Sqr = fHalfTm1 * fHalfTm1;

            m_afValue[0] = f2mT * f1mHalfTSqr;
            m_afValue[1] = fT * f1mHalfTSqr + f3mT * fExpr;
            m_afValue[2] = fT * fExpr + f3mT * fHalfTm1Sqr;
            m_afValue[3] = fTm1 * fHalfTm1Sqr;
        }
        else
        {
            float fTm1 = fT - 1.0f;
            float fTm2 = fT - 2.0f;
            float f3mT = 3.0f - fT;
            float fHalf3mT = 0.5f * f3mT;
            float fTm2Sqr = fTm2 * fTm2;
            float fExpr0 = fOneThird * f3mT * fHalf3mT;
            float fExpr1 = 0.5f * (fTm1 * fHalf3mT + f3mT * fTm2);

            m_afValue[0] = f3mT * fExpr0;
            m_afValue[1] = fT * fExpr0 + f3mT * fExpr1;
            m_afValue[2] = fTm1 * fExpr1 + f3mT * fTm2Sqr;
            m_afValue[3] = fTm2 * fTm2Sqr;
        }
        return;
    }

    if (m_iQuantity == 5)
    {
        if (i == 3)
        {
            float f1mT = 1.0f - fT;
            float f2mT = 2.0f - fT;
            float fHalfT = 0.5f * fT;
            float f1mTSqr = f1mT * f1mT;
            float fExpr = 0.5f * (fT * f1mT + f2mT * fHalfT);
            float fHalfTSqr = fHalfT * fHalfT;

            m_afValue[0] = f1mT * f1mTSqr;
            m_afValue[1] = fT * f1mTSqr + f2mT * fExpr;
            m_afValue[2] = fT * fExpr + f2mT * fHalfTSqr;
            m_afValue[3] = fT * fHalfTSqr;
        }
        else
        {
            float fTm1 = fT - 1.0f;
            float f2mT = 2.0f - fT;
            float fHalfT = 0.5f * fT;
            float fTm1Sqr = fTm1 * fTm1;
            float f1mHalfT = 1.0f - fHalfT;
            float f1mHalfTSqr = f1mHalfT * f1mHalfT;
            float fExpr = f1mHalfT * (fHalfT + fTm1);

            m_afValue[0] = f2mT * f1mHalfTSqr;
            m_afValue[1] = fT * f1mHalfTSqr + f2mT * fExpr;
            m_afValue[2] = fT * fExpr + f2mT * fTm1Sqr;
            m_afValue[3] = fTm1 * fTm1Sqr;
        }
        return;
    }

    if (m_iQuantity == 4)
    {
        float f1mT = 1.0f - fT;
        float fTSqr = fT * fT;
        float f1mTSqr = f1mT * f1mT;

        m_afValue[0] = f1mT * f1mTSqr;
        m_afValue[1] = 3.0f * fT * f1mTSqr;
        m_afValue[2] = 3.0f * fTSqr * f1mT;
        m_afValue[3] = fT * fTSqr;
        return;
    }
}

class NiBSplineBasisData : public NiObject
{
public:
    NiBSplineBasis<float, 3>& GetDegree3Basis_FUN_141c35110();

protected:
    NiBSplineBasis<float, 3> m_kBasisDegree3;
};

class NiCompUtility
{
public:
    static void DecompressFloatArray(const short* pasSource,
        unsigned int uiSourceCount, float fOffset, float fHalfRange,
        float* pafDest, unsigned int uiDestCount);
};

class NiBSplineData : public NiObject
{
public:
    typedef unsigned int Handle;

    const short* GetCompactControlPoint(Handle kHandle,
        unsigned int uiIndex, unsigned int uiDimension) const
    {
        return &((m_pasCompactControlPoints + kHandle)[uiIndex * uiDimension]);
    }

    void GetCompactedValueDegree3(float fTime, float* afPos,
        unsigned int uiDimension, NiBSplineBasisData* pkBasisData,
        Handle kControlPointHandle, float fOffset, float fHalfRange) const;

protected:
    float* m_pafControlPoints;
    short* m_pasCompactControlPoints;
    unsigned int m_uiControlPointCount;
    unsigned int m_uiCompactControlPointCount;
};

void NiBSplineData::GetCompactedValueDegree3(float fTime, float* afPos,
    unsigned int uiDimension, NiBSplineBasisData* pkBasisData,
    Handle kControlPointHandle, float fOffset, float fHalfRange) const
{
    int iMin, iMax;
    NiBSplineBasis<float, 3>& kBasis = pkBasisData->GetDegree3Basis_FUN_141c35110();
    kBasis.Compute(fTime, iMin, iMax);

    const short* psSource = GetCompactControlPoint(kControlPointHandle,
        iMin, uiDimension);

    unsigned int uiNumItems = uiDimension * 4;
    float afSource[16];

    NiCompUtility::DecompressFloatArray(psSource, uiNumItems,
        fOffset, fHalfRange, afSource, uiNumItems);

    float fBasisValue = kBasis.GetValue(0);
    unsigned int srcIdx = 0;
    unsigned int j;
    for (j = 0; j < uiDimension; j++)
        afPos[j] = fBasisValue * afSource[srcIdx++];

    for (int i = iMin + 1, iIndex = 1; i <= iMax; i++, iIndex++)
    {
        fBasisValue = kBasis.GetValue(iIndex);
        for (j = 0; j < uiDimension; j++)
            afPos[j] += fBasisValue * afSource[srcIdx++];
    }
}
}   // namespace f4m_141c359d0

// @f4 0x141c35d30
// NiBSplineBasis<float,3>::Compute   nibsplinebasis.inl:166
namespace f4m_141c35d40 {
struct CubicSplineBasis
{
    int count;
    float weight0, weight1, weight2, weight3;
    float lastTime;
    int first, last;
    void ComputeBasisWeights(float time, int& start, int& end);
};
// Caches the span for a time value and computes the four cubic spline basis weights, handling counts from 4 to 7 and above.
// src: Fallout New Vegas CubicSplineBasis::ComputeBasisWeights reference.
void CubicSplineBasis::ComputeBasisWeights(float time, int& start, int& end)
{
    if (*reinterpret_cast<unsigned int*>(&time) == *reinterpret_cast<unsigned int*>(&lastTime))
    {
        start = first;
        end = last;
        return;
    }
    *reinterpret_cast<unsigned int*>(&lastTime) = *reinterpret_cast<unsigned int*>(&time);
    int iSpanCount = count - 3;
    int span = !(time >= 1.0f) ? int(time * iSpanCount) + 3 : count - 1;
    first = start = span - 3;
    last = end = span;
    float scaledTime = float(iSpanCount) * time;
    const float third = 1.0f / 3.0f;
    if (count >= 7)
    {
        int n1 = iSpanCount + 1;
        int n2 = n1 + 1;
        float a = span > 5 ? float(span - 5) : 0.0f;
        float b = span > 4 ? float(span - 4) : 0.0f;
        float c = float(span - 3);
        float d = float(span - 2);
        float e = span < n1 ? float(span - 1) : float(iSpanCount);
        float f = span < iSpanCount ? float(span) : float(iSpanCount);
        float invDB = span == 3 ? 1.0f : 0.5f;
        float invEC = span == n2 ? 1.0f : 0.5f;
        float invDA = span == 3 ? 1.0f : span == 4 ? 0.5f : third;
        float invEB = span == 3 || span == n2 ? 0.5f : third;
        float invFC = span == n2 ? 1.0f : span == n1 ? 0.5f : third;
        float tb = scaledTime - b;
        float tc = scaledTime - c;
        float dt = d - scaledTime;
        float et = e - scaledTime;
        float lower = dt * invDB;
        float upper = tc * invEC;
        float left = dt * invDA * lower;
        float middle = (lower * tb + upper * et) * invEB;
        float right = upper * (tc * invFC);
        weight0 = dt * left;
        float ta = scaledTime - a;
        weight1 = et * middle + left * ta;
        float ft = f - scaledTime;
        weight2 = middle * tb + ft * right;
        weight3 = tc * right;
    }
    else if (count == 6)
    {
        if (span == 3)
        {
            float dt = 1.0f - scaledTime;
            float et = 2.0f - scaledTime;
            float upper = scaledTime * 0.5f;
            float left = dt * dt;
            float middle = 0.5f * (upper * et + dt * scaledTime);
            float right = upper * (scaledTime * third);
            weight0 = dt * left;
            weight1 = left * scaledTime + et * middle;
            float ft = 3.0f - scaledTime;
            weight2 = middle * scaledTime + ft * right;
            weight3 = scaledTime * right;
        }
        else if (span == 4)
        {
            float tc = scaledTime - 1.0f;
            float et = 3.0f - scaledTime;
            float halfTime = scaledTime * 0.5f;
            float lower = 1.0f - halfTime;
            float upper = 0.5f * tc;
            float left = lower * lower;
            float middle = (lower * scaledTime + upper * et) * third;
            float right = upper * upper;
            float dt = 2.0f - scaledTime;
            weight0 = dt * left;
            weight1 = left * scaledTime + middle * et;
            weight2 = scaledTime * middle + et * right;
            weight3 = right * tc;
        }
        else
        {
            float tb = scaledTime - 1.0f;
            float tc = scaledTime - 2.0f;
            float dt = 3.0f - scaledTime;
            float lower = dt * 0.5f;
            float right = tc * tc;
            float left = (dt * third) * lower;
            float middle = 0.5f * (lower * tb + dt * tc);
            weight0 = left * dt;
            weight1 = scaledTime * left + middle * dt;
            weight2 = tb * middle + dt * right;
            weight3 = right * tc;
        }
    }
    else if (count == 5)
    {
        if (span == 3)
        {
            float dt = 1.0f - scaledTime;
            float et = 2.0f - scaledTime;
            float upper = scaledTime * 0.5f;
            float left = dt * dt;
            float middle = 0.5f * (upper * et + dt * scaledTime);
            float right = upper * upper;
            weight0 = dt * left;
            weight1 = left * scaledTime + middle * et;
            weight2 = middle * scaledTime + et * right;
            weight3 = scaledTime * right;
        }
        else
        {
            float tc = scaledTime - 1.0f;
            float dt = 2.0f - scaledTime;
            float halfTime = scaledTime * 0.5f;
            float right = tc * tc;
            float lower = 1.0f - halfTime;
            float left = lower * lower;
            float middle = (halfTime + tc) * lower;
            weight0 = left * dt;
            weight1 = left * scaledTime + middle * dt;
            weight2 = scaledTime * middle + dt * right;
            weight3 = right * tc;
        }
    }
    else if (count == 4)
    {
        float lower = 1.0f - scaledTime;
        float right = scaledTime * scaledTime;
        float left = lower * lower;
        weight0 = left * lower;
        weight1 = left * (scaledTime * 3.0f);
        weight2 = lower * (3.0f * right);
        weight3 = scaledTime * right;
    }
}
}   // namespace f4m_141c35d40

// @f4 0x141c362f0
// NiBSplineBasis<float,3>::GetValue   nibsplinebasis.inl:135
namespace f4m_141c36300 {
struct Floats_141c36300
{
    float pad;
    float values[1];

    float NiBSplineBasis_GetValue(int i) const;
};

float Floats_141c36300::NiBSplineBasis_GetValue(int i) const
{
    return values[i];
}
}   // namespace f4m_141c36300

// @f4 0x142af15e0
// `dynamic initializer for 'NiBSplineData::ms_RTTI''   nibsplinedata.cpp:21
namespace f4m_142af15f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineData type by name.  src: STRING "NiBSplineData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineData_ms_RTTI, "NiBSplineData", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af15f0
