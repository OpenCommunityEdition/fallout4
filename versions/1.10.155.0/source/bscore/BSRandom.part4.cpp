#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <random>
#include <string.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x141b12b00
// BSRandom::Init   bsrandom.cpp:44
namespace f4m_141b12b10 {
// src: PC_PDB_2019 0x141b12b10

extern std::mt19937 DAT_143844430;
extern const float DAT_1438457c0;
extern const float DAT_1438457c4;
extern const float DAT_142dcb030;
extern float DAT_145b5aea0[512];
extern bool DAT_145b5ae90;

namespace BSRandom {
void Init(unsigned int aSeed);
}

void BSRandom::Init(unsigned int aSeed)
{
    if (!DAT_145b5ae90) {
        DAT_143844430.seed(1);
        float fRange = DAT_1438457c4 - DAT_1438457c0;
        for (float* pValue = DAT_145b5aea0; pValue != DAT_145b5aea0 + 512; ++pValue)
            *pValue = static_cast<float>(DAT_143844430()) * DAT_142dcb030 * fRange + DAT_1438457c0;
        DAT_145b5ae90 = true;
    }
    DAT_143844430.seed(aSeed ? aSeed : 1);
}
}   // namespace f4m_141b12b10

// @f4 0x141b12c70
// BSRandom::UnsignedInt   bsrandom.cpp:64
namespace f4m_141b12c80 {
extern char DAT_143844430;
extern float DAT_1438457c4;
extern float DAT_1438457c0;
extern float DAT_142dcb030;
extern uint32_t std_mersenne_twister_op_call(char* generator);

uint32_t BSRandom_UnsignedInt(uint32_t count)
{
    if (count <= 1)
        return 0;
    float f = ((DAT_1438457c4 - DAT_1438457c0) * ((float)(uint64_t)std_mersenne_twister_op_call(&DAT_143844430) * DAT_142dcb030) + DAT_1438457c0) * (float)(uint64_t)count;
    return (uint32_t)(int64_t)f;
}
}   // namespace f4m_141b12c80

// @f4 0x141b12ce0
// BSRandom::UnsignedInt   bsrandom.cpp:75
namespace f4m_141b12cf0 {
extern int DAT_1438457b8;
extern int DAT_1438457bc;
extern unsigned char DAT_143844430[];
void std_uniform_int_Eval(void*, void*, int, int);

void BSRandom_UnsignedInt_2()
{
    std_uniform_int_Eval(&DAT_1438457b8, DAT_143844430, DAT_1438457b8, DAT_1438457bc);
}
}   // namespace f4m_141b12cf0

// @f4 0x141b12d10
// BSRandom::UnsignedInt   bsrandom.cpp:85
namespace f4m_141b12d20 {
extern char DAT_143844430;
extern float DAT_1438457c0;
extern float DAT_1438457c4;
extern float DAT_142dcb030;
uint32_t std_mersenne_twister_op_call(void* generator);

int BSRandom_UnsignedInt_3(int low, int high)
{
    if (high == 0)
        return 0;
    uint32_t range = high - low;
    float scale = (float)(std_mersenne_twister_op_call(&DAT_143844430)) * DAT_142dcb030 * (DAT_1438457c4 - DAT_1438457c0) + DAT_1438457c0;
    return (int)(int64_t)(scale * (float)range) + low;
}
}   // namespace f4m_141b12d20

// @f4 0x141b12da0
// BSRandom::Int   bsrandom.cpp:102
namespace f4m_141b12db0 {
extern unsigned char DAT_143844430[];
extern uint32_t DAT_1438457b8;
extern uint32_t DAT_1438457bc;

void std_uniform_int_Eval(void*, void*, uint32_t, uint32_t);

void BSRandom_Int()
{
    std_uniform_int_Eval(&DAT_1438457b8, DAT_143844430, DAT_1438457b8, DAT_1438457bc);
}
}   // namespace f4m_141b12db0

// @f4 0x141b12dd0
// BSRandom::Int   bsrandom.cpp:112
namespace f4m_141b12de0 {
// src: reasoned name -- RNG-driven interpolation of an integer interval
extern "C" {
extern unsigned char DAT_143844430[];
extern float DAT_1438457c0;
extern float DAT_1438457c4;
extern float DAT_142dcb030;
unsigned int std_mersenne_twister_op_call(void* state);
}

int BSRandom_Int_2(int a, int b)
{
    int64_t r = std_mersenne_twister_op_call(DAT_143844430);
    float f = (float)r * DAT_142dcb030;
    f = f * (DAT_1438457c4 - DAT_1438457c0) + DAT_1438457c0;
    return a + (int)(f * (float)(b - a));
}
}   // namespace f4m_141b12de0

// @f4 0x141b12e40
// BSRandom::Float   bsrandom.cpp:128
namespace f4m_141b12e50 {
extern uint8_t DAT_143844430[];
extern float DAT_142dcb030;
extern float DAT_1438457c0;
extern float DAT_1438457c4;
uint64_t std_mersenne_twister_op_call(uint64_t);

float BSRandom_Float(float arg1,float arg2)
{
  uint32_t value1;

  value1 = (uint32_t)(std_mersenne_twister_op_call((uint64_t)(DAT_143844430)));
  return ((DAT_1438457c4 - DAT_1438457c0) * ((float)value1 * DAT_142dcb030) + DAT_1438457c0) *
         (arg2 - arg1) + arg1;
}
}   // namespace f4m_141b12e50

