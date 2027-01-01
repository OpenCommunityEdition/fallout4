#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

// @f4 0x141c521f0
// NiTCBFloatKey::RegisterLoader   nitcbfloatkey.cpp:23
namespace f4m_141c52200 {
// Forward declarations for callee functions // src: PDB 1.10.155
__int64 NiTCBFloatKey_CreateFromStream(void); // NiTCBFloatKey::CreateFromStream
__int64 NiTCBFloatKey_SaveToStream(void); // NiTCBFloatKey::SaveToStream
__int64 NiTCBFloatKey_Copy(void); // NiTCBFloatKey::Copy
__int64 NiTCBFloatKey_CreateArray(void); // NiTCBFloatKey::CreateArray
__int64 NiTCBFloatKey_DeleteArray(void); // NiTCBFloatKey::DeleteArray
__int64 NiTCBFloatKey_Interpolate(void); // NiTCBFloatKey::Interpolate
__int64 NiTCBFloatKey_Equal(void); // NiTCBFloatKey::Equal
__int64 NiTCBFloatKey_FillDerivedVals(void); // NiTCBFloatKey::FillDerivedVals
__int64 NiTCBFloatKey_Insert(void); // NiTCBFloatKey::Insert

// Globals from DECLS.txt
extern unsigned __int64 DAT_145c0aa78;
extern unsigned __int64 DAT_145c0ab98;
extern unsigned __int64 DAT_145c0acb8;
extern unsigned __int64 DAT_145c0add8;
extern unsigned __int64 DAT_145c0aef8;
extern unsigned __int64 DAT_145c0b018;
extern unsigned __int64 DAT_145c0b138;
extern unsigned __int64 DAT_145c0b258;
extern unsigned __int64 DAT_145c0b378;
extern unsigned __int64 DAT_145c0b498;
extern unsigned __int64 DAT_145c0b5b8;
extern unsigned __int64 DAT_145c0b6d8;
extern unsigned char DAT_145c0b7e3;
extern unsigned char bRegistered;

// NiTCBFloatKey::RegisterLoader // src: PDB 1.10.155
__int64 NiTCBFloatKey_RegisterLoader(void)
{
    if (bRegistered)
        return 0;
    bRegistered = 1;
    DAT_145c0aa78 = (__int64)NiTCBFloatKey_CreateFromStream;
    DAT_145c0b7e3 = 28;
    DAT_145c0b5b8 = (__int64)NiTCBFloatKey_SaveToStream;
    DAT_145c0ab98 = 0;
    DAT_145c0b138 = (__int64)NiTCBFloatKey_Copy;
    DAT_145c0add8 = 0;
    DAT_145c0b258 = (__int64)NiTCBFloatKey_CreateArray;
    DAT_145c0aef8 = 0;
    DAT_145c0b378 = (__int64)NiTCBFloatKey_DeleteArray;
    DAT_145c0acb8 = (__int64)NiTCBFloatKey_Interpolate;
    DAT_145c0b018 = (__int64)NiTCBFloatKey_Equal;
    DAT_145c0b6d8 = (__int64)NiTCBFloatKey_FillDerivedVals;
    DAT_145c0b498 = (__int64)NiTCBFloatKey_Insert;
    return 1;
}
}   // namespace f4m_141c52200

