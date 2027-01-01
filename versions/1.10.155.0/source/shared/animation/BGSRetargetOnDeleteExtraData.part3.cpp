#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1429a2280
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429a2290 {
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
}   // namespace f4m_1429a2290

// @f4 0x1429a22d0
// `dynamic initializer for 'BGSRetargetOnDeleteExtraData::RetargetExtraName''   bgsretargetondeleteextradata.cpp:13
namespace f4m_1429a22e0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void BSFixedString_ctor(void* object, const char* name);
int atexit_f(void* destructor);

extern unsigned char BGSRetargetOnDeleteExtraData_RetargetExtraName[];
extern unsigned char destroy_RetargetExtraName[];

void init_RetargetExtraName()
{
    BSFixedString_ctor(BGSRetargetOnDeleteExtraData_RetargetExtraName, "BGSRetargetOnDeleteExtra");
    atexit_f(destroy_RetargetExtraName);
}
}   // namespace f4m_1429a22e0

// @f4 0x142b52500
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b52510 {
// The destructor of a static array of handle entries, written out as the function the compiler generates,
// because the checker binds only placeholders: it releases the entries from the last to the first.


class BSHandleRefObject  // src: RTTI
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;  // low 10 bits: references; bit 10: a handle is active
};

class HandleEntry
{
public:
    ~HandleEntry()
    {
        BSHandleRefObject* released = object;
        if (released && (_InterlockedDecrement(&released->refCount) & 0x3FF) == 0)
            released->DeleteThis();
    }

    unsigned int bits;
    unsigned char unknown004[4];
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[0x200000];

void destroy_HandleEntries()
{
    HandleEntry* entry = BSPointerHandleManager_HandleEntries + 0x200000;
    for (int count = 0x1FFFFF; count >= 0; --count)
    {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace f4m_142b52510

// @f4 0x142b52580
// `dynamic atexit destructor for 'BGSRetargetOnDeleteExtraData::RetargetExtraName''
namespace f4m_142b52590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSRetargetOnDeleteExtraData_RetargetExtraName;
void BSFixedString_dtor(void *object);

void destroy_RetargetExtraName_2() { BSFixedString_dtor(&BGSRetargetOnDeleteExtraData_RetargetExtraName); }
}   // namespace f4m_142b52590
