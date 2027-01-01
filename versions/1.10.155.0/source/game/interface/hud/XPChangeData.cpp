#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "NiPoint3.h"

// @f4 0x140ae5760
// XPChangeData::XPChangeData   xpchangedata.cpp:27
namespace f4m_140ae5770 {
struct Params_140ae5770
{
    uint32_t id;
    float a;
    float b;
    uint8_t flag;
};

Params_140ae5770* XPChangeData_ctor(Params_140ae5770* self, uint32_t id, float a, float b, uint8_t flag)
{
    self->id = id;
    self->a = a;
    self->b = b;
    self->flag = flag;
    return self;
}
}   // namespace f4m_140ae5770
