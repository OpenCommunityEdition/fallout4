#include "f4_common.h"
#include <type_traits>
#include <intrin.h>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <cstdint>
#include <Windows.h>
#include "MemoryManager.h"
#include <emmintrin.h>
#include <new>

// @f4 0x140d2e6d0
// BSTObjectArena<TESBoundObject *,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_140d2e6e0 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Page_140d2e6e0 {
    uint64_t items[256];
    Page_140d2e6e0* next;
};

struct ChunkQueue_140d2e6e0 {
    Page_140d2e6e0* head;
    Page_140d2e6e0** tailNext;
    Page_140d2e6e0* tail;
    Page_140d2e6e0* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_140d2e6e0(ChunkQueue_140d2e6e0* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_140d2e6e0* cur = q->head;
    uint64_t* pageEnd = cur->items + 256;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_140d2e6e0* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page_140d2e6e0* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_140d2e6e0

// @f4 0x140d2e760
// BSTObjectArena<MuzzleFlash const *,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_140d2e770 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Page_140d2e770 {
    uint64_t items[256];
    Page_140d2e770* next;
};

struct ChunkQueue_140d2e770 {
    Page_140d2e770* head;
    Page_140d2e770** tailNext;
    Page_140d2e770* tail;
    Page_140d2e770* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_140d2e770(ChunkQueue_140d2e770* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_140d2e770* cur = q->head;
    uint64_t* pageEnd = cur->items + 256;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_140d2e770* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page_140d2e770* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_140d2e770

// @f4 0x140d2e7f0
// BSTObjectArena<MovieResource,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_140d2e800 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Item_140d2e800 {
    char data[16];
};

struct Page_140d2e800 {
    Item_140d2e800 items[256];
    Page_140d2e800* next;
};

struct ChunkQueue_140d2e800 {
    Page_140d2e800* head;
    Page_140d2e800** tailNext;
    Page_140d2e800* tail;
    Page_140d2e800* freeList;
    Item_140d2e800* headPtr;
    Item_140d2e800* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_140d2e800(ChunkQueue_140d2e800* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_140d2e800* cur = q->head;
    Item_140d2e800* pageEnd = cur->items + 256;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_140d2e800* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page_140d2e800* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_140d2e800

// @f4 0x140d2e880
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_140d2e890 {
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaHeapAlloc,256>::ClearFront  // src: PDB 1.10.155

extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* apArena, void* apPage);  // BSTObjectArenaHeapAlloc::Deallocate

// Arena of 256 BSPointerHandle objects (4 bytes each) per page; the page links its next page after the buffer.
struct BSTObjectArena
{
    struct Page
    {
        char cBuffer[0x400];
        Page* pNext;
    };

    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30
};

void BSTObjectArena_ClearFront(BSTObjectArena* apArena, bool abFreeMemory)
{
    apArena->pCurrHeadPos += 4;
    BSTObjectArena::Page* pHead = apArena->pHead;
    if (apArena->pCurrHeadPos < (char*)&pHead->pNext)
    {
        --apArena->Size;
        return;
    }
    BSTObjectArena::Page* pNext = pHead->pNext;
    if (pHead == apArena->pCurr)
    {
        apArena->ppTail = (BSTObjectArena::Page**)apArena;
        apArena->pCurrAddPos = nullptr;
        apArena->pCurrHeadPos = nullptr;
        apArena->pCurr = nullptr;
    }
    else
    {
        apArena->pCurrHeadPos = (char*)pNext;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaHeapAlloc_Deallocate(apArena, pHead);
        --apArena->Size;
        apArena->pHead = pNext;
        return;
    }
    pHead->pNext = apArena->pAvail;
    BSTObjectArena::Page* oldHead = apArena->pHead;
    apArena->pHead = pNext;
    apArena->pAvail = oldHead;
    --apArena->Size;
}
}   // namespace f4m_140d2e890

// @f4 0x142a9f040
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a9f050 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a9f050

// @f4 0x142a9f050
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a9f060 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a9f060

// @f4 0x142a9f060
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a9f070 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a9f070

// @f4 0x142bd9630
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd9640 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd9640

// @f4 0x142bd9640
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd9650 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd9650

// @f4 0x142bd9650
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd9660 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bd9660
