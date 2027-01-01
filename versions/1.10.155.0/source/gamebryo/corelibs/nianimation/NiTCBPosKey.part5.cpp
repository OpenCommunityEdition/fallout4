#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

// @f4 0x141c537f0
// NiTCBPosKey::InterpolateD1   nitcbposkey.cpp:94
namespace f4m_141c53800 {
struct NiPoint3_141c53800
{
    float x, y, z;

    NiPoint3_141c53800() {}
    NiPoint3_141c53800(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3_141c53800 operator*(float s) const { return NiPoint3_141c53800(x * s, y * s, z * s); }
    NiPoint3_141c53800 operator+(const NiPoint3_141c53800& o) const { return NiPoint3_141c53800(x + o.x, y + o.y, z + o.z); }
};

class NiAnimationKey
{
public:
    float m_fTime;
};

class NiTCBPosKey
{
public:
    static void InterpolateD1(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey* pKey1, void* pResult);

    char pad00[0x28];
    NiPoint3_141c53800 m_DD;    // 0x28
    NiPoint3_141c53800 m_A;     // 0x34
    NiPoint3_141c53800 m_B;     // 0x40
};

// src: PC_PDB_2019 0x141c53800
void NiTCBPosKey::InterpolateD1(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey* pKey1, void* pResult)
{
    const NiTCBPosKey* key = (const NiTCBPosKey*)pKey0;
    NiPoint3_141c53800* result = (NiPoint3_141c53800*)pResult;
    *result = (key->m_A * 2.0f + key->m_B * (fTime * 3.0f)) * fTime + key->m_DD;
}
}   // namespace f4m_141c53800

// @f4 0x141c53890
// NiTCBPosKey::InterpolateD2   nitcbposkey.cpp:105
namespace f4m_141c538a0 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(fScalar * x, fScalar * y, fScalar * z); }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float x, y, z;
};

class NiAnimationKey {
public:
    float m_fTime;
};

class NiPosKey : public NiAnimationKey {
public:
    NiPoint3 m_Pos;
};

class NiTCBPosKey : public NiPosKey {
public:
    static void InterpolateD2(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey*, void* pResult);
    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    NiPoint3 m_DS;
    NiPoint3 m_DD;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

// src: PC_PDB_2019 0x141c538a0
void NiTCBPosKey::InterpolateD2(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey*, void* pResult)
{
    NiTCBPosKey* pTCB0 = (NiTCBPosKey*)pKey0;
    *(NiPoint3*)pResult = pTCB0->m_A * 2.0f + pTCB0->m_B * (6.0f * fTime);
}
}   // namespace f4m_141c538a0

// @f4 0x141c53a10
// NiTCBPosKey::FillDerivedVals   nitcbposkey.cpp:146
namespace f4m_141c53a20 {
struct CurveVector {
    float x, y, z;

    CurveVector(float a, float b, float c) : x(a), y(b), z(c) {}
    CurveVector(const CurveVector &other) : x(other.x), y(other.y), z(other.z) {}

