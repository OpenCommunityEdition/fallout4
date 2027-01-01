#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140ae1150
// HUDInventoryChangeMessageEvent::HandlePlayerItemAdded   scopedhudinventorychangemessagehelper.cpp:43
namespace f4m_140ae1160 {
// Returns the value the guard is built from.  src: reasoned name
extern "C" void* BGSInventoryItem_GetDisplayFullName(void* aSelf);

// Builds the guard.  src: reasoned name
extern "C" void BSFixedStringCS_ctor(void** aGuard, void* aValue);

// Destroys the guard.  src: reasoned name
extern "C" void BSFixedStringCS_dtor(void** aGuard);

// Lazily creates the global table.  src: reasoned name
extern "C" void* BSTGlobalEvent_EventSource_ctor(void* aStorage, void* aArgument);

// Inserts the entry into the table.  src: reasoned name
extern "C" void BSTEventSource_Notify(void* aTable, void* aEntry);

// The lazily created global table.
// src: reasoned name
struct GlobalTable
{
    char pad0[0x10];
    char m_body;  // +0x10
};

// The table pointer.  src: reasoned name
extern "C" GlobalTable* DAT_145a620d0;

// Storage for the global table.  src: reasoned name
extern "C" char DAT_145a620e0[];

// The descriptor the table is created from.
// src: reasoned name
struct TableDescriptor
{
    char pad0[0x10];
    char m_field10;  // +0x10
};

// The descriptor itself.  src: reasoned name
extern "C" TableDescriptor* DAT_1458cec18;

// One insert request.
// src: reasoned name
struct InsertEntry
{
    void* m_pSelf;            // +0x00
    void* m_pGuard;           // +0x08
    unsigned int m_uiCount;   // +0x10
    unsigned int m_uiField14; // +0x14
};

void HUDInventoryChangeMessageEvent_HandlePlayerItemAdded(void* self, void* a2, unsigned int aCount)
{
    if (aCount == 0)
        return;

    InsertEntry entry;
    void* guardValue = BGSInventoryItem_GetDisplayFullName(self);
    entry.m_pSelf = self;
    BSFixedStringCS_ctor(&entry.m_pGuard, guardValue);
    entry.m_uiCount = aCount;
    entry.m_uiField14 = 0;

    if (!DAT_145a620d0)
        DAT_145a620d0 = (GlobalTable*)BSTGlobalEvent_EventSource_ctor(DAT_145a620e0, &DAT_1458cec18->m_field10);

    BSTEventSource_Notify(&DAT_145a620d0->m_body, &entry);
    BSFixedStringCS_dtor(&entry.m_pGuard);
}
}   // namespace f4m_140ae1160

// @f4 0x140ae11e0
// HUDInventoryChangeMessageEvent::HUDInventoryChangeMessageEvent   scopedhudinventorychangemessagehelper.cpp:34
namespace f4m_140ae11f0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
	unsigned int u10;
	unsigned int u14;
};

void BSFixedStringCS_ctor(void*, unsigned __int64);

Object* HUDInventoryChangeMessageEvent_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3, unsigned int auiArg4)
{
	apThis->u0 = auiArg1;
	BSFixedStringCS_ctor(&apThis->k8, auiArg2);
	apThis->u10 = (unsigned int)auiArg3;
	apThis->u14 = (unsigned int)auiArg4;
	return apThis;
}
}   // namespace f4m_140ae11f0

// @f4 0x140ae1220
// HUDInventoryChangeMessageEvent::MatchesDisplayName   scopedhudinventorychangemessagehelper.cpp:57
namespace f4m_140ae1230 {
// src: reasoned name. The fields this function touches.
struct Record_140ae1230 {
    char unk0[0x8];
    void* key;  // 8
};

// src: reasoned name. Whether both records hold the same key.
bool HUDInventoryChangeMessageEvent_MatchesDisplayName(const Record_140ae1230* record, const Record_140ae1230* other)
{
    return record->key == other->key;
}
}   // namespace f4m_140ae1230

// @f4 0x140ae1240
// ScopedHUDInventoryChangeMessageHelper::ScopedHUDInventoryChangeMessageHelper   scopedhudinventorychangemessagehelper.cpp:66
namespace f4m_140ae1250 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An array that keeps its first items in the object itself.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <int Size>
struct BSTSmallArray {
    BSTSmallArray() : capacity(0x80000000) { BSTArrayBase_ctor(&size); }

