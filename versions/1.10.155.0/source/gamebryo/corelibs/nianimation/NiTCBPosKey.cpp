#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

// @f4 0x141c52d40
// NiTCBPosKey::RegisterLoader   nitcbposkey.cpp:20
namespace f4m_141c52d50 {
typedef void (*Handler)();

extern char bRegistered;
extern char DAT_145c0b7e9;
extern Handler DAT_145c0aaa8;
extern Handler DAT_145c0b5e8;
extern Handler DAT_145c0b168;
extern Handler DAT_145c0b288;
extern Handler DAT_145c0b3a8;
extern Handler DAT_145c0abc8;
extern Handler DAT_145c0ace8;
extern Handler DAT_145c0ae08;
extern Handler DAT_145c0af28;
extern Handler DAT_145c0b048;
extern Handler DAT_145c0b708;
extern Handler DAT_145c0b4c8;

void NiTCBPosKey_CreateFromStream();
void NiTCBPosKey_SaveToStream();
void NiTCBPosKey_Copy();
void NiTCBPosKey_CreateArray();
void NiTCBPosKey_DeleteArray();
void NiTCBPosKey_ComputeMaxCurvature();
void NiTCBPosKey_Interpolate();
void NiTCBPosKey_InterpolateD1();
void NiTCBPosKey_InterpolateD2();
void NiTCBPosKey_Equal();
void NiTCBPosKey_FillDerivedVals();
void NiTCBPosKey_Insert();

int NiTCBPosKey_RegisterLoader()
{
    if (bRegistered) {
        return 0;
    }
    bRegistered = 1;
    DAT_145c0b7e9 = 0x4c;
    DAT_145c0aaa8 = NiTCBPosKey_CreateFromStream;
    DAT_145c0b5e8 = NiTCBPosKey_SaveToStream;
    DAT_145c0b168 = NiTCBPosKey_Copy;
    DAT_145c0b288 = NiTCBPosKey_CreateArray;
    DAT_145c0b3a8 = NiTCBPosKey_DeleteArray;
    DAT_145c0abc8 = NiTCBPosKey_ComputeMaxCurvature;
    DAT_145c0ace8 = NiTCBPosKey_Interpolate;
    DAT_145c0ae08 = NiTCBPosKey_InterpolateD1;
    DAT_145c0af28 = NiTCBPosKey_InterpolateD2;
    DAT_145c0b048 = NiTCBPosKey_Equal;
    DAT_145c0b708 = NiTCBPosKey_FillDerivedVals;
    DAT_145c0b4c8 = NiTCBPosKey_Insert;
    return 1;
}
}   // namespace f4m_141c52d50

