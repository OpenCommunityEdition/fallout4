#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <string.h>
#include "BSScrapArray.h"
#include <new>
#include <cstdint>
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <wchar.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140bcbab0
// TerminalMenuUtils::StopHolotapeMovie   terminalmenu.cpp:359
namespace f4m_140bcbac0 {
extern "C" void* TerminalMenuUtils_pHolotapeMovie;
extern "C" void* DAT_1458d0ac8;
extern "C" void* InterfaceStrings_QTerminalMenu();
extern "C" void UIMessageQueue_AddMessage(void* self, void* arg, int flag);

extern "C" void TerminalMenuUtils_StopHolotapeMovie(void* param)
{
    if (TerminalMenuUtils_pHolotapeMovie == param) {
        void* rbx = DAT_1458d0ac8;
        void* rax = InterfaceStrings_QTerminalMenu();
        UIMessageQueue_AddMessage(rbx, rax, 1);
    }
}
}   // namespace f4m_140bcbac0

// @f4 0x140bcdf00
// HackingGame::GetColNum   terminalmenu.cpp:1270
namespace f4m_140bcdf10 {
extern float DAT_142d27274;
extern float DAT_142c49180;

int HackingGame_GetColNum(uint32_t value)
{
    if (value < 0x180)
    {
        float scaled = static_cast<float>(value);
        scaled = scaled * DAT_142d27274;
        scaled = scaled * DAT_142c49180;
        return static_cast<int64_t>(scaled);
    }
    return -1;
}
}   // namespace f4m_140bcdf10

// @f4 0x140bd0bb0
// BSTArray<HackingGame::WordMapping,BSTArrayHeapAllocator>::BSTArray<HackingGame::WordMapping,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140bd0bc0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140bd0bc0

// @f4 0x140bd0c20
// BSTArray<HackingGame::WordBucket,BSTArrayHeapAllocator>::BSTArray<HackingGame::WordBucket,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140bd0c30 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_6(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140bd0c30

// @f4 0x140bd0da0
// REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::ConcreteEventCallbackFactory<TerminalRunResultsCallback>   tesobjectrefr_events.h:92
namespace f4m_140bd0db0 {
uint64_t REFREventCallbacks_IEventCallbackFactory_RegisterFactory(uint64_t);

extern unsigned char DAT_142d26d30[];

uint64_t REFREventCallbacks_ConcreteEventCallbackFactory_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d26d30);
    static_cast<uint32_t>(strncpy_s(reinterpret_cast<char*>((arg1 + 8)), static_cast<size_t>(static_cast<uint32_t>(static_cast<uint64_t>(0x4f) + 0x1)), reinterpret_cast<const char*>(arg2), static_cast<size_t>(0x4f)));
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(arg1);
    return arg1;
}
}   // namespace f4m_140bd0db0

// @f4 0x140bd0ff0
// HackingGame::WordMapping::WordMapping
namespace f4m_140bd1000 {
void BSFixedStringCS_ctor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* HackingGame_WordMapping_ctor(char* arg0, char* arg1)
{
    BSFixedStringCS_ctor(arg0);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = value2;
    uint8_t value3 = *reinterpret_cast<uint8_t*>((arg1 + 0xC));
    *reinterpret_cast<uint8_t*>((arg0 + 0xC)) = value3;
    return arg0;
}
}   // namespace f4m_140bd1000

// @f4 0x140bd1110
// BSTArray<HackingGame::WordMapping,BSTArrayHeapAllocator>::~BSTArray<HackingGame::WordMapping,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140bd1120 {
extern void BSFixedStringCS_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_5(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedStringCS_dtor(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140bd1120

// @f4 0x140bd11f0
// BSTArray<HackingGame::WordBucket,BSTArrayHeapAllocator>::~BSTArray<HackingGame::WordBucket,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140bd1200 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_7(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_140bd1200

// @f4 0x140bd14a0
// REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::~ConcreteEventCallbackFactory<TerminalRunResultsCallback>   tesobjectrefr_events.h:96
namespace f4m_140bd14b0 {
extern void* DAT_142d26d30[];
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* apThis);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* apThis);

void REFREventCallbacks_ConcreteEventCallbackFactory_dtor(void** apThis)
{
	*apThis = DAT_142d26d30;
	REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(apThis);
	REFREventCallbacks_IEventCallbackFactory_dtor(apThis);
}
}   // namespace f4m_140bd14b0