    uint32_t capacity;
    union {
        void* heap;
        uint8_t local[Size];
    };
    uint32_t size;
};

class TESBoundObject;

// Collects inventory changes and shows them on the HUD when it ends.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ScopedHUDInventoryChangeMessageHelper {
public:
    ScopedHUDInventoryChangeMessageHelper(TESBoundObject* object);

    TESBoundObject* object;
    BSTSmallArray<0x60> changes;
};

// src: modding community (Buffout 4 PDB)
ScopedHUDInventoryChangeMessageHelper::ScopedHUDInventoryChangeMessageHelper(TESBoundObject* object) : object(object)
{
}
}   // namespace f4m_140ae1250

// @f4 0x140ae1270
// ScopedHUDInventoryChangeMessageHelper::~ScopedHUDInventoryChangeMessageHelper   scopedhudinventorychangemessagehelper.cpp:74
namespace f4m_140ae1280 {
struct String_140ae1280
{
    void* value;                            
};

struct Event_140ae1280
{
    uint64_t unk00;                         
    String_140ae1280 text;                  
    uint64_t unk10;                         
};

struct Base_140ae1280
{
    uint32_t size;                          
};

struct Array_140ae1280
{
    uint32_t capacityAndStorage;            
    uint32_t unk04;                         
    union
    {
        Event_140ae1280* heapEntries;       
        Event_140ae1280 inlineStorage[4];   
    };
    Base_140ae1280 base;                    

    Event_140ae1280* begin()
    {
        if (!base.size)
            return 0;
        if (capacityAndStorage & 0x80000000u)
            return inlineStorage;
        return heapEntries;
    }

    Event_140ae1280* end()
    {
        if (!base.size)
            return 0;
        Event_140ae1280* entries;
        if (capacityAndStorage & 0x80000000u)
            entries = inlineStorage;
        else
            entries = heapEntries;
        return entries + base.size;
    }
};

struct Scope_140ae1280
{
    void* boundObject;                      
    Array_140ae1280 array;                  
};

struct Notifier_140ae1280
{
    uint8_t unk00[0x10];                    
};

struct EventSource_140ae1280
{
    uint8_t unk00[0x10];                    
    Notifier_140ae1280 notifier;            
};

struct KillSource_140ae1280
{
    uint8_t unk00[0x10];                    
};

extern EventSource_140ae1280* DAT_145a620d0;
extern EventSource_140ae1280 DAT_145a620e0;
extern KillSource_140ae1280* DAT_1458cec18;

EventSource_140ae1280* BSTGlobalEvent_EventSource_ctor(EventSource_140ae1280* source, KillSource_140ae1280* kill);
void BSTEventSource_Notify(Notifier_140ae1280* notifier, const Event_140ae1280* event);
void BSFixedStringCS_dtor(String_140ae1280* text);
void BSTSmallArrayHeapAllocatorCore_Deallocate(Array_140ae1280* array);
void BSTArrayBase_dtor(Base_140ae1280* base);

// src: PC_PDB_2019 0x140ae1280
void ScopedHUDInventoryChangeMessageHelper_dtor(Scope_140ae1280* self)
{
    Event_140ae1280* it = self->array.begin();
    Event_140ae1280* last = self->array.end();
    Array_140ae1280* array = &self->array;

    for (; it != last; ++it)
    {
        EventSource_140ae1280* source = DAT_145a620d0;
        if (!source)
        {
            source = BSTGlobalEvent_EventSource_ctor(&DAT_145a620e0, DAT_1458cec18 + 1);
            DAT_145a620d0 = source;
        }
        BSTEventSource_Notify(&source->notifier, it);
    }

    uint32_t isInline = array->capacityAndStorage >> 31;
    Event_140ae1280* data = isInline ? array->inlineStorage : array->heapEntries;

    if (data)
    {
        uint32_t elementCount = array->base.size;
        Event_140ae1280* elements = isInline ? array->inlineStorage : array->heapEntries;

        for (uint32_t i = 0; i < elementCount; ++i)
            BSFixedStringCS_dtor(&elements[i].text);

        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->base.size = 0;
    }

    return BSTArrayBase_dtor(&array->base);
}
}   // namespace f4m_140ae1280
