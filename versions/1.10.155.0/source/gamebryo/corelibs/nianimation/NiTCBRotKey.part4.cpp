#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>
#include <new>

// @f4 0x141c53fb0
// NiTCBRotKey::RegisterLoader   nitcbrotkey.cpp:20
namespace f4m_141c53fc0 {
extern uint8_t bRegistered;
extern unsigned char NiTCBRotKey_CreateFromStream[];
extern uint64_t DAT_145c0aad8;
extern unsigned char NiTCBRotKey_SaveToStream[];
extern uint8_t DAT_145c0b7ef;
extern uint64_t DAT_145c0b618;
extern unsigned char NiTCBRotKey_Copy[];
extern uint64_t DAT_145c0abf8;
extern uint64_t DAT_145c0b198;
extern unsigned char NiTCBRotKey_CreateArray[];
extern uint64_t DAT_145c0ae38;
extern uint64_t DAT_145c0b2b8;
extern unsigned char NiTCBRotKey_DeleteArray[];
extern uint64_t DAT_145c0af58;
extern uint64_t DAT_145c0b3d8;
extern unsigned char NiTCBRotKey_Interpolate[];
extern uint64_t DAT_145c0ad18;
extern unsigned char NiTCBRotKey_Equal[];
extern uint64_t DAT_145c0b078;
extern unsigned char NiTCBRotKey_FillDerivedVals[];
extern uint64_t DAT_145c0b738;
extern unsigned char NiTCBRotKey_Insert[];
extern uint64_t DAT_145c0b4f8;

uint32_t NiTCBRotKey_RegisterLoader()
{
    const uint8_t value1 = bRegistered;
    if (!(value1 == 0)) {
        return 0;
    }
    bRegistered = 1;
    DAT_145c0aad8 = reinterpret_cast<uintptr_t>(NiTCBRotKey_CreateFromStream);
    DAT_145c0b7ef = 0x40;
    DAT_145c0b618 = reinterpret_cast<uintptr_t>(NiTCBRotKey_SaveToStream);
    DAT_145c0abf8 = static_cast<uint64_t>(0);
    DAT_145c0b198 = reinterpret_cast<uintptr_t>(NiTCBRotKey_Copy);
    DAT_145c0ae38 = static_cast<uint64_t>(0);
    DAT_145c0b2b8 = reinterpret_cast<uintptr_t>(NiTCBRotKey_CreateArray);
    DAT_145c0af58 = static_cast<uint64_t>(0);
    DAT_145c0b3d8 = reinterpret_cast<uintptr_t>(NiTCBRotKey_DeleteArray);
    DAT_145c0ad18 = reinterpret_cast<uintptr_t>(NiTCBRotKey_Interpolate);
    DAT_145c0b078 = reinterpret_cast<uintptr_t>(NiTCBRotKey_Equal);
    DAT_145c0b738 = reinterpret_cast<uintptr_t>(NiTCBRotKey_FillDerivedVals);
    DAT_145c0b4f8 = reinterpret_cast<uintptr_t>(NiTCBRotKey_Insert);
    return static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1);
}
}   // namespace f4m_141c53fc0

// @f4 0x141c54250
// NiTCBRotKey::LoadBinary   nitcbrotkey.cpp:209
namespace f4m_141c54260 {
struct SaveStream
{
    virtual void Close();
    virtual void Flush();
    virtual void Seek();
    virtual void GetSize();
    virtual void Read();
    virtual size_t Write(const void* source, size_t size);

    size_t position;

    void WriteValue(const uint32_t& value)
    {
        position += Write(&value, sizeof(value));
    }
};

struct SaveWriter
{
    unsigned char writerState[0x398];
    SaveStream* stream;
};

struct SaveRecord
{
    uint32_t recordType;
    uint32_t recordHeader[4];
    uint32_t firstValue;
    uint32_t secondValue;
    uint32_t thirdValue;
};

void NiRotKey_LoadBinary(const SaveRecord* record, SaveWriter* writer);

void NiTCBRotKey_LoadBinary(const SaveRecord* record, SaveWriter* writer)
{
    NiRotKey_LoadBinary(record, writer);
    writer->stream->WriteValue(record->firstValue);
    writer->stream->WriteValue(record->secondValue);
    writer->stream->WriteValue(record->thirdValue);
}
}   // namespace f4m_141c54260

// @f4 0x141c54900
// NiTCBRotKey::FillDerivedVals   nitcbrotkey.cpp:126
namespace f4m_141c54910 {
class NiAnimationKey {
public:
    float m_fTime;
};

class NiQuaternion {
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

class NiRotKey : public NiAnimationKey {
public:
    static void FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);
};

class NiTCBRotKey : public NiRotKey {
public:
    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    NiQuaternion m_A;
    NiQuaternion m_B;

    void CalculateDVals(const NiTCBRotKey* pkPrev, const NiTCBRotKey* pkNext);
    static void FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);
};

extern "C" void NiRotKey_FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);
extern "C" void NiTCBRotKey_CalculateDVals(NiTCBRotKey* key, const NiTCBRotKey* pkPrev, const NiTCBRotKey* pkNext);

