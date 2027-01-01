#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140008ff0
// BGSAIWorldLocationPrimitive::GetOuterBoundRadius   bgsaiworldlocationprimitive.cpp:242
namespace f4m_140008ff0 {
// src: PC_PDB_2019 0x140008ff0

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

struct SmartPtr_14000ac90
{
    TESObjectREFR* pObject;
};

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer(const unsigned int* apHandle, SmartPtr_14000ac90& arSmartPtr);

class NiPoint3
{
public:
    float Length() const
    {
        return sqrtf(x * x + y * y + z * z);
    }

    float x;
    float y;
    float z;
};

class BGSPrimitive
{
public:
    uint64_t unk00;
    uint32_t unk08;
    NiPoint3 kRadii;
};

class BGSAIWorldLocationPrimitive
{
public:
    virtual float GetOuterBoundRadius() const;

    unsigned int hRef;
    BGSPrimitive* pPrim;
};

float BGSAIWorldLocationPrimitive::GetOuterBoundRadius() const
{
    SmartPtr_14000ac90 spref;
    spref.pObject = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&hRef, spref);
    TESObjectREFR* pRef = spref.pObject;
    if (pRef)
    {
        float fRadius = pPrim->kRadii.Length();
        pRef->handleRefObject.DecRefCount();
        return fRadius;
    }
    return 0.0f;
}
}   // namespace f4m_140008ff0

// @f4 0x14000af60
// NiPoint3::Length   nipoint3.h:495
namespace f4m_14000af60 {
float NiPoint3_Length(float* v)
{
    float a = v[0] * v[0];
    float b = v[1] * v[1];
    float c = v[2] * v[2];
    return sqrtf(a + b + c);
}
}   // namespace f4m_14000af60

// @f4 0x14000afa0
// NiSqrt   nimath.inl:122
namespace f4m_14000afa0 {
// Square root of a float.
float NiSqrt(float value)
{
    return sqrtf(value);
}
}   // namespace f4m_14000afa0

// @f4 0x14000b210
// sqrt   math.h:541
namespace f4m_14000b210 {
// sqrt_f: square root of a single-precision value (src: reasoned from sqrtss in disasm).
// Plain leaf: sqrtss xmm0, xmm0; ret.
float sqrt_f(float value)
{
    return sqrtf(value);
}
}   // namespace f4m_14000b210