    CurveVector &operator=(const CurveVector &other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    CurveVector operator-(const CurveVector &other) const {
        return CurveVector(x - other.x, y - other.y, z - other.z);
    }

    CurveVector operator+(const CurveVector &other) const {
        return CurveVector(x + other.x, y + other.y, z + other.z);
    }

    CurveVector operator*(float scale) const { return CurveVector(scale * x, scale * y, scale * z); }
};

struct TCBPositionKey {
    float time;
    CurveVector position;
    float tension, continuity, bias;
    CurveVector incoming, outgoing, quadratic, cubic;
};

void NiTCBPosKey_CalculateDVals(TCBPositionKey *key, const CurveVector &previous, const CurveVector &next,
                   float previousInterval, float nextInterval);

// src: reasoned from the registered TCB position-key tangent and coefficient calculations.
void FillTCBPositionCoefficients(TCBPositionKey *keys, unsigned count) {
    const unsigned last = count - 1;
    if (count >= 2) {
        NiTCBPosKey_CalculateDVals(keys, keys[0].position * 2.0f - keys[1].position, keys[1].position, 1.0f, 1.0f);
        for (unsigned i = 1, previousIndex = 0; i < last; ++i, ++previousIndex) {
            TCBPositionKey &center = keys[i];
            const TCBPositionKey &previous = keys[previousIndex];
            const TCBPositionKey &following = keys[i + 1];
            NiTCBPosKey_CalculateDVals(&center, previous.position, following.position, center.time - previous.time,
                          following.time - center.time);
        }
        const unsigned penultimate = count - 2;
        NiTCBPosKey_CalculateDVals(&keys[last], keys[penultimate].position,
                      keys[last].position * 2.0f - keys[penultimate].position, 1.0f, 1.0f);
    }
    for (unsigned i = 0; i < last; ++i) {
        TCBPositionKey &left = keys[i];
        const TCBPositionKey &right = keys[i + 1];
        const CurveVector &start = left.position;
        left.quadratic = (right.position - start) * 3.0f - (left.outgoing * 2.0f + right.incoming);
        left.cubic = (left.outgoing + right.incoming) - (right.position - start) * 2.0f;
    }
}
}   // namespace f4m_141c53a20

// @f4 0x141c53ca0
// NiTCBPosKey::CalculateDVals   nitcbposkey.cpp:115
namespace f4m_141c53cb0 {
struct CurveVector {
    float x, y, z;

    CurveVector(float a, float b, float c) : x(a), y(b), z(c) {}
    CurveVector(const CurveVector& other) : x(other.x), y(other.y), z(other.z) {}

    CurveVector& operator=(const CurveVector& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    CurveVector& operator+=(const CurveVector& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    CurveVector operator-(const CurveVector& other) const {
        return CurveVector(x - other.x, y - other.y, z - other.z);
    }

    CurveVector operator+(const CurveVector& other) const {
        CurveVector result = *this;
        result += other;
        return result;
    }

    CurveVector operator*(float scale) const {
        return CurveVector(scale * x, scale * y, scale * z);
    }

    CurveVector& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
};

struct TCBPositionKey {
    float time;
    CurveVector position;
    float tension, continuity, bias;
    CurveVector incoming, outgoing;
};

void NiTCBPosKey_CalculateDVals(TCBPositionKey* key, const CurveVector& previous, const CurveVector& next,
                   float previousInterval, float nextInterval)
{
    CurveVector before = key->position - previous;
    CurveVector after = next - key->position;

    float plusBias = 1.0f + key->bias;
    float minusBias = 1.0f - key->bias;
    float tension = (1.0f - key->tension) * 0.5f;
    float plusContinuity = (1.0f + key->continuity) * tension;
    float minusContinuity = (1.0f - key->continuity) * tension;

    key->incoming = before * (minusContinuity * plusBias) + after * (plusContinuity * minusBias);
    key->outgoing = before * (plusContinuity * plusBias) + after * (minusContinuity * minusBias);

    float invTime = 2.0f / (previousInterval + nextInterval);
    key->incoming *= previousInterval * invTime;
    key->outgoing *= nextInterval * invTime;
}
}   // namespace f4m_141c53cb0

// @f4 0x141c53f20
// NiTCBPosKey::`vector deleting destructor'
namespace f4m_141c53f30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiTCBPosKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c53f30

// @f4 0x142af2230
// `dynamic initializer for 'theNiTCBPosKeyautoloader''   nitcbposkey.cpp:20
namespace f4m_142af2240 {
// Static initializer: caches the result of NiTCBPosKey_RegisterLoader in NiTCBPosKeyautoloaderresult.

uint32_t NiTCBPosKey_RegisterLoader();

extern uint32_t NiTCBPosKeyautoloaderresult;

void init_theNiTCBPosKeyautoloader()
{
	NiTCBPosKeyautoloaderresult = NiTCBPosKey_RegisterLoader();
}
}   // namespace f4m_142af2240