// @f4 0x141c522b0
// NiTCBFloatKey::RegisterSupportedFunctions   nitcbfloatkey.cpp:28
namespace f4m_141c522c0 {
// Callback tables filled in for every (row, slot) pair.  src: reasoned name
extern "C" uint64_t NiAnimationKey_ms_curves[];
extern "C" uint64_t NiAnimationKey_ms_interps[];
extern "C" uint64_t NiAnimationKey_ms_interpd1s[];
extern "C" uint64_t NiAnimationKey_ms_interpd2s[];
extern "C" uint64_t NiAnimationKey_ms_equals[];
extern "C" uint64_t NiAnimationKey_ms_inserts[];
extern "C" uint64_t NiAnimationKey_ms_fillderived[];

extern "C" void NiTCBFloatKey_Insert();
extern "C" void NiTCBFloatKey_Interpolate();
extern "C" void NiTCBFloatKey_Equal();
extern "C" void NiTCBFloatKey_FillDerivedVals();

// Installs the four callbacks and clears the matching state slots for one entry.
// src: reasoned name
extern "C" void NiTCBFloatKey_RegisterSupportedFunctions(int row, int slot)
{
    int64_t index = (int64_t)row * 6 + (int64_t)slot;

    NiAnimationKey_ms_interps[index] = (uint64_t)&NiTCBFloatKey_Interpolate;
    NiAnimationKey_ms_curves[index] = 0;
    NiAnimationKey_ms_equals[index] = (uint64_t)&NiTCBFloatKey_Equal;
    NiAnimationKey_ms_interpd1s[index] = 0;
    NiAnimationKey_ms_fillderived[index] = (uint64_t)&NiTCBFloatKey_FillDerivedVals;
    NiAnimationKey_ms_interpd2s[index] = 0;
    NiAnimationKey_ms_inserts[index] = (uint64_t)&NiTCBFloatKey_Insert;
}
}   // namespace f4m_141c522c0

// @f4 0x141c52480
// NiTCBFloatKey::LoadBinary   nitcbfloatkey.cpp:216
namespace f4m_141c52490 {
// LoadBinary-style loader: base class data, then three 4-byte values.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);
struct Emitter_141c52490
{
	char pad00[0x8];
	float width;   // +0x8
	float height;  // +0xC
	float depth;   // +0x10
};

void NiFloatKey_LoadBinary(Emitter_141c52490* self, NiStream* stream);

void NiTCBFloatKey_LoadBinary(Emitter_141c52490* self, NiStream* stream)
{
	NiFloatKey_LoadBinary(self, stream);
	StreamRead(stream, &self->width, 4);
	StreamRead(stream, &self->height, 4);
	StreamRead(stream, &self->depth, 4);
}
}   // namespace f4m_141c52490