// src: PC_PDB_2019 0x141c54910
void NiTCBRotKey::FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize)
{
    if (uiNumKeys < 2)
        return;

    unsigned int count = uiNumKeys;
    NiTCBRotKey* keys = static_cast<NiTCBRotKey*>(pkKeys);
    NiRotKey_FillDerivedVals(pkKeys, uiNumKeys, ucSize);

    NiTCBRotKey_CalculateDVals(keys, keys, reinterpret_cast<NiTCBRotKey*>(reinterpret_cast<uint8_t*>(keys) + 0x40));

    unsigned int last = count - 1;
    if (last <= 1)
        goto tail;

    NiTCBRotKey* current = keys;
    uint64_t loopCount = static_cast<uint64_t>(last - 1);
    do {
        NiTCBRotKey* next = reinterpret_cast<NiTCBRotKey*>(reinterpret_cast<uint8_t*>(current) + 0x40);
        NiTCBRotKey_CalculateDVals(next, current, reinterpret_cast<NiTCBRotKey*>(reinterpret_cast<uint8_t*>(current) + 0x80));
        current = next;
        --loopCount;
    } while (loopCount != 0);

tail:
    NiTCBRotKey* tail = reinterpret_cast<NiTCBRotKey*>(reinterpret_cast<uint8_t*>(keys) + (static_cast<size_t>(last) << 6));
    NiTCBRotKey* prev = reinterpret_cast<NiTCBRotKey*>(reinterpret_cast<uint8_t*>(keys) + (static_cast<size_t>(count - 2) << 6));
    NiTCBRotKey_CalculateDVals(tail, prev, tail);
}
}   // namespace f4m_141c54910

// @f4 0x141c549b0
// NiTCBRotKey::CalculateDVals   nitcbrotkey.cpp:88
namespace f4m_141c549c0 {
// src: PC_PDB_2019 0x141c549c0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)

// src: PDB 1.10.155 (members, constructors, operators, UnitInverse, Exp, Log and their parameters)
class NiQuaternion
{
public:
    NiQuaternion() {}
    NiQuaternion(float w, float x, float y, float z);

    NiQuaternion operator+(const NiQuaternion& q) const;
    NiQuaternion operator-(const NiQuaternion& q) const;
    NiQuaternion& operator*=(const NiQuaternion& q);

    NiQuaternion operator*(const NiQuaternion& q) const
    {
        NiQuaternion qtemp = *this;
        return qtemp *= q;
    }

    friend NiQuaternion operator*(float scale, const NiQuaternion& q)
    {
        return NiQuaternion(scale * q.m_fW, scale * q.m_fX, scale * q.m_fY, scale * q.m_fZ);
    }

    static NiQuaternion UnitInverse(const NiQuaternion& p);
    static NiQuaternion Exp(const NiQuaternion& q);
    static NiQuaternion Log(const NiQuaternion& q);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PDB 1.10.155 (member)
class NiAnimationKey
{
protected:
    float m_fTime;
};

// src: PDB 1.10.155 (base, member)
class NiRotKey : public NiAnimationKey
{
protected:
    NiQuaternion m_quat;
};

// src: PDB 1.10.155 (base, members, CalculateDVals and its parameters)
class NiTCBRotKey : public NiRotKey
{
protected:
    void CalculateDVals(const NiTCBRotKey* pPrev, const NiTCBRotKey* pNext);

    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    NiQuaternion m_A;
    NiQuaternion m_B;
};

// The control quaternions on each side of this key for squad interpolation: the tangents are weighted sums of the
// logarithms of the turns from the previous key and to the next one, weighted by the key's tension, continuity and
// bias and by where this key lies between its neighbours in time.
void NiTCBRotKey::CalculateDVals(const NiTCBRotKey* pPrev, const NiTCBRotKey* pNext)
{
    // the turns from the previous key to this one and from this one to the next, as logarithms
    NiQuaternion logPrev = NiQuaternion::Log(NiQuaternion::UnitInverse(pPrev->m_quat) * m_quat);
    NiQuaternion logNext = NiQuaternion::Log(NiQuaternion::UnitInverse(m_quat) * pNext->m_quat);

    // the tension, continuity and bias factors
    float inverseSpan = 1.0f / (pNext->m_fTime - pPrev->m_fTime);
    float tension = 1.0f - m_fTension;
    float continuityLess = 1.0f - m_fContinuity;
    float continuityMore = 1.0f + m_fContinuity;
    float biasLess = 1.0f - m_fBias;
    float biasMore = 1.0f + m_fBias;

    // the outgoing tangent and the control quaternion after this key
    float share = (m_fTime - pPrev->m_fTime) * inverseSpan;
    float prevWeight = share * tension * continuityMore * biasMore;
    float nextWeight = share * tension * continuityLess * biasLess;
    NiQuaternion Tout = nextWeight * logNext + prevWeight * logPrev;
    m_A = m_quat * NiQuaternion::Exp(0.5f * (Tout - logNext));

    // the incoming tangent and the control quaternion before this key
    share = (pNext->m_fTime - m_fTime) * inverseSpan;
    prevWeight = share * tension * continuityLess * biasMore;
    nextWeight = share * tension * continuityMore * biasLess;
    NiQuaternion Tin = nextWeight * logNext + prevWeight * logPrev;
    m_B = m_quat * NiQuaternion::Exp(0.5f * (logPrev - Tin));
}
}   // namespace f4m_141c549c0

// @f4 0x142af22a0
// `dynamic initializer for 'theNiTCBRotKeyautoloader''   nitcbrotkey.cpp:20
namespace f4m_142af22b0 {
extern uint32_t NiTCBRotKeyautoloaderresult;
uint32_t NiTCBRotKey_RegisterLoader();

void init_theNiTCBRotKeyautoloader()
{
    NiTCBRotKeyautoloaderresult = NiTCBRotKey_RegisterLoader();
}
}   // namespace f4m_142af22b0
