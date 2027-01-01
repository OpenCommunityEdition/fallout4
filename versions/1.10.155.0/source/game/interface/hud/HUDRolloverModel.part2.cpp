#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <atomic>
#include <new>
#include <stdint.h>
#include "TESForm.h"
#include <type_traits>
#include <string.h>
#include "BSTArray.h"
#include <utility>
#include "MemoryManager.h"
#include "Actor.h"

// @f4 0x140ac6ef0
// BSTCachedCalculation<<lambda_37e35637c996d9808a4167152b8b1c8f> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6f00 {
// The lazy-init worker; lives in another unit.
unsigned int lambda_b5fa5026_op_call(void* source);

// An entry with a lazily computed value and its initialized flag.
struct TheType {
    unsigned int field00;       // +0x00
    bool field04;               // +0x04
    void* field08;              // +0x08

    TheType* BSTCachedCalculation_op_call_45();
};

// Computes the value on first use (the worker may recursively set the flag), stores it,
// marks the entry initialized unless the recursive path already did, and returns the entry.
TheType* TheType::BSTCachedCalculation_op_call_45() {
    if (field04 == 0) {
        field00 = lambda_b5fa5026_op_call(field08);
        if (field04 == 0) {
            field04 = 1;
        }
    }
    return this;
}
}   // namespace f4m_140ac6f00
