#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141608df0
// BSAnimationGraphManager::Save   bsanimationgraphmanager.cpp:387
namespace f4m_141608e00 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Stream_1608e00 {
    virtual void v0();
    virtual void v8();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60(uint32_t* pSize);
    virtual void v68();
    virtual void v70(uint64_t* pVal);
};

struct Obj_1608e00 {
    uint8_t unk00[0x40];
    uint32_t capacity;
    uint32_t unk44;
    void* items[1];
    uint32_t size;
    uint8_t unk54[0xc8 - 0x54];
    BSSpinLock lock;

    void* at(uint32_t i) {
        void** buf = (capacity >> 31) ? items : static_cast<void**>(items[0]);
        return buf[i];
    }
};

extern "C" void* __fastcall BShkbAnimationGraph_GetGraphTypeImpl(void* item);
extern "C" uint64_t __fastcall BSFixedString_QString(void* p);
extern "C" uint8_t __fastcall BShkbAnimationGraph_SaveImpl(void* item, Stream_1608e00* s, uint8_t flag);

uint8_t __fastcall target_141608e00(Obj_1608e00* self, Stream_1608e00* s, uint8_t flag) {
    uint8_t ok = 1;
    LockGuard guard(&self->lock);
    uint32_t sz = self->size;
    s->v60(&sz);
    for (uint32_t i = 0; i < self->size; ++i) {
        uint64_t val = BSFixedString_QString(BShkbAnimationGraph_GetGraphTypeImpl(self->at(i)));
        s->v70(&val);
        if (BShkbAnimationGraph_SaveImpl(self->at(i), s, flag) && ok) {
            ok = 1;
        } else {
            ok = 0;
        }
    }
    return ok;
}
}   // namespace f4m_141608e00
