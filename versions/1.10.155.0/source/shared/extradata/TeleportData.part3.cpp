#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>
#include "BSTArray.h"

// @f4 0x1400e0840
// DoorTeleportData::LoadGame   teleportdata.cpp:556
namespace f4m_1400e0840 {
extern void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* data, unsigned int size, unsigned int alignment);
extern void BGSLoadGameBuffer_LoadFormID(void* stream, void* reference);
// src: reasoned name; streams two three-component vectors, a flag, and a reference.
void SerializeVectorPairRecord(void* record, void* stream)
{
    char* state = static_cast<char*>(record);
    BGSLoadGameBuffer_LoadDataEndian(stream, state + 0xc, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, state + 0x18, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, state + 0x24, 1, 1);
    BGSLoadGameBuffer_LoadFormID(stream, state + 8);
}
}   // namespace f4m_1400e0840

// @f4 0x1429a7760
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429a7770 {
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
}   // namespace f4m_1429a7770

// @f4 0x1429a7790
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429a77a0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429a77a0

// @f4 0x142b55220
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b55230 {
class BSHandleRefObject142b55230 {
public:
    virtual ~BSHandleRefObject142b55230();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b55230 {
    BSHandleRefObject142b55230* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b55230 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b55230()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b55230* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b55230* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b55230
