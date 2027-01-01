#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <new>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x140270400
// CFilter::QNoCollision   bhkcollisionfilter.h:98
namespace f4m_140270410 {
struct Object_140270410
{
    uint32_t CFilter_QNoCollision() const;

    uint32_t unkBits : 14; // 0x00
    uint32_t flag : 1;    // bit 14
};

// Returns flag bit 14.
uint32_t Object_140270410::CFilter_QNoCollision() const
{
    return flag;
}
}   // namespace f4m_140270410
