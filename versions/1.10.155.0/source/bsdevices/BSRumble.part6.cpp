#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <emmintrin.h>

// @f4 0x141b25de0
// Rumble::AutoRumblePause::AutoRumblePause   bsrumble.cpp:323
namespace f4m_141b25df0 {
extern "C" int32_t DAT_145b5bdbc;
extern "C" void XInputSetState_f(void* a, void* b);

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[8];
};

// A one-word state block passed to the initialiser.  src: reasoned name
struct State
{
    int32_t m_nValue;
};

// src: reasoned name
Self* Rumble_AutoRumblePause_ctor(Self* self)
{
    ++DAT_145b5bdbc;
    State state = {};
    XInputSetState_f(NULL, &state);
    return self;
}
}   // namespace f4m_141b25df0

// @f4 0x141b25f40
// Rumble::AddContinuousRumble   bsrumble.cpp:100
namespace f4m_141b25f50 {
struct Entry_1b25f50 {
    float val;
    uint32_t id;
};

struct Arr_1b25f50 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern BSSpinLock DAT_145b5be50;
extern uint32_t DAT_145b5bdb8;
extern Arr_1b25f50 DAT_145b5be08;
extern Arr_1b25f50 DAT_145b5bdf0;

uint32_t __fastcall target_141b25f50(uint32_t kind, float val) {
    DAT_145b5be50.Lock();
    uint32_t id = DAT_145b5bdb8;
    Entry_1b25f50 entry = { val, id };
    Entry_1b25f50* slot = 0;
    if (kind == 1) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_145b5be08.alloc);
        uint32_t idx = DAT_145b5be08.base.AddUninitialized(functor, DAT_145b5be08.alloc.capacity, sizeof(Entry_1b25f50));
        if (idx != static_cast<uint32_t>(-1)) {
            slot = static_cast<Entry_1b25f50*>(DAT_145b5be08.alloc.data) + idx;
        }
    } else {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_145b5bdf0.alloc);
        uint32_t idx = DAT_145b5bdf0.base.AddUninitialized(functor, DAT_145b5bdf0.alloc.capacity, sizeof(Entry_1b25f50));
        if (idx != static_cast<uint32_t>(-1)) {
            slot = static_cast<Entry_1b25f50*>(DAT_145b5bdf0.alloc.data) + idx;
        }
    }
    if (slot) {
        *slot = entry;
    }
    ++DAT_145b5bdb8;
    DAT_145b5be50.Unlock();
    return id;
}
}   // namespace f4m_141b25f50

// @f4 0x141b268b0
// Rumble::PauseRumble   bsrumble_xinput.cpp:53
namespace f4m_141b268c0 {
// The vibration record XInput takes: two 16-bit motor speeds.
// src: reasoned name (XINPUT_VIBRATION layout at the call site)
struct XInputVibration {
    unsigned short left;   // 0x00
    unsigned short right;  // 0x02
};

extern "C" unsigned long XInputSetState_f(unsigned long userIndex, XInputVibration* vibration);

// Stops the first controller's vibration by sending it an empty record.
// src: reasoned name (XInputSetState wrapper; see the other callers of the
// import thunk, which fill the same two 16-bit fields)
void XInput_StopVibration()
{
    XInputVibration vibration = {};
    XInputSetState_f(0, &vibration);
}
}   // namespace f4m_141b268c0

// @f4 0x141b26c40
// <lambda_586e44e5ab173532872be0059004f2b5>::operator()   bsrumble.cpp:264
namespace f4m_141b26c50 {
struct Pair_141b26c50
{
    float value;    // 0x00
    float time;     // 0x04
};

struct PairArray_141b26c50
{
    Pair_141b26c50* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10

    Pair_141b26c50* begin() { return base.size == 0 ? 0 : data; }
    Pair_141b26c50* end() { return base.size == 0 ? 0 : data + base.size; }

    Pair_141b26c50* Erase(Pair_141b26c50* it)
    {
        uint32_t size = base.size;
        uint32_t index = (uint32_t)(it - data);
        uint32_t count = 1;
        uint32_t remaining = size - index - 1;
        if (remaining < count)
            count = remaining;
        base.MoveItems(data, index, size - count, count, sizeof(Pair_141b26c50));
        --base.size;
        if (base.size == 0)
            return 0;
        return data + index;
    }
};

// Tracks the maximum value and ages every entry, dropping the ones that run out.
void lambda_586e44e5_op_call(const float* decay, float* maxValue, PairArray_141b26c50* array)
{
    Pair_141b26c50* it = array->base.size == 0 ? 0 : array->data;
    while (it != (array->base.size == 0 ? 0 : array->data + array->base.size))
    {
        float v = it->value;
        *maxValue = *maxValue > v ? *maxValue : v;
        if (it->time > *decay)
        {
            it->time -= *decay;
            ++it;
        }
        else
        {
            it = array->Erase(it);
        }
    }
}
}   // namespace f4m_141b26c50