// @f4 0x141b12eb0
// BSRandom::Float0To1   bsrandom.cpp:137
namespace f4m_141b12ec0 {
struct RandomGenerator;
extern RandomGenerator DAT_143844430;
uint32_t std_mersenne_twister_op_call(RandomGenerator* generator);
extern float DAT_1438457c0;
extern float DAT_1438457c4;
extern const float DAT_142dcb030;

// A random float in the configured [min, max) range.
float BSRandom_Float0To1() {
    return static_cast<float>(std_mersenne_twister_op_call(&DAT_143844430)) * DAT_142dcb030 * (DAT_1438457c4 - DAT_1438457c0) + DAT_1438457c0;
}
}   // namespace f4m_141b12ec0

// @f4 0x141b12f00
// BSRandom::Float0To1Seed   bsrandom.cpp:146
namespace f4m_141b12f10 {
// src: reasoned name — indexed float table lookup, target index masked to 9 bits.
extern "C" {
    extern float DAT_145b5aea0[];
}

float BSRandom_Float0To1Seed(int index)
{
    return DAT_145b5aea0[index & 0x1ff];
}
}   // namespace f4m_141b12f10

// @f4 0x141b12f20
// BSRandom::FloatNeg1To1   bsrandom.cpp:155
namespace f4m_141b12f30 {
extern "C" uint32_t std_mersenne_twister_op_call(void* self);
extern "C" char DAT_143844430;
extern "C" float DAT_1438457cc;
extern "C" float DAT_1438457c8;
extern "C" float DAT_142dcb030;

extern "C" float BSRandom_FloatNeg1To1()
{
    uint32_t n = std_mersenne_twister_op_call(&DAT_143844430);
    float a = DAT_1438457cc;
    float b = DAT_1438457c8;
    float x = static_cast<float>(n);
    x = x * DAT_142dcb030;
    x = x * (a - b);
    x = x + b;
    return x;
}
}   // namespace f4m_141b12f30

// @f4 0x141b12f70
// BSRandom::FloatTwoPi   bsrandom.cpp:163
namespace f4m_141b12f80 {
extern "C" uint32_t std_mersenne_twister_op_call(void* self);
extern "C" char DAT_143844430;
extern "C" float DAT_145b5b6a4;
extern "C" float DAT_145b5b6a0;
extern "C" float DAT_142dcb030;

extern "C" float BSRandom_FloatTwoPi()
{
    uint32_t n = std_mersenne_twister_op_call(&DAT_143844430);
    float a = DAT_145b5b6a4;
    float b = DAT_145b5b6a0;
    float x = static_cast<float>(n);
    x = x * DAT_142dcb030;
    x = x * (a - b);
    x = x + b;
    return x;
}
}   // namespace f4m_141b12f80

// @f4 0x141b12fc0
// BSRandom::FloatNegPiToPi   bsrandom.cpp:171
namespace f4m_141b12fd0 {
extern "C" uint32_t std_mersenne_twister_op_call(void* self);
extern "C" char DAT_143844430;
extern "C" float DAT_145b5b6a4;
extern "C" float DAT_145b5b6a0;
extern "C" float DAT_142dcb030;
extern "C" float DAT_142c49dd8;

extern "C" float BSRandom_FloatNegPiToPi()
{
    uint32_t n = std_mersenne_twister_op_call(&DAT_143844430);
    float a = DAT_145b5b6a4;
    float b = DAT_145b5b6a0;
    float x = static_cast<float>(n);
    x = x * DAT_142dcb030;
    x = x * (a - b);
    x = x + b;
    x = x - DAT_142c49dd8;
    return x;
}
}   // namespace f4m_141b12fd0

// @f4 0x142aecd30
// `anonymous namespace'::`dynamic initializer for 'Float2PIDist''   bsrandom.cpp:32
namespace f4m_142aecd40 {
extern float TWOPI;
extern float DAT_145b5b6a4;

float init_Float2PIDist()
{
    DAT_145b5b6a4 = TWOPI - 1e-05f;
    return TWOPI - 1e-05f;
}
}   // namespace f4m_142aecd40

// @f4 0x142aecd50
// `anonymous namespace'::`dynamic initializer for 'Generator''   bsrandom.cpp:27
namespace f4m_142aecd60 {
extern uint32_t DAT_143844430;
extern uint32_t DAT_143844438[];
extern uint32_t DAT_143844df4;

// src: PC_PDB_2019 0x142aecd60 (`anonymous namespace'::`dynamic initializer for 'Generator'')
void GeneratorDynamicInitializer()
{
    intptr_t value = 0x1571;
    uint32_t index = 1;
    uint32_t* current = DAT_143844438;
    uint32_t* end = &DAT_143844df4;

    do
    {
        uint32_t shifted = (uint32_t)value >> 30;
        value = (intptr_t)((uint32_t)value ^ shifted);
        value = (intptr_t)((uint32_t)value * 0x6c078965 + index);
        ++index;
        *current++ = (uint32_t)value;
    } while ((intptr_t)current < (intptr_t)end);

    DAT_143844430 = 0x270;
}
}   // namespace f4m_142aecd60
