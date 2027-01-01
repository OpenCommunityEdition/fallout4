#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>

// @f4 0x141c4cff0
// NiBoolKey::RegisterSupportedFunctions   niboolkey.cpp:31
namespace f4m_141c4d000 {
typedef void (*Handler)();

// Handler tables indexed by [first kind][second kind].
extern Handler NiAnimationKey_ms_curves[][6];
extern Handler NiAnimationKey_ms_interps[][6];
extern Handler NiAnimationKey_ms_interpd1s[][6];
extern Handler NiAnimationKey_ms_interpd2s[][6];
extern Handler NiAnimationKey_ms_equals[][6];
extern Handler NiAnimationKey_ms_inserts[][6];
extern Handler NiAnimationKey_ms_fillderived[][6];

void NiBoolKey_ComputeMaxCurvature();
void NiBoolKey_Interpolate();
void NiBoolKey_InterpolateD1();
void NiBoolKey_InterpolateD2();
void NiBoolKey_Equal();
void NiBoolKey_FillDerivedVals();

// Registers the handlers for one pair of kinds.
void NiBoolKey_RegisterSupportedFunctions(int first, int second)
{
    NiAnimationKey_ms_curves[first][second] = NiBoolKey_ComputeMaxCurvature;
    NiAnimationKey_ms_inserts[first][second] = 0;
    NiAnimationKey_ms_interps[first][second] = NiBoolKey_Interpolate;
    NiAnimationKey_ms_interpd1s[first][second] = NiBoolKey_InterpolateD1;
    NiAnimationKey_ms_interpd2s[first][second] = NiBoolKey_InterpolateD2;
    NiAnimationKey_ms_equals[first][second] = NiBoolKey_Equal;
    NiAnimationKey_ms_fillderived[first][second] = NiBoolKey_FillDerivedVals;
}
}   // namespace f4m_141c4d000

// @f4 0x141c4d120
// NiBoolKey::SaveBinary   niboolkey.cpp:176
namespace f4m_141c4d130 {
class Stream_141c4d130
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual uint64_t Write(const void* data, uint32_t size);

    uint64_t position;      // 0x08
};

struct Data_141c4d130
{
    char pad00[4];
    uint8_t flag;           // 0x04
};

class Saver_141c4d130
{
public:
    void NiBoolKey_SaveBinary(Data_141c4d130* data);
    void NiAnimationKey_SaveBinary(Data_141c4d130* data);

    char pad00[0x3a0];
    Stream_141c4d130* stream;   // 0x3a0
};

void Saver_141c4d130::NiBoolKey_SaveBinary(Data_141c4d130* data)
{
    NiAnimationKey_SaveBinary(data);
    bool flag = data->flag != 0;
    Stream_141c4d130* s = stream;
    s->position += s->Write(&flag, 1);
}
}   // namespace f4m_141c4d130

// @f4 0x141c4d170
// NiBoolKey::Equal   niboolkey.cpp:133
namespace f4m_141c4d180 {
// A value carrying a float key and a trailing one-byte flag.
struct FloatKeyedValue {
    float key;
    uint8_t flag;
};

bool NiAnimationKey_Equal(const FloatKeyedValue* lhs, const FloatKeyedValue* rhs);

// Equal when the float keys match and the trailing flags match.
bool NiBoolKey_Equal(const FloatKeyedValue* lhs, const FloatKeyedValue* rhs) {
    if (!NiAnimationKey_Equal(lhs, rhs))
        return false;
    return lhs->flag == rhs->flag;
}
}   // namespace f4m_141c4d180

// @f4 0x141c4d3a0
// NiBoolKey::GenInterpDefault   niboolkey.cpp:106
namespace f4m_141c4d3b0 {
// NiBoolKey_GenInterpDefault: bool animation key lookup at time a_time. Uses the first key before the first
// key time and the last key after the last key time; otherwise interpolates through the general
// key search. With no keys it returns the default value.

struct BoolKey
{
    float time;
    bool value;
};

extern bool NiBoolKey_ms_bDefault;

bool NiBoolKey_GenInterp(float a_time, BoolKey* a_keys, uint32_t a_keyType, uint32_t a_numKeys, uint32_t* a_lastIndex,
                   uint8_t a_stride);

bool NiBoolKey_GenInterpDefault(float a_time, BoolKey* a_keys, uint32_t a_keyType, uint32_t a_numKeys, uint8_t a_stride)
{
    if (a_numKeys != 0) {
        if (!(a_time >= a_keys->time)) {
            return a_keys->value;
        }
        uint32_t lastOffset = (a_numKeys - 1) * a_stride;
        char* keyBytes = reinterpret_cast<char*>(a_keys);
        if (a_time > *reinterpret_cast<float*>(keyBytes + lastOffset)) {
            return *reinterpret_cast<bool*>(keyBytes + lastOffset + 4);
        }
        uint32_t lastIndex = 0;
        return NiBoolKey_GenInterp(a_time, a_keys, a_keyType, a_numKeys, &lastIndex, a_stride);
    }
    return NiBoolKey_ms_bDefault;
}
}   // namespace f4m_141c4d3b0

// @f4 0x141c4d430
// NiBoolKey::ComputeMaxCurvature   niboolkey.inl:72
namespace f4m_141c4d440 {
// Same code as 0x14104dbb0 (matched). Original name unknown.
float NiBoolKey_ComputeMaxCurvature_2()
{
    return 0.0f;
}
}   // namespace f4m_141c4d440

// @f4 0x141c4d490
// NiBoolKey::Interpolate   niboolkey.inl:42
namespace f4m_141c4d4a0 {
extern unsigned char NiBoolKey_ms_bDefault;

void NiBoolKey_Interpolate_2(void*, void*, void*, unsigned char* result)
{
    *result = NiBoolKey_ms_bDefault;
}
}   // namespace f4m_141c4d4a0

// @f4 0x141c4d4a0
// NiBoolKey::InterpolateD1   niboolkey.inl:50
namespace f4m_141c4d4b0 {
extern unsigned char NiBoolKey_ms_bDefault;

void NiBoolKey_InterpolateD1_2(void*, void*, void*, unsigned char* result)
{
    *result = NiBoolKey_ms_bDefault;
}
}   // namespace f4m_141c4d4b0

// @f4 0x141c4d4b0
// NiBoolKey::InterpolateD2   niboolkey.inl:58
namespace f4m_141c4d4c0 {
extern unsigned char NiBoolKey_ms_bDefault;

void NiBoolKey_InterpolateD2_2(void*, void*, void*, unsigned char* result)
{
    *result = NiBoolKey_ms_bDefault;
}
}   // namespace f4m_141c4d4c0

// @f4 0x142af1fc0
// `dynamic initializer for 'theNiBoolKeyautoloader''   niboolkey.cpp:23
namespace f4m_142af1fd0 {
extern uint32_t NiBoolKeyautoloaderresult;
uint32_t NiBoolKey_RegisterLoader();

void init_theNiBoolKeyautoloader()
{
    NiBoolKeyautoloaderresult = NiBoolKey_RegisterLoader();
}
}   // namespace f4m_142af1fd0