// @f4 0x141c52510
// NiTCBFloatKey::SaveToStream   nitcbfloatkey.cpp:226
namespace f4m_141c52520 {
// Helper that serializes the first two words of one record.
void NiFloatKey_SaveBinary(void* owner, void* record);

struct Record {
    uint32_t word00;
    uint32_t word04;
    uint32_t word08;
    uint32_t word0C;
    uint32_t word10;
    uint32_t word14;
    uint32_t word18;
};

// A sink with a fixed vtable; slot 6 appends a block of bytes.
struct Stream {
    virtual void unused0() {}
    virtual void unused1() {}
    virtual void unused2() {}
    virtual void unused3() {}
    virtual void unused4() {}
    virtual void unused5() {}
    virtual uint64_t append(const void* data, uint64_t size) { return size; }
    uint64_t written;
};

struct Owner {
    uint8_t precedingFields[0x3a0];
    Stream* stream;
};

void NiTCBFloatKey_SaveToStream(Owner* owner, Record* records, uint32_t count)
{
    if (count == 0)
        return;

    uint64_t remaining = count;
    Record* record = records;
    do {
        NiFloatKey_SaveBinary(owner, record);

        Stream* stream = owner->stream;
        stream->written += stream->append(&record->word08, 4);

        stream = owner->stream;
        stream->written += stream->append(&record->word0C, 4);

        stream = owner->stream;
        stream->written += stream->append(&record->word10, 4);

        ++record;
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_141c52520

// @f4 0x141c525d0
// NiTCBFloatKey::SaveBinary   nitcbfloatkey.cpp:236
namespace f4m_141c525e0 {
uint64_t NiFloatKey_SaveBinary();
class DispatchInterface141c525e0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c525e0_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c525e0_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiTCBFloatKey_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    NiFloatKey_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c525e0_31*>(value2)->Invoke(arg2 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c525e0_4f*>(value6)->Invoke(arg2 + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c525e0_6d*>(value10)->Invoke(arg2 + 0x10, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    return callResult4;
}
}   // namespace f4m_141c525e0

// @f4 0x141c52660
// NiTCBFloatKey::Copy   nitcbfloatkey.cpp:67
namespace f4m_141c52670 {
// Same code as 0x142433c40 (matched). Original name unknown.

struct DataBlock7
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
};

extern "C" void NiTCBFloatKey_Copy(DataBlock7* dest, DataBlock7* src)
{
    dest->field00 = src->field00;
    dest->field04 = src->field04;
    dest->field08 = src->field08;
    dest->field0c = src->field0c;
    dest->field10 = src->field10;
    dest->field14 = src->field14;
    dest->field18 = src->field18;
}
}   // namespace f4m_141c52670

// @f4 0x141c52730
// NiTCBFloatKey::DeleteArray   nitcbfloatkey.cpp:86
namespace f4m_141c52740 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiTCBFloatKey_DeleteArray(void* apArg1)
{
    if (apArg1 != 0)
    {
        void* rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) - 4);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
    }
}
}   // namespace f4m_141c52740

// @f4 0x141c52960
// NiTCBFloatKey::Interpolate   nitcbfloatkey.cpp:56
namespace f4m_141c52970 {
struct BlendInputA {
    int unk00;
    float f04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    float f18;
};

struct BlendInputB {
    int unk00;
    float f04;
    int unk08;
    int unk0c;
    int unk10;
    float f14;
};

float NiInterpScalar_TCB(float a, float b, float c, float d, float e);

// Packs fields of two inputs with a pass-through scalar and stores the result.
void NiTCBFloatKey_Interpolate(float value, const BlendInputA* a, const BlendInputB* b, float* out) {
    const float b14 = b->f14;
    const float b4 = b->f04;
    const float a4 = a->f04;
    const float a18 = a->f18;
    *out = NiInterpScalar_TCB(value, a4, a18, b4, b14);
}
}   // namespace f4m_141c52970

// @f4 0x141c52a20
// NiTCBFloatKey::FillDerivedVals   nitcbfloatkey.cpp:124
namespace f4m_141c52a30 {
class NiAnimationKey {
protected:
    float time;
};

class NiFloatKey : public NiAnimationKey {
protected:
    float value;
};

class NiTCBFloatKey : public NiFloatKey {
protected:
    static void FillDerivedVals(NiAnimationKey* animationKeys, unsigned int keyCount, unsigned char keySize);
    static void CalculateDVals(NiTCBFloatKey& key, float previousValue, float nextValue, float previousInterval,
                               float nextInterval);

private:
    float tension;
    float continuity;
    float bias;
    float incomingTangent;
    float outgoingTangent;
};

// src: PC_PDB_2019 0x141c52a30
void NiTCBFloatKey::FillDerivedVals(NiAnimationKey* animationKeys, unsigned int keyCount, unsigned char)
{
    if (keyCount < 2)
        return;

    NiTCBFloatKey* keys = static_cast<NiTCBFloatKey*>(animationKeys);
    CalculateDVals(keys[0], 2.0f * keys[0].value - keys[1].value, keys[1].value, 1.0f, 1.0f);

    const unsigned int last = keyCount - 1;
    for (unsigned int index = 1; index < last; ++index) {
        CalculateDVals(keys[index], keys[index - 1].value, keys[index + 1].value,
                       keys[index].time - keys[index - 1].time, keys[index + 1].time - keys[index].time);
    }

    const unsigned int previous = keyCount - 2;
    CalculateDVals(keys[last], keys[previous].value, keys[last].value * 2.0f - keys[previous].value, 1.0f, 1.0f);
}
}   // namespace f4m_141c52a30

// @f4 0x141c52b30
// NiTCBFloatKey::CalculateDVals   nitcbfloatkey.cpp:93
namespace f4m_141c52b40 {
// src: PC_PDB_2019 0x141c52b40 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (member)
class NiAnimationKey
{
public:
    float m_fTime;
};

// src: PDB 1.10.155 (base, member, GetValue)
class NiFloatKey : public NiAnimationKey
{
public:
    float GetValue() const { return m_fValue; }

