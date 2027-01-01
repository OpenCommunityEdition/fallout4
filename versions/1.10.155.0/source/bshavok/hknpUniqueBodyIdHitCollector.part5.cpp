#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stddef.h>
#include <windows.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x141db4ff0
// hkArrayBase<hknpCollisionResult>::removeAt   hkarray.inl:202
namespace f4m_141db5000 {
// hkArrayBase_removeAt: removes entry a_index (96-byte entries) by moving the last entry into its
// place.

struct Entry96
{
    unsigned long long data[12];
};

struct Entry96List
{
    void hkArrayBase_removeAt(int a_index);

    Entry96* entries;
    int count;
};

void Entry96List::hkArrayBase_removeAt(int a_index)
{
    --count;
    int last = count;
    if (last != a_index) {
        Entry96* list = entries;
        const unsigned long long* source = list[last].data;
        unsigned long long* destination = list[a_index].data;
        for (unsigned long long i = 0; i < 12; ++i) {
            destination[i] = source[i];
        }
    }
}
}   // namespace f4m_141db5000
