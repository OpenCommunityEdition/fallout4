#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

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
