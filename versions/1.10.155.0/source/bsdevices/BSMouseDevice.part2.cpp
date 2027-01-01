#include "f4_common.h"
#include <stdint.h>

// @f4 0x141b32350
// BSMouseDevice::BSMouseDevice   bsmousedevice.cpp:19
namespace f4m_141b32360 {
extern char DAT_143846610;
extern int8_t DAT_143846614;
extern uint64_t MouseMapString;
extern void* __restrict DAT_142e0e778;

struct Stream {
    uint8_t data[0x40];
    Stream(const Stream& rhs_) { memcpy(data, rhs_.data, sizeof(data)); }
    Stream() {}
};

void NiMemStream_ctor(Stream*, const void*, uint32_t) throw();
void BSInputDevice_LoadButtonInfoFromStream(void*, Stream*);
void NiMemStream_dtor(Stream*) throw();
struct BSMouseDevice {
    void* vtbl;
    volatile int64_t f08;
    uint8_t pad10[0xc];
    uint32_t f1c;
    int32_t f1c_hi;
    uint32_t f24;
    void* volatile f28;
    uint8_t pad30[8];
    uint64_t f38;
    uint8_t pad40[12];
    int32_t f4c;
    int32_t f4c_hi;
    uint16_t f54;
    uint16_t f54_hi;
    void* f58;
    uint8_t pad60[8];
    int64_t f68;
    BSMouseDevice& operator=(const BSMouseDevice& rhs_) { vtbl = rhs_.vtbl; f08 = rhs_.f08; f1c = rhs_.f1c; f1c_hi = rhs_.f1c_hi; f24 = rhs_.f24; f28 = rhs_.f28; f38 = rhs_.f38; f4c = rhs_.f4c; f4c_hi = rhs_.f4c_hi; f54 = rhs_.f54; f54_hi = rhs_.f54_hi; f58 = rhs_.f58; f68 = rhs_.f68; memcpy(pad10, rhs_.pad10, sizeof(pad10)); memcpy(pad30, rhs_.pad30, sizeof(pad30)); memcpy(pad40, rhs_.pad40, sizeof(pad40)); memcpy(pad60, rhs_.pad60, sizeof(pad60)); return *this; }
};

BSMouseDevice* BSMouseDevice_ctor(BSMouseDevice* __restrict self)
{
    
    {
      Stream s;
    
      ((uint64_t*)&self->f1c)[0] = 0;
      (&self->f08)[0] = 0x1;
      (&self->f28)[0] = &DAT_143846610;
      (&self->f24)[0] = 0;
      (&self->f38)[0] = 0;
      (&self->f58)[0] = &DAT_143846614;
      ((uint64_t*)&self->f4c)[0] = 0;
      ((uint32_t*)&self->f54)[0] = 0;
      (&self->f68)[0] = 0;
    
    
      auto t1 = (void**)self;
      (((((t1)))))[0] = &DAT_142e0e778;
    
      NiMemStream_ctor(&s, &MouseMapString, 0x9cu);
      BSInputDevice_LoadButtonInfoFromStream(self, &s);
      NiMemStream_dtor(&s);
    }
    return (BSMouseDevice*)(self);
}
}   // namespace f4m_141b32360

// @f4 0x141b323d0
// BSMouseDevice::`scalar deleting destructor'
namespace f4m_141b323e0 {
extern "C" {
    extern const void* DAT_142e0db18[];
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void BSInputDevice_ClearButtonMap(void* p);
    void BSTScatterTableBase_dtor(void* p);
    void BSTScatterTableBase_dtor_2(void* p);
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

struct Obj {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

Obj* BSMouseDevice_scalar_deleting_destructor(Obj* self, uint32_t flags) {
    self->vptr = DAT_142e0db18;
    BSInputDevice_ClearButtonMap(self);
    BSTScatterTableBase_dtor(&self->m48);
    BSTScatterTableBase_dtor_2(&self->m18);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141b323e0
