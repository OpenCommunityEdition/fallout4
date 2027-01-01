#include "f4_common.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include "TESForm.h"
#include <memory>
#include <type_traits>
#include "BSFixedString.h"
#include <stdlib.h>
#include "MemoryManager.h"

// @f4 0x1404340b0
// REFREventCallbacks::IEventCallback::Save   tesobjectrefr_events.cpp:34
namespace f4m_1404340c0 {
// addr: 0x1404340c0
// src: PC_PDB_2019 0x1404340c0
// src: public symbol name, PC_PDB_2019 0x1404340c0

// Saves the callback's event string: a 4-byte length prefix followed by its bytes.

// BSStorageDefs::StreamBuffer
struct StreamBuffer_1404340c0
{
    char* pBufferStart;
    size_t uiBufferSize;
    char* pCurrent;
};

// BSStorage
struct BSStorage_1404340c0
{
    virtual int FUN_slot0() = 0;
    virtual int FUN_slot1() = 0;
    virtual int FUN_slot2() = 0;
    virtual int FUN_slot3() = 0;
    virtual int FUN_slot4() = 0;
    virtual int Write(uint64_t uiSize, const uint8_t* pData) = 0;

    uint64_t unk08;
    StreamBuffer_1404340c0* upStreamBuffer;
    bool UseStreamBuffer;

    // PrepareStreamBuffer
    int BSStorage_PrepareStreamBuffer(uint64_t uiSize) throw();
    // Write<uint32_t>
    int BSStorage_Write(uint32_t uiValue) throw();
};

// BSFixedString
struct BSFixedString_1404340c0
{
    // QString
    const char* BSFixedString_QString() const throw();
};

// REFREventCallbacks::IEventCallback
struct IEventCallback_1404340c0
{
    virtual ~IEventCallback_1404340c0();
    virtual void func1() = 0;
    virtual bool Save(BSStorage_1404340c0& arkStorage) const;
    virtual BSFixedString_1404340c0& GetString() const;

    bool REFREventCallbacks_IEventCallback_Save(BSStorage_1404340c0& arkStorage) const throw();
};

bool IEventCallback_1404340c0::REFREventCallbacks_IEventCallback_Save(BSStorage_1404340c0& arkStorage) const throw()
{
    const char* text = GetString().BSFixedString_QString();

    unsigned int length = text ? (unsigned int)strlen(text) : 0;

    int eResult;
    if (arkStorage.UseStreamBuffer && arkStorage.upStreamBuffer)
    {
        eResult = arkStorage.BSStorage_PrepareStreamBuffer((size_t)length + 4);
        if (eResult == 0)
        {
            StreamBuffer_1404340c0* pBuffer = arkStorage.upStreamBuffer;

            unsigned int slen = text ? (unsigned int)strlen(text) : 0;

            *reinterpret_cast<uint32_t*>(pBuffer->pCurrent) = slen;
            pBuffer->pCurrent += 4;

            if (slen)
            {
                size_t n = slen;
                memcpy_s(pBuffer->pCurrent,
                         pBuffer->pBufferStart + pBuffer->uiBufferSize - pBuffer->pCurrent,
                         text, slen);
                pBuffer->pCurrent += n;
            }
        }
    }
    else
    {
        eResult = arkStorage.BSStorage_Write(length);
        if (eResult == 0 && length)
            eResult = arkStorage.Write(length, reinterpret_cast<const uint8_t*>(text));
    }

    return eResult == 0;
}
}   // namespace f4m_1404340c0

// @f4 0x140434480
// REFREventCallbacks::IEventCallbackFactory::UnregisterFactory   tesobjectrefr_events.cpp:130
namespace f4m_140434490 {
// An intrusive-list node: the first three virtuals occupy the vtable slots the engine reserves;
// GetNext (slot 3) walks the list and SetNext (slot 4) relinks it.  The call offsets in the
// original routine fix the slots, so the stand-in keeps them explicit.
struct ListNode {
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual ListNode* GetNext() = 0;
    virtual void SetNext(ListNode* next) = 0;
};

extern ListNode* pHead_f;

// REFREventCallbacks_IEventCallbackFactory_UnregisterFactory: unlink target from the intrusive list rooted at pHead_f.
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(ListNode* target) {
    ListNode* prev = pHead_f;
    ListNode* cur = prev;
    if (prev == nullptr) return;

    while (cur != nullptr) {
        if (cur == target) {
            if (cur == pHead_f) {
                pHead_f = cur->GetNext();
            } else {
                prev->SetNext(cur->GetNext());
            }
            return;
        }
        prev = cur;
        cur = cur->GetNext();
    }
}
}   // namespace f4m_140434490

// @f4 0x140434500
// TESHitEvent::GetTarget   tesobjectrefr_events.cpp:2091
namespace f4m_140434510 {
struct Id_140434510
{
    uint32_t v;
    Id_140434510() {}
    Id_140434510(const Id_140434510& o) : v(o.v) {}
};

struct Obj_140434510
{
    char pad00[0x44];
    Id_140434510 id;        // 0x44
    char pad48[0xe0 - 0x48];
    void* cached;           // 0xe0
    char pade8[0x100 - 0xe8];
    bool enabled;           // 0x100

