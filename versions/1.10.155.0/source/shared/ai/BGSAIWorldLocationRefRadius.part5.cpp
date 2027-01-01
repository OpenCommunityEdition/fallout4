#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "Setting.h"
#include <float.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14000bdf0
// BGSAIWorldLocationRefRadius::LoadGame   bgsaiworldlocationrefradius.cpp:382
namespace f4m_14000bdf0 {
struct Object;

struct Member8_Object
{
	char data[0x4];
};

struct Memberc_Object
{
	char data[0x4];
};

struct Member10_Object
{
	char data[0x4];
};

struct Member14_Object
{
	char data[0x4];
};

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Memberc_Object kc;
	Member10_Object k10;
	Member14_Object k14;
	Member18_Object k18;
};

void BGSLoadGameBuffer_LoadFormID(unsigned __int64, void*);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void BGSAIWorldLocationRefRadius_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSLoadGameBuffer_LoadFormID(auiArg1, &apThis->k8);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->kc, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k10, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k14, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k18, 1, 1);
}
}   // namespace f4m_14000bdf0

// @f4 0x14299ff70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_14299ff80 {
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
}   // namespace f4m_14299ff80

// @f4 0x14299ffa0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_14299ffb0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_14299ffb0

// @f4 0x142b51720
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b51730 {
// Reference-counted object: virtual slots, then a 32-bit count.
struct CountedObject {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    long refCount;
};

// One table entry: an object pointer and an unused 64-bit field.
struct CountedEntry {
    CountedObject* object;
    uint64_t field_8;
};

extern CountedEntry DAT_1458cd038;

// Walks the table backwards from its end, releasing each object reference.
void destroy_HandleEntries() {
    int index = 0x1fffff;
    CountedEntry* cursor = &DAT_1458cd038;
    for (; index >= 0; --index) {
        --cursor;
        CountedObject* object = cursor->object;
        if (object != 0) {
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0) {
                object->VirtualSlot1();
            }
        }
    }
}
}   // namespace f4m_142b51730
