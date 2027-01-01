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

// @f4 0x141c54070
// NiTCBRotKey::RegisterSupportedFunctions   nitcbrotkey.cpp:25
namespace f4m_141c54080 {
extern "C" {
void NiTCBRotKey_Interpolate_2(void);
void NiTCBRotKey_Equal_2(void);
void NiTCBRotKey_FillDerivedVals_2(void);
void NiTCBRotKey_Insert_2(void);
extern void* NiAnimationKey_ms_interps[];
extern void* NiAnimationKey_ms_curves[];
extern void* NiAnimationKey_ms_equals[];
extern void* NiAnimationKey_ms_interpd1s[];
extern void* NiAnimationKey_ms_fillderived[];
extern void* NiAnimationKey_ms_interpd2s[];
extern void* NiAnimationKey_ms_inserts[];
}

// Registers handler slot callbacks in global dispatch tables.
// src: reasoned name
void RegisterHandlerSlot_141c54080(int a, int b) {
    intptr_t idx = (intptr_t)a * 6 + b;
    NiAnimationKey_ms_interps[idx] = (void*)&NiTCBRotKey_Interpolate_2;
    NiAnimationKey_ms_curves[idx] = 0;
    NiAnimationKey_ms_equals[idx] = (void*)&NiTCBRotKey_Equal_2;
    NiAnimationKey_ms_interpd1s[idx] = 0;
    NiAnimationKey_ms_fillderived[idx] = (void*)&NiTCBRotKey_FillDerivedVals_2;
    NiAnimationKey_ms_interpd2s[idx] = 0;
    NiAnimationKey_ms_inserts[idx] = (void*)&NiTCBRotKey_Insert_2;
}
}   // namespace f4m_141c54080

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

// @f4 0x141c542e0
// NiTCBRotKey::SaveToStream   nitcbrotkey.cpp:219
namespace f4m_141c542f0 {
class Stream_141c542f0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t Read(void* destination, uint32_t size);

    uint64_t position;
};

struct Loader_141c542f0 {
    uint8_t unk00[0x3a0];
    Stream_141c542f0* stream;
};

struct Record_141c542f0 {
    uint8_t unk00[0x14];
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint8_t unk20[0x20];
};

void NiRotKey_SaveBinary(Loader_141c542f0* loader, Record_141c542f0* record);

void NiTCBRotKey_SaveToStream_2(Loader_141c542f0* loader, Record_141c542f0* records, uint32_t count)
{
    for (uint32_t i = 0; i < count; i++)
    {
        Record_141c542f0* record = &records[i];
        NiRotKey_SaveBinary(loader, record);
        Stream_141c542f0* stream = loader->stream;
        stream->position += stream->Read(&record->first, 4);
        stream = loader->stream;
        stream->position += stream->Read(&record->second, 4);
        stream = loader->stream;
        stream->position += stream->Read(&record->third, 4);
    }
}
}   // namespace f4m_141c542f0

