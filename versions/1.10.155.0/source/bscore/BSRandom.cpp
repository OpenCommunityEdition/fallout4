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

// @f4 0x141b13020
// std::uniform_real<float>::operator()<std::mersenne_twister_engine<unsigned int,32,624,397,31,2567483615,11,4294967295,7,2636928640,15,4022730752,18,1812433253> >   random:3564
namespace f4m_141b13030 {
extern const float DAT_142dcb030;

uint32_t std_mersenne_twister_op_call(void* source);

// A float range.
struct Range_141b13030
{
    float std_uniform_real_op_call(void* source) const;

    float min; // 0x00
    float max; // 0x04
};

// Interpolates across the range by the source's value scaled by DAT_142dcb030.
float Range_141b13030::std_uniform_real_op_call(void* source) const
{
    float t = (float)std_mersenne_twister_op_call(source) * DAT_142dcb030;
    return (max - min) * t + min;
}
}   // namespace f4m_141b13030

// @f4 0x141b13130
// std::uniform_real<float>::_Eval<std::mersenne_twister_engine<unsigned int,32,624,397,31,2567483615,11,4294967295,7,2636928640,15,4022730752,18,1812433253> >   random:3598
namespace f4m_141b13140 {
struct RandomSampler;
struct RandomState;

struct FloatRange {
    float minimum;
    float maximum;
};

uint32_t std_mersenne_twister_op_call(RandomState* state);

float std_uniform_real_Eval(RandomSampler*, RandomState* state, const FloatRange* range)
{
    const uint32_t draw = std_mersenne_twister_op_call(state);
    const float fraction = static_cast<float>(draw) * (1.0f / 4294967296.0f);
    return (range->maximum - range->minimum) * fraction + range->minimum;
}
}   // namespace f4m_141b13140

// @f4 0x141b13170
// std::_Nrand<std::mersenne_twister_engine<unsigned int,32,624,397,31,2567483615,11,4294967295,7,2636928640,15,4022730752,18,1812433253>,unsigned int,float>   random:50
namespace f4m_141b13180 {
// The object the frame range is queried from.  src: reasoned name
struct Timeline;

// Total length of the animation in seconds.  src: reasoned name
extern "C" float DAT_142d458cc;

extern "C" int std_mersenne_twister_op_call(Timeline* self);

// Fraction of the animation remaining at the given moment.
float std_Nrand(Timeline* self, uint32_t index, float offset)
{
    int32_t total = std_mersenne_twister_op_call(self);
    uint32_t remaining = (uint32_t)total - index;
    return (float)remaining / ((DAT_142d458cc - (float)index) + offset);
}
}   // namespace f4m_141b13180

// @f4 0x141b132e0
// std::_Rng_from_urng<unsigned int,std::mersenne_twister_engine<unsigned int,32,624,397,31,2567483615,11,4294967295,7,2636928640,15,4022730752,18,1812433253> >::operator()   xutility:3467
namespace f4m_141b132f0 {
// src: PC_PDB_2019 0x141b132f0
template class std::_Rng_from_urng<unsigned int, std::mt19937>;
}   // namespace f4m_141b132f0

// @f4 0x141b13380
// std::mersenne_twister<unsigned int,32,624,397,31,2567483615,11,7,2636928640,15,4022730752,18>::operator()   random:1375
namespace f4m_141b13390 {
// Returns the next value of the engine's 32-bit Mersenne Twister (the standard mt19937 parameters): refills the
// history when it is used up, then tempers the next history word.

struct RandomMT
{
	enum
	{
		kN = 624,
		kM = 397
	};

	void std_mersenne_twister_Refill_lower();  // refills the lower half of the history
	uint32_t std_mersenne_twister_op_call();

	void RefillUpper()
	{
		for (int32_t i = kN; i < 2 * kN; ++i) {
			uint32_t mixed = (history[i - kN] & 0x80000000) | (history[i - kN + 1] & 0x7FFFFFFF);
			history[i] = (mixed >> 1) ^ (mixed & 1 ? 0x9908B0DF : 0) ^ history[i - kN + kM];
		}
	}

	uint32_t index;               // 0000
	uint32_t history[2 * kN];     // 0004
	uint32_t temperMask;          // 1384
};

uint32_t RandomMT::std_mersenne_twister_op_call()
{
	if (index == kN)
		RefillUpper();
	else if (2 * kN <= index)
		std_mersenne_twister_Refill_lower();

	uint32_t result = history[index++];
	result ^= (result >> 11) & temperMask;
	result ^= (result << 7) & 0x9D2C5680;
	result ^= (result << 15) & 0xEFC60000;
	result ^= result >> 18;
	return result;
}
}   // namespace f4m_141b13390