// @f4 0x141c52e10
// NiTCBPosKey::RegisterSupportedFunctions   nitcbposkey.cpp:25
namespace f4m_141c52e20 {
extern void* NiAnimationKey_ms_curves[];
extern void* NiAnimationKey_ms_interps[];
extern char NiTCBPosKey_Interpolate[];
extern void* NiAnimationKey_ms_interpd1s[];
extern void* NiAnimationKey_ms_interpd2s[];
extern void* NiAnimationKey_ms_equals[];
extern void* NiAnimationKey_ms_fillderived[];
extern void* NiAnimationKey_ms_inserts[];
void NiTCBPosKey_ComputeMaxCurvature();
void NiTCBPosKey_InterpolateD1();
void NiTCBPosKey_InterpolateD2();
void NiTCBPosKey_Equal();
void NiTCBPosKey_FillDerivedVals();
void NiTCBPosKey_Insert();

void NiTCBPosKey_RegisterSupportedFunctions(unsigned int auiArg0, unsigned int auiArg1)
{
	NiAnimationKey_ms_curves[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiTCBPosKey_ComputeMaxCurvature;
	NiAnimationKey_ms_interps[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiTCBPosKey_Interpolate;
	NiAnimationKey_ms_interpd1s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiTCBPosKey_InterpolateD1;
	NiAnimationKey_ms_interpd2s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiTCBPosKey_InterpolateD2;
	NiAnimationKey_ms_equals[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiTCBPosKey_Equal;
	NiAnimationKey_ms_fillderived[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiTCBPosKey_FillDerivedVals;
	NiAnimationKey_ms_inserts[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiTCBPosKey_Insert;
}
}   // namespace f4m_141c52e20

// @f4 0x141c52ff0
// NiTCBPosKey::LoadBinary   nitcbposkey.cpp:283
namespace f4m_141c53000 {
struct BinaryStream {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual __int64 Read(void* dst, unsigned __int64 size);
    __int64 position;
};
inline void ReadValue(BinaryStream* s, void* dst) { s->position += s->Read(dst, 4); }
struct NiStream { char pad[0x398]; BinaryStream* input; };
struct Obj {
    char pad[0x10]; float a; float b; float c;
    void NiPosKey_LoadBinary(NiStream*);
    void NiTCBPosKey_LoadBinary(NiStream* stream);
};
void Obj::NiTCBPosKey_LoadBinary(NiStream* stream) {
    NiPosKey_LoadBinary(stream);
    ReadValue(stream->input, &a);
    ReadValue(stream->input, &b);
    ReadValue(stream->input, &c);
}
}   // namespace f4m_141c53000

// @f4 0x141c53080
// NiTCBPosKey::SaveToStream   nitcbposkey.cpp:293
namespace f4m_141c53090 {
class Stream_141c53090 {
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

struct Loader_141c53090 {
    uint8_t unk00[0x3a0];
    Stream_141c53090* stream;
};

struct Record_141c53090 {
    uint8_t unk00[0x10];
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint8_t unk1c[0x30];
};

void NiPosKey_SaveBinary(Loader_141c53090* loader, Record_141c53090* record);

void NiTCBPosKey_SaveToStream(Loader_141c53090* loader, Record_141c53090* records, uint32_t count)
{
    for (uint32_t i = 0; i < count; i++)
    {
        Record_141c53090* record = &records[i];
        NiPosKey_SaveBinary(loader, record);
        Stream_141c53090* stream = loader->stream;
        stream->position += stream->Read(&record->first, 4);
        stream = loader->stream;
        stream->position += stream->Read(&record->second, 4);
        stream = loader->stream;
        stream->position += stream->Read(&record->third, 4);
    }
}
}   // namespace f4m_141c53090

// @f4 0x141c53140
// NiTCBPosKey::SaveBinary   nitcbposkey.cpp:303
namespace f4m_141c53150 {
uint64_t NiPosKey_SaveBinary();
class DispatchInterface141c53150_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c53150_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c53150_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiTCBPosKey_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    NiPosKey_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c53150_31*>(value2)->Invoke(arg2 + 0x10, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c53150_4f*>(value6)->Invoke(arg2 + 0x14, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c53150_6d*>(value10)->Invoke(arg2 + 0x18, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    return callResult4;
}
}   // namespace f4m_141c53150

// @f4 0x141c531d0
// NiTCBPosKey::Copy   nitcbposkey.cpp:55
namespace f4m_141c531e0 {
class NiAnimationKey;
struct TCBPositionKeyData
{
    TCBPositionKeyData& operator=(const TCBPositionKeyData& other)
    {
        time = other.time;
        positionX = other.positionX;
        positionY = other.positionY;
        positionZ = other.positionZ;
        tension = other.tension;
        continuity = other.continuity;
        bias = other.bias;
        unk1c = other.unk1c;
        unk20 = other.unk20;
        unk24 = other.unk24;
        firstCoefficientX = other.firstCoefficientX;
        firstCoefficientY = other.firstCoefficientY;
        firstCoefficientZ = other.firstCoefficientZ;
        secondCoefficientX = other.secondCoefficientX;
        secondCoefficientY = other.secondCoefficientY;
        secondCoefficientZ = other.secondCoefficientZ;
        thirdCoefficientX = other.thirdCoefficientX;
        thirdCoefficientY = other.thirdCoefficientY;
        thirdCoefficientZ = other.thirdCoefficientZ;
        return *this;
    }

    float time;     // 0x00
    float positionX;     // 0x04
    float positionY;     // 0x08
    float positionZ;     // 0x0c
    float tension;     // 0x10
    float continuity;     // 0x14
    float bias;     // 0x18
    float unk1c;     // 0x1c
    float unk20;     // 0x20
    float unk24;     // 0x24
    float firstCoefficientX;     // 0x28
    float firstCoefficientY;     // 0x2c
    float firstCoefficientZ;     // 0x30
    float secondCoefficientX;     // 0x34
    float secondCoefficientY;     // 0x38
    float secondCoefficientZ;     // 0x3c
    float thirdCoefficientX;     // 0x40
    float thirdCoefficientY;     // 0x44
    float thirdCoefficientZ;     // 0x48
};

// Copy function in the table of the animation keys: assigns one position key with tension, continuity and bias to another.
void NiTCBPosKey_Copy_2(NiAnimationKey* target, const NiAnimationKey* source)
{
    *reinterpret_cast<TCBPositionKeyData*>(target) = *reinterpret_cast<const TCBPositionKeyData*>(source);
}
}   // namespace f4m_141c531e0

// @f4 0x141c532f0
// NiTCBPosKey::DeleteArray   nitcbposkey.cpp:76
namespace f4m_141c53300 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiTCBPosKey_DeleteArray(void* apArg1)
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
}   // namespace f4m_141c53300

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

// @f4 0x141c53ef0
// NiTCBPosKeyautoloader::NiTCBPosKeyautoloader   nitcbposkey.cpp:20
namespace f4m_141c53f00 {
extern int NiTCBPosKeyautoloaderresult;
int NiTCBPosKey_RegisterLoader(void*);

void* NiTCBPosKeyautoloader_ctor(void* apArg1)
{
    NiTCBPosKeyautoloaderresult = NiTCBPosKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace f4m_141c53f00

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
