#include "f4_common.h"
#include <new>
#include <assert.h>
#include <intrin.h>
#include <type_traits>


// 1.10.163: 0x1425b0280
namespace f4m_1425b0280 {
extern void* DAT_1438b0ae0;

void* FUN_1425b0280()
{
    return DAT_1438b0ae0;
}
}   // namespace f4m_1425b0280

// 1.10.163: 0x1425b0290
namespace f4m_1425b0290 {
// Global pointer-sized value read by the getter.
extern void* DAT_14304e3c0;

// Returns the global value.
void* FUN_1425b0290()
{
    return DAT_14304e3c0;
}
}   // namespace f4m_1425b0290

// 1.10.163: 0x1425b02a0
namespace f4m_1425b02a0 {
struct Manager_1425b02a0
{
    uint8_t       unk00[0x1b120];
    volatile long state; // 0x1b120
};

extern Manager_1425b02a0* DAT_1466a3978;

// Reads the manager's state atomically; 15 when there is no manager.
long FUN_1425b02a0()
{
    if (DAT_1466a3978)
    {
        return _InterlockedOr(&DAT_1466a3978->state, 0);
    }
    return 15;
}
}   // namespace f4m_1425b02a0

// 1.10.163: 0x1425b02e0
namespace f4m_1425b02e0 {
struct Object {
    uint8_t pad0[0x1b120];
    long value;
};

long FUN_1425b02e0(Object* obj)
{
    return _InterlockedOr(&obj->value, 0);
}
}   // namespace f4m_1425b02e0

// 1.10.163: 0x1425b0300
namespace f4m_1425b0300 {
// A block whose third pointer slot sits at offset 0x18.
struct OwnedBlockC {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the block's pointer field at 0x18.
void* FUN_1425b0300(OwnedBlockC* self)
{
    return self->unk18;
}
}   // namespace f4m_1425b0300

// 1.10.163: 0x1425b0310
namespace f4m_1425b0310 {
struct Record_1425b0310
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
};
int FUN_1425b0310(const Record_1425b0310* record)
{
    return record->unk20;
}
}   // namespace f4m_1425b0310

// 1.10.163: 0x1425b0320
namespace f4m_1425b0320 {
void* FUN_1425b0320(void* value)
{
    return value;
}
}   // namespace f4m_1425b0320

// 1.10.163: 0x1425b0330
namespace f4m_1425b0330 {
// src: REASONED writes the address of the selected field and returns the output pointer.
const uint8_t** WriteFieldAddressAt3B0ToOutput0(const uint8_t* fields, const uint8_t** output) {
    output[0] = fields + 944;
    return output;
}
}   // namespace f4m_1425b0330

// 1.10.163: 0x1425b07c0
namespace f4m_1425b07c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1425b07c0()
{
}
}   // namespace f4m_1425b07c0

// 1.10.163: 0x1425b0c30
namespace f4m_1425b0c30 {
struct CallbackEntry
{
    void *context;
    void (*handler)(void *);
};

// src: reasoned name - invokes and then clears each stored callback in a range of entries
void ClearCallbackRange(void *owner, CallbackEntry *first, CallbackEntry *last)
{
    if (first == last)
        return;

    for (CallbackEntry *entry = first; entry != last; ++entry) {
        if (entry != 0) {
            if (entry->handler != 0) {
                void *context = entry->context;
                entry->handler(context);
            }
            entry->context = 0;
        }
    }
}
}   // namespace f4m_1425b0c30

// 1.10.163: 0x1425b0d40
namespace f4m_1425b0d40 {
extern "C" void* DAT_1465a34c0;

struct Element_1425b0d40 {
    void* ptr;
    void (*dtor)(void*);
};

struct Container_1425b0d40 {
    Element_1425b0d40* begin;
    Element_1425b0d40* end;
    uint64_t unk10;
};

extern "C" void FUN_1425b0d40(Container_1425b0d40* self)
{
    Element_1425b0d40* begin = self->begin;
    if (begin != nullptr) {
        Element_1425b0d40* end = self->end;
        Element_1425b0d40* p = begin;
        while (p != end) {
            if (p != nullptr) {
                void (*dtor)(void*) = p->dtor;
                if (dtor != nullptr) {
                    dtor(p->ptr);
                }
                p->ptr = nullptr;
            }
            ++p;
        }
        void (*freeFn)(void*) = reinterpret_cast<void (*)(void*)>(DAT_1465a34c0);
        freeFn(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->unk10 = 0;
    }
}
}   // namespace f4m_1425b0d40