    void* TESHitEvent_GetTarget();
};

void BSPointerHandleManagerInterface_GetSmartPointer(Id_140434510 id, void** out);

void* Obj_140434510::TESHitEvent_GetTarget()
{
    if (enabled)
    {
        void** slot = &cached;
        if (!*slot)
            BSPointerHandleManagerInterface_GetSmartPointer(id, slot);
    }
    return cached;
}
}   // namespace f4m_140434510

// @f4 0x140434550
// TESHitEvent::GetCause   tesobjectrefr_events.cpp:2101
namespace f4m_140434560 {
struct TESObjectREFR;

// Opaque handle used by the pointer-handle manager. // src: PDB 1.10.155
struct BSPointerHandle
{
    unsigned int Bits;
};

// TESHitEvent layout up to the hit-data flag. // src: PDB 1.10.155
struct TESHitEvent
{
    char HitDataPrefix[0x40];
    BSPointerHandle HitAggressor; // HitData.hAggressor.iBits
    char HitDataRest[0x9c];
    TESObjectREFR* spTarget;
    TESObjectREFR* spCause;
    char Material[8];
    unsigned int uiSourceFormID;
    unsigned int uiProjectileFormID;
    bool bUsesHitData;
};

// Resolves a pointer handle into a smart pointer. // src: PDB 1.10.155
bool BSPointerHandleManagerInterface_GetSmartPointer(const BSPointerHandle* handle, TESObjectREFR** result);

// TESHitEvent::GetCause // src: PDB 1.10.155
TESObjectREFR* TESHitEvent_GetCause(TESHitEvent* thisPtr)
{
    if (thisPtr->bUsesHitData)
    {
        if (thisPtr->spCause == nullptr)
        {
            BSPointerHandle handle;
            handle.Bits = thisPtr->HitAggressor.Bits;
            BSPointerHandleManagerInterface_GetSmartPointer(&handle, &thisPtr->spCause);
        }
    }
    return thisPtr->spCause;
}
}   // namespace f4m_140434560

// @f4 0x1404345a0
// TESHitEvent::GetMaterial   tesobjectrefr_events.cpp:2111
namespace f4m_1404345b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xcc];
    int mcc; // +0xcc
    uint8_t padd0[0x20];
    void* mf0; // +0xf0
    uint8_t padf8[0x8];
    unsigned char m100; // +0x100
};

struct Object2
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
Object2* BGSMaterialType_GetMaterialFromID(int);
void* BSFixedString_ctor(void*, void*);
void* BSFixedString_op_assign(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void* TESHitEvent_GetMaterial(Object* apArg1)
{
    if (apArg1->m100 != 0)
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 = DAT_1458d4178 | 1;
            BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
            atexit_f(QEmptyString_2_destroy_empty);
        }
        if ((void*)apArg1->mf0 == (void*)DAT_1458d4170)
        {
            Object2* result3 = (Object2*)BGSMaterialType_GetMaterialFromID(apArg1->mcc);
            if (result3 != 0)
            {
                BSFixedString_op_assign(&apArg1->mf0, &result3->m60);
            }
        }
    }
    return &apArg1->mf0;
}
}   // namespace f4m_1404345b0

// @f4 0x140434730
// TESHitEvent::GetProjectileFormID   tesobjectrefr_events.cpp:2155
namespace f4m_140434740 {
// What the lookup returns: the cached value sits at +0x14.  src: reasoned name
struct LookupResult
{
    uint8_t m_uiUnk00[0x14];
    uint32_t m_uiValue;  // 0x14
};

extern "C" LookupResult* TESObjectWEAP_GetProjectile(void* pSource, void* pKey, void* pContext);

// The object whose cached value this reads.  src: reasoned name
struct CachedValue
{
    uint8_t m_uiUnk000[0x58];
    void* m_pSource;   // 0x58
    void* m_pContext;  // 0x60
    uint8_t m_uiUnk068[0x80 - 0x68];
    void* m_pKey;      // 0x80
    uint8_t m_uiUnk088[0xfc - 0x88];
    uint32_t m_uiCached;  // 0xfc
    bool m_bValid;        // 0x100

    uint32_t GetValue();
};

// Returns the cached value, resolving it once when the object is valid and the
// cache is still empty.  src: reasoned name
uint32_t CachedValue::GetValue()
{
    if (!m_bValid || m_uiCached != 0)
        return m_uiCached;
    if (m_pSource != NULL && m_pKey != NULL)
    {
        LookupResult* pResult = TESObjectWEAP_GetProjectile(m_pSource, m_pKey, m_pContext);
        if (pResult != NULL)
            m_uiCached = pResult->m_uiValue;
    }
    return m_uiCached;
}
}   // namespace f4m_140434740

// @f4 0x1429ce1e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429ce1f0 {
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
}   // namespace f4m_1429ce1f0

// @f4 0x1429ce210
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429ce220 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429ce220

// @f4 0x142b6a430
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6a440 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142b6a440
