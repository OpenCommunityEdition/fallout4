#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSTArray.h"

// @f4 0x140138a30
// BGSBipedObjectForm::CopyComponent   bgsbipedobjectform.cpp:88
namespace f4m_140138a40 {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436d5ca0[];
extern unsigned char DAT_1436cdee8[];

void BGSBipedObjectForm_CopyComponent(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = RTDynamicCast(arg2, 0, reinterpret_cast<uintptr_t>(DAT_1436cdee8), reinterpret_cast<uintptr_t>(DAT_1436d5ca0), 0);
    if (callResult1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value2;
    return;
}
}   // namespace f4m_140138a40

// @f4 0x140138a90
// BGSBipedObjectForm::FillsBipedSlot   bgsbipedobjectform.cpp:131
namespace f4m_140138aa0 {
// A 32-bit set at +0x08.  src: reasoned name
struct BitSet {
    char unknown000[8];
    uint32_t bits;

    bool BGSBipedObjectForm_FillsBipedSlot(int bit) const;
};

bool BitSet::BGSBipedObjectForm_FillsBipedSlot(int bit) const
{
    if (bit >= 32)
        return false;
    return (bits & (1 << bit)) ? true : false;
}
}   // namespace f4m_140138aa0

// @f4 0x140138ae0
// BGSBipedObjectForm::GetFormAsBipedObject   bgsbipedobjectform.cpp:153
namespace f4m_140138af0 {
// Returns a pointer to a sub-object selected by the type byte. // src: reasoned name

void* SelectSubObject(void* self)
{
    void* result = 0;
    if (self) {
        unsigned int kind = *(unsigned char*)((char*)self + 0x1a);
        switch (kind) {
        case 0x1d:
            result = (char*)self + 0x1e0;
            break;
        case 0x69:
            result = (char*)self + 0x30;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140138af0

// @f4 0x140138b10
// BGSBipedObjectForm::GetFormAsBipedObject   bgsbipedobjectform.cpp:182
namespace f4m_140138b20 {
// Returns a pointer to a sub-object selected by the type byte. // src: reasoned name

void* BGSBipedObjectForm_GetFormAsBipedObject(void* self)
{
    void* result = 0;
    if (self) {
        unsigned int kind = *(unsigned char*)((char*)self + 0x1a);
        switch (kind) {
        case 0x1d:
            result = (char*)self + 0x1e0;
            break;
        case 0x69:
            result = (char*)self + 0x30;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140138b20

// @f4 0x1429aa7b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429aa7c0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429aa7c0

// @f4 0x1429aa7e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429aa7f0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429aa7f0

// @f4 0x142b57100
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b57110 {
// A refcounted entry: dispatch table in front, the shared count behind it.
struct TheType {
    virtual void v0();
    virtual void Destroy();
    long field08;
};

// One slot of the global entry table: the entry pointer plus its padding.
struct Slot {
    TheType* node;
    void* pad08;
};

// The global entry table; the sweep walks it from the last slot down to the first.
extern Slot DAT_1458cd038;

// Teardown sweep: drops one reference from every table entry and destroys the entries
// whose reference count's low ten bits just reached zero.
void destroy_HandleEntries() {
    int i = 0x1fffff;
    Slot* it = (Slot*)&DAT_1458cd038;
    for (; i >= 0; --i) {
        TheType* node = (--it)->node;
        if (node != 0) {
            if ((_InterlockedDecrement(&node->field08) & 0x3ff) == 0) {
                node->Destroy();
            }
        }
    }
}
}   // namespace f4m_142b57110