// @f4 0x140bd1570
// HackingGame::WordBucket::~WordBucket
namespace f4m_140bd1580 {
struct BSFixedStringCS
{
    void* value;
};

void BSFixedStringCS_dtor(BSFixedStringCS*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

struct WordBucketData
{
    BSFixedStringCS* data;
    uint8_t pad08[8];
    uint32_t size;
};

namespace HackingGame
{
    class WordBucket
    {
    public:
        uint64_t uiID;
        WordBucketData DataA;
        ~WordBucket();
    };
}

// src: PC_PDB_2019 0x140bd1580
HackingGame::WordBucket::~WordBucket()
{
    WordBucketData* data = &DataA;
    BSFixedStringCS* item = data->data;
    if (item != 0)
    {
        uint32_t count = data->size;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                BSFixedStringCS_dtor(item);
                ++item;
                --remaining;
            } while (remaining != 0);
        }
        BSTArrayHeapAllocator_Deallocate(data);
        data->size = 0;
    }
    BSTArrayBase_dtor(&data->size);
    BSTArrayHeapAllocator_dtor(data);
}
}   // namespace f4m_140bd1580

// @f4 0x140bd19f0
// REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::`scalar deleting destructor'
namespace f4m_140bd1a00 {
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
extern const void* const DAT_142d26d30[];
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteEventCallbackFactoryOfTerminalRunResultsCallback; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteEventCallbackFactoryOfTerminalRunResultsCallback(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d26d30;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(object);
    REFREventCallbacks_IEventCallbackFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140bd1a00

// @f4 0x140bd1bc0
// TerminalRunResultsCallback::`scalar deleting destructor'
namespace f4m_140bd1bd0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class TerminalRunResultsCallback;

void REFREventCallbacks_IEventCallback_dtor(TerminalRunResultsCallback* object);  // TerminalRunResultsCallback's destructor

// src: RTTI (slot 0 of TerminalRunResultsCallback's vtable, .?AVTerminalRunResultsCallback@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TerminalRunResultsCallback* object, unsigned int flags)
{
    REFREventCallbacks_IEventCallback_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140bd1bd0

// @f4 0x140bd1c20
// HackingGame::WordBucket::`scalar deleting destructor'
namespace f4m_140bd1c30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HackingGame_WordBucket_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HackingGame_WordBucket_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HackingGame_WordBucket_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140bd1c30

// @f4 0x140bd1c80
// HackingGame::WordMapping::`scalar deleting destructor'
namespace f4m_140bd1c90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* HackingGame_WordMapping_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedStringCS_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140bd1c90

// @f4 0x140bd1d80
// BSTArray<HackingGame::WordMapping,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140bd1d90 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern unsigned int BSTArrayBase_AddUninitialized(void* pThis, void* pFunctor, unsigned int uiCapacity, unsigned int uiElementSize);
extern void BSFixedStringCS_ctor(void* pDst, void* pSrc);

struct Elem_140bd1d90 {
    void* m_o00;
    unsigned int m_o08;
    unsigned char m_o0c;
};

struct Struct_140bd1d90 {
    Elem_140bd1d90* m_o00;
    unsigned int m_o08;
    unsigned int m_o0c;
    char m_o10[1];
};

struct Functor_140bd1d90 {
    void* vftable;
    void* m_o08;
};

unsigned int BSTArray_Add_7(Struct_140bd1d90* pThis, Elem_140bd1d90* pSrc) {
    Functor_140bd1d90 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_o08 = pThis;
    unsigned int idx = BSTArrayBase_AddUninitialized(pThis->m_o10, &functor, pThis->m_o08, 0x10);
    functor.vftable = &DAT_142c496c8;
    Elem_140bd1d90* elem = pThis->m_o00 + idx;
    if (elem) {
        BSFixedStringCS_ctor(elem, pSrc);
        elem->m_o08 = pSrc->m_o08;
        elem->m_o0c = pSrc->m_o0c;
    }
    return idx;
}
}   // namespace f4m_140bd1d90

// @f4 0x140bd1f50
// BSTArray<HackingGame::WordMapping,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140bd1f60 {
struct HackingGame_WordMapping;  // HackingGame::WordMapping

// BSTArray<HackingGame::WordMapping, BSTArrayHeapAllocator>
struct HackingGame_WordMappingArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HackingGame_WordMappingArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(HackingGame::WordMapping) */);
}
}   // namespace f4m_140bd1f60

// @f4 0x140bd1fd0
// BSTArray<HackingGame::WordBucket,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140bd1fe0 {
struct HackingGame_WordBucket;  // HackingGame::WordBucket

// BSTArray<HackingGame::WordBucket, BSTArrayHeapAllocator>
struct HackingGame_WordBucketArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HackingGame_WordBucketArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(HackingGame::WordBucket) */);
}
}   // namespace f4m_140bd1fe0