// @f4 0x141b13450
// std::_Rng_from_urng<unsigned int,std::mersenne_twister_engine<unsigned int,32,624,397,31,2567483615,11,4294967295,7,2636928640,15,4022730752,18,1812433253> >::_Get_all_bits   xutility:3489
namespace f4m_141b13460 {
struct Context
{
    void* unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
};

uint32_t std_mersenne_twister_op_call(void* object);

uint32_t std_Rng_from_urng_Get_all_bits(Context* context)
{
    uint32_t result = 0;
    uint64_t position = 0;
    do
    {
        result <<= context->unknown008;
        uint32_t value;
        do
        {
            value = std_mersenne_twister_op_call(context->unknown000);
        } while (value > context->unknown010);
        position += context->unknown008;
        result |= value;
    } while (position < 0x20);
    return result;
}
}   // namespace f4m_141b13460

// @f4 0x141b134b0
// std::_Rng_from_urng<unsigned int,std::mersenne_twister_engine<unsigned int,32,624,397,31,2567483615,11,4294967295,7,2636928640,15,4022730752,18,1812433253> >::_Get_bits   xutility:3504
namespace f4m_141b134c0 {
// src: PC_PDB_2019 0x141b134c0
//
// The uniform-range adapter around a Mersenne twister engine: draw the next
// engine value and retry until it fits the mask.

struct RngFromUrng
{
    std::mt19937* m_ref;     // 0x00
    unsigned __int64 m_bits; // 0x08
    unsigned int m_bmask;    // 0x10
};

unsigned int std_Rng_from_urng_Get_bits(RngFromUrng* self)
{
    for (;;)
    {
        unsigned int value = (*self->m_ref)() - (std::mt19937::min)();
        if (value <= self->m_bmask)
            return value;
    }
}
}   // namespace f4m_141b134c0

// @f4 0x141b13680
// std::mersenne_twister<unsigned int,32,624,397,31,2567483615,11,7,2636928640,15,4022730752,18>::_Refill_upper   random:1425
namespace f4m_141b13690 {
// std::mt19937's upper-half block refill.  The game emits the shared base
// class's out-of-line copy; the explicit instantiation produces it.  src: PC_PDB_2019 0x141b13690
template class std::mersenne_twister<unsigned int, 32, 624, 397, 31,
    0x9908b0df, 11, 7, 0x9d2c5680, 15, 0xefc60000, 18>;
}   // namespace f4m_141b13690

// @f4 0x141b136d0
// std::mersenne_twister_engine<unsigned int,32,624,397,31,2567483615,11,4294967295,7,2636928640,15,4022730752,18,1812433253>::max   random:1597
namespace f4m_141b136e0 {
// Always returns -1.
int32_t std_mersenne_twister_engine_max()
{
    return -1;
}
}   // namespace f4m_141b136e0

// @f4 0x141b136e0
// std::mersenne_twister_engine<unsigned int,32,624,397,31,2567483615,11,4294967295,7,2636928640,15,4022730752,18,1812433253>::min   random:1592
namespace f4m_141b136f0 {
int std_mersenne_twister_engine_min()
{
    return 0;
}
}   // namespace f4m_141b136f0

// @f4 0x141b136f0
// std::mersenne_twister<unsigned int,32,624,397,31,2567483615,11,7,2636928640,15,4022730752,18>::seed   random:1335
namespace f4m_141b13700 {
struct DataBlock
{
    uint32_t count;
    uint32_t seed;
    uint32_t values[0x26f];
};

void std_mersenne_twister_seed(DataBlock* block, uint32_t seed, uint32_t multiplier)
{
    block->seed = seed;
    uint32_t offset = 1;
    uint32_t* current = block->values;
    for (uint64_t remaining = 0x26f; remaining != 0; --remaining)
    {
        seed ^= seed >> 0x1e;
        seed = seed * multiplier + offset++;
        *current = seed;
        ++current;
    }
    block->count = 0x270;
}
}   // namespace f4m_141b13700

// @f4 0x141b13740
// std::mersenne_twister_engine<unsigned int,32,624,397,31,2567483615,11,4294967295,7,2636928640,15,4022730752,18,1812433253>::seed   random:1558
namespace f4m_141b13750 {
struct FUN_141b13750_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t state[0x270];
};

extern "C" void std_mersenne_twister_engine_seed(FUN_141b13750_Struct* self, uint32_t seed)
{
    self->unk04 = seed;
    uint32_t value = seed;
    uint32_t i = 1;
    uint32_t* p = self->state;
    uint64_t n = 0x26F;
    do {
        uint32_t high = value >> 30;
        value ^= high;
        value = value * 0x6C078965U + i;
        ++i;
        *p = value;
        ++p;
    } while (--n);
    self->unk00 = 0x270;
}
}   // namespace f4m_141b13750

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