// @f4 0x141c543a0
// NiTCBRotKey::SaveBinary   nitcbrotkey.cpp:229
namespace f4m_141c543b0 {
uint64_t NiRotKey_SaveBinary();
class DispatchInterface141c543b0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c543b0_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c543b0_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiTCBRotKey_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    NiRotKey_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c543b0_31*>(value2)->Invoke(arg2 + 0x14, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c543b0_4f*>(value6)->Invoke(arg2 + 0x18, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c543b0_6d*>(value10)->Invoke(arg2 + 0x1c, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    return callResult4;
}
}   // namespace f4m_141c543b0

// @f4 0x141c54430
// NiTCBRotKey::Copy   nitcbrotkey.cpp:53
namespace f4m_141c54440 {
class NiAnimationKey;
struct TCBRotationKeyData
{
    TCBRotationKeyData& operator=(const TCBRotationKeyData& other)
    {
        time = other.time;
        rotationW = other.rotationW;
        rotationX = other.rotationX;
        rotationY = other.rotationY;
        rotationZ = other.rotationZ;
        tension = other.tension;
        continuity = other.continuity;
        bias = other.bias;
        unk20 = other.unk20;
        unk24 = other.unk24;
        unk28 = other.unk28;
        unk2c = other.unk2c;
        unk30 = other.unk30;
        unk34 = other.unk34;
        unk38 = other.unk38;
        unk3c = other.unk3c;
        return *this;
    }

    float time;     // 0x00
    float rotationW;     // 0x04
    float rotationX;     // 0x08
    float rotationY;     // 0x0c
    float rotationZ;     // 0x10
    float tension;     // 0x14
    float continuity;     // 0x18
    float bias;     // 0x1c
    float unk20;     // 0x20
    float unk24;     // 0x24
    float unk28;     // 0x28
    float unk2c;     // 0x2c
    float unk30;     // 0x30
    float unk34;     // 0x34
    float unk38;     // 0x38
    float unk3c;     // 0x3c
};

// Copy function in the table of the animation keys: assigns one rotation key with tension, continuity and bias to another.
void NiTCBRotKey_Copy_2(NiAnimationKey* target, const NiAnimationKey* source)
{
    *reinterpret_cast<TCBRotationKeyData*>(target) = *reinterpret_cast<const TCBRotationKeyData*>(source);
}
}   // namespace f4m_141c54440

// @f4 0x141c54570
// NiTCBRotKey::DeleteArray   nitcbrotkey.cpp:72
namespace f4m_141c54580 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, int* initState);
void MemoryManager_Deallocate(void* heap, void* block, int flags);

// Frees a block allocated with a 4-byte header, initialising the heap first if needed.
void NiTCBRotKey_DeleteArray_2(void* memory)
{
    if (memory) {
        char* block = static_cast<char*>(memory) - 4;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
    }
}
}   // namespace f4m_141c54580

// @f4 0x141c54810
// NiTCBRotKey::Interpolate   nitcbrotkey.cpp:79
namespace f4m_141c54820 {
struct Arg2;
struct Arg1;

struct Member4_Arg2
{
	char data[0x2c];
};

struct Member30_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0x4];
	Member4_Arg2 k4;
	Member30_Arg2 k30;
};

struct Member4_Arg1
{
	char data[0x1c];
};

struct Member20_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x4];
	Member4_Arg1 k4;
	Member20_Arg1 k20;
};

void NiQuaternion_Squad(unsigned __int64, float, void*, void*, void*, void*);

void NiTCBRotKey_Interpolate_2(float afArg0, Arg1* apArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	NiQuaternion_Squad(auiArg3, afArg0, &apArg1->k4, &apArg1->k20, &apArg2->k30, &apArg2->k4);
}
}   // namespace f4m_141c54820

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

// @f4 0x141c54e00
// NiTCBRotKey::NiTCBRotKey   nitcbrotkey.inl:17
namespace f4m_141c54e10 {
void NiQuaternion_ctor(float* object, float first, float second, float third, float fourth);

struct Object
{
    float unknown000;
    float unknown004;
};

Object* NiTCBRotKey_ctor(Object* object)
{
    object->unknown000 = -1.0f;
    NiQuaternion_ctor(&object->unknown004, 0.0f, 0.0f, 0.0f, 0.0f);
    return object;
}
}   // namespace f4m_141c54e10

// @f4 0x141c54e30
// NiTCBRotKeyautoloader::NiTCBRotKeyautoloader   nitcbrotkey.cpp:20
namespace f4m_141c54e40 {
extern int NiTCBRotKeyautoloaderresult;
int NiTCBRotKey_RegisterLoader(void*);

void* NiTCBRotKeyautoloader_ctor(void* apArg1)
{
    NiTCBRotKeyautoloaderresult = NiTCBRotKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace f4m_141c54e40

// @f4 0x141c54e60
// NiTCBRotKey::`vector deleting destructor'
namespace f4m_141c54e70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiTCBRotKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141c54e70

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