// @f4 0x140bd2190
// BSTArray<HackingGame::WordMapping,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140bd21a0 {
extern "C" void BSFixedStringCS_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_2(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedStringCS_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140bd21a0

// @f4 0x140bd2270
// BSTArray<HackingGame::WordBucket,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140bd2280 {
void BSFixedStringCS_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_Clear(int64_t *argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  uint64_t value3;
  int64_t *value4;
  
  if (*argument1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value4 = (int64_t *)(*argument1 + 8);
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *value4;
        if (value1 != 0) {
          if (*(uint32_t *)(value4 + 2) != 0) {
            value3 = (uint64_t)*(uint32_t *)(value4 + 2);
            do {
              BSFixedStringCS_dtor((uint64_t)(value1));
              value1 = value1 + 8;
              value3 = value3 - 1;
            } while (value3 != 0);
          }
          BSTArrayHeapAllocator_Deallocate((uint64_t)(value4));
          *(uint32_t *)(value4 + 2) = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value4 + 2));
        BSTArrayHeapAllocator_dtor((uint64_t)(value4));
        value4 = value4 + 4;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140bd2280

// @f4 0x140bd27e0
// BSTArray<HackingGame::WordMapping,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140bd27f0 {
void BSFixedStringCS_dtor(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void BSTArray_DestructItems(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSFixedStringCS_dtor(entry);
        ++entry;
    }
}
}   // namespace f4m_140bd27f0

// @f4 0x140bd2860
// BSTArray<HackingGame::WordBucket,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140bd2870 {
class BSFixedStringCS;
extern void BSFixedStringCS_dtor(BSFixedStringCS*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

class BSFixedStringCS {
    const char* data;
public:
    ~BSFixedStringCS() { BSFixedStringCS_dtor(this); }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class HackingGame {
public:
    class WordBucket {
        unsigned __int64 uiID;
        BSTArray<BSFixedStringCS, BSTArrayHeapAllocator> DataA;
    };
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x140bd2870
void BSTArray<T, Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    T* item = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~T();
}

template void BSTArray<HackingGame::WordBucket, BSTArrayHeapAllocator>::DestructItems(unsigned, unsigned);
}   // namespace f4m_140bd2870

// @f4 0x140bd2a70
// REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::GetCallbackType   tesobjectrefr_events.h:104
namespace f4m_140bd2a80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140bd2a80

// @f4 0x140bd2b30
// REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::GetNext   tesobjectrefr_events.h:108
namespace f4m_140bd2b40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetNext(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_140bd2b40

// @f4 0x140bd2b40
// HackingGame::GetNumCharsPerColumn   terminalmenu.cpp:476
namespace f4m_140bd2b50 {
// src: reasoned — constant 0xc0
int HackingGame_GetNumCharsPerColumn()
{
    return 0xc0;
}
}   // namespace f4m_140bd2b50

// @f4 0x140bd2b50
// HackingGame::GetNumSelectableChars   terminalmenu.cpp:477
namespace f4m_140bd2b60 {
// Returns the fixed size 0x180.
int HackingGame_GetNumSelectableChars()
{
    return 0x180;
}
}   // namespace f4m_140bd2b60

// @f4 0x140bd2b70
// BSTSmartPointer<REFREventCallbacks::IEventCallback,BSTSmartPointerIntrusiveRefCount>::GetPtr   bstsmartpointer.h:76
namespace f4m_140bd2b80 {
// Stand-in for the object whose first pointer field at 0x00 is read.
struct UnkObject_140bd2b80 {
    void* unk00;
};

void* BSTSmartPointer_GetPtr(UnkObject_140bd2b80* self)
{
    return self->unk00;
}
}   // namespace f4m_140bd2b80

// @f4 0x140bd2b90
// HackingGame::GetStarted   terminalmenu.cpp:469
namespace f4m_140bd2ba0 {
struct Flags_140bd2ba0
{
    uint8_t enabled : 1; // bit 0
};

extern Flags_140bd2ba0 HackingGame_ucFlags;

// Returns the global enabled bit.
uint32_t HackingGame_GetStarted()
{
    return HackingGame_ucFlags.enabled;
}
}   // namespace f4m_140bd2ba0

// @f4 0x140bd35b0
// REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::SetNext   tesobjectrefr_events.h:115
namespace f4m_140bd35c0 {
// Replaces the item held at +0x58; when one was held, the new item is first told about it (virtual slot 4).
struct Item
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void TakeOver(Item* a_previous);
};

struct ItemSlot
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	Item* item;

	void REFREventCallbacks_ConcreteEventCallbackFactory_SetNext(Item* a_item);
};

void ItemSlot::REFREventCallbacks_ConcreteEventCallbackFactory_SetNext(Item* a_item)
{
	if (item)
		a_item->TakeOver(item);
	item = a_item;
}
}   // namespace f4m_140bd35c0

// @f4 0x140bd3680
// BSTArray<HackingGame::WordMapping,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_140bd3690 {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_Swap(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace f4m_140bd3690

// @f4 0x140bd3700
// BSTArrayInternal::SwapItems<HackingGame::WordMapping,16>::Swap   bstarray.inl:1231
namespace f4m_140bd3710 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_Swap(Arg* a, Arg* b)
{
    Scratch scratch;
    BSTArrayInternal_SwapElements(a, b, &scratch, 16);
}
}   // namespace f4m_140bd3710