    float m_fValue;
};

// src: PDB 1.10.155 (base, members, accessors, CalculateDVals and its parameters)
class NiTCBFloatKey : public NiFloatKey
{
public:
    float GetTension() const { return m_fTension; }
    float GetContinuity() const { return m_fContinuity; }
    float GetBias() const { return m_fBias; }

    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    float m_fDS;
    float m_fDD;

protected:
    static void CalculateDVals(NiTCBFloatKey& result, float fValSub1, float fValPlus1, float fPreLen, float fNextLen);
};

// The key's outgoing and incoming tangents from the values of its neighbours: the differences to the previous and the
// next value, weighted by tension, continuity and bias, then scaled by the lengths of the time spans on either side
// relative to their mean.
void NiTCBFloatKey::CalculateDVals(NiTCBFloatKey& result, float fValSub1, float fValPlus1, float fPreLen,
                                   float fNextLen)
{
    float fromPrevious = result.GetValue() - fValSub1;
    float toNext = fValPlus1 - result.GetValue();

    float continuityMore = 1.0f + result.GetContinuity();
    float continuityLess = 1.0f - result.GetContinuity();
    float biasMore = 1.0f + result.GetBias();
    float biasLess = 1.0f - result.GetBias();
    float halfTension = 0.5f * (1.0f - result.GetTension());
    float tensionMore = halfTension * continuityMore;
    float tensionLess = halfTension * continuityLess;

    result.m_fDS = (tensionLess * biasMore) * fromPrevious + (tensionMore * biasLess) * toNext;
    result.m_fDD = (tensionMore * biasMore) * fromPrevious + (tensionLess * biasLess) * toNext;

    // scaled for the time spans on either side
    float scale = 2.0f / (fPreLen + fNextLen);
    result.m_fDS *= fPreLen * scale;
    result.m_fDD *= fNextLen * scale;
}
}   // namespace f4m_141c52b40

// @f4 0x141c52c50
// NiTCBFloatKeyautoloader::NiTCBFloatKeyautoloader   nitcbfloatkey.cpp:23
namespace f4m_141c52c60 {
// NiTCBFloatKeyautoloader_ctor: refreshes the cached global value from the given object and returns it.

extern unsigned int NiTCBFloatKeyautoloaderresult;

struct CachedSource
{
    CachedSource* NiTCBFloatKeyautoloader_ctor();
    unsigned int NiTCBFloatKey_RegisterLoader();
};

CachedSource* CachedSource::NiTCBFloatKeyautoloader_ctor()
{
    NiTCBFloatKeyautoloaderresult = NiTCBFloatKey_RegisterLoader();
    return this;
}
}   // namespace f4m_141c52c60

// @f4 0x141c52c80
// NiTCBFloatKey::`vector deleting destructor'
namespace f4m_141c52c90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiTCBFloatKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141c52c90

// @f4 0x142af2210
// `dynamic initializer for 'theNiTCBFloatKeyautoloader''   nitcbfloatkey.cpp:23
namespace f4m_142af2220 {
extern uint32_t NiTCBFloatKeyautoloaderresult;
uint32_t NiTCBFloatKey_RegisterLoader();

void init_theNiTCBFloatKeyautoloader()
{
    NiTCBFloatKeyautoloaderresult = NiTCBFloatKey_RegisterLoader();
}
}   // namespace f4m_142af2220
