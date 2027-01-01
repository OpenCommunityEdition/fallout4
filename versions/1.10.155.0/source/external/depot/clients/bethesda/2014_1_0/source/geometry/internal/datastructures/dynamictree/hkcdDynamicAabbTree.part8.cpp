#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include <cstdint>
#include <hkPlanarPrelude.h>

// @f4 0x141f35120
// hkcdDynamicAabbTree::reserveLeaves   hkcddynamicaabbtree.cpp:40
namespace f4m_141f35130 {
uint32_t hkcdDynamicTree_DynamicStorage_reserveNodes(uint32_t* holder, uint32_t* result, uint32_t value);

struct State_141f35130
{
    char unk00[0x18];
    uint32_t* holder;
};

uint32_t* hkcdDynamicAabbTree_reserveLeaves(State_141f35130* state, uint32_t* result, uint32_t value)
{
    uint32_t* holder = state->holder;
    if (!holder) {
        *result = 1;
        return result;
    }
    hkcdDynamicTree_DynamicStorage_reserveNodes(holder, result, value + value);
    return result;
}
}   // namespace f4m_141f35130
