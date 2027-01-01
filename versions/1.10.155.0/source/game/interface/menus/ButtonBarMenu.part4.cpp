#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>
#include <new>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140b07370
// BSTValueEventSink<SaveLoadMessageStringEvent>::BSTEventValueData::BSTEventValueData
namespace f4m_140b07380 {
extern "C" void BSFixedStringCS_ctor_3(void* self);
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct BSFixedString_140b07380 {
    void* unk00;
};

struct Obj_140b07380 {
    uint8_t unk00[8];
    BSFixedString_140b07380 str;
    uint8_t hasStr;
    uint8_t unk11[7];
    uint8_t flag18;
};

extern "C" Obj_140b07380* BSTValueEventSink_BSTEventValueData_ctor(Obj_140b07380* self, Obj_140b07380* other)
{
    self->hasStr = 0;
    if (other->hasStr != 0) {
        BSFixedStringCS_ctor_3(self);
        BSFixedString_ctor(&self->str, &other->str);
        self->hasStr = 1;
    }
    self->flag18 = other->flag18;
    return self;
}
}   // namespace f4m_140b07380
