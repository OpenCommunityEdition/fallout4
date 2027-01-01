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

// @f4 0x140434090
// REFREventCallbacks::IEventCallback::~IEventCallback   tesobjectrefr_events.cpp:27
namespace f4m_1404340a0 {
// Object whose vtable is installed here (src: RTTI REFREventCallbacks::IEventCallback).
struct REFREventCallbacks_IEventCallback {
    const void* const* vtable;
};

// vtable of REFREventCallbacks::IEventCallback (src: RTTI .?AVIEventCallback@REFREventCallbacks@@)
extern const void* const DAT_142c89a78[];

// src: RTTI (constructor of REFREventCallbacks::IEventCallback with nothing to do but install its vtable)
void ConstructREFREventCallbacks_IEventCallback(REFREventCallbacks_IEventCallback* object)
{
    object->vtable = DAT_142c89a78;
}
}   // namespace f4m_1404340a0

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

// @f4 0x140434340
// REFREventCallbacks::IEventCallback::Load   tesobjectrefr_events.cpp:71
namespace f4m_140434350 {
// Always true (a trivial override).
bool REFREventCallbacks_IEventCallback_Load()
{
    return true;
}
}   // namespace f4m_140434350

// @f4 0x140434350
// REFREventCallbacks::IEventCallbackFactory::~IEventCallbackFactory   tesobjectrefr_events.cpp:78
namespace f4m_140434360 {
// Object whose vtable is installed here (src: RTTI REFREventCallbacks::IEventCallbackFactory).
struct REFREventCallbacks_IEventCallbackFactory {
    const void* const* vtable;
};

// vtable of REFREventCallbacks::IEventCallbackFactory (src: RTTI .?AVIEventCallbackFactory@REFREventCallbacks@@)
extern const void* const DAT_142c89aa8[];

// src: RTTI (constructor of REFREventCallbacks::IEventCallbackFactory with nothing to do but install its vtable)
void ConstructREFREventCallbacks_IEventCallbackFactory(REFREventCallbacks_IEventCallbackFactory* object)
{
    object->vtable = DAT_142c89aa8;
}
}   // namespace f4m_140434360

// @f4 0x140434370
// REFREventCallbacks::IEventCallbackFactory::GetFactory   tesobjectrefr_events.cpp:85
namespace f4m_140434380 {
// src: PC_PDB_2019 0x140434380 (symbol map: REFREventCallbacks::IEventCallbackFactory::GetFactory(char const*);
//      the factories form a list headed by pHead_f, compared with _strnicmp over 0x50 characters)

namespace REFREventCallbacks
{
    // src: RTTI
    class IEventCallbackFactory
    {
    public:
        virtual ~IEventCallbackFactory();
        virtual void Slot08();
        virtual const char* GetName() const;
        virtual IEventCallbackFactory* GetNext() const;

        static IEventCallbackFactory* GetFactory(const char* name);
    };
}

extern REFREventCallbacks::IEventCallbackFactory* pHead_f;

namespace REFREventCallbacks
{
    IEventCallbackFactory* IEventCallbackFactory::GetFactory(const char* name)
    {
        IEventCallbackFactory* result = 0;
        IEventCallbackFactory* factory = pHead_f;
        while (factory) {
            if (_strnicmp(factory->GetName(), name, 0x50) == 0) {
                result = factory;
                break;
            }
            factory = factory->GetNext();
        }
        return result;
    }
}
}   // namespace f4m_140434380

// @f4 0x1404343f0
// REFREventCallbacks::IEventCallbackFactory::RegisterFactory   tesobjectrefr_events.cpp:106
namespace f4m_140434400 {
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* a, const char* b, size_t count);

namespace REFREventCallbacks
{
    class IEventCallbackFactory
    {
    public:
        virtual void Slot0();
        virtual void Slot1();
        virtual const char* GetName() = 0;                              // 0x10
        virtual IEventCallbackFactory* GetNext() = 0;                   // 0x18
        virtual void SetNext(IEventCallbackFactory* apNext) = 0;        // 0x20

    protected:
        static void RegisterFactory(IEventCallbackFactory* apFactory);
    };
}

extern REFREventCallbacks::IEventCallbackFactory* pHead_f;   // pHead

// src: PC_PDB_2019 0x140434400
void REFREventCallbacks::IEventCallbackFactory::RegisterFactory(IEventCallbackFactory* apFactory)
{
    for (IEventCallbackFactory* it = pHead_f; it; it = it->GetNext())
    {
        const char* newName = apFactory->GetName();
        if (_strnicmp(it->GetName(), newName, 80) == 0)
            return;
    }
    apFactory->SetNext(pHead_f);
    pHead_f = apFactory;
}
}   // namespace f4m_140434400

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

// @f4 0x1404347a0
// TESObjectREFR_Events::RegisterForEventProcessed   tesobjectrefr_events.cpp:173
namespace f4m_1404347b0 {
struct Object;
struct Owner;
Owner* QSource_f(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForEventProcessed(Object* object)
{
    BSTEventSource_RegisterSink(QSource_f(object), object);
}
}   // namespace f4m_1404347b0

// @f4 0x1404347d0
// TESObjectREFR_Events::UnregisterForEventProcessed   tesobjectrefr_events.cpp:180
namespace f4m_1404347e0 {
struct Object;
struct Owner;
Owner* QSource_f(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForEventProcessed(Object* object)
{
    BSTEventSource_UnregisterSink(QSource_f(object), object);
}
}   // namespace f4m_1404347e0

// @f4 0x140434800
// TESObjectREFR_Events::SendEventProcessed   tesobjectrefr_events.cpp:188
namespace f4m_140434810 {
struct Key140434810 {
    uint32_t id;     // 00
    bool value;        // 04
};
// Get the manager.
void* QSource_f();
void BSTEventSource_Notify(void* manager, const Key140434810* key);

void TESObjectREFR_Events_SendEventProcessed(uint32_t id, bool value)
{
    Key140434810 key;
    key.id = id;
    key.value = value;
    BSTEventSource_Notify(QSource_f(), &key);
}
}   // namespace f4m_140434810

// @f4 0x140434830
// TESObjectREFR_Events::RegisterForTerminalMenuItemRun   tesobjectrefr_events.cpp:195
namespace f4m_140434840 {
struct Object;
struct Owner;
Owner* QSource_2(Object* object);
void BSTEventSource_RegisterSink_2(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTerminalMenuItemRun(Object* object)
{
    BSTEventSource_RegisterSink_2(QSource_2(object), object);
}
}   // namespace f4m_140434840

// @f4 0x140434860
// TESObjectREFR_Events::UnregisterForTerminalMenuItemRun   tesobjectrefr_events.cpp:202
namespace f4m_140434870 {
struct Object;
struct Owner;
Owner* QSource_2(Object* object);
void BSTEventSource_UnregisterSink_2(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTerminalMenuItemRun(Object* object)
{
    BSTEventSource_UnregisterSink_2(QSource_2(object), object);
}
}   // namespace f4m_140434870

// @f4 0x140434890
// TESObjectREFR_Events::SendTerminalMenuItemRun   tesobjectrefr_events.cpp:213
namespace f4m_1404348a0 {
extern "C" void* QSource_2();
extern "C" void BSTEventSource_Notify_2(void* self, void* arg);

struct RefCounted_1404348a0 {
    void* vtable;
    volatile long refCount;
};

struct Arg_1404348a0 {
    RefCounted_1404348a0* ptr;
    void* unk08;
    uint32_t unk10;
    uint16_t unk14;
};

extern "C" void TESObjectREFR_Events_SendTerminalMenuItemRun(uint32_t a1, uint16_t a2, void* a3, Arg_1404348a0* a4)
{
    RefCounted_1404348a0* obj = a4->ptr;
    Arg_1404348a0 local;
    local.ptr = obj;
    if (obj != nullptr) {
        _InterlockedIncrement(&obj->refCount);
    }
    local.unk08 = a3;
    local.unk10 = a1;
    local.unk14 = a2;
    void* result = QSource_2();
    BSTEventSource_Notify_2(result, &local);
    RefCounted_1404348a0* p = local.ptr;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = static_cast<void**>(p->vtable);
            typedef void (*Fn)(RefCounted_1404348a0*, int);
            reinterpret_cast<Fn>(vt[0])(p, 1);
        }
    }
}
}   // namespace f4m_1404348a0

// @f4 0x1404348f0
// TESObjectREFR_Events::RegisterForActivate   tesobjectrefr_events.cpp:220
namespace f4m_140434900 {
struct Object;
struct Owner;
Owner* QSource_3(Object* object);
void BSTEventSource_RegisterSink_3(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForActivate(Object* object)
{
    BSTEventSource_RegisterSink_3(QSource_3(object), object);
}
}   // namespace f4m_140434900

// @f4 0x140434920
// TESObjectREFR_Events::UnregisterForActivate   tesobjectrefr_events.cpp:227
namespace f4m_140434930 {
struct Object;
struct Owner;
Owner* QSource_3(Object* object);
void BSTEventSource_UnregisterSink_3(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForActivate(Object* object)
{
    BSTEventSource_UnregisterSink_3(QSource_3(object), object);
}
}   // namespace f4m_140434930

// @f4 0x140434950
// TESObjectREFR_Events::SendActivate   tesobjectrefr_events.cpp:235
namespace f4m_140434960 {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct RefCounted
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

void RefCounted::Destroy()
{
}

void RefCounted::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct SharedThing
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    RefCounted ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(SharedThing* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        SharedThing* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    SharedThing* ptr;
};

void* QSource_3(SmartPointer& a, SmartPointer& b);
void BSTEventSource_Notify_3(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void TESObjectREFR_Events_SendActivate(SmartPointer& a, SmartPointer& b)
{
    SmartPointer pair[2] = { a, b };
    BSTEventSource_Notify_3(QSource_3(a, b), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace f4m_140434960

// @f4 0x1404349f0
// TESObjectREFR_Events::RegisterForExitFurniture   tesobjectrefr_events.cpp:242
namespace f4m_140434a00 {
struct Object;
struct Owner;
Owner* QSource_4(Object* object);
void BSTEventSource_RegisterSink_4(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForExitFurniture(Object* object)
{
    BSTEventSource_RegisterSink_4(QSource_4(object), object);
}
}   // namespace f4m_140434a00

// @f4 0x140434a20
// TESObjectREFR_Events::UnregisterForExitFurniture   tesobjectrefr_events.cpp:249
namespace f4m_140434a30 {
struct Object;
struct Owner;
Owner* QSource_4(Object* object);
void BSTEventSource_UnregisterSink_4(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForExitFurniture(Object* object)
{
    BSTEventSource_UnregisterSink_4(QSource_4(object), object);
}
}   // namespace f4m_140434a30

// @f4 0x140434a50
// TESObjectREFR_Events::SendExitFurniture   tesobjectrefr_events.cpp:257
namespace f4m_140434a60 {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct RefCounted
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

void RefCounted::Destroy()
{
}

void RefCounted::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct SharedThing
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    RefCounted ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(SharedThing* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        SharedThing* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    SharedThing* ptr;
};

void* QSource_4(SmartPointer& a, SmartPointer& b);
void BSTEventSource_Notify_4(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void TESObjectREFR_Events_SendExitFurniture(SmartPointer& a, SmartPointer& b)
{
    SmartPointer pair[2] = { a, b };
    BSTEventSource_Notify_4(QSource_4(a, b), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace f4m_140434a60

// @f4 0x140434af0
// TESObjectREFR_Events::RegisterForActiveEffectApplyRemoveEvent   tesobjectrefr_events.cpp:264
namespace f4m_140434b00 {
struct Object;
struct Owner;
Owner* QSource_5(Object* object);
void BSTEventSource_RegisterSink_5(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForActiveEffectApplyRemoveEvent(Object* object)
{
    BSTEventSource_RegisterSink_5(QSource_5(object), object);
}
}   // namespace f4m_140434b00

// @f4 0x140434b20
// TESObjectREFR_Events::UnregisterForActiveEffectApplyRemoveEvent   tesobjectrefr_events.cpp:271
namespace f4m_140434b30 {
struct Object;
struct Owner;
Owner* QSource_5(Object* object);
void BSTEventSource_UnregisterSink_5(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForActiveEffectApplyRemoveEvent(Object* object)
{
    BSTEventSource_UnregisterSink_5(QSource_5(object), object);
}
}   // namespace f4m_140434b30

// @f4 0x140434b50
// TESObjectREFR_Events::SendActiveEffectApplyRemoveEvent   tesobjectrefr_events.cpp:281
namespace f4m_140434b60 {
struct Object_140434b60;
struct Object2_140434b60;
struct Object3_140434b60;
struct Object4_140434b60;
struct Object5_140434b60;
struct Object6_140434b60;
struct Object7_140434b60;
struct Object8_140434b60;

struct Object_140434b60
{
    Object2_140434b60* m0; 
};

struct Object2_140434b60
{
    uint8_t pad0[0x28];
    int m28; 
};

struct Object3_140434b60
{
    Object4_140434b60* m0; 
};

struct Object4_140434b60
{
    uint8_t pad0[0x28];
    int m28; 
};

struct Object5_140434b60
{
    uint8_t pad0[0x20];
    unsigned char m20; 
};

struct Object6_140434b60
{
    virtual void unk0();
    virtual void* unk8();
    int m8; 
};

struct Object7_140434b60
{
    uint8_t pad0[0x20];
    unsigned char m20; 
};

struct Object8_140434b60
{
    virtual void unk0();
    virtual void* unk8();
    int m8; 
};

struct StackObj20_140434b60
{
    Object7_140434b60* m0; 
    Object5_140434b60* m8; 
    unsigned short m10; 
    unsigned char m12; 
};


void* QSource_5(Object_140434b60*, Object3_140434b60*, unsigned short, unsigned char);
void* BSTEventSource_Notify_5(void*, void*);

void TESObjectREFR_Events_SendActiveEffectApplyRemoveEvent(Object_140434b60* apArg1, Object3_140434b60* apArg2, unsigned short apArg3, unsigned char apArg4)
{
    StackObj20_140434b60 tmp;
    tmp.m0 = (Object7_140434b60*)apArg1->m0;
    void* value2 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        void* value = apArg1->m0;
        _InterlockedIncrement((long*)&apArg1->m0->m28);
        value2 = value;
    }
    tmp.m0 = (Object7_140434b60*)value2;
    tmp.m8 = (Object5_140434b60*)apArg2->m0;
    void* value4 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        void* value3 = apArg2->m0;
        _InterlockedIncrement((long*)&apArg2->m0->m28);
        value4 = value3;
    }
    tmp.m8 = (Object5_140434b60*)value4;
    tmp.m10 = apArg3;
    tmp.m12 = apArg4;
    void* result = QSource_5(apArg1, apArg2, apArg3, apArg4);
    BSTEventSource_Notify_5(result, &tmp);
    if (tmp.m8 != 0)
    {
        Object6_140434b60* sub = (Object6_140434b60*)&tmp.m8->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
    }
    int value13 = -1;
    if (tmp.m0 != 0)
    {
        Object8_140434b60* sub2 = (Object8_140434b60*)&tmp.m0->m20;
        value13 = _InterlockedExchangeAdd((long*)&sub2->m8, value13) - 1;
        if ((value13 & 0x3ff) == 0)
        {
            sub2->unk8();
        }
    }
}
}   // namespace f4m_140434b60

// @f4 0x140434c00
// TESObjectREFR_Events::RegisterForActorLocationChange   tesobjectrefr_events.cpp:288
namespace f4m_140434c10 {
struct Entry;
struct EntryRegistry;

EntryRegistry* QSource_6();
void BSTEventSource_RegisterSink_6(EntryRegistry* registry, Entry* entry);

void TESObjectREFR_Events_RegisterForActorLocationChange(Entry* entry)
{
    BSTEventSource_RegisterSink_6(QSource_6(), entry);
}
}   // namespace f4m_140434c10

// @f4 0x140434c30
// TESObjectREFR_Events::UnregisterForActorLocationChange   tesobjectrefr_events.cpp:295
namespace f4m_140434c40 {
struct Object;
struct Owner;
Owner* QSource_6(Object* object);
void BSTEventSource_UnregisterSink_6(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForActorLocationChange(Object* object)
{
    BSTEventSource_UnregisterSink_6(QSource_6(object), object);
}
}   // namespace f4m_140434c40

// @f4 0x140434c60
// TESObjectREFR_Events::SendActorLocationChange   tesobjectrefr_events.cpp:304
namespace f4m_140434c70 {
// addr: 0x140434c70
// src: reasoned from the disassembly of the location change dispatch

struct Handle_140434c70
{
	virtual void Unk00();
	virtual void DeleteThis();
	long refCount;
};

struct Obj_140434c70
{
	uint8_t         pad[0x20];
	Handle_140434c70 handle;
};

struct Event_140434c70
{
	Obj_140434c70* ref;
	void*          first;
	void*          second;
};

struct TESActorLocationChangeEvent;

template <class T>
struct BSTEventSource;

template <>
struct BSTEventSource<TESActorLocationChangeEvent>
{
	void Notify(const TESActorLocationChangeEvent& a_event);
};

BSTEventSource<TESActorLocationChangeEvent>* QSource_6();

void TESObjectREFR_Events_SendActorLocationChange(Obj_140434c70** a_ref, void* a_first, void* a_second)
{
	Event_140434c70 ev;
	Obj_140434c70* p = *a_ref;
	ev.ref = p;
	if (p)
		_InterlockedIncrement(&p->handle.refCount);
	ev.ref = p;
	ev.first = a_first;
	ev.second = a_second;
	QSource_6()->Notify(reinterpret_cast<const TESActorLocationChangeEvent&>(ev));
	Obj_140434c70* q = ev.ref;
	if (q)
	{
		Handle_140434c70* h = &q->handle;
		if ((_InterlockedDecrement(&h->refCount) & 0x3FF) == 0)
			h->DeleteThis();
	}
}
}   // namespace f4m_140434c70

// @f4 0x140434cd0
// TESObjectREFR_Events::RegisterForBookRead   tesobjectrefr_events.cpp:311
namespace f4m_140434ce0 {
struct Object;
struct Owner;
Owner* QSource_7(Object* object);
void BSTEventSource_RegisterSink_7(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForBookRead(Object* object)
{
    BSTEventSource_RegisterSink_7(QSource_7(object), object);
}
}   // namespace f4m_140434ce0

// @f4 0x140434d00
// TESObjectREFR_Events::UnregisterForBookRead   tesobjectrefr_events.cpp:318
namespace f4m_140434d10 {
struct Object;
struct Owner;
Owner* QSource_7(Object* object);
void BSTEventSource_UnregisterSink_7(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForBookRead(Object* object)
{
    BSTEventSource_UnregisterSink_7(QSource_7(object), object);
}
}   // namespace f4m_140434d10

// @f4 0x140434e00
// TESObjectREFR_Events::UnregisterForCellAttachDetach   tesobjectrefr_events.cpp:342
namespace f4m_140434e10 {
struct Object;
struct Owner;
Owner* QSource_8(Object* object);
void BSTEventSource_UnregisterSink_8(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCellAttachDetach(Object* object)
{
    BSTEventSource_UnregisterSink_8(QSource_8(object), object);
}
}   // namespace f4m_140434e10

// @f4 0x140434e30
// TESObjectREFR_Events::SendCellAttachDetach   tesobjectrefr_events.cpp:350
namespace f4m_140434e40 {
// addr: 0x140434e40
// src: reasoned from the disassembly of the cell attach dispatch

struct Handle_140434e40
{
	virtual void Unk00();
	virtual void DeleteThis();
	long refCount;
};

struct Obj_140434e40
{
	uint8_t          pad[0x20];
	Handle_140434e40 handle;
};

struct Event_140434e40
{
	Obj_140434e40* ref;
	uint8_t        attached;
};

struct TESCellAttachDetachEvent;

template <class T>
struct BSTEventSource;

template <>
struct BSTEventSource<TESCellAttachDetachEvent>
{
	void Notify(const TESCellAttachDetachEvent& a_event);
};

BSTEventSource<TESCellAttachDetachEvent>* QSource_8();

void TESObjectREFR_Events_SendCellAttachDetach(Obj_140434e40** a_ref, uint8_t a_attached)
{
	Event_140434e40 ev;
	Obj_140434e40* p = *a_ref;
	ev.ref = p;
	if (p)
		_InterlockedIncrement(&p->handle.refCount);
	ev.ref = p;
	ev.attached = a_attached;
	QSource_8()->Notify(reinterpret_cast<const TESCellAttachDetachEvent&>(ev));
	Obj_140434e40* q = ev.ref;
	if (q)
	{
		Handle_140434e40* h = &q->handle;
		if ((_InterlockedDecrement(&h->refCount) & 0x3FF) == 0)
			h->DeleteThis();
	}
}
}   // namespace f4m_140434e40

// @f4 0x140434ef0
// TESObjectREFR_Events::UnregisterForCellFullyLoaded   tesobjectrefr_events.cpp:365
namespace f4m_140434f00 {
struct Object;
struct Owner;
Owner* QSource_9(Object* object);
void BSTEventSource_UnregisterSink_9(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCellFullyLoaded(Object* object)
{
    BSTEventSource_UnregisterSink_9(QSource_9(object), object);
}
}   // namespace f4m_140434f00

// @f4 0x140434f20
// TESObjectREFR_Events::SendCellFullyLoaded   tesobjectrefr_events.cpp:372
namespace f4m_140434f30 {
void* QSource_9();
void BSTEventSource_Notify_6(void* apThis, void** apValue);

void TESObjectREFR_Events_SendCellFullyLoaded(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_Notify_6(QSource_9(), &pValue);
}
}   // namespace f4m_140434f30

// @f4 0x140434fb0
// TESObjectREFR_Events::UnregisterForCellReadyToApplyDecals   tesobjectrefr_events.cpp:387
namespace f4m_140434fc0 {
struct Object;
struct Owner;
Owner* QSource_10(Object* object);
void BSTEventSource_UnregisterSink_10(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals(Object* object)
{
    BSTEventSource_UnregisterSink_10(QSource_10(object), object);
}
}   // namespace f4m_140434fc0

// @f4 0x140434fe0
// TESObjectREFR_Events::SendCellReadyToApplyDecals   tesobjectrefr_events.cpp:394
namespace f4m_140434ff0 {
void* QSource_10();
void BSTEventSource_Notify_7(void* apThis, void** apValue);

void TESObjectREFR_Events_SendCellReadyToApplyDecals(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_Notify_7(QSource_10(), &pValue);
}
}   // namespace f4m_140434ff0

// @f4 0x140435010
// TESObjectREFR_Events::RegisterForCombat   tesobjectrefr_events.cpp:401
namespace f4m_140435020 {
struct Object;
struct Owner;
Owner* QSource_11(Object* object);
void BSTEventSource_RegisterSink_8(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForCombat(Object* object)
{
    BSTEventSource_RegisterSink_8(QSource_11(object), object);
}
}   // namespace f4m_140435020

// @f4 0x140435040
// TESObjectREFR_Events::UnregisterForCombat   tesobjectrefr_events.cpp:408
namespace f4m_140435050 {
struct Object;
struct Owner;
Owner* QSource_11(Object* object);
void BSTEventSource_UnregisterSink_11(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCombat(Object* object)
{
    BSTEventSource_UnregisterSink_11(QSource_11(object), object);
}
}   // namespace f4m_140435050

// @f4 0x140435070
// TESObjectREFR_Events::SendCombat   tesobjectrefr_events.cpp:417
namespace f4m_140435080 {
// Builds a two-reference event on the stack and dispatches it through its event source.

// src: RTTI (class key); handle reference count lives in the low 10 bits
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

// src: RTTI (class key)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (class key)
template <class T>
class NiPointer_140435080 {
public:
    NiPointer_140435080(const NiPointer_140435080& other) throw() : object(other.object)
    {
        T* p = object;
        if (p)
            p->IncRef();
        object = p;
    }
    ~NiPointer_140435080() throw()
    {
        if (object)
            object->DecRef();
    }

    T* object;
};

struct RefPairEvent_140435080 {
    RefPairEvent_140435080(const NiPointer_140435080<TESObjectREFR>& a, const NiPointer_140435080<TESObjectREFR>& b, unsigned int v) throw()
        : first(a), second(b), value(v)
    {
    }

    NiPointer_140435080<TESObjectREFR> first;
    NiPointer_140435080<TESObjectREFR> second;
    unsigned int value;
};

struct RefPairEventSource;
RefPairEventSource* QSource_11() throw();
void BSTEventSource_Notify_8(RefPairEventSource* source, const RefPairEvent_140435080* event) throw();

void TESObjectREFR_Events_SendCombat(const NiPointer_140435080<TESObjectREFR>& first, const NiPointer_140435080<TESObjectREFR>& second, unsigned int value)
{
    RefPairEvent_140435080 event(first, second, value);
    BSTEventSource_Notify_8(QSource_11(), &event);
}
}   // namespace f4m_140435080

// @f4 0x140435110
// TESObjectREFR_Events::RegisterForCommandModeCompleteCommand   tesobjectrefr_events.cpp:636
namespace f4m_140435120 {
struct Object;
struct Owner;
Owner* QSource_12(Object* object);
void BSTEventSource_RegisterSink_9(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForCommandModeCompleteCommand(Object* object)
{
    BSTEventSource_RegisterSink_9(QSource_12(object), object);
}
}   // namespace f4m_140435120

// @f4 0x140435140
// TESObjectREFR_Events::UnregisterForCommandModeCompleteCommand   tesobjectrefr_events.cpp:643
namespace f4m_140435150 {
struct Object;
struct Owner;
Owner* QSource_12(Object* object);
void BSTEventSource_UnregisterSink_12(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCommandModeCompleteCommand(Object* object)
{
    BSTEventSource_UnregisterSink_12(QSource_12(object), object);
}
}   // namespace f4m_140435150

// @f4 0x140435170
// TESObjectREFR_Events::SendCommandModeCompleteCommand   tesobjectrefr_events.cpp:651
namespace f4m_140435180 {
// Builds a two-reference event on the stack and dispatches it through its event source.

// src: RTTI (class key); handle reference count lives in the low 10 bits
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

// src: RTTI (class key)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (class key)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) throw() : object(other.object)
    {
        T* p = object;
        if (p)
            p->IncRef();
        object = p;
    }
    ~NiPointer() throw()
    {
        if (object)
            object->DecRef();
    }

    T* object;
};

struct RefPairEvent {
    RefPairEvent(const NiPointer<TESObjectREFR>& a, const NiPointer<TESObjectREFR>& b, unsigned int v) throw()
        : first(a), second(b), value(v)
    {
    }

    NiPointer<TESObjectREFR> first;
    NiPointer<TESObjectREFR> second;
    unsigned int value;
};

struct RefPairEventSource;
RefPairEventSource* QSource_12() throw();
void BSTEventSource_Notify_9(RefPairEventSource* source, const RefPairEvent* event) throw();

void TESObjectREFR_Events_SendCommandModeCompleteCommand(const NiPointer<TESObjectREFR>& first, const NiPointer<TESObjectREFR>& second, unsigned int value)
{
    RefPairEvent event(first, second, value);
    BSTEventSource_Notify_9(QSource_12(), &event);
}
}   // namespace f4m_140435180

// @f4 0x140435210
// TESObjectREFR_Events::RegisterForCommandModeEnter   tesobjectrefr_events.cpp:658
namespace f4m_140435220 {
struct Object;
struct Owner;
Owner* QSource_13(Object* object);
void BSTEventSource_RegisterSink_10(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForCommandModeEnter(Object* object)
{
    BSTEventSource_RegisterSink_10(QSource_13(object), object);
}
}   // namespace f4m_140435220

// @f4 0x140435240
// TESObjectREFR_Events::UnregisterForCommandModeEnter   tesobjectrefr_events.cpp:665
namespace f4m_140435250 {
struct Object;
struct Owner;
Owner* QSource_13(Object* object);
void BSTEventSource_UnregisterSink_13(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCommandModeEnter(Object* object)
{
    BSTEventSource_UnregisterSink_13(QSource_13(object), object);
}
}   // namespace f4m_140435250

// @f4 0x1404352d0
// TESObjectREFR_Events::RegisterForCommandModeExit   tesobjectrefr_events.cpp:679
namespace f4m_1404352e0 {
struct Object;
struct Owner;
Owner* QSource_14(Object* object);
void BSTEventSource_RegisterSink_11(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForCommandModeExit(Object* object)
{
    BSTEventSource_RegisterSink_11(QSource_14(object), object);
}
}   // namespace f4m_1404352e0

// @f4 0x140435300
// TESObjectREFR_Events::UnregisterForCommandModeExit   tesobjectrefr_events.cpp:686
namespace f4m_140435310 {
struct Object;
struct Owner;
Owner* QSource_14(Object* object);
void BSTEventSource_UnregisterSink_14(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCommandModeExit(Object* object)
{
    BSTEventSource_UnregisterSink_14(QSource_14(object), object);
}
}   // namespace f4m_140435310

// @f4 0x140435390
// TESObjectREFR_Events::RegisterForCommandModeGiveCommand   tesobjectrefr_events.cpp:700
namespace f4m_1404353a0 {
struct Object;
struct Owner;
Owner* QSource_15(Object* object);
void BSTEventSource_RegisterSink_12(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForCommandModeGiveCommand(Object* object)
{
    BSTEventSource_RegisterSink_12(QSource_15(object), object);
}
}   // namespace f4m_1404353a0

// @f4 0x1404353c0
// TESObjectREFR_Events::UnregisterForCommandModeGiveCommand   tesobjectrefr_events.cpp:707
namespace f4m_1404353d0 {
struct Object;
struct Owner;
Owner* QSource_15(Object* object);
void BSTEventSource_UnregisterSink_15(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForCommandModeGiveCommand(Object* object)
{
    BSTEventSource_UnregisterSink_15(QSource_15(object), object);
}
}   // namespace f4m_1404353d0

// @f4 0x1404353f0
// TESObjectREFR_Events::SendCommandModeGiveCommand   tesobjectrefr_events.cpp:715
namespace f4m_140435400 {
// Builds a two-reference event on the stack and dispatches it through its event source.

// src: RTTI (class key); handle reference count lives in the low 10 bits
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

// src: RTTI (class key)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (class key)
template <class T>
class NiPointer_140435400 {
public:
    NiPointer_140435400(const NiPointer_140435400& other) throw() : object(other.object)
    {
        T* p = object;
        if (p)
            p->IncRef();
        object = p;
    }
    ~NiPointer_140435400() throw()
    {
        if (object)
            object->DecRef();
    }

    T* object;
};

struct RefPairEvent_140435400 {
    RefPairEvent_140435400(const NiPointer_140435400<TESObjectREFR>& a, const NiPointer_140435400<TESObjectREFR>& b, unsigned int v) throw()
        : first(a), second(b), value(v)
    {
    }

    NiPointer_140435400<TESObjectREFR> first;
    NiPointer_140435400<TESObjectREFR> second;
    unsigned int value;
};

struct RefPairEventSource;
RefPairEventSource* QSource_15() throw();
void BSTEventSource_Notify_10(RefPairEventSource* source, const RefPairEvent_140435400* event) throw();

void TESObjectREFR_Events_SendCommandModeGiveCommand(const NiPointer_140435400<TESObjectREFR>& first, const NiPointer_140435400<TESObjectREFR>& second, unsigned int value)
{
    RefPairEvent_140435400 event(first, second, value);
    BSTEventSource_Notify_10(QSource_15(), &event);
}
}   // namespace f4m_140435400

// @f4 0x140435490
// TESObjectREFR_Events::RegisterForContainerChanged   tesobjectrefr_events.cpp:425
namespace f4m_1404354a0 {
struct Object;
struct Owner;
Owner* QSource_16(Object* object);
void BSTEventSource_RegisterSink_13(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForContainerChanged(Object* object)
{
    BSTEventSource_RegisterSink_13(QSource_16(object), object);
}
}   // namespace f4m_1404354a0

// @f4 0x1404354c0
// TESObjectREFR_Events::UnregisterForContainerChanged   tesobjectrefr_events.cpp:432
namespace f4m_1404354d0 {
struct Object;
struct Owner;
Owner* QSource_16(Object* object);
void BSTEventSource_UnregisterSink_16(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForContainerChanged(Object* object)
{
    BSTEventSource_UnregisterSink_16(QSource_16(object), object);
}
}   // namespace f4m_1404354d0

// @f4 0x1404354f0
// TESObjectREFR_Events::SendContainerChanged   tesobjectrefr_events.cpp:445
namespace f4m_140435500 {
extern "C" void* QSource_16();
extern "C" void BSTEventSource_Notify_11(void* self, void* params);

extern "C" void TESObjectREFR_Events_SendContainerChanged(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint16_t f)
{
    struct {
        uint32_t p0;
        uint32_t p1;
        uint32_t p2;
        uint32_t p3;
        uint32_t p4;
        uint16_t p5;
    } params;
    params.p0 = a;
    params.p1 = b;
    params.p2 = c;
    params.p3 = d;
    params.p4 = e;
    params.p5 = f;
    void* obj = QSource_16();
    BSTEventSource_Notify_11(obj, &params);
}
}   // namespace f4m_140435500

// @f4 0x140435540
// TESObjectREFR_Events::RegisterForLocationLoaded   tesobjectrefr_events.cpp:453
namespace f4m_140435550 {
struct Object;
struct Owner;
Owner* QSource_17(Object* object);
void BSTEventSource_RegisterSink_14(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForLocationLoaded(Object* object)
{
    BSTEventSource_RegisterSink_14(QSource_17(object), object);
}
}   // namespace f4m_140435550

// @f4 0x140435570
// TESObjectREFR_Events::UnregisterForLocationLoaded   tesobjectrefr_events.cpp:460
namespace f4m_140435580 {
struct Object;
struct Owner;
Owner* QSource_17(Object* object);
void BSTEventSource_UnregisterSink_17(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForLocationLoaded(Object* object)
{
    BSTEventSource_UnregisterSink_17(QSource_17(object), object);
}
}   // namespace f4m_140435580

// @f4 0x1404355a0
// TESObjectREFR_Events::SendLocationLoaded   tesobjectrefr_events.cpp:467
namespace f4m_1404355b0 {
struct Object;
struct Owner;
Owner* QSource_17(Object* object);
void BSTEventSource_Notify_12(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_SendLocationLoaded(Object* object)
{
    BSTEventSource_Notify_12(QSource_17(object), object);
}
}   // namespace f4m_1404355b0

// @f4 0x1404355d0
// TESObjectREFR_Events::RegisterForDeferredKill   tesobjectrefr_events.cpp:474
namespace f4m_1404355e0 {
struct Object;
struct Owner;
Owner* QSource_18(Object* object);
void BSTEventSource_RegisterSink_15(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForDeferredKill(Object* object)
{
    BSTEventSource_RegisterSink_15(QSource_18(object), object);
}
}   // namespace f4m_1404355e0

// @f4 0x140435600
// TESObjectREFR_Events::UnregisterForDeferredKill   tesobjectrefr_events.cpp:481
namespace f4m_140435610 {
struct Object;
struct Owner;
Owner* QSource_18(Object* object);
void BSTEventSource_UnregisterSink_18(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForDeferredKill(Object* object)
{
    BSTEventSource_UnregisterSink_18(QSource_18(object), object);
}
}   // namespace f4m_140435610

// @f4 0x140435630
// TESObjectREFR_Events::SendDeferredKill   tesobjectrefr_events.cpp:489
namespace f4m_140435640 {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct RefCounted
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

void RefCounted::Destroy()
{
}

void RefCounted::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct SharedThing
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    RefCounted ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(SharedThing* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        SharedThing* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    SharedThing* ptr;
};

void* QSource_18(SmartPointer& a, SmartPointer& b);
void BSTEventSource_Notify_13(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void TESObjectREFR_Events_SendDeferredKill(SmartPointer& a, SmartPointer& b)
{
    SmartPointer pair[2] = { a, b };
    BSTEventSource_Notify_13(QSource_18(a, b), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace f4m_140435640

// @f4 0x1404356d0
// TESObjectREFR_Events::RegisterForDeath   tesobjectrefr_events.cpp:496
namespace f4m_1404356e0 {
struct Object;
struct Owner;
Owner* QSource_19(Object* object);
void BSTEventSource_RegisterSink_16(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForDeath(Object* object)
{
    BSTEventSource_RegisterSink_16(QSource_19(object), object);
}
}   // namespace f4m_1404356e0

// @f4 0x140435700
// TESObjectREFR_Events::UnregisterForDeath   tesobjectrefr_events.cpp:503
namespace f4m_140435710 {
struct Object;
struct Owner;
Owner* QSource_19(Object* object);
void BSTEventSource_UnregisterSink_19(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForDeath(Object* object)
{
    BSTEventSource_UnregisterSink_19(QSource_19(object), object);
}
}   // namespace f4m_140435710

// @f4 0x140435730
// TESObjectREFR_Events::SendDeath   tesobjectrefr_events.cpp:511
namespace f4m_140435740 {
struct RefCount_140435740 {
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long count;
};

class TESObjectREFR {
public:
    char pad[0x20];
    RefCount_140435740 handle;
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(0) {}
    NiPointer(const NiPointer& o) throw() : m_pObject(o.m_pObject)
    {
        T* p = o.m_pObject;
        if (p) _InterlockedIncrement(&p->handle.count);
        m_pObject = p;
    }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            RefCount_140435740* c = &m_pObject->handle;
            if (((_InterlockedExchangeAdd(&c->count, -1) - 1) & 0x3ff) == 0)
                c->DeleteThis();
        }
    }
    T* m_pObject;
};

struct TESDeathEvent {
    NiPointer<TESObjectREFR> spActorDying;
    NiPointer<TESObjectREFR> spActorKiller;
    bool bDead;
};

template <class T> class BSTEventSource {
public:
    void Notify(const T& evn) throw();
};

BSTEventSource<TESDeathEvent>* QSource_19() throw();

namespace TESObjectREFR_Events {
void SendDeath(const NiPointer<TESObjectREFR>& ahActorDying, const NiPointer<TESObjectREFR>& ahActorKiller);
}

// src: PC_PDB_2019 0x140435740
void TESObjectREFR_Events::SendDeath(const NiPointer<TESObjectREFR>& ahActorDying, const NiPointer<TESObjectREFR>& ahActorKiller)
{
    TESDeathEvent evn = { ahActorDying, ahActorKiller, true };
    QSource_19()->Notify(evn);
}
}   // namespace f4m_140435740

// @f4 0x1404357d0
// TESObjectREFR_Events::SendDying   tesobjectrefr_events.cpp:519
namespace f4m_1404357e0 {
struct TESObjectREFR;

// BSHandleRefObject, the reference-counted handle base of TESObjectREFR.  // src: CommonLibF4
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject() {}   // 00
    virtual void DeleteThis() {}      // 08
    uint32_t m_uiRefCount;            // 08

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// TESObjectREFR  // src: PDB 1.10.155
struct TESObjectREFR
{
    char pad00[0x20];
    BSHandleRefObject handleRefObject;  // +0x20
};

// NiPointer<TESObjectREFR>  // src: PDB 1.10.155
template <class T>
struct NiPointer
{
    T* m_pObject;  // 00
};

// TESDeathEvent  // src: PDB 1.10.155
struct TESDeathEvent
{
    NiPointer<TESObjectREFR> hActorDying;   // 00
    NiPointer<TESObjectREFR> hActorKiller;  // 08
    bool bDead;                             // 10
};

struct BSTEventSourceTESDeathEvent;

extern BSTEventSourceTESDeathEvent* QSource_19();
extern void BSTEventSource_Notify_14(BSTEventSourceTESDeathEvent* apSource, const TESDeathEvent* apEvent);

// src: PC_PDB_2019 0x1404357e0
namespace TESObjectREFR_Events
{
void SendDying(const NiPointer<TESObjectREFR>& ahActorDying, const NiPointer<TESObjectREFR>& ahActorKiller)
{
    TESDeathEvent arEvent;

    TESObjectREFR* pDying = ahActorDying.m_pObject;
    arEvent.hActorDying.m_pObject = pDying;
    if (pDying != nullptr)
        pDying->handleRefObject.IncRefCount();
    arEvent.hActorDying.m_pObject = pDying;

    TESObjectREFR* pKiller = ahActorKiller.m_pObject;
    arEvent.hActorKiller.m_pObject = pKiller;
    if (pKiller != nullptr)
        pKiller->handleRefObject.IncRefCount();
    arEvent.hActorKiller.m_pObject = pKiller;

    // The reference counter increments are full memory barriers, so the event's pointers are
    // written again afterwards to leave them in memory for the notify call.
    arEvent.bDead = false;

    BSTEventSource_Notify_14(QSource_19(), &arEvent);

    if (arEvent.hActorKiller.m_pObject != nullptr)
        arEvent.hActorKiller.m_pObject->handleRefObject.DecRefCount();

    if (arEvent.hActorDying.m_pObject != nullptr)
        arEvent.hActorDying.m_pObject->handleRefObject.DecRefCount();
}
}  // namespace TESObjectREFR_Events
}   // namespace f4m_1404357e0

// @f4 0x140435870
// TESObjectREFR_Events::RegisterForDestructionStageChanged   tesobjectrefr_events.cpp:526
namespace f4m_140435880 {
struct Object;
struct Owner;
Owner* QSource_20(Object* object);
void BSTEventSource_RegisterSink_17(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForDestructionStageChanged(Object* object)
{
    BSTEventSource_RegisterSink_17(QSource_20(object), object);
}
}   // namespace f4m_140435880

// @f4 0x1404358a0
// TESObjectREFR_Events::UnregisterForDestructionStageChanged   tesobjectrefr_events.cpp:533
namespace f4m_1404358b0 {
struct Object;
struct Owner;
Owner* QSource_20(Object* object);
void BSTEventSource_UnregisterSink_20(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForDestructionStageChanged(Object* object)
{
    BSTEventSource_UnregisterSink_20(QSource_20(object), object);
}
}   // namespace f4m_1404358b0

// @f4 0x1404358d0
// TESObjectREFR_Events::SendDestructionStageChanged   tesobjectrefr_events.cpp:542
namespace f4m_1404358e0 {
struct Object_1404358e0;
struct Object2_1404358e0;
struct Object3_1404358e0;
struct Object4_1404358e0;

struct Object_1404358e0
{
    Object2_1404358e0* m0; // +0x0
};

struct Object2_1404358e0
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};

struct Object3_1404358e0
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4_1404358e0
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};

struct StackObj20_1404358e0
{
    Object3_1404358e0* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};


void* QSource_20(Object_1404358e0*, int, int);
void* BSTEventSource_Notify_15(void*, void*);

void TESObjectREFR_Events_SendDestructionStageChanged(Object_1404358e0* apArg1, int apArg2, int apArg3)
{
    StackObj20_1404358e0 tmp;
    tmp.m0 = (Object3_1404358e0*)apArg1->m0;
    void* value2 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        void* value = apArg1->m0;
        _InterlockedIncrement((long*)&apArg1->m0->m28);
        value2 = value;
    }
    tmp.m0 = (Object3_1404358e0*)value2;
    tmp.m8 = apArg2;
    tmp.mc = apArg3;
    void* result = QSource_20(apArg1, apArg2, apArg3);
    BSTEventSource_Notify_15(result, &tmp);
    if (tmp.m0 != 0)
    {
        Object4_1404358e0* sub = (Object4_1404358e0*)&tmp.m0->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
    }
}
}   // namespace f4m_1404358e0

// @f4 0x140435940
// TESObjectREFR_Events::RegisterForEnterBleedout   tesobjectrefr_events.cpp:549
namespace f4m_140435950 {
struct Object;
struct Owner;
Owner* QSource_21(Object* object);
void BSTEventSource_RegisterSink_18(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForEnterBleedout(Object* object)
{
    BSTEventSource_RegisterSink_18(QSource_21(object), object);
}
}   // namespace f4m_140435950

// @f4 0x140435970
// TESObjectREFR_Events::UnregisterForEnterBleedout   tesobjectrefr_events.cpp:556
namespace f4m_140435980 {
struct Object;
struct Owner;
Owner* QSource_21(Object* object);
void BSTEventSource_UnregisterSink_21(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForEnterBleedout(Object* object)
{
    BSTEventSource_UnregisterSink_21(QSource_21(object), object);
}
}   // namespace f4m_140435980

// @f4 0x140435a00
// TESObjectREFR_Events::RegisterForEnterSneaking   tesobjectrefr_events.cpp:571
namespace f4m_140435a10 {
struct Object;
struct Owner;
Owner* QSource_22(Object* object);
void BSTEventSource_RegisterSink_19(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForEnterSneaking(Object* object)
{
    BSTEventSource_RegisterSink_19(QSource_22(object), object);
}
}   // namespace f4m_140435a10

// @f4 0x140435a30
// TESObjectREFR_Events::UnregisterForEnterSneaking   tesobjectrefr_events.cpp:578
namespace f4m_140435a40 {
struct Object;
struct Owner;
Owner* QSource_22(Object* object);
void BSTEventSource_UnregisterSink_22(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForEnterSneaking(Object* object)
{
    BSTEventSource_UnregisterSink_22(QSource_22(object), object);
}
}   // namespace f4m_140435a40

// @f4 0x140435ac0
// TESObjectREFR_Events::RegisterForEscortWaitStart   tesobjectrefr_events.cpp:593
namespace f4m_140435ad0 {
struct Object;
struct Owner;
Owner* QSource_23(Object* object);
void BSTEventSource_RegisterSink_20(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForEscortWaitStart(Object* object)
{
    BSTEventSource_RegisterSink_20(QSource_23(object), object);
}
}   // namespace f4m_140435ad0

// @f4 0x140435af0
// TESObjectREFR_Events::UnregisterForEscortWaitStart   tesobjectrefr_events.cpp:600
namespace f4m_140435b00 {
struct Object;
struct Owner;
Owner* QSource_23(Object* object);
void BSTEventSource_UnregisterSink_23(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForEscortWaitStart(Object* object)
{
    BSTEventSource_UnregisterSink_23(QSource_23(object), object);
}
}   // namespace f4m_140435b00

// @f4 0x140435b80
// TESObjectREFR_Events::RegisterForEscortWaitStop   tesobjectrefr_events.cpp:614
namespace f4m_140435b90 {
struct Object;
struct Owner;
Owner* QSource_24(Object* object);
void BSTEventSource_RegisterSink_21(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForEscortWaitStop(Object* object)
{
    BSTEventSource_RegisterSink_21(QSource_24(object), object);
}
}   // namespace f4m_140435b90

// @f4 0x140435bb0
// TESObjectREFR_Events::UnregisterForEscortWaitStop   tesobjectrefr_events.cpp:621
namespace f4m_140435bc0 {
struct Object;
struct Owner;
Owner* QSource_24(Object* object);
void BSTEventSource_UnregisterSink_24(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForEscortWaitStop(Object* object)
{
    BSTEventSource_UnregisterSink_24(QSource_24(object), object);
}
}   // namespace f4m_140435bc0

// @f4 0x140435c40
// TESObjectREFR_Events::RegisterForEquip   tesobjectrefr_events.cpp:723
namespace f4m_140435c50 {
struct Object;
struct Owner;
Owner* QSource_25(Object* object);
void BSTEventSource_RegisterSink_22(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForEquip(Object* object)
{
    BSTEventSource_RegisterSink_22(QSource_25(object), object);
}
}   // namespace f4m_140435c50

// @f4 0x140435c70
// TESObjectREFR_Events::UnregisterForEquip   tesobjectrefr_events.cpp:730
namespace f4m_140435c80 {
struct Object;
struct Owner;
Owner* QSource_25(Object* object);
void BSTEventSource_UnregisterSink_25(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForEquip(Object* object)
{
    BSTEventSource_UnregisterSink_25(QSource_25(object), object);
}
}   // namespace f4m_140435c80

// @f4 0x140435ca0
// TESObjectREFR_Events::SendEquip   tesobjectrefr_events.cpp:742
namespace f4m_140435cb0 {
extern "C" void* QSource_25();
extern "C" void BSTEventSource_Notify_16(void* self, void* arg);

struct Cls_140435cb0 {
    void* unk00;
};

struct RefCounted_140435cb0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Obj_140435cb0 {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct Locals_140435cb0 {
    void* ptr;
    uint32_t a2;
    uint32_t a4;
    uint16_t a3;
    uint8_t a5;
};

extern "C" void TESObjectREFR_Events_SendEquip(Cls_140435cb0* self, uint32_t a2, uint16_t a3, uint32_t a4, uint8_t a5)
{
    void* rax = self->unk00;
    Locals_140435cb0 loc;
    loc.ptr = rax;
    if (rax != nullptr) {
        _InterlockedIncrement(&static_cast<Obj_140435cb0*>(rax)->refCount);
    }
    loc.ptr = rax;
    loc.a2 = a2;
    loc.a4 = a4;
    loc.a3 = a3;
    loc.a5 = a5;
    void* r = QSource_25();
    BSTEventSource_Notify_16(r, &loc);
    void* rcx = loc.ptr;
    if (rcx != nullptr) {
        RefCounted_140435cb0* rc = reinterpret_cast<RefCounted_140435cb0*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace f4m_140435cb0

// @f4 0x140435d20
// TESObjectREFR_Events::RegisterForFormDeleteEvent   tesobjectrefr_events.cpp:749
namespace f4m_140435d30 {
struct Object;
struct Owner;
Owner* QSource_26(Object* object);
void BSTEventSource_RegisterSink_23(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForFormDeleteEvent(Object* object)
{
    BSTEventSource_RegisterSink_23(QSource_26(object), object);
}
}   // namespace f4m_140435d30

// @f4 0x140435d50
// TESObjectREFR_Events::UnregisterForFormDeleteEvent   tesobjectrefr_events.cpp:756
namespace f4m_140435d60 {
struct Object;
struct Owner;
Owner* QSource_26(Object* object);
void BSTEventSource_UnregisterSink_26(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForFormDeleteEvent(Object* object)
{
    BSTEventSource_UnregisterSink_26(QSource_26(object), object);
}
}   // namespace f4m_140435d60

// @f4 0x140435d80
// TESObjectREFR_Events::RegisterForFormIDRemap   tesobjectrefr_events.cpp:770
namespace f4m_140435d90 {
struct Object;
struct Owner;
Owner* QSource_27(Object* object);
void BSTEventSource_RegisterSink_24(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForFormIDRemap(Object* object)
{
    BSTEventSource_RegisterSink_24(QSource_27(object), object);
}
}   // namespace f4m_140435d90

// @f4 0x140435db0
// TESObjectREFR_Events::UnregisterForFormIDRemap   tesobjectrefr_events.cpp:777
namespace f4m_140435dc0 {
struct Object;
struct Owner;
Owner* QSource_27(Object* object);
void BSTEventSource_UnregisterSink_27(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForFormIDRemap(Object* object)
{
    BSTEventSource_UnregisterSink_27(QSource_27(object), object);
}
}   // namespace f4m_140435dc0

// @f4 0x140435de0
// TESObjectREFR_Events::SendFormIDRemapEvent   tesobjectrefr_events.cpp:785
namespace f4m_140435df0 {
struct Key140435df0 {
    uint32_t id;     // 00
    uint32_t value;        // 04
};
// Get the manager.
void* QSource_27();
void BSTEventSource_Notify_17(void* manager, const Key140435df0* key);

void TESObjectREFR_Events_SendFormIDRemapEvent(uint32_t id, uint32_t value)
{
    Key140435df0 key;
    key.id = id;
    key.value = value;
    BSTEventSource_Notify_17(QSource_27(), &key);
}
}   // namespace f4m_140435df0

// @f4 0x140435e10
// TESObjectREFR_Events::SendFormDeleteEvent   tesobjectrefr_events.cpp:763
namespace f4m_140435e20 {
void* QSource_26();
void BSTEventSource_Notify_18(void* apThis, int* apValue);

void TESObjectREFR_Events_SendFormDeleteEvent(int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_Notify_18(QSource_26(), &iValue);
}
}   // namespace f4m_140435e20

// @f4 0x140435e40
// TESObjectREFR_Events::RegisterForFurniture   tesobjectrefr_events.cpp:792
namespace f4m_140435e50 {
struct Object;
struct Owner;
Owner* QSource_28(Object* object);
void BSTEventSource_RegisterSink_25(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForFurniture(Object* object)
{
    BSTEventSource_RegisterSink_25(QSource_28(object), object);
}
}   // namespace f4m_140435e50

// @f4 0x140435e70
// TESObjectREFR_Events::UnregisterForFurniture   tesobjectrefr_events.cpp:799
namespace f4m_140435e80 {
struct Object;
struct Owner;
Owner* QSource_28(Object* object);
void BSTEventSource_UnregisterSink_28(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForFurniture(Object* object)
{
    BSTEventSource_UnregisterSink_28(QSource_28(object), object);
}
}   // namespace f4m_140435e80

// @f4 0x140435ea0
// TESObjectREFR_Events::SendFurniture   tesobjectrefr_events.cpp:807
namespace f4m_140435eb0 {
struct EventSource;

class ReferenceHandle
{
public:
    virtual ~ReferenceHandle();
    virtual void DeleteThis();

    long count;

    void Acquire()
    {
        _InterlockedIncrement(&count);
    }

    void Release()
    {
        if (((_InterlockedExchangeAdd(&count, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Reference
{
    void* vtable;
    uintptr_t formData08;
    uintptr_t formData10;
    uintptr_t formData18;
    ReferenceHandle handle;
};

struct ReferencePointer
{
    Reference* reference;

    ReferencePointer(const ReferencePointer& source) : reference(source.reference)
    {
        Attach(reference);
    }

    void Attach(Reference* object)
    {
        if (object)
            object->handle.Acquire();
        reference = object;
    }

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

struct ReferenceEvent
{
    ReferencePointer source;
    ReferencePointer target;
    uint32_t eventFlags;
};

EventSource* QSource_28();
void BSTEventSource_Notify_19(EventSource* events, const ReferenceEvent& event);

void TESObjectREFR_Events_SendFurniture(const ReferencePointer& source, const ReferencePointer& target, uint32_t eventFlags)
{
    ReferenceEvent event = {source, target, eventFlags};

    BSTEventSource_Notify_19(QSource_28(), event);

    event.target.Release();
    event.source.Release();
}
}   // namespace f4m_140435eb0

// @f4 0x140435f40
// TESObjectREFR_Events::RegisterForGrabReleaseEvent   tesobjectrefr_events.cpp:813
namespace f4m_140435f50 {
struct Object;
struct Owner;
Owner* QSource_29(Object* object);
void BSTEventSource_RegisterSink_26(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForGrabReleaseEvent(Object* object)
{
    BSTEventSource_RegisterSink_26(QSource_29(object), object);
}
}   // namespace f4m_140435f50

// @f4 0x140435f70
// TESObjectREFR_Events::UnregisterForGrabReleaseEvent   tesobjectrefr_events.cpp:820
namespace f4m_140435f80 {
struct Object;
struct Owner;
Owner* QSource_29(Object* object);
void BSTEventSource_UnregisterSink_29(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForGrabReleaseEvent(Object* object)
{
    BSTEventSource_UnregisterSink_29(QSource_29(object), object);
}
}   // namespace f4m_140435f80

// @f4 0x140435fa0
// TESObjectREFR_Events::SendGrabReleaseEvent   tesobjectrefr_events.cpp:828
namespace f4m_140435fb0 {
struct ReferenceCount
{
    virtual ~ReferenceCount();
    virtual void DeleteThis();

    long countAndFlags;
};

struct ObjectReference
{
    void* vtable;
    void* baseForm;
    void* extraData;
    uint64_t state;
    ReferenceCount references;
};

struct ReferencePointer
{
    ObjectReference* object;

    explicit ReferencePointer(ObjectReference* reference) : object(reference)
    {
        Attach(reference);
    }

    void Attach(ObjectReference* reference)
    {
        if (reference)
        {
            _InterlockedIncrement(&reference->references.countAndFlags);
        }
        object = reference;
    }

    void Release()
    {
        if (object)
        {
            ReferenceCount& references = object->references;
            if ((_InterlockedDecrement(&references.countAndFlags) & 0x3ff) == 0)
            {
                references.DeleteThis();
            }
        }
    }
};

struct ReferenceRequest
{
    ReferencePointer reference;
    bool enabled;

    ReferenceRequest(ObjectReference* object, bool enabled)
        : reference(object), enabled(enabled) {}
};

struct ReferenceController;
ReferenceController* QSource_29(ReferencePointer* reference);
void BSTEventSource_Notify_20(ReferenceController* controller, ReferenceRequest* request);

void TESObjectREFR_Events_SendGrabReleaseEvent(ReferencePointer* reference, bool enabled)
{
    ReferenceRequest request(reference->object, enabled);
    BSTEventSource_Notify_20(QSource_29(reference), &request);
    request.reference.Release();
}
}   // namespace f4m_140435fb0

// @f4 0x140436000
// TESObjectREFR_Events::RegisterForHit   tesobjectrefr_events.cpp:835
namespace f4m_140436010 {
struct Object;
struct Owner;
Owner* QSource_30(Object* object);
void BSTEventSource_RegisterSink_27(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForHit(Object* object)
{
    BSTEventSource_RegisterSink_27(QSource_30(object), object);
}
}   // namespace f4m_140436010

// @f4 0x140436030
// TESObjectREFR_Events::UnregisterForHit   tesobjectrefr_events.cpp:842
namespace f4m_140436040 {
struct Object;
struct Owner;
Owner* QSource_30(Object* object);
void BSTEventSource_UnregisterSink_30(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForHit(Object* object)
{
    BSTEventSource_UnregisterSink_30(QSource_30(object), object);
}
}   // namespace f4m_140436040

// @f4 0x140436060
// TESObjectREFR_Events::SendHit   tesobjectrefr_events.cpp:855
namespace f4m_140436070 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};

__int64 QSource_30();
void BSTEventSource_Notify_21(__int64, __int64);
void HitData_ctor(__int64);
void HitData_dtor(__int64);
void BSFixedString_ctor_2(__int64, __int64);
void BSFixedString_dtor(__int64);

void TESObjectREFR_Events_SendHit(__int64 a0, __int64 a1, int a2, int a3, __int64 a4)
{
    struct { __int64 q[33]; } lframe;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1044;
    __int64 v1053;
    __int64 v1054;
    __int64 v1068;
    __int64 v1082;
    unsigned int v1083;
    __int64 v1084;
    unsigned int v1085;
    unsigned int v1087;
    __int64 v1088;
    __int64 v1102;
    __int64 v1103;
    unsigned int v1105;
    __int64 v1106;
    __int64 v1120;
    __int64 v1134;
    __int64 v1135;
    __int64 v1136;
    __int64 v1137;
    __int64 v_l8;
    __int64 t3;
    int t5;
    __int64 t7;
    int t9;
    __int64 t16;
    unsigned int t18;
    __int64 t22;
    unsigned int t24;
    __int64 v_w_rsp;
    v1005 = (__int64)((__int64)(a0));
    v1006 = (__int64)((__int64)&lframe);
    v1007 = (unsigned int)((unsigned int)(a3));
    v1008 = (unsigned int)((unsigned int)(a2));
    v1009 = (__int64)((__int64)(a1));
    HitData_ctor((__int64)(v1006));
    v1023 = (__int64)(*(__int64*)((char*)(v1005)));
    *(__int64*)((char*)((__int64)&lframe) + 224) = (__int64)(v1023);
    if (v1023 != (__int64)0) {
        t3 = (__int64)((__int64)&*(int*)((char*)(v1023) + 40));
        t5 = (int)_InterlockedIncrement((long*)(t3));
    }
    *(__int64*)((char*)((__int64)&lframe) + 224) = (__int64)(v1023);
    v1024 = (__int64)(*(__int64*)((char*)(v1009)));
    *(__int64*)((char*)((__int64)&lframe) + 232) = (__int64)(v1024);
    if (v1024 != (__int64)0) {
        t7 = (__int64)((__int64)&*(int*)((char*)(v1024) + 40));
        t9 = (int)_InterlockedIncrement((long*)(t7));
    }
    v1025 = (__int64)((__int64)(a4));
    v1026 = (__int64)((__int64)&lframe + (__int64)240);
    *(__int64*)((char*)((__int64)&lframe) + 232) = (__int64)(v1024);
    BSFixedString_ctor_2((__int64)(v1026), (__int64)(v1025));
    *(int*)((char*)((__int64)&lframe) + 248) = (int)(v1008);
    *(int*)((char*)((__int64)&lframe) + 252) = (int)(v1007);
    *(unsigned char*)((char*)((__int64)&lframe) + 256) = (unsigned char)((unsigned char)0);
    v1044 = (__int64)QSource_30();
    v1053 = (__int64)((__int64)&lframe);
    v1054 = (__int64)(v1044);
    BSTEventSource_Notify_21((__int64)(v1054), (__int64)(v1053));
    v1068 = (__int64)((__int64)&lframe + (__int64)240);
    BSFixedString_dtor((__int64)(v1068));
    v1082 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 232));
    v1083 = (unsigned int)((int)(-1));
    if (v1082 != (__int64)0) {
        v1084 = (__int64)(v1082 + (__int64)32);
        v1085 = (unsigned int)(v1083);
        t16 = (__int64)((__int64)&*(int*)((char*)(v1084) + 8));
        v1087 = (int)_InterlockedDecrement((long*)(t16));
        t18 = (unsigned int)(v1087 & (unsigned int)1023);
        if (t18 == (unsigned int)0) {
            v1088 = (__int64)(*(__int64*)((char*)(v1084)));
            ((vc0*)(v1084))->s1();
        }
    }
    v1102 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 224));
    if (v1102 != (__int64)0) {
        v1103 = (__int64)(v1102 + (__int64)32);
        t22 = (__int64)((__int64)&*(int*)((char*)(v1103) + 8));
        v1105 = (int)_InterlockedDecrement((long*)(t22));
        t24 = (unsigned int)(v1105 & (unsigned int)1023);
        if (t24 == (unsigned int)0) {
            v1106 = (__int64)(*(__int64*)((char*)(v1103)));
            ((vc1*)(v1103))->s1();
        }
    }
    v1120 = (__int64)((__int64)&lframe);
    HitData_dtor((__int64)(v1120));
    v1134 = (__int64)((__int64)&v_l8);
    v1135 = (__int64)(*(__int64*)((char*)(v1134) + 16));
    v1136 = (__int64)(*(__int64*)((char*)(v1134) + 24));
    v1137 = (__int64)(*(__int64*)((char*)(v1134) + 32));
    v_w_rsp = (__int64)(v1134);
    return;
}
}   // namespace f4m_140436070

// @f4 0x140436260
// TESObjectREFR_Events::RegisterForHolotapeChatter   tesobjectrefr_events.cpp:870
namespace f4m_140436270 {
struct Object;
struct Owner;
Owner* QSource_31(Object* object);
void BSTEventSource_RegisterSink_28(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForHolotapeChatter(Object* object)
{
    BSTEventSource_RegisterSink_28(QSource_31(object), object);
}
}   // namespace f4m_140436270

// @f4 0x140436290
// TESObjectREFR_Events::UnregisterForHolotapeChatter   tesobjectrefr_events.cpp:877
namespace f4m_1404362a0 {
struct Object;
struct Owner;
Owner* QSource_31(Object* object);
void BSTEventSource_UnregisterSink_31(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForHolotapeChatter(Object* object)
{
    BSTEventSource_UnregisterSink_31(QSource_31(object), object);
}
}   // namespace f4m_1404362a0

// @f4 0x1404362c0
// TESObjectREFR_Events::SendHolotapeChatter   tesobjectrefr_events.cpp:889
namespace f4m_1404362d0 {
struct RefCount_1404362d0 {
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long count;
};

class TESObjectREFR {
public:
    char pad[0x20];
    RefCount_1404362d0 handle;
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(0) {}
    NiPointer(const NiPointer& o) throw() : m_pObject(o.m_pObject)
    {
        T* p = o.m_pObject;
        if (p) _InterlockedIncrement(&p->handle.count);
        m_pObject = p;
    }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            RefCount_1404362d0* c = &m_pObject->handle;
            if (((_InterlockedExchangeAdd(&c->count, -1) - 1) & 0x3ff) == 0)
                c->DeleteThis();
        }
    }
    T* m_pObject;
};

class BSFixedString {
public:
    BSFixedString(const char* s) throw();
    ~BSFixedString() throw();
    const char* data;
};

struct HolotapeChatterEvent {
    NiPointer<TESObjectREFR> spRef;      // 0x00
    BSFixedString sChatter;              // 0x08
    float fNumericData;                  // 0x10
    NiPointer<TESObjectREFR> spTapeRef;  // 0x18
    uint32_t uiTapeBaseID;               // 0x20
    uint16_t usTapeUniqueID;             // 0x24
};

template <class T> class BSTEventSource {
public:
    void Notify(const T& evn) throw();
};

struct HolotapeChatterEventSource;
BSTEventSource<HolotapeChatterEvent>* QSource_31() throw();

namespace TESObjectREFR_Events {
// src: PC_PDB_2019 0x1404362d0
void SendHolotapeChatter(const NiPointer<TESObjectREFR>& aspRef, const NiPointer<TESObjectREFR>& aspTapeRef,
                         unsigned int auiTapeBaseID, unsigned short ausTapeUniqueID, const char* apChatter, float afNumericData);
}

void TESObjectREFR_Events::SendHolotapeChatter(const NiPointer<TESObjectREFR>& aspRef, const NiPointer<TESObjectREFR>& aspTapeRef,
                         unsigned int auiTapeBaseID, unsigned short ausTapeUniqueID, const char* apChatter, float afNumericData)
{
    HolotapeChatterEvent evn = { aspRef, BSFixedString(apChatter), afNumericData, aspTapeRef, auiTapeBaseID, ausTapeUniqueID };
    QSource_31()->Notify(evn);
}
}   // namespace f4m_1404362d0

// @f4 0x1404363b0
// TESObjectREFR_Events::RegisterForHolotapePlay   tesobjectrefr_events.cpp:896
namespace f4m_1404363c0 {
struct Object;
struct Owner;
Owner* QSource_32(Object* object);
void BSTEventSource_RegisterSink_29(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForHolotapePlay(Object* object)
{
    BSTEventSource_RegisterSink_29(QSource_32(object), object);
}
}   // namespace f4m_1404363c0

// @f4 0x1404363e0
// TESObjectREFR_Events::UnregisterForHolotapePlay   tesobjectrefr_events.cpp:903
namespace f4m_1404363f0 {
struct Object;
struct Owner;
Owner* QSource_32(Object* object);
void BSTEventSource_UnregisterSink_32(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForHolotapePlay(Object* object)
{
    BSTEventSource_UnregisterSink_32(QSource_32(object), object);
}
}   // namespace f4m_1404363f0

// @f4 0x140436410
// TESObjectREFR_Events::SendHolotapePlay   tesobjectrefr_events.cpp:913
namespace f4m_140436420 {
struct ReferenceCounter
{
    virtual void Destroy();
    virtual void DeleteThis();

    long references;

    void Acquire()
    {
        _InterlockedIncrement(&references);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ObjectReference
{
    void* formVtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
    ReferenceCounter handle;
};

struct ReferencePtr
{
    ObjectReference* reference;

    void Acquire(ObjectReference* object)
    {
        reference = object;
        if (reference)
            reference->handle.Acquire();
    }

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

struct ReferenceRequest
{
    ReferencePtr firstObject;
    ReferencePtr secondObject;
    uint32_t eventId;
    uint16_t eventFlags;
};

struct EventDispatcher;
EventDispatcher* QSource_32();
void BSTEventSource_Notify_22(EventDispatcher* dispatcher, const ReferenceRequest* request);

void TESObjectREFR_Events_SendHolotapePlay(ObjectReference* firstObject, ObjectReference* secondObject,
                   uint32_t eventId, uint16_t eventFlags)
{
    ReferenceRequest request;
    request.firstObject.Acquire(firstObject);
    request.secondObject.Acquire(secondObject);
    request.eventId = eventId;
    request.eventFlags = eventFlags;
    BSTEventSource_Notify_22(QSource_32(), &request);
    request.secondObject.Release();
    request.firstObject.Release();
}
}   // namespace f4m_140436420

// @f4 0x1404364b0
// TESObjectREFR_Events::RegisterForWNPCTransfer   tesobjectrefr_events.cpp:920
namespace f4m_1404364c0 {
struct Object;
struct Owner;
Owner* QSource_33(Object* object);
void BSTEventSource_RegisterSink_30(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForWNPCTransfer(Object* object)
{
    BSTEventSource_RegisterSink_30(QSource_33(object), object);
}
}   // namespace f4m_1404364c0

// @f4 0x1404364e0
// TESObjectREFR_Events::UnregisterForWNPCTransfer   tesobjectrefr_events.cpp:927
namespace f4m_1404364f0 {
struct Object;
struct Owner;
Owner* QSource_33(Object* object);
void BSTEventSource_UnregisterSink_33(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForWNPCTransfer(Object* object)
{
    BSTEventSource_UnregisterSink_33(QSource_33(object), object);
}
}   // namespace f4m_1404364f0

// @f4 0x140436510
// TESObjectREFR_Events::SendWNPCTransferEvent   tesobjectrefr_events.cpp:936
namespace f4m_140436520 {
// Returns the shared task queue.  src: reasoned name
void* QSource_33();

// Submits the job through the queue with its packed argument block.  src: reasoned name
void BSTEventSource_Notify_23(void* queue, void* arguments);

// Reference counter shared by the payload objects.  src: reasoned name
struct ControlBlock {
    void** vtable;          // +0
    volatile long count;    // +8
};

// Reference-counted payload handed to the queue.  src: reasoned name
struct Payload {
    char pad000[0x20];
    ControlBlock control;   // +0x20
};

// Job argument block.  src: reasoned name
struct JobArguments {
    Payload* object;        // +0
    void* first;            // +8
    void* second;           // +0x10
};

// Submits the job and releases the payload reference.  src: reasoned name
void TESObjectREFR_Events_SendWNPCTransferEvent(JobArguments* job, void* first, void* second)
{
    Payload* object = (Payload*)*(void**)job;

    JobArguments arguments;
    arguments.object = object;
    if (object)
        _InterlockedIncrement(&object->control.count);
    arguments.object = object;
    arguments.first = first;
    arguments.second = second;

    BSTEventSource_Notify_23(QSource_33(), &arguments);

    Payload* submitted = arguments.object;
    if (submitted) {
        ControlBlock* control = &submitted->control;
        long count = _InterlockedExchangeAdd(&control->count, -1) - 1;
        if ((count & 0x3ff) == 0)
            ((void (*)(ControlBlock*))control->vtable[1])(control);
    }
}
}   // namespace f4m_140436520

// @f4 0x140436580
// TESObjectREFR_Events::RegisterForInitScript   tesobjectrefr_events.cpp:943
namespace f4m_140436590 {
struct Object;
struct Owner;
Owner* QSource_34(Object* object);
void BSTEventSource_RegisterSink_31(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForInitScript(Object* object)
{
    BSTEventSource_RegisterSink_31(QSource_34(object), object);
}
}   // namespace f4m_140436590

// @f4 0x1404365b0
// TESObjectREFR_Events::UnregisterForInitScript   tesobjectrefr_events.cpp:950
namespace f4m_1404365c0 {
struct Object;
struct Owner;
Owner* QSource_34(Object* object);
void BSTEventSource_UnregisterSink_34(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForInitScript(Object* object)
{
    BSTEventSource_UnregisterSink_34(QSource_34(object), object);
}
}   // namespace f4m_1404365c0

// @f4 0x140436640
// TESObjectREFR_Events::RegisterForLocationCleared   tesobjectrefr_events.cpp:964
namespace f4m_140436650 {
struct Object;
struct Owner;
Owner* QSource_35(Object* object);
void BSTEventSource_RegisterSink_32(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForLocationCleared(Object* object)
{
    BSTEventSource_RegisterSink_32(QSource_35(object), object);
}
}   // namespace f4m_140436650

// @f4 0x140436670
// TESObjectREFR_Events::UnregisterForLocationCleared   tesobjectrefr_events.cpp:971
namespace f4m_140436680 {
struct Object;
struct Owner;
Owner* QSource_35(Object* object);
void BSTEventSource_UnregisterSink_35(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForLocationCleared(Object* object)
{
    BSTEventSource_UnregisterSink_35(QSource_35(object), object);
}
}   // namespace f4m_140436680

// @f4 0x1404366a0
// TESObjectREFR_Events::SendLocationClearedChange   tesobjectrefr_events.cpp:978
namespace f4m_1404366b0 {
void* QSource_35();
void BSTEventSource_Notify_24(void* apThis, void** apValue);

void TESObjectREFR_Events_SendLocationClearedChange(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_Notify_24(QSource_35(), &pValue);
}
}   // namespace f4m_1404366b0

// @f4 0x1404366d0
// TESObjectREFR_Events::RegisterForLockChanged   tesobjectrefr_events.cpp:985
namespace f4m_1404366e0 {
struct Object;
struct Owner;
Owner* QSource_36(Object* object);
void BSTEventSource_RegisterSink_33(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForLockChanged(Object* object)
{
    BSTEventSource_RegisterSink_33(QSource_36(object), object);
}
}   // namespace f4m_1404366e0

// @f4 0x140436700
// TESObjectREFR_Events::UnregisterForLockChanged   tesobjectrefr_events.cpp:992
namespace f4m_140436710 {
struct Object;
struct Owner;
Owner* QSource_36(Object* object);
void BSTEventSource_UnregisterSink_36(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForLockChanged(Object* object)
{
    BSTEventSource_UnregisterSink_36(QSource_36(object), object);
}
}   // namespace f4m_140436710

// @f4 0x140436730
// TESObjectREFR_Events::SendLockChanged   tesobjectrefr_events.cpp:999
namespace f4m_140436740 {
// TESObjectREFR_Events_SendLockChanged: builds an event holding one reference, sends it through the event source,
// then drops the reference it took.

class HandleRefCounted
{
public:
    virtual ~HandleRefCounted();
    virtual void DeleteThis();

    volatile long refCountAndFlags;
};

class RefObjectBase
{
public:
    virtual ~RefObjectBase();

    unsigned char pad08[0x18];
};

class EventRef : public RefObjectBase, public HandleRefCounted
{
};

class EventRefPtr
{
public:
    EventRefPtr(const EventRefPtr& a_rhs) throw() : object(a_rhs.object)
    {
        Attach(a_rhs.object);
    }

    void Attach(EventRef* a_object) throw()
    {
        if (a_object) {
            _InterlockedIncrement(&static_cast<HandleRefCounted*>(a_object)->refCountAndFlags);
        }
        object = a_object;
    }

    ~EventRefPtr() throw()
    {
        if (object) {
            HandleRefCounted* counted = object;
            if ((_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
                counted->DeleteThis();
            }
        }
    }

    EventRef* object;
};

struct RefEvent
{
    explicit RefEvent(const EventRefPtr& a_ref) throw() : ref(a_ref) {}

    EventRefPtr ref;
};

struct RefEventSource;

RefEventSource* QSource_36() throw();
void BSTEventSource_Notify_25(RefEventSource* a_source, RefEvent* a_event) throw();

void TESObjectREFR_Events_SendLockChanged(const EventRefPtr& a_ref)
{
    RefEvent event(a_ref);
    BSTEventSource_Notify_25(QSource_36(), &event);
}
}   // namespace f4m_140436740

// @f4 0x140436790
// TESObjectREFR_Events::RegisterForLoadGame   tesobjectrefr_events.cpp:1006
namespace f4m_1404367a0 {
struct Object;
struct Owner;
Owner* QSource_37(Object* object);
void BSTEventSource_RegisterSink_34(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForLoadGame(Object* object)
{
    BSTEventSource_RegisterSink_34(QSource_37(object), object);
}
}   // namespace f4m_1404367a0

// @f4 0x1404367c0
// TESObjectREFR_Events::UnregisterForLoadGame   tesobjectrefr_events.cpp:1013
namespace f4m_1404367d0 {
struct Object;
struct Owner;
Owner* QSource_37(Object* object);
void BSTEventSource_UnregisterSink_37(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForLoadGame(Object* object)
{
    BSTEventSource_UnregisterSink_37(QSource_37(object), object);
}
}   // namespace f4m_1404367d0

// @f4 0x1404367f0
// TESObjectREFR_Events::SendLoadGame   tesobjectrefr_events.cpp:1019
namespace f4m_140436800 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* QSource_37();
void BSTEventSource_Notify_26(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void TESObjectREFR_Events_SendLoadGame()
{
    Scratch scratch;
    BSTEventSource_Notify_26(QSource_37(), &scratch);
}
}   // namespace f4m_140436800

// @f4 0x140436820
// TESObjectREFR_Events::RegisterForMagicEffectApply   tesobjectrefr_events.cpp:1026
namespace f4m_140436830 {
struct Object;
struct Owner;
Owner* QSource_38(Object* object);
void BSTEventSource_RegisterSink_35(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForMagicEffectApply(Object* object)
{
    BSTEventSource_RegisterSink_35(QSource_38(object), object);
}
}   // namespace f4m_140436830

// @f4 0x140436850
// TESObjectREFR_Events::UnregisterForMagicEffectApply   tesobjectrefr_events.cpp:1033
namespace f4m_140436860 {
struct Object;
struct Owner;
Owner* QSource_38(Object* object);
void BSTEventSource_UnregisterSink_38(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForMagicEffectApply(Object* object)
{
    BSTEventSource_UnregisterSink_38(QSource_38(object), object);
}
}   // namespace f4m_140436860

// @f4 0x140436880
// TESObjectREFR_Events::SendMagicEffectApply   tesobjectrefr_events.cpp:1042
namespace f4m_140436890 {
// Builds a two-reference event on the stack and dispatches it through its event source.

// src: RTTI (class key); handle reference count lives in the low 10 bits
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

// src: RTTI (class key)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (class key)
template <class T>
class NiPointer_140436890 {
public:
    NiPointer_140436890(const NiPointer_140436890& other) throw() : object(other.object)
    {
        T* p = object;
        if (p)
            p->IncRef();
        object = p;
    }
    ~NiPointer_140436890() throw()
    {
        if (object)
            object->DecRef();
    }

    T* object;
};

struct RefPairEvent_140436890 {
    RefPairEvent_140436890(const NiPointer_140436890<TESObjectREFR>& a, const NiPointer_140436890<TESObjectREFR>& b, unsigned int v) throw()
        : first(a), second(b), value(v)
    {
    }

    NiPointer_140436890<TESObjectREFR> first;
    NiPointer_140436890<TESObjectREFR> second;
    unsigned int value;
};

struct RefPairEventSource;
RefPairEventSource* QSource_38() throw();
void BSTEventSource_Notify_27(RefPairEventSource* source, const RefPairEvent_140436890* event) throw();

void TESObjectREFR_Events_SendMagicEffectApply(const NiPointer_140436890<TESObjectREFR>& first, const NiPointer_140436890<TESObjectREFR>& second, unsigned int value)
{
    RefPairEvent_140436890 event(first, second, value);
    BSTEventSource_Notify_27(QSource_38(), &event);
}
}   // namespace f4m_140436890

// @f4 0x140436920
// TESObjectREFR_Events::RegisterForMagicWardHit   tesobjectrefr_events.cpp:1049
namespace f4m_140436930 {
struct Object;
struct Owner;
Owner* QSource_39(Object* object);
void BSTEventSource_RegisterSink_36(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForMagicWardHit(Object* object)
{
    BSTEventSource_RegisterSink_36(QSource_39(object), object);
}
}   // namespace f4m_140436930

// @f4 0x140436950
// TESObjectREFR_Events::UnregisterForMagicWardHit   tesobjectrefr_events.cpp:1056
namespace f4m_140436960 {
struct Object;
struct Owner;
Owner* QSource_39(Object* object);
void BSTEventSource_UnregisterSink_39(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForMagicWardHit(Object* object)
{
    BSTEventSource_UnregisterSink_39(QSource_39(object), object);
}
}   // namespace f4m_140436960

// @f4 0x140436980
// TESObjectREFR_Events::SendMagicWardHit   tesobjectrefr_events.cpp:1065
namespace f4m_140436990 {
class Counted_140436990
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Target_140436990
{
    char pad00[0x20];
    Counted_140436990 counted;  // 0x20
};

struct Ref_140436990
{
    Target_140436990* ptr;
};

struct Request_140436990
{
    Target_140436990* first;    // 0x00
    Target_140436990* second;   // 0x08
    int a;                      // 0x10
    int b;                      // 0x14
};

void* QSource_39();
void BSTEventSource_Notify_28(void* object, Request_140436990* request);

static void Release(Target_140436990* object)
{
    if (object)
    {
        Counted_140436990* c = &object->counted;
        if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
            c->Destroy();
    }
}

void TESObjectREFR_Events_SendMagicWardHit(Ref_140436990* first, Ref_140436990* second, int a, int b)
{
    Request_140436990 request;
    request.first = first->ptr;
    Target_140436990* p = first->ptr;
    if (p)
        _InterlockedIncrement(&p->counted.refCount);
    request.first = p;
    request.second = second->ptr;
    Target_140436990* q = second->ptr;
    if (q)
        _InterlockedIncrement(&q->counted.refCount);
    request.second = q;
    request.a = a;
    request.b = b;
    BSTEventSource_Notify_28(QSource_39(), &request);
    Release(request.second);
    Release(request.first);
}
}   // namespace f4m_140436990

// @f4 0x140436a30
// TESObjectREFR_Events::RegisterForObjectLoaded   tesobjectrefr_events.cpp:1072
namespace f4m_140436a40 {
struct Object;
struct Owner;
Owner* QSource_40(Object* object);
void BSTEventSource_RegisterSink_37(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForObjectLoaded(Object* object)
{
    BSTEventSource_RegisterSink_37(QSource_40(object), object);
}
}   // namespace f4m_140436a40

// @f4 0x140436a60
// TESObjectREFR_Events::UnregisterForObjectLoaded   tesobjectrefr_events.cpp:1079
namespace f4m_140436a70 {
struct Object;
struct Owner;
Owner* QSource_40(Object* object);
void BSTEventSource_UnregisterSink_40(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForObjectLoaded(Object* object)
{
    BSTEventSource_UnregisterSink_40(QSource_40(object), object);
}
}   // namespace f4m_140436a70

// @f4 0x140436a90
// TESObjectREFR_Events::SendObjectLoaded   tesobjectrefr_events.cpp:1087
namespace f4m_140436aa0 {
struct Key140436aa0 {
    uint32_t id;     // 00
    bool value;        // 04
};
// Get the manager.
void* QSource_40();
void BSTEventSource_Notify_29(void* manager, const Key140436aa0* key);

void TESObjectREFR_Events_SendObjectLoaded(uint32_t id, bool value)
{
    Key140436aa0 key;
    key.id = id;
    key.value = value;
    BSTEventSource_Notify_29(QSource_40(), &key);
}
}   // namespace f4m_140436aa0

// @f4 0x140436ac0
// TESObjectREFR_Events::RegisterForOpenCloseEvent   tesobjectrefr_events.cpp:1094
namespace f4m_140436ad0 {
struct Object;
struct Owner;
Owner* QSource_41(Object* object);
void BSTEventSource_RegisterSink_38(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOpenCloseEvent(Object* object)
{
    BSTEventSource_RegisterSink_38(QSource_41(object), object);
}
}   // namespace f4m_140436ad0

// @f4 0x140436af0
// TESObjectREFR_Events::UnregisterForOpenCloseEvent   tesobjectrefr_events.cpp:1101
namespace f4m_140436b00 {
struct Object;
struct Owner;
Owner* QSource_41(Object* object);
void BSTEventSource_UnregisterSink_41(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOpenCloseEvent(Object* object)
{
    BSTEventSource_UnregisterSink_41(QSource_41(object), object);
}
}   // namespace f4m_140436b00

// @f4 0x140436b20
// TESObjectREFR_Events::SendOpenCloseEvent   tesobjectrefr_events.cpp:1110
namespace f4m_140436b30 {
// Reference-counted interface embedded at +0x20 of a managed object.
// src: modding community
struct RefCounted {
    virtual void unkVirtual();
    virtual void Destroy();
    volatile long refCount;  // +0x08
};

struct ManagedObject {
    uint64_t unk00, unk08, unk10, unk18;
    RefCounted refCounted;  // +0x20
};

struct Handle {
    ManagedObject* first;
    ManagedObject* second;
    bool flag;
};

// Takes the address of the slot: increment the reference count of the object it holds.
static inline void addRef(ManagedObject** pp) {
    ManagedObject* p = *pp;
    if (p)
        _InterlockedIncrement(&p->refCounted.refCount);
    *pp = p;
}

extern "C" {
void* QSource_41(ManagedObject** a, ManagedObject** b, bool c);
void BSTEventSource_Notify_30(void* result, Handle* h);
}

void TESObjectREFR_Events_SendOpenCloseEvent(ManagedObject** a, ManagedObject** b, bool c) {
    Handle h;
    h.first = *a;
    addRef(&h.first);
    h.second = *b;
    addRef(&h.second);
    h.flag = c;
    void* result = QSource_41(a, b, c);
    BSTEventSource_Notify_30(result, &h);

    if (h.second) {
        RefCounted* rc = &h.second->refCounted;
        long old = _InterlockedExchangeAdd(&rc->refCount, -1) - 1;
        if ((old & 0x3ff) == 0)
            rc->Destroy();
    }
    if (h.first) {
        RefCounted* rc = &h.first->refCounted;
        long old = _InterlockedExchangeAdd(&rc->refCount, -1) - 1;
        if ((old & 0x3ff) == 0)
            rc->Destroy();
    }
}
}   // namespace f4m_140436b30

// @f4 0x140436bc0
// TESObjectREFR_Events::RegisterForPackage   tesobjectrefr_events.cpp:1117
namespace f4m_140436bd0 {
struct Object;
struct Owner;
Owner* QSource_42(Object* object);
void BSTEventSource_RegisterSink_39(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForPackage(Object* object)
{
    BSTEventSource_RegisterSink_39(QSource_42(object), object);
}
}   // namespace f4m_140436bd0

// @f4 0x140436bf0
// TESObjectREFR_Events::UnregisterForPackage   tesobjectrefr_events.cpp:1124
namespace f4m_140436c00 {
struct Object;
struct Owner;
Owner* QSource_42(Object* object);
void BSTEventSource_UnregisterSink_42(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForPackage(Object* object)
{
    BSTEventSource_UnregisterSink_42(QSource_42(object), object);
}
}   // namespace f4m_140436c00

// @f4 0x140436c20
// TESObjectREFR_Events::SendPackage   tesobjectrefr_events.cpp:1133
namespace f4m_140436c30 {
struct Object_140436c30;
struct Object2_140436c30;
struct Object3_140436c30;
struct Object4_140436c30;

struct Object_140436c30
{
    Object2_140436c30* m0; // +0x0
};

struct Object2_140436c30
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};

struct Object3_140436c30
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4_140436c30
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};

struct StackObj20_140436c30
{
    Object3_140436c30* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};


void* QSource_42(int, Object_140436c30*, int);
void* BSTEventSource_Notify_31(void*, void*);

void TESObjectREFR_Events_SendPackage(int apArg1, Object_140436c30* apArg2, int apArg3)
{
    StackObj20_140436c30 tmp;
    tmp.m0 = (Object3_140436c30*)apArg2->m0;
    void* value2 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        void* value = apArg2->m0;
        _InterlockedIncrement((long*)&apArg2->m0->m28);
        value2 = value;
    }
    tmp.m0 = (Object3_140436c30*)value2;
    tmp.m8 = apArg1;
    tmp.mc = apArg3;
    void* result = QSource_42(apArg1, apArg2, apArg3);
    BSTEventSource_Notify_31(result, &tmp);
    if (tmp.m0 != 0)
    {
        Object4_140436c30* sub = (Object4_140436c30*)&tmp.m0->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
    }
}
}   // namespace f4m_140436c30

// @f4 0x140436c90
// TESObjectREFR_Events::RegisterForPerkEntryRun   tesobjectrefr_events.cpp:1140
namespace f4m_140436ca0 {
struct Object;
struct Owner;
Owner* QSource_43(Object* object);
void BSTEventSource_RegisterSink_40(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForPerkEntryRun(Object* object)
{
    BSTEventSource_RegisterSink_40(QSource_43(object), object);
}
}   // namespace f4m_140436ca0

// @f4 0x140436cc0
// TESObjectREFR_Events::UnregisterForPerkEntryRun   tesobjectrefr_events.cpp:1147
namespace f4m_140436cd0 {
struct Object;
struct Owner;
Owner* QSource_43(Object* object);
void BSTEventSource_UnregisterSink_43(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForPerkEntryRun(Object* object)
{
    BSTEventSource_UnregisterSink_43(QSource_43(object), object);
}
}   // namespace f4m_140436cd0

// @f4 0x140436cf0
// TESObjectREFR_Events::SendPerkEntryRun   tesobjectrefr_events.cpp:1156
namespace f4m_140436d00 {
struct FirstBase_140436d00 {
    virtual void unk00();
    uint8_t unk08[0x18];          
};

struct CountedBase_140436d00 {
    virtual void unk00();
    virtual void release();
    long refCount;                

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject_140436d00 : FirstBase_140436d00, CountedBase_140436d00 {
};

struct CallData_140436d00 {
    RefObject_140436d00* first;   
    RefObject_140436d00* second;  
    uint32_t value;               
    uint16_t index;               
};

static inline RefObject_140436d00* retain_140436d00(RefObject_140436d00* ptr)
{
    if (ptr)
        _InterlockedIncrement(&ptr->refCount);
    return ptr;
}

void* QSource_43(uint32_t value, uint16_t index, RefObject_140436d00** a, RefObject_140436d00** b);
void BSTEventSource_Notify_32(void* result, CallData_140436d00* data);

void TESObjectREFR_Events_SendPerkEntryRun(uint32_t value, uint16_t index, RefObject_140436d00** a, RefObject_140436d00** b)
{
    CallData_140436d00 data;
    RefObject_140436d00* first = *a;
    data.first = first;
    data.first = retain_140436d00(first);
    RefObject_140436d00* second = *b;
    data.second = second;
    data.second = retain_140436d00(second);
    data.value = value;
    data.index = index;

    void* result = QSource_43(value, index, a, b);
    BSTEventSource_Notify_32(result, &data);

    if (data.second)
        data.second->ReleaseReference();
    if (data.first)
        data.first->ReleaseReference();
}
}   // namespace f4m_140436d00

// @f4 0x140436da0
// TESObjectREFR_Events::RegisterForPickpocketFailed   tesobjectrefr_events.cpp:1163
namespace f4m_140436db0 {
struct Object;
struct Owner;
Owner* QSource_44(Object* object);
void BSTEventSource_RegisterSink_41(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForPickpocketFailed(Object* object)
{
    BSTEventSource_RegisterSink_41(QSource_44(object), object);
}
}   // namespace f4m_140436db0

// @f4 0x140436dd0
// TESObjectREFR_Events::UnregisterForPickpocketFailed   tesobjectrefr_events.cpp:1170
namespace f4m_140436de0 {
struct Object;
struct Owner;
Owner* QSource_44(Object* object);
void BSTEventSource_UnregisterSink_44(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForPickpocketFailed(Object* object)
{
    BSTEventSource_UnregisterSink_44(QSource_44(object), object);
}
}   // namespace f4m_140436de0

// @f4 0x140436e60
// TESObjectREFR_Events::RegisterForQuestInit   tesobjectrefr_events.cpp:1184
namespace f4m_140436e70 {
struct Object;
struct Owner;
Owner* QSource_45(Object* object);
void BSTEventSource_RegisterSink_42(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForQuestInit(Object* object)
{
    BSTEventSource_RegisterSink_42(QSource_45(object), object);
}
}   // namespace f4m_140436e70

// @f4 0x140436e90
// TESObjectREFR_Events::UnregisterForQuestInit   tesobjectrefr_events.cpp:1191
namespace f4m_140436ea0 {
struct Object;
struct Owner;
Owner* QSource_45(Object* object);
void BSTEventSource_UnregisterSink_45(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForQuestInit(Object* object)
{
    BSTEventSource_UnregisterSink_45(QSource_45(object), object);
}
}   // namespace f4m_140436ea0

// @f4 0x140436ec0
// TESObjectREFR_Events::SendQuestInit   tesobjectrefr_events.cpp:1198
namespace f4m_140436ed0 {
void* QSource_45();
void BSTEventSource_Notify_33(void* apThis, int* apValue);

void TESObjectREFR_Events_SendQuestInit(int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_Notify_33(QSource_45(), &iValue);
}
}   // namespace f4m_140436ed0

// @f4 0x140436ef0
// TESObjectREFR_Events::RegisterForQuestStage   tesobjectrefr_events.cpp:1205
namespace f4m_140436f00 {
struct Object;
struct Owner;
Owner* QSource_46(Object* object);
void BSTEventSource_RegisterSink_43(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForQuestStage(Object* object)
{
    BSTEventSource_RegisterSink_43(QSource_46(object), object);
}
}   // namespace f4m_140436f00

// @f4 0x140436f20
// TESObjectREFR_Events::UnregisterForQuestStage   tesobjectrefr_events.cpp:1212
namespace f4m_140436f30 {
struct Object;
struct Owner;
Owner* QSource_46(Object* object);
void BSTEventSource_UnregisterSink_46(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForQuestStage(Object* object)
{
    BSTEventSource_UnregisterSink_46(QSource_46(object), object);
}
}   // namespace f4m_140436f30

// @f4 0x140436f50
// TESObjectREFR_Events::SendQuestStage   tesobjectrefr_events.cpp:1223
namespace f4m_140436f60 {
uint64_t QSource_46();
uint64_t BSTEventSource_Notify_34(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140436f60_4d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t TESObjectREFR_Events_SendQuestStage(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint16_t value3;
        uint8_t value4;
    };
    LocalHelperState1 localState1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg4);
    localState1.value1 = value41;
    if (!(value41 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value41)->value);
    }
    localState1.value2 = static_cast<uint32_t>(arg1);
    localState1.value3 = static_cast<uint16_t>(arg2);
    localState1.value4 = static_cast<uint8_t>(arg3);
    const uint64_t callResult351 = QSource_46();
    const uint64_t callResult481 = BSTEventSource_Notify_34(callResult351, reinterpret_cast<uintptr_t>(&localState1));
    const uint64_t value531 = localState1.value1;
    if (value531 == 0) {
        return callResult481;
    } else {
        const uint32_t atomicValue631 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value531)->value));
        if (atomicValue631 != 0) {
            return callResult481;
        } else {
            const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value531);
            const uint64_t callResult771 = reinterpret_cast<DispatchInterface140436f60_4d*>(value531)->Invoke(1);
            return callResult771;
        }
    }
}
}   // namespace f4m_140436f60

// @f4 0x140436fb0
// TESObjectREFR_Events::RegisterForQuestStageItemDone   tesobjectrefr_events.cpp:1230
namespace f4m_140436fc0 {
struct Object;
struct Owner;
Owner* QSource_47(Object* object);
void BSTEventSource_RegisterSink_44(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForQuestStageItemDone(Object* object)
{
    BSTEventSource_RegisterSink_44(QSource_47(object), object);
}
}   // namespace f4m_140436fc0

// @f4 0x140436fe0
// TESObjectREFR_Events::UnregisterForQuestStageItemDone   tesobjectrefr_events.cpp:1237
namespace f4m_140436ff0 {
struct Object;
struct Owner;
Owner* QSource_47(Object* object);
void BSTEventSource_UnregisterSink_47(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForQuestStageItemDone(Object* object)
{
    BSTEventSource_UnregisterSink_47(QSource_47(object), object);
}
}   // namespace f4m_140436ff0

// @f4 0x140437010
// TESObjectREFR_Events::SendQuestStageItemDone   tesobjectrefr_events.cpp:1246
namespace f4m_140437020 {
struct Local20;

struct Local20
{
	unsigned int u0;
	unsigned short u4;
	unsigned char u6;
	char pad07[0x1];
};

unsigned __int64 QSource_47();
void BSTEventSource_Notify_35(unsigned __int64, void*);

void TESObjectREFR_Events_SendQuestStageItemDone(unsigned int auiArg0, unsigned short auiArg1, unsigned char auiArg2)
{
	Local20 kLocal20;
	kLocal20.u0 = (unsigned int)auiArg0;
	kLocal20.u4 = (unsigned short)auiArg1;
	kLocal20.u6 = (unsigned char)auiArg2;
	unsigned __int64 r0 = QSource_47();
	BSTEventSource_Notify_35(r0, &kLocal20);
}
}   // namespace f4m_140437020

// @f4 0x140437040
// TESObjectREFR_Events::RegisterForQuestStartStop   tesobjectrefr_events.cpp:1253
namespace f4m_140437050 {
struct Object;
struct Owner;
Owner* QSource_48(Object* object);
void BSTEventSource_RegisterSink_45(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForQuestStartStop(Object* object)
{
    BSTEventSource_RegisterSink_45(QSource_48(object), object);
}
}   // namespace f4m_140437050

// @f4 0x140437070
// TESObjectREFR_Events::UnregisterForQuestStartStop   tesobjectrefr_events.cpp:1260
namespace f4m_140437080 {
struct Object;
struct Owner;
Owner* QSource_48(Object* object);
void BSTEventSource_UnregisterSink_48(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForQuestStartStop(Object* object)
{
    BSTEventSource_UnregisterSink_48(QSource_48(object), object);
}
}   // namespace f4m_140437080

// @f4 0x1404370a0
// TESObjectREFR_Events::SendQuestStartStop   tesobjectrefr_events.cpp:1269
namespace f4m_1404370b0 {
struct Local20;

struct Local20
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
	char pad06[0x2];
};

unsigned __int64 QSource_48();
void BSTEventSource_Notify_36(unsigned __int64, void*);

void TESObjectREFR_Events_SendQuestStartStop(unsigned int auiArg0, unsigned char auiArg1, unsigned char auiArg2)
{
	Local20 kLocal20;
	kLocal20.u0 = (unsigned int)auiArg0;
	kLocal20.u4 = (unsigned char)auiArg1;
	kLocal20.u5 = (unsigned char)auiArg2;
	unsigned __int64 r0 = QSource_48();
	BSTEventSource_Notify_36(r0, &kLocal20);
}
}   // namespace f4m_1404370b0

// @f4 0x1404370d0
// TESObjectREFR_Events::RegisterForReset   tesobjectrefr_events.cpp:1276
namespace f4m_1404370e0 {
struct Object;
struct Owner;
Owner* QSource_49(Object* object);
void BSTEventSource_RegisterSink_46(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForReset(Object* object)
{
    BSTEventSource_RegisterSink_46(QSource_49(object), object);
}
}   // namespace f4m_1404370e0

// @f4 0x140437100
// TESObjectREFR_Events::UnregisterForReset   tesobjectrefr_events.cpp:1283
namespace f4m_140437110 {
struct Object;
struct Owner;
Owner* QSource_49(Object* object);
void BSTEventSource_UnregisterSink_49(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForReset(Object* object)
{
    BSTEventSource_UnregisterSink_49(QSource_49(object), object);
}
}   // namespace f4m_140437110

// @f4 0x140437190
// TESObjectREFR_Events::RegisterForResolveNPCTemplatesEvent   tesobjectrefr_events.cpp:1297
namespace f4m_1404371a0 {
struct Object;
struct Owner;
Owner* QSource_50(Object* object);
void BSTEventSource_RegisterSink_47(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForResolveNPCTemplatesEvent(Object* object)
{
    BSTEventSource_RegisterSink_47(QSource_50(object), object);
}
}   // namespace f4m_1404371a0

// @f4 0x1404371c0
// TESObjectREFR_Events::UnregisterForResolveNPCTemplatesEvent   tesobjectrefr_events.cpp:1304
namespace f4m_1404371d0 {
struct Object;
struct Owner;
Owner* QSource_50(Object* object);
void BSTEventSource_UnregisterSink_50(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForResolveNPCTemplatesEvent(Object* object)
{
    BSTEventSource_UnregisterSink_50(QSource_50(object), object);
}
}   // namespace f4m_1404371d0

// @f4 0x1404371f0
// TESObjectREFR_Events::SendResolveNPCTemplatesEvent   tesobjectrefr_events.cpp:1311
namespace f4m_140437200 {
void* QSource_50();
void BSTEventSource_Notify_37(void* apThis, int* apValue);

void TESObjectREFR_Events_SendResolveNPCTemplatesEvent(int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_Notify_37(QSource_50(), &iValue);
}
}   // namespace f4m_140437200

// @f4 0x140437220
// TESObjectREFR_Events::RegisterForScene   tesobjectrefr_events.cpp:1318
namespace f4m_140437230 {
struct Object;
struct Owner;
Owner* QSource_51(Object* object);
void BSTEventSource_RegisterSink_48(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForScene(Object* object)
{
    BSTEventSource_RegisterSink_48(QSource_51(object), object);
}
}   // namespace f4m_140437230

// @f4 0x140437250
// TESObjectREFR_Events::UnregisterForScene   tesobjectrefr_events.cpp:1325
namespace f4m_140437260 {
struct Object;
struct Owner;
Owner* QSource_51(Object* object);
void BSTEventSource_UnregisterSink_51(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForScene(Object* object)
{
    BSTEventSource_UnregisterSink_51(QSource_51(object), object);
}
}   // namespace f4m_140437260

// @f4 0x140437280
// TESObjectREFR_Events::SendScene   tesobjectrefr_events.cpp:1336
namespace f4m_140437290 {
uint64_t QSource_51();
uint64_t BSTEventSource_Notify_38(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140437290_4d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t TESObjectREFR_Events_SendScene(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
        uint16_t value3;
        uint64_t value4;
    };
    LocalHelperState1 localState1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg4);
    localState1.value1 = static_cast<uint32_t>(arg1);
    localState1.value2 = static_cast<uint32_t>(arg2);
    localState1.value3 = static_cast<uint16_t>(arg3);
    localState1.value4 = value41;
    if (!(value41 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value41)->value);
    }
    const uint64_t callResult351 = QSource_51();
    const uint64_t callResult481 = BSTEventSource_Notify_38(callResult351, reinterpret_cast<uintptr_t>(&localState1));
    const uint64_t value531 = localState1.value4;
    if (value531 == 0) {
        return callResult481;
    } else {
        const uint32_t atomicValue631 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value531)->value));
        if (atomicValue631 != 0) {
            return callResult481;
        } else {
            const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value531);
            const uint64_t callResult771 = reinterpret_cast<DispatchInterface140437290_4d*>(value531)->Invoke(1);
            return callResult771;
        }
    }
}
}   // namespace f4m_140437290

// @f4 0x1404372e0
// TESObjectREFR_Events::RegisterForSceneAction   tesobjectrefr_events.cpp:1343
namespace f4m_1404372f0 {
struct Object;
struct Owner;
Owner* QSource_52(Object* object);
void BSTEventSource_RegisterSink_49(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForSceneAction(Object* object)
{
    BSTEventSource_RegisterSink_49(QSource_52(object), object);
}
}   // namespace f4m_1404372f0

// @f4 0x140437310
// TESObjectREFR_Events::UnregisterForSceneAction   tesobjectrefr_events.cpp:1350
namespace f4m_140437320 {
struct Object;
struct Owner;
Owner* QSource_52(Object* object);
void BSTEventSource_UnregisterSink_52(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForSceneAction(Object* object)
{
    BSTEventSource_UnregisterSink_52(QSource_52(object), object);
}
}   // namespace f4m_140437320

// @f4 0x140437340
// TESObjectREFR_Events::SendSceneAction   tesobjectrefr_events.cpp:1363
namespace f4m_140437350 {
uint64_t QSource_52(uint64_t);
uint64_t BSTEventSource_Notify_39(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140437350_60 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t TESObjectREFR_Events_SendSceneAction(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
        uint32_t value3;
        uint32_t value4;
        uint16_t value5;
        uint64_t value6;
    };
    LocalHelperState1 localState1;
    localState1.value1 = static_cast<uint32_t>(arg1);
    localState1.value2 = static_cast<uint32_t>(arg2);
    localState1.value5 = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg5)));
    localState1.value3 = static_cast<uint32_t>(arg3);
    const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg6);
    localState1.value4 = static_cast<uint32_t>(arg4);
    localState1.value6 = value321;
    if (!(value321 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value321)->value);
    }
    const uint64_t callResult541 = QSource_52(value321);
    const uint64_t callResult671 = BSTEventSource_Notify_39(callResult541, reinterpret_cast<uintptr_t>(&localState1));
    const uint64_t value721 = localState1.value6;
    if (value721 == 0) {
        return callResult671;
    } else {
        const uint32_t atomicValue821 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value721)->value));
        if (atomicValue821 != 0) {
            return callResult671;
        } else {
            const uint64_t value881 = *reinterpret_cast<const uint64_t*>(value721);
            const uint64_t callResult961 = reinterpret_cast<DispatchInterface140437350_60*>(value721)->Invoke(1);
            return callResult961;
        }
    }
}
}   // namespace f4m_140437350

// @f4 0x1404373b0
// TESObjectREFR_Events::RegisterForScenePhase   tesobjectrefr_events.cpp:1370
namespace f4m_1404373c0 {
struct Object;
struct Owner;
Owner* QSource_53(Object* object);
void BSTEventSource_RegisterSink_50(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForScenePhase(Object* object)
{
    BSTEventSource_RegisterSink_50(QSource_53(object), object);
}
}   // namespace f4m_1404373c0

// @f4 0x1404373e0
// TESObjectREFR_Events::UnregisterForScenePhase   tesobjectrefr_events.cpp:1377
namespace f4m_1404373f0 {
struct Object;
struct Owner;
Owner* QSource_53(Object* object);
void BSTEventSource_UnregisterSink_53(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForScenePhase(Object* object)
{
    BSTEventSource_UnregisterSink_53(QSource_53(object), object);
}
}   // namespace f4m_1404373f0

// @f4 0x140437410
// TESObjectREFR_Events::SendScenePhase   tesobjectrefr_events.cpp:1389
namespace f4m_140437420 {
// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_140437420
{
    virtual void DeleteThis(uint32_t flags); // slot 0, deleting destructor

    volatile long refCount; // 0x08
};

// src: modding community (NiPointer)
struct NiPointer_140437420
{
    NiPointer_140437420(const NiPointer_140437420& other) : object(other.object)
    {
        if (object)
        {
            _InterlockedIncrement(&object->refCount);
        }
    }
    ~NiPointer_140437420()
    {
        NiRefObject_140437420* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0)
        {
            released->DeleteThis(1);
        }
    }

    NiRefObject_140437420* object;
};

// The event sent to the handlers.
struct Event_140437420
{
    Event_140437420(uint32_t a, uint32_t b, uint32_t c, uint16_t d, const NiPointer_140437420& e) : a(a), b(b), c(c), d(d), e(e) {}

    uint32_t            a; // 0x00
    uint32_t            b; // 0x04
    uint32_t            c; // 0x08
    uint16_t            d; // 0x0C
    NiPointer_140437420 e; // 0x10
};

struct Dispatcher_140437420
{
    void BSTEventSource_Notify_40(const Event_140437420* event) throw(); // sends the event
};

Dispatcher_140437420* QSource_53() throw(); // the dispatcher

// Sends the event built from the arguments.
void TESObjectREFR_Events_SendScenePhase(uint32_t a, uint32_t b, uint32_t c, uint16_t d, const NiPointer_140437420& e)
{
    Event_140437420 event(a, b, c, d, e);
    QSource_53()->BSTEventSource_Notify_40(&event);
}
}   // namespace f4m_140437420

// @f4 0x140437480
// TESObjectREFR_Events::RegisterForSellEvent   tesobjectrefr_events.cpp:1396
namespace f4m_140437490 {
struct Object;
struct Owner;
Owner* QSource_54(Object* object);
void BSTEventSource_RegisterSink_51(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForSellEvent(Object* object)
{
    BSTEventSource_RegisterSink_51(QSource_54(object), object);
}
}   // namespace f4m_140437490

// @f4 0x1404374b0
// TESObjectREFR_Events::UnregisterForSellEvent   tesobjectrefr_events.cpp:1403
namespace f4m_1404374c0 {
struct Object;
struct Owner;
Owner* QSource_54(Object* object);
void BSTEventSource_UnregisterSink_54(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForSellEvent(Object* object)
{
    BSTEventSource_UnregisterSink_54(QSource_54(object), object);
}
}   // namespace f4m_1404374c0

// @f4 0x1404374e0
// TESObjectREFR_Events::SendSellEvent   tesobjectrefr_events.cpp:1412
namespace f4m_1404374f0 {
extern "C" void* QSource_54();
extern "C" void BSTEventSource_Notify_41(void* self, void* arg);

struct Cls_1404374f0 {
    void* unk00;
};

struct RefCounted_1404374f0 {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct DecRef_1404374f0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Arg_1404374f0 {
    void* ptr;
    uint32_t unk08;
    uint16_t unk0c;
};

extern "C" void TESObjectREFR_Events_SendSellEvent(Cls_1404374f0* self, uint32_t a2, uint16_t a3)
{
    void* rax = self->unk00;
    Arg_1404374f0 arg;
    arg.ptr = rax;
    if (rax != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted_1404374f0*>(rax)->refCount);
    }
    arg.ptr = rax;
    arg.unk08 = a2;
    arg.unk0c = a3;
    void* r = QSource_54();
    BSTEventSource_Notify_41(r, &arg);
    void* rcx = arg.ptr;
    if (rcx != nullptr) {
        DecRef_1404374f0* rc = reinterpret_cast<DecRef_1404374f0*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace f4m_1404374f0

// @f4 0x140437550
// TESObjectREFR_Events::RegisterForSleepStartEvent   tesobjectrefr_events.cpp:1419
namespace f4m_140437560 {
struct Object;
struct Owner;
Owner* QSource_55(Object* object);
void BSTEventSource_RegisterSink_52(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForSleepStartEvent(Object* object)
{
    BSTEventSource_RegisterSink_52(QSource_55(object), object);
}
}   // namespace f4m_140437560

// @f4 0x140437580
// TESObjectREFR_Events::UnregisterForSleepStartEvent   tesobjectrefr_events.cpp:1426
namespace f4m_140437590 {
struct Object;
struct Owner;
Owner* QSource_55(Object* object);
void BSTEventSource_UnregisterSink_55(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForSleepStartEvent(Object* object)
{
    BSTEventSource_UnregisterSink_55(QSource_55(object), object);
}
}   // namespace f4m_140437590

// @f4 0x1404375b0
// TESObjectREFR_Events::SendSleepStartEvent   tesobjectrefr_events.cpp:1434
namespace f4m_1404375c0 {
struct RefCount_1404362d0 {
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long count;
};

class TESObjectREFR {
public:
    char pad[0x20];
    RefCount_1404362d0 handle;
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(0) {}
    NiPointer(const NiPointer& o) throw() : m_pObject(o.m_pObject)
    {
        T* p = o.m_pObject;
        if (p) _InterlockedIncrement(&p->handle.count);
        m_pObject = p;
    }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            RefCount_1404362d0* c = &m_pObject->handle;
            if (((_InterlockedExchangeAdd(&c->count, -1) - 1) & 0x3ff) == 0)
                c->DeleteThis();
        }
    }
    T* m_pObject;
};

struct TESSleepStartEvent {
    TESSleepStartEvent(float start, float end, NiPointer<TESObjectREFR> bed) throw()
        : fStartTime(start), fDesiredEndTime(end), spBed(bed) {}
    float fStartTime;
    float fDesiredEndTime;
    NiPointer<TESObjectREFR> spBed;
};

template <class T> class BSTEventSource {
public:
    void Notify(const T& evn) throw();
};

BSTEventSource<TESSleepStartEvent>* QSource_55() throw();

namespace TESObjectREFR_Events {
// src: PC_PDB_2019 0x1404375c0
void SendSleepStartEvent(float afStartTime, float afDesiredEndTime, const NiPointer<TESObjectREFR>& aBed);
}

void TESObjectREFR_Events::SendSleepStartEvent(float afStartTime, float afDesiredEndTime, const NiPointer<TESObjectREFR>& aBed)
{
    TESSleepStartEvent evn(afStartTime, afDesiredEndTime, aBed);
    QSource_55()->Notify(evn);
}
}   // namespace f4m_1404375c0

// @f4 0x140437650
// TESObjectREFR_Events::RegisterForSleepStopEvent   tesobjectrefr_events.cpp:1441
namespace f4m_140437660 {
struct Object;
struct Owner;
Owner* QSource_56(Object* object);
void BSTEventSource_RegisterSink_53(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForSleepStopEvent(Object* object)
{
    BSTEventSource_RegisterSink_53(QSource_56(object), object);
}
}   // namespace f4m_140437660

// @f4 0x140437680
// TESObjectREFR_Events::UnregisterForSleepStopEvent   tesobjectrefr_events.cpp:1448
namespace f4m_140437690 {
struct Object;
struct Owner;
Owner* QSource_56(Object* object);
void BSTEventSource_UnregisterSink_56(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForSleepStopEvent(Object* object)
{
    BSTEventSource_UnregisterSink_56(QSource_56(object), object);
}
}   // namespace f4m_140437690

// @f4 0x1404376b0
// TESObjectREFR_Events::SendSleepStopEvent   tesobjectrefr_events.cpp:1456
namespace f4m_1404376c0 {
struct Object_1404376c0;
struct Object2_1404376c0;
struct Object3_1404376c0;
struct Object4_1404376c0;
struct Object5_1404376c0;

struct Object_1404376c0
{
    Object2_1404376c0* m0; 
};

struct Object2_1404376c0
{
    uint8_t pad0[0x20];
    unsigned char m20; 
    uint8_t pad21[0x7];
    int m28; 
};

struct Object3_1404376c0
{
    virtual void unk0();
    virtual void* unk8(Object_1404376c0*);
    int m8; 
};

struct Object4_1404376c0
{
    uint8_t pad0[0x20];
    unsigned char m20; 
};

struct Object5_1404376c0
{
    virtual void unk0();
    virtual void* unk8();
    int m8; 
};

struct StackObj20_1404376c0
{
    unsigned char m0; 
    uint8_t pad1[0x7];
    Object4_1404376c0* m8; 
};


void* QSource_56();
void* BSTEventSource_Notify_42(void*, void*);

void TESObjectREFR_Events_SendSleepStopEvent(unsigned char apArg1, Object_1404376c0* apArg2)
{
    StackObj20_1404376c0 tmp;
    Object2_1404376c0* value2 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        void* value = apArg2->m0;
        _InterlockedIncrement((long*)&apArg2->m0->m28);
        value2 = (Object2_1404376c0*)value;
    }
    tmp.m0 = apArg1;
    tmp.m8 = (Object4_1404376c0*)value2;
    if (value2 != 0)
    {
        _InterlockedIncrement((long*)&value2->m28);
    }
    tmp.m8 = (Object4_1404376c0*)value2;
    if (value2 != 0)
    {
        Object3_1404376c0* sub = (Object3_1404376c0*)&value2->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->unk8(apArg2);
        }
    }
    void* result3 = QSource_56();
    BSTEventSource_Notify_42(result3, &tmp);
    int value11 = -1;
    if (tmp.m8 != 0)
    {
        Object5_1404376c0* sub2 = (Object5_1404376c0*)&tmp.m8->m20;
        value11 = _InterlockedExchangeAdd((long*)&sub2->m8, value11) - 1;
        if ((value11 & 0x3ff) == 0)
        {
            sub2->unk8();
        }
    }
}
}   // namespace f4m_1404376c0

// @f4 0x140437740
// TESObjectREFR_Events::RegisterForSpellCast   tesobjectrefr_events.cpp:1463
namespace f4m_140437750 {
struct Object;
struct Owner;
Owner* QSource_57(Object* object);
void BSTEventSource_RegisterSink_54(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForSpellCast(Object* object)
{
    BSTEventSource_RegisterSink_54(QSource_57(object), object);
}
}   // namespace f4m_140437750

// @f4 0x140437770
// TESObjectREFR_Events::UnregisterForSpellCast   tesobjectrefr_events.cpp:1470
namespace f4m_140437780 {
struct Object;
struct Owner;
Owner* QSource_57(Object* object);
void BSTEventSource_UnregisterSink_57(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForSpellCast(Object* object)
{
    BSTEventSource_UnregisterSink_57(QSource_57(object), object);
}
}   // namespace f4m_140437780

// @f4 0x1404377a0
// TESObjectREFR_Events::SendSpellCast   tesobjectrefr_events.cpp:1478
namespace f4m_1404377b0 {
extern "C" void* QSource_57();
extern "C" void BSTEventSource_Notify_43(void* self, void* arg);

struct Cls_140437a20 {
    void* unk00;
};

struct RefCountedInc_140437a20 {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct RefCountedDec_140437a20 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Arg_140437a20 {
    void* ptr;
    uint32_t unk08;
};

extern "C" void TESObjectREFR_Events_SendSpellCast(Cls_140437a20* self, uint32_t value)
{
    Arg_140437a20 arg;
    void* rax = self->unk00;
    arg.ptr = rax;
    if (rax != nullptr) {
        RefCountedInc_140437a20* rc0 = reinterpret_cast<RefCountedInc_140437a20*>(rax);
        _InterlockedIncrement(&rc0->refCount);
    }
    arg.ptr = rax;
    arg.unk08 = value;
    void* result = QSource_57();
    BSTEventSource_Notify_43(result, &arg);
    void* rcx = arg.ptr;
    if (rcx != nullptr) {
        RefCountedDec_140437a20* rc = reinterpret_cast<RefCountedDec_140437a20*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace f4m_1404377b0

// @f4 0x140437800
// TESObjectREFR_Events::RegisterForTopicInfo   tesobjectrefr_events.cpp:1485
namespace f4m_140437810 {
struct Object;
struct Owner;
Owner* QSource_58(Object* object);
void BSTEventSource_RegisterSink_55(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTopicInfo(Object* object)
{
    BSTEventSource_RegisterSink_55(QSource_58(object), object);
}
}   // namespace f4m_140437810

// @f4 0x140437830
// TESObjectREFR_Events::UnregisterForTopicInfo   tesobjectrefr_events.cpp:1492
namespace f4m_140437840 {
struct Object;
struct Owner;
Owner* QSource_58(Object* object);
void BSTEventSource_UnregisterSink_58(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTopicInfo(Object* object)
{
    BSTEventSource_UnregisterSink_58(QSource_58(object), object);
}
}   // namespace f4m_140437840

// @f4 0x140437860
// TESObjectREFR_Events::SendTopicInfo   tesobjectrefr_events.cpp:1504
namespace f4m_140437870 {
// A reference header reached through a sub-object at +0x20 of the owning
// object; the count is eight bytes in and slot 1 of its vtable destroys it.
struct AssetRef
{
    virtual void Slot0();
    virtual void Release();          // slot 1
    volatile long m_iCount;          // +0x08
};

struct Asset
{
    uint8_t m_auGap00[0x20];
    AssetRef m_ref;                  // +0x20
};

struct Reference
{
    virtual void DeleteThis(uint32_t uiFlags);  // slot 0
    volatile long m_lRefCount;       // +0x08
};

// The payload handed to the task dispatcher.
struct TaskParams
{
    Asset*     m_pAsset;             // +0x00
    Reference* m_pRef;               // +0x08
    int32_t    m_iFirst;             // +0x10
    int32_t    m_iSecond;            // +0x14
    uint16_t   m_usThird;            // +0x18
};

extern "C" void* QSource_58();
extern "C" void BSTEventSource_Notify_44(void* pTable, TaskParams* pParams);

// src: reasoned name — builds the task payload from the caller's arguments and
// hands it to the task table.
void TESObjectREFR_Events_SendTopicInfo(int32_t iFirst, Asset** ppAsset, int32_t iSecond, uint16_t usThird,
                   Reference** ppRef)
{
    TaskParams params;

    Asset* pAsset = *ppAsset;
    params.m_pAsset = pAsset;
    if (pAsset)
        _InterlockedIncrement(&pAsset->m_ref.m_iCount);
    params.m_pAsset = pAsset;

    params.m_pRef = *ppRef;
    if (params.m_pRef)
        _InterlockedIncrement(&params.m_pRef->m_lRefCount);

    params.m_iFirst = iFirst;
    params.m_iSecond = iSecond;
    params.m_usThird = usThird;

    BSTEventSource_Notify_44(QSource_58(), &params);

    if (params.m_pRef)
    {
        Reference* pRef = params.m_pRef;
        if (_InterlockedDecrement(&pRef->m_lRefCount) == 0)
            pRef->DeleteThis(1);
    }

    if (params.m_pAsset)
    {
        AssetRef* pRef = &params.m_pAsset->m_ref;
        if ((_InterlockedDecrement(&pRef->m_iCount) & 0x3ff) == 0)
            pRef->Release();
    }
}
}   // namespace f4m_140437870

// @f4 0x140437900
// TESObjectREFR_Events::RegisterForTrackedStatsEvent   tesobjectrefr_events.cpp:1511
namespace f4m_140437910 {
struct Object;
struct Owner;
Owner* QSource_59(Object* object);
void BSTEventSource_RegisterSink_56(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTrackedStatsEvent(Object* object)
{
    BSTEventSource_RegisterSink_56(QSource_59(object), object);
}
}   // namespace f4m_140437910

// @f4 0x140437930
// TESObjectREFR_Events::UnregisterForTrackedStatsEvent   tesobjectrefr_events.cpp:1518
namespace f4m_140437940 {
struct Object;
struct Owner;
Owner* QSource_59(Object* object);
void BSTEventSource_UnregisterSink_59(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTrackedStatsEvent(Object* object)
{
    BSTEventSource_UnregisterSink_59(QSource_59(object), object);
}
}   // namespace f4m_140437940

// @f4 0x140437960
// TESObjectREFR_Events::SendTrackedStatsEvent   tesobjectrefr_events.cpp:1526
namespace f4m_140437970 {
extern "C" void BSFixedString_ctor_2(void* self, void* src);
extern "C" void* QSource_59();
extern "C" void BSTEventSource_Notify_45(void* self, void* item);
extern "C" void BSFixedString_dtor(void* self);

extern "C" void TESObjectREFR_Events_SendTrackedStatsEvent(void* src, uint32_t value)
{
    uint8_t local[0x10];
    BSFixedString_ctor_2(local, src);
    *reinterpret_cast<uint32_t*>(local + 8) = value;
    void* obj = QSource_59();
    BSTEventSource_Notify_45(obj, local);
    BSFixedString_dtor(local);
}
}   // namespace f4m_140437970

// @f4 0x1404379b0
// TESObjectREFR_Events::RegisterForTranslationEvent   tesobjectrefr_events.cpp:1533
namespace f4m_1404379c0 {
struct Object;
struct Owner;
Owner* QSource_60(Object* object);
void BSTEventSource_RegisterSink_57(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTranslationEvent(Object* object)
{
    BSTEventSource_RegisterSink_57(QSource_60(object), object);
}
}   // namespace f4m_1404379c0

// @f4 0x1404379e0
// TESObjectREFR_Events::UnregisterForTranslationEvent   tesobjectrefr_events.cpp:1540
namespace f4m_1404379f0 {
struct Object;
struct Owner;
Owner* QSource_60(Object* object);
void BSTEventSource_UnregisterSink_60(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTranslationEvent(Object* object)
{
    BSTEventSource_UnregisterSink_60(QSource_60(object), object);
}
}   // namespace f4m_1404379f0

// @f4 0x140437a10
// TESObjectREFR_Events::SendTranslationEvent   tesobjectrefr_events.cpp:1548
namespace f4m_140437a20 {
extern "C" void* QSource_60();
extern "C" void BSTEventSource_Notify_46(void* self, void* arg);

struct Cls_140437a20 {
    void* unk00;
};

struct RefCountedInc_140437a20 {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct RefCountedDec_140437a20 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Arg_140437a20 {
    void* ptr;
    uint32_t unk08;
};

extern "C" void TESObjectREFR_Events_SendTranslationEvent(Cls_140437a20* self, uint32_t value)
{
    Arg_140437a20 arg;
    void* rax = self->unk00;
    arg.ptr = rax;
    if (rax != nullptr) {
        RefCountedInc_140437a20* rc0 = reinterpret_cast<RefCountedInc_140437a20*>(rax);
        _InterlockedIncrement(&rc0->refCount);
    }
    arg.ptr = rax;
    arg.unk08 = value;
    void* result = QSource_60();
    BSTEventSource_Notify_46(result, &arg);
    void* rcx = arg.ptr;
    if (rcx != nullptr) {
        RefCountedDec_140437a20* rc = reinterpret_cast<RefCountedDec_140437a20*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace f4m_140437a20

// @f4 0x140437a70
// TESObjectREFR_Events::RegisterForTrapHit   tesobjectrefr_events.cpp:1555
namespace f4m_140437a80 {
struct Object;
struct Owner;
Owner* QSource_61(Object* object);
void BSTEventSource_RegisterSink_58(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTrapHit(Object* object)
{
    BSTEventSource_RegisterSink_58(QSource_61(object), object);
}
}   // namespace f4m_140437a80

// @f4 0x140437aa0
// TESObjectREFR_Events::UnregisterForTrapHit   tesobjectrefr_events.cpp:1562
namespace f4m_140437ab0 {
struct Object;
struct Owner;
Owner* QSource_61(Object* object);
void BSTEventSource_UnregisterSink_61(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTrapHit(Object* object)
{
    BSTEventSource_UnregisterSink_61(QSource_61(object), object);
}
}   // namespace f4m_140437ab0

// @f4 0x140437ad0
// TESObjectREFR_Events::SendTrapHit   tesobjectrefr_events.cpp:1583
namespace f4m_140437ae0 {
// TESObjectREFR_Events_SendTrapHit: builds an event from the two references, the two positions and the extra
// values, sends it through the event source, then drops the references it took.

class HandleRefCounted
{
public:
    virtual ~HandleRefCounted();
    virtual void DeleteThis();

    volatile long refCountAndFlags;
};

class RefObjectBase
{
public:
    virtual ~RefObjectBase();

    unsigned char pad08[0x18];
};

class EventRef : public RefObjectBase, public HandleRefCounted
{
};

class EventRefPtr
{
public:
    EventRefPtr(const EventRefPtr& a_rhs) throw() : object(a_rhs.object)
    {
        Attach(a_rhs.object);
    }

    void Attach(EventRef* a_object) throw()
    {
        if (a_object) {
            _InterlockedIncrement(&static_cast<HandleRefCounted*>(a_object)->refCountAndFlags);
        }
        object = a_object;
    }

    ~EventRefPtr() throw()
    {
        if (object) {
            HandleRefCounted* counted = object;
            if ((_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
                counted->DeleteThis();
            }
        }
    }

    EventRef* object;
};

struct EventPosition
{
    EventPosition(const EventPosition& a_rhs) throw() : value(a_rhs.value) {}

    __m128 value;
};

struct RefPairEvent
{
    RefPairEvent(const EventRefPtr& a_first, const EventRefPtr& a_second, unsigned int a_type,
                 const EventPosition& a_from, const EventPosition& a_to, unsigned int a_value1,
                 bool a_flag, unsigned int a_value2) throw() :
        first(a_first),
        second(a_second),
        type(a_type),
        from(a_from),
        to(a_to),
        value1(a_value1),
        value2(a_value2),
        flag(a_flag)
    {
    }

    EventRefPtr first;
    EventRefPtr second;
    unsigned int type;
    EventPosition from;
    EventPosition to;
    unsigned int value1;
    unsigned int value2;
    bool flag;
};

struct RefPairEventSource;

RefPairEventSource* QSource_61() throw();
void BSTEventSource_Notify_47(RefPairEventSource* a_source, RefPairEvent* a_event) throw();

void TESObjectREFR_Events_SendTrapHit(unsigned int a_type, const EventRefPtr& a_first, const EventRefPtr& a_second,
                   const EventPosition& a_from, const EventPosition& a_to, unsigned int a_value1,
                   bool a_flag, unsigned int a_value2)
{
    RefPairEvent event(a_first, a_second, a_type, a_from, a_to, a_value1, a_flag, a_value2);
    BSTEventSource_Notify_47(QSource_61(), &event);
}
}   // namespace f4m_140437ae0

// @f4 0x140437bb0
// TESObjectREFR_Events::RegisterForTrigger   tesobjectrefr_events.cpp:1590
namespace f4m_140437bc0 {
struct Object;
struct Owner;
Owner* QSource_62(Object* object);
void BSTEventSource_RegisterSink_59(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTrigger(Object* object)
{
    BSTEventSource_RegisterSink_59(QSource_62(object), object);
}
}   // namespace f4m_140437bc0

// @f4 0x140437be0
// TESObjectREFR_Events::UnregisterForTrigger   tesobjectrefr_events.cpp:1597
namespace f4m_140437bf0 {
struct Object;
struct Owner;
Owner* QSource_62(Object* object);
void BSTEventSource_UnregisterSink_62(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTrigger(Object* object)
{
    BSTEventSource_UnregisterSink_62(QSource_62(object), object);
}
}   // namespace f4m_140437bf0

// @f4 0x140437c10
// TESObjectREFR_Events::SendTrigger   tesobjectrefr_events.cpp:1605
namespace f4m_140437c20 {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct RefCounted
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

void RefCounted::Destroy()
{
}

void RefCounted::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct SharedThing
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    RefCounted ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(SharedThing* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        SharedThing* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    SharedThing* ptr;
};

void* QSource_62(SmartPointer& a, SmartPointer& b);
void BSTEventSource_Notify_48(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void TESObjectREFR_Events_SendTrigger(SmartPointer& a, SmartPointer& b)
{
    SmartPointer pair[2] = { a, b };
    BSTEventSource_Notify_48(QSource_62(a, b), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace f4m_140437c20

// @f4 0x140437cb0
// TESObjectREFR_Events::RegisterForTriggerEnter   tesobjectrefr_events.cpp:1612
namespace f4m_140437cc0 {
struct Object;
struct Owner;
Owner* QSource_63(Object* object);
void BSTEventSource_RegisterSink_60(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTriggerEnter(Object* object)
{
    BSTEventSource_RegisterSink_60(QSource_63(object), object);
}
}   // namespace f4m_140437cc0

// @f4 0x140437ce0
// TESObjectREFR_Events::UnregisterForTriggerEnter   tesobjectrefr_events.cpp:1619
namespace f4m_140437cf0 {
struct Object;
struct Owner;
Owner* QSource_63(Object* object);
void BSTEventSource_UnregisterSink_63(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTriggerEnter(Object* object)
{
    BSTEventSource_UnregisterSink_63(QSource_63(object), object);
}
}   // namespace f4m_140437cf0

// @f4 0x140437d10
// TESObjectREFR_Events::SendTriggerEnter   tesobjectrefr_events.cpp:1627
namespace f4m_140437d20 {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct RefCounted
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

void RefCounted::Destroy()
{
}

void RefCounted::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct SharedThing
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    RefCounted ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(SharedThing* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        SharedThing* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    SharedThing* ptr;
};

void* QSource_63(SmartPointer& a, SmartPointer& b);
void BSTEventSource_Notify_49(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void TESObjectREFR_Events_SendTriggerEnter(SmartPointer& a, SmartPointer& b)
{
    SmartPointer pair[2] = { a, b };
    BSTEventSource_Notify_49(QSource_63(a, b), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace f4m_140437d20

// @f4 0x140437db0
// TESObjectREFR_Events::RegisterForTriggerLeave   tesobjectrefr_events.cpp:1634
namespace f4m_140437dc0 {
struct Object;
struct Owner;
Owner* QSource_64(Object* object);
void BSTEventSource_RegisterSink_61(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForTriggerLeave(Object* object)
{
    BSTEventSource_RegisterSink_61(QSource_64(object), object);
}
}   // namespace f4m_140437dc0

// @f4 0x140437de0
// TESObjectREFR_Events::UnregisterForTriggerLeave   tesobjectrefr_events.cpp:1641
namespace f4m_140437df0 {
struct Object;
struct Owner;
Owner* QSource_64(Object* object);
void BSTEventSource_UnregisterSink_64(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForTriggerLeave(Object* object)
{
    BSTEventSource_UnregisterSink_64(QSource_64(object), object);
}
}   // namespace f4m_140437df0

// @f4 0x140437e10
// TESObjectREFR_Events::SendTriggerLeave   tesobjectrefr_events.cpp:1649
namespace f4m_140437e20 {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct RefCounted
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

void RefCounted::Destroy()
{
}

void RefCounted::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct SharedThing
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    RefCounted ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(SharedThing* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        SharedThing* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    SharedThing* ptr;
};

void* QSource_64(SmartPointer& a, SmartPointer& b);
void BSTEventSource_Notify_50(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void TESObjectREFR_Events_SendTriggerLeave(SmartPointer& a, SmartPointer& b)
{
    SmartPointer pair[2] = { a, b };
    BSTEventSource_Notify_50(QSource_64(a, b), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace f4m_140437e20

// @f4 0x140437eb0
// TESObjectREFR_Events::RegisterForUniqueIDChange   tesobjectrefr_events.cpp:1656
namespace f4m_140437ec0 {
struct Object;
struct Owner;
Owner* QSource_65(Object* object);
void BSTEventSource_RegisterSink_62(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForUniqueIDChange(Object* object)
{
    BSTEventSource_RegisterSink_62(QSource_65(object), object);
}
}   // namespace f4m_140437ec0

// @f4 0x140437ee0
// TESObjectREFR_Events::UnregisterForUniqueIDChange   tesobjectrefr_events.cpp:1663
namespace f4m_140437ef0 {
struct Object;
struct Owner;
Owner* QSource_65(Object* object);
void BSTEventSource_UnregisterSink_65(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForUniqueIDChange(Object* object)
{
    BSTEventSource_UnregisterSink_65(QSource_65(object), object);
}
}   // namespace f4m_140437ef0

// @f4 0x140437f10
// TESObjectREFR_Events::SendUniqueIDChange   tesobjectrefr_events.cpp:1674
namespace f4m_140437f20 {
extern "C" void* QSource_65();
extern "C" void BSTEventSource_Notify_51(void* self, void* params);

extern "C" void TESObjectREFR_Events_SendUniqueIDChange(uint16_t a, uint32_t b, uint16_t c, uint32_t d, uint32_t e)
{
    struct Params {
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        uint16_t unk0c;
        uint16_t unk0e;
    };
    Params params;
    params.unk00 = b;
    params.unk04 = d;
    params.unk0c = a;
    params.unk0e = c;
    params.unk08 = e;
    void* obj = QSource_65();
    BSTEventSource_Notify_51(obj, &params);
}
}   // namespace f4m_140437f20

// @f4 0x140437f50
// TESObjectREFR_Events::RegisterForWaitStartEvent   tesobjectrefr_events.cpp:1681
namespace f4m_140437f60 {
struct Object;
struct Owner;
Owner* QSource_66(Object* object);
void BSTEventSource_RegisterSink_63(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForWaitStartEvent(Object* object)
{
    BSTEventSource_RegisterSink_63(QSource_66(object), object);
}
}   // namespace f4m_140437f60

// @f4 0x140437f80
// TESObjectREFR_Events::UnregisterForWaitStartEvent   tesobjectrefr_events.cpp:1688
namespace f4m_140437f90 {
struct Object;
struct Owner;
Owner* QSource_66(Object* object);
void BSTEventSource_UnregisterSink_66(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForWaitStartEvent(Object* object)
{
    BSTEventSource_UnregisterSink_66(QSource_66(object), object);
}
}   // namespace f4m_140437f90

// @f4 0x140437fb0
// TESObjectREFR_Events::SendWaitStartEvent   tesobjectrefr_events.cpp:1696
namespace f4m_140437fc0 {
struct Pair {
  float first;
  float second;
};

void *QSource_66();
void BSTEventSource_Notify_52(void *object, const Pair *pair);

void TESObjectREFR_Events_SendWaitStartEvent(float first, float second) {
  Pair pair = {first, second};
  void *result = QSource_66();
  BSTEventSource_Notify_52(result, &pair);
}
}   // namespace f4m_140437fc0

// @f4 0x140437fe0
// TESObjectREFR_Events::RegisterForWaitStopEvent   tesobjectrefr_events.cpp:1703
namespace f4m_140437ff0 {
struct Object;
struct Owner;
Owner* QSource_67(Object* object);
void BSTEventSource_RegisterSink_64(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForWaitStopEvent(Object* object)
{
    BSTEventSource_RegisterSink_64(QSource_67(object), object);
}
}   // namespace f4m_140437ff0

// @f4 0x140438010
// TESObjectREFR_Events::UnregisterForWaitStopEvent   tesobjectrefr_events.cpp:1710
namespace f4m_140438020 {
struct Object;
struct Owner;
Owner* QSource_67(Object* object);
void BSTEventSource_UnregisterSink_67(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForWaitStopEvent(Object* object)
{
    BSTEventSource_UnregisterSink_67(QSource_67(object), object);
}
}   // namespace f4m_140438020

// @f4 0x140438040
// TESObjectREFR_Events::SendWaitStopEvent   tesobjectrefr_events.cpp:1718
namespace f4m_140438050 {
uint64_t QSource_67();
uint64_t BSTEventSource_Notify_53(uint64_t, uint64_t);

uint64_t TESObjectREFR_Events_SendWaitStopEvent(uint64_t arg1)
{
    uint8_t outputValue1;
    outputValue1 = static_cast<uint8_t>(arg1);
    const uint64_t callResult1 = QSource_67();
    const uint64_t callResult2 = BSTEventSource_Notify_53(callResult1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace f4m_140438050

// @f4 0x140438070
// TESObjectREFR_Events::RegisterForSwitchRaceCompleteEvent   tesobjectrefr_events.cpp:1725
namespace f4m_140438080 {
struct Object;
struct Owner;
Owner* QSource_68(Object* object);
void BSTEventSource_RegisterSink_65(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForSwitchRaceCompleteEvent(Object* object)
{
    BSTEventSource_RegisterSink_65(QSource_68(object), object);
}
}   // namespace f4m_140438080

// @f4 0x1404380a0
// TESObjectREFR_Events::UnregisterForSwitchRaceCompleteEvent   tesobjectrefr_events.cpp:1732
namespace f4m_1404380b0 {
struct Object;
struct Owner;
Owner* QSource_68(Object* object);
void BSTEventSource_UnregisterSink_68(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForSwitchRaceCompleteEvent(Object* object)
{
    BSTEventSource_UnregisterSink_68(QSource_68(object), object);
}
}   // namespace f4m_1404380b0

// @f4 0x140438130
// TESObjectREFR_Events::RegisterForConsciousnessEvent   tesobjectrefr_events.cpp:1746
namespace f4m_140438140 {
struct Object;
struct Owner;
Owner* QSource_69(Object* object);
void BSTEventSource_RegisterSink_66(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForConsciousnessEvent(Object* object)
{
    BSTEventSource_RegisterSink_66(QSource_69(object), object);
}
}   // namespace f4m_140438140

// @f4 0x140438160
// TESObjectREFR_Events::UnregisterForConsciousnessEvent   tesobjectrefr_events.cpp:1753
namespace f4m_140438170 {
struct Object;
struct Owner;
Owner* QSource_69(Object* object);
void BSTEventSource_UnregisterSink_69(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForConsciousnessEvent(Object* object)
{
    BSTEventSource_UnregisterSink_69(QSource_69(object), object);
}
}   // namespace f4m_140438170

// @f4 0x140438190
// TESObjectREFR_Events::SendConsciousnessEvent   tesobjectrefr_events.cpp:1761
namespace f4m_1404381a0 {
struct Object_1404381a0;
struct Object2_1404381a0;
struct Object3_1404381a0;
struct Object4_1404381a0;
struct Object5_1404381a0;

struct Object_1404381a0
{
    Object2_1404381a0* m0; // +0x0
};

struct Object2_1404381a0
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    int m28; // +0x28
};

struct Object3_1404381a0
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4_1404381a0
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};

struct Object5_1404381a0
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};

struct StackObj20_1404381a0
{
    Object3_1404381a0* m0; // +0x0
    unsigned char m8; // +0x8
};


void* QSource_69(unsigned char, Object_1404381a0*);
void* BSTEventSource_Notify_54(void*, void*);

void TESObjectREFR_Events_SendConsciousnessEvent(unsigned char apArg1, Object_1404381a0* apArg2)
{
    StackObj20_1404381a0 tmp;
    tmp.m0 = (Object3_1404381a0*)apArg2->m0;
    void* value2 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg2->m0->m28);
    }
    tmp.m0 = (Object3_1404381a0*)value2;
    tmp.m8 = apArg1;
    void* result = QSource_69(apArg1, apArg2);
    BSTEventSource_Notify_54(result, &tmp);
    if (tmp.m0 != 0)
    {
        Object4_1404381a0* sub = (Object4_1404381a0*)&tmp.m0->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
    }
    if (apArg2->m0 != 0)
    {
        Object5_1404381a0* sub2 = (Object5_1404381a0*)&apArg2->m0->m20;
        if (((_InterlockedExchangeAdd((long*)&sub2->m8, -1) - 1) & 0x3ff) == 0)
        {
            sub2->unk8();
        }
    }
}
}   // namespace f4m_1404381a0

// @f4 0x140438230
// TESObjectREFR_Events::RegisterForLimbCrippleEvent   tesobjectrefr_events.cpp:1768
namespace f4m_140438240 {
struct Object;
struct Owner;
Owner* QSource_70(Object* object);
void BSTEventSource_RegisterSink_67(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForLimbCrippleEvent(Object* object)
{
    BSTEventSource_RegisterSink_67(QSource_70(object), object);
}
}   // namespace f4m_140438240

// @f4 0x140438260
// TESObjectREFR_Events::UnregisterForLimbCrippleEvent   tesobjectrefr_events.cpp:1775
namespace f4m_140438270 {
struct Object;
struct Owner;
Owner* QSource_70(Object* object);
void BSTEventSource_UnregisterSink_70(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForLimbCrippleEvent(Object* object)
{
    BSTEventSource_UnregisterSink_70(QSource_70(object), object);
}
}   // namespace f4m_140438270

// @f4 0x140438290
// TESObjectREFR_Events::SendLimbCrippleEvent   tesobjectrefr_events.cpp:1784
namespace f4m_1404382a0 {
void* QSource_70(void* a, bool b, void** c, bool d);
void BSTEventSource_Notify_55(void* obj, void* args);

void TESObjectREFR_Events_SendLimbCrippleEvent(void* a, bool b, void** c, bool d) {
    struct {
        void* ref;
        void* a;
        bool b;
        bool d;
    } args;

    void* first = *c;
    args.ref = first;
    if (first) {
        _InterlockedIncrement((long*)((char*)first + 0x28));
    }
    args.ref = first;
    args.a = a;
    args.b = b;
    args.d = d;

    void* obj = QSource_70(a, b, c, d);
    BSTEventSource_Notify_55(obj, &args);

    void* ref = args.ref;
    if (ref) {
        void* sub = (char*)ref + 0x20;
        if ((_InterlockedDecrement((long*)((char*)sub + 8)) & 0x3ff) == 0) {
            void** vtbl = *(void***)sub;
            ((void (*)(void*))vtbl[1])(sub);
        }
    }

    void* held = *c;
    if (held) {
        void* sub = (char*)held + 0x20;
        if ((_InterlockedDecrement((long*)((char*)sub + 8)) & 0x3ff) == 0) {
            void** vtbl = *(void***)sub;
            ((void (*)(void*))vtbl[1])(sub);
        }
    }
}
}   // namespace f4m_1404382a0

// @f4 0x140438330
// TESObjectREFR_Events::RegisterForPickNewIdleEvent   tesobjectrefr_events.cpp:1791
namespace f4m_140438340 {
struct Object;
struct Owner;
Owner* QSource_71(Object* object);
void BSTEventSource_RegisterSink_68(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForPickNewIdleEvent(Object* object)
{
    BSTEventSource_RegisterSink_68(QSource_71(object), object);
}
}   // namespace f4m_140438340

// @f4 0x140438360
// TESObjectREFR_Events::UnregisterForPickNewIdleEvent   tesobjectrefr_events.cpp:1798
namespace f4m_140438370 {
struct Object;
struct Owner;
Owner* QSource_71(Object* object);
void BSTEventSource_UnregisterSink_71(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForPickNewIdleEvent(Object* object)
{
    BSTEventSource_UnregisterSink_71(QSource_71(object), object);
}
}   // namespace f4m_140438370

// @f4 0x140438390
// TESObjectREFR_Events::SendPickNewIdleEvent   tesobjectrefr_events.cpp:1805
namespace f4m_1404383a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0;
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28;
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct Event
{
    Object3* actor;
};

extern "C" void* QSource_71(Object* object);
extern "C" void BSTEventSource_Notify_56(void* source, const Event* event);

void TESObjectREFR_Events_SendPickNewIdleEvent(Object* aspActor)
{
    Object2* actor = aspActor->m0;
    Event event;
    event.actor = (Object3*)actor;
    if (actor != 0)
    {
        _InterlockedIncrement((long*)&actor->m28);
    }
    event.actor = (Object3*)actor;
    void* source = QSource_71(aspActor);
    BSTEventSource_Notify_56(source, &event);
    Object3* value = event.actor;
    if (value != 0)
    {
        Object4* sub = (Object4*)((uint8_t*)value + 0x20);
        long oldValue = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((oldValue - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
}
}   // namespace f4m_1404383a0

// @f4 0x1404383f0
// TESObjectREFR_Events::RegisterForOnPCDialogueTarget   tesobjectrefr_events.cpp:1812
namespace f4m_140438400 {
struct Object;
struct Owner;
Owner* QSource_72(Object* object);
void BSTEventSource_RegisterSink_69(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPCDialogueTarget(Object* object)
{
    BSTEventSource_RegisterSink_69(QSource_72(object), object);
}
}   // namespace f4m_140438400

// @f4 0x140438420
// TESObjectREFR_Events::UnregisterForOnPCDialogueTarget   tesobjectrefr_events.cpp:1819
namespace f4m_140438430 {
struct Object;
struct Owner;
Owner* QSource_72(Object* object);
void BSTEventSource_UnregisterSink_72(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPCDialogueTarget(Object* object)
{
    BSTEventSource_UnregisterSink_72(QSource_72(object), object);
}
}   // namespace f4m_140438430

// @f4 0x1404384b0
// TESObjectREFR_Events::RegisterForRadiationDamage   tesobjectrefr_events.cpp:1834
namespace f4m_1404384c0 {
struct Object;
struct Owner;
Owner* QSource_73(Object* object);
void BSTEventSource_RegisterSink_70(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForRadiationDamage(Object* object)
{
    BSTEventSource_RegisterSink_70(QSource_73(object), object);
}
}   // namespace f4m_1404384c0

// @f4 0x1404384e0
// TESObjectREFR_Events::UnregisterForRadiationDamage   tesobjectrefr_events.cpp:1841
namespace f4m_1404384f0 {
struct Object;
struct Owner;
Owner* QSource_73(Object* object);
void BSTEventSource_UnregisterSink_73(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForRadiationDamage(Object* object)
{
    BSTEventSource_UnregisterSink_73(QSource_73(object), object);
}
}   // namespace f4m_1404384f0

// @f4 0x140438510
// TESObjectREFR_Events::SendRadiationDamage   tesobjectrefr_events.cpp:1849
namespace f4m_140438520 {
struct ReferenceState {
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long references;
};

struct ObjectReference {
    unsigned char formState[0x20];
    ReferenceState reference;
};

struct ObjectPtr {
    ObjectReference* object;

    static ObjectReference* Retain(ObjectReference* object)
    {
        if (object)
            _InterlockedIncrement(&object->reference.references);
        return object;
    }

    explicit ObjectPtr(const ObjectPtr& source) : object(source.object)
    {
        object = Retain(object);
    }

    void Release()
    {
        ObjectReference* retained = object;
        if (retained) {
            ReferenceState* state = &retained->reference;
            long remaining = _InterlockedExchangeAdd(&state->references, -1) - 1;
            if (!(remaining & 0x3ff))
                state->DeleteThis();
        }
    }
};

struct UpdateRequest {
    ObjectPtr reference;
    bool enabled;

    UpdateRequest(const ObjectPtr& source, bool value) : reference(source), enabled(value) {}
};

struct UpdateQueue;

extern "C" {
    UpdateQueue* QSource_73(const ObjectPtr*);
    void BSTEventSource_Notify_57(UpdateQueue*, UpdateRequest*);
}

void TESObjectREFR_Events_SendRadiationDamage(const ObjectPtr* reference, bool enabled)
{
    UpdateRequest request(*reference, enabled);
    UpdateQueue* queue = QSource_73(reference);
    BSTEventSource_Notify_57(queue, &request);
    request.reference.Release();
}
}   // namespace f4m_140438520

// @f4 0x140438570
// TESObjectREFR_Events::RegisterForOnPlayerHealTeammate   tesobjectrefr_events.cpp:1856
namespace f4m_140438580 {
struct Object;
struct Owner;
Owner* QSource_74(Object* object);
void BSTEventSource_RegisterSink_71(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerHealTeammate(Object* object)
{
    BSTEventSource_RegisterSink_71(QSource_74(object), object);
}
}   // namespace f4m_140438580

// @f4 0x1404385a0
// TESObjectREFR_Events::UnregisterForOnPlayerHealTeammate   tesobjectrefr_events.cpp:1863
namespace f4m_1404385b0 {
struct Object;
struct Owner;
Owner* QSource_74(Object* object);
void BSTEventSource_UnregisterSink_74(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerHealTeammate(Object* object)
{
    BSTEventSource_UnregisterSink_74(QSource_74(object), object);
}
}   // namespace f4m_1404385b0

// @f4 0x140438630
// TESObjectREFR_Events::RegisterForOnPlayerCompanionDismiss   tesobjectrefr_events.cpp:1877
namespace f4m_140438640 {
struct Object;
struct Owner;
Owner* QSource_75(Object* object);
void BSTEventSource_RegisterSink_72(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerCompanionDismiss(Object* object)
{
    BSTEventSource_RegisterSink_72(QSource_75(object), object);
}
}   // namespace f4m_140438640

// @f4 0x140438660
// TESObjectREFR_Events::UnregisterForOnPlayerCompanionDismiss   tesobjectrefr_events.cpp:1884
namespace f4m_140438670 {
struct Object;
struct Owner;
Owner* QSource_75(Object* object);
void BSTEventSource_UnregisterSink_75(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerCompanionDismiss(Object* object)
{
    BSTEventSource_UnregisterSink_75(QSource_75(object), object);
}
}   // namespace f4m_140438670

// @f4 0x1404386f0
// TESObjectREFR_Events::RegisterForOnPlayerFallLongDistance   tesobjectrefr_events.cpp:1898
namespace f4m_140438700 {
struct Object;
struct Owner;
Owner* QSource_76(Object* object);
void BSTEventSource_RegisterSink_73(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerFallLongDistance(Object* object)
{
    BSTEventSource_RegisterSink_73(QSource_76(object), object);
}
}   // namespace f4m_140438700

// @f4 0x140438720
// TESObjectREFR_Events::UnregisterForOnPlayerFallLongDistance   tesobjectrefr_events.cpp:1905
namespace f4m_140438730 {
struct Object;
struct Owner;
Owner* QSource_76(Object* object);
void BSTEventSource_UnregisterSink_76(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerFallLongDistance(Object* object)
{
    BSTEventSource_UnregisterSink_76(QSource_76(object), object);
}
}   // namespace f4m_140438730

// @f4 0x140438750
// TESObjectREFR_Events::SendOnPlayerFallLongDistance   tesobjectrefr_events.cpp:1911
namespace f4m_140438760 {
uint64_t QSource_76();
uint64_t BSTEventSource_Notify_58(uint64_t, uint64_t);

uint64_t TESObjectREFR_Events_SendOnPlayerFallLongDistance(float arg1)
{
    float outputValue1;
    outputValue1 = arg1;
    const uint64_t callResult1 = QSource_76();
    const uint64_t callResult2 = BSTEventSource_Notify_58(callResult1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace f4m_140438760

// @f4 0x140438780
// TESObjectREFR_Events::RegisterForOnPlayerModArmorWeapon   tesobjectrefr_events.cpp:1918
namespace f4m_140438790 {
struct Object;
struct Owner;
Owner* QSource_77(Object* object);
void BSTEventSource_RegisterSink_74(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerModArmorWeapon(Object* object)
{
    BSTEventSource_RegisterSink_74(QSource_77(object), object);
}
}   // namespace f4m_140438790

// @f4 0x1404387b0
// TESObjectREFR_Events::UnregisterForOnPlayerModArmorWeapon   tesobjectrefr_events.cpp:1925
namespace f4m_1404387c0 {
struct Object;
struct Owner;
Owner* QSource_77(Object* object);
void BSTEventSource_UnregisterSink_77(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerModArmorWeapon(Object* object)
{
    BSTEventSource_UnregisterSink_77(QSource_77(object), object);
}
}   // namespace f4m_1404387c0

// @f4 0x1404387e0
// TESObjectREFR_Events::SendOnPlayerModArmorWeapon   tesobjectrefr_events.cpp:1933
namespace f4m_1404387f0 {
uint64_t QSource_77();
void BSTEventSource_Notify_59(uint64_t object, uint64_t* values);

void TESObjectREFR_Events_SendOnPlayerModArmorWeapon(uint64_t first, uint64_t second)
{
    uint64_t values[2] = { first, second };
    uint64_t object = QSource_77();
    BSTEventSource_Notify_59(object, values);
}
}   // namespace f4m_1404387f0

// @f4 0x140438810
// TESObjectREFR_Events::RegisterForOnPlayerCreateRobot   tesobjectrefr_events.cpp:1940
namespace f4m_140438820 {
struct Object;
struct Owner;
Owner* QSource_78(Object* object);
void BSTEventSource_RegisterSink_75(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerCreateRobot(Object* object)
{
    BSTEventSource_RegisterSink_75(QSource_78(object), object);
}
}   // namespace f4m_140438820

// @f4 0x140438840
// TESObjectREFR_Events::UnregisterForOnPlayerCreateRobot   tesobjectrefr_events.cpp:1947
namespace f4m_140438850 {
struct Object;
struct Owner;
Owner* QSource_78(Object* object);
void BSTEventSource_UnregisterSink_78(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerCreateRobot(Object* object)
{
    BSTEventSource_UnregisterSink_78(QSource_78(object), object);
}
}   // namespace f4m_140438850

// @f4 0x1404388d0
// TESObjectREFR_Events::RegisterForOnPlayerModRobot   tesobjectrefr_events.cpp:1961
namespace f4m_1404388e0 {
struct Object;
struct Owner;
Owner* QSource_79(Object* object);
void BSTEventSource_RegisterSink_76(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerModRobot(Object* object)
{
    BSTEventSource_RegisterSink_76(QSource_79(object), object);
}
}   // namespace f4m_1404388e0

// @f4 0x140438900
// TESObjectREFR_Events::UnregisterForOnPlayerModRobot   tesobjectrefr_events.cpp:1968
namespace f4m_140438910 {
struct Object;
struct Owner;
Owner* QSource_79(Object* object);
void BSTEventSource_UnregisterSink_79(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerModRobot(Object* object)
{
    BSTEventSource_UnregisterSink_79(QSource_79(object), object);
}
}   // namespace f4m_140438910

// @f4 0x140438930
// TESObjectREFR_Events::SendOnPlayerModRobot   tesobjectrefr_events.cpp:1976
namespace f4m_140438940 {
// Queues a {reference, value} message with the manager from QSource_79 (BSTEventSource_Notify_60), keeping a handle
// reference on the object for the message's lifetime. Real name unknown.

// src: RTTI (BSHandleRefObject: NiRefObject with the handle count in the upper bits of the refcount)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;   // 08
};

class TESObjectREFR
{
public:
    char unk00[0x20];
    BSHandleRefObject handleRefObject;   // 20
};

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& rhs) : object(rhs.object) { Attach(object); }
    void Attach(T* p) throw()
    {
        if (p)
            p->handleRefObject.IncRefCount();
        object = p;
    }
    ~NiPointer() throw()
    {
        if (object)
            object->handleRefObject.DecRefCount();
    }

    T* object;
};

struct RefMessage
{
    RefMessage(const NiPointer<TESObjectREFR>& ref, uint64_t value) : ref(ref), value(value) {}

    NiPointer<TESObjectREFR> ref;   // 00
    uint64_t value;                 // 08
};

struct MessageManager;
MessageManager* QSource_79() throw();
void BSTEventSource_Notify_60(MessageManager* manager, const RefMessage& message) throw();

void TESObjectREFR_Events_SendOnPlayerModRobot(const NiPointer<TESObjectREFR>& ref, uint64_t value)
{
    RefMessage message(ref, value);
    BSTEventSource_Notify_60(QSource_79(), message);
}
}   // namespace f4m_140438940

// @f4 0x1404389a0
// TESObjectREFR_Events::RegisterForOnPlayerFireWeapon   tesobjectrefr_events.cpp:1983
namespace f4m_1404389b0 {
struct Object;
struct Owner;
Owner* QSource_80(Object* object);
void BSTEventSource_RegisterSink_77(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerFireWeapon(Object* object)
{
    BSTEventSource_RegisterSink_77(QSource_80(object), object);
}
}   // namespace f4m_1404389b0

// @f4 0x1404389d0
// TESObjectREFR_Events::UnregisterForOnPlayerFireWeapon   tesobjectrefr_events.cpp:1990
namespace f4m_1404389e0 {
struct Object;
struct Owner;
Owner* QSource_80(Object* object);
void BSTEventSource_UnregisterSink_80(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerFireWeapon(Object* object)
{
    BSTEventSource_UnregisterSink_80(QSource_80(object), object);
}
}   // namespace f4m_1404389e0

// @f4 0x140438a00
// TESObjectREFR_Events::SendOnPlayerFireWeapon   tesobjectrefr_events.cpp:1998
namespace f4m_140438a10 {
void* QSource_80();
void BSTEventSource_Notify_61(void* apThis, void** apValue);

void TESObjectREFR_Events_SendOnPlayerFireWeapon(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_Notify_61(QSource_80(), &pValue);
}
}   // namespace f4m_140438a10

// @f4 0x140438a30
// TESObjectREFR_Events::RegisterForOnPlayerSwimming   tesobjectrefr_events.cpp:2006
namespace f4m_140438a40 {
struct Object;
struct Owner;
Owner* QSource_81(Object* object);
void BSTEventSource_RegisterSink_78(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerSwimming(Object* object)
{
    BSTEventSource_RegisterSink_78(QSource_81(object), object);
}
}   // namespace f4m_140438a40

// @f4 0x140438a60
// TESObjectREFR_Events::UnregisterForOnPlayerSwimming   tesobjectrefr_events.cpp:2013
namespace f4m_140438a70 {
struct Object;
struct Owner;
Owner* QSource_81(Object* object);
void BSTEventSource_UnregisterSink_81(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerSwimming(Object* object)
{
    BSTEventSource_UnregisterSink_81(QSource_81(object), object);
}
}   // namespace f4m_140438a70

// @f4 0x140438a90
// TESObjectREFR_Events::SendOnPlayerSwimming   tesobjectrefr_events.cpp:2019
namespace f4m_140438aa0 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* QSource_81();
void BSTEventSource_Notify_62(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void TESObjectREFR_Events_SendOnPlayerSwimming()
{
    Scratch scratch;
    BSTEventSource_Notify_62(QSource_81(), &scratch);
}
}   // namespace f4m_140438aa0

// @f4 0x140438ac0
// TESObjectREFR_Events::RegisterForOnPlayerEnterVertibird   tesobjectrefr_events.cpp:2026
namespace f4m_140438ad0 {
struct Object;
struct Owner;
Owner* QSource_82(Object* object);
void BSTEventSource_RegisterSink_79(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerEnterVertibird(Object* object)
{
    BSTEventSource_RegisterSink_79(QSource_82(object), object);
}
}   // namespace f4m_140438ad0

// @f4 0x140438af0
// TESObjectREFR_Events::UnregisterForOnPlayerEnterVertibird   tesobjectrefr_events.cpp:2033
namespace f4m_140438b00 {
struct Object;
struct Owner;
Owner* QSource_82(Object* object);
void BSTEventSource_UnregisterSink_82(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerEnterVertibird(Object* object)
{
    BSTEventSource_UnregisterSink_82(QSource_82(object), object);
}
}   // namespace f4m_140438b00

// @f4 0x140438b80
// TESObjectREFR_Events::RegisterForOnPlayerUseWorkBench   tesobjectrefr_events.cpp:2047
namespace f4m_140438b90 {
struct Object;
struct Owner;
Owner* QSource_83(Object* object);
void BSTEventSource_RegisterSink_80(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnPlayerUseWorkBench(Object* object)
{
    BSTEventSource_RegisterSink_80(QSource_83(object), object);
}
}   // namespace f4m_140438b90

// @f4 0x140438bb0
// TESObjectREFR_Events::UnregisterForOnPlayerUseWorkBench   tesobjectrefr_events.cpp:2054
namespace f4m_140438bc0 {
struct Object;
struct Owner;
Owner* QSource_83(Object* object);
void BSTEventSource_UnregisterSink_83(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnPlayerUseWorkBench(Object* object)
{
    BSTEventSource_UnregisterSink_83(QSource_83(object), object);
}
}   // namespace f4m_140438bc0

// @f4 0x140438c40
// TESObjectREFR_Events::RegisterForOnSpeechChallengeAvailable   tesobjectrefr_events.cpp:2068
namespace f4m_140438c50 {
struct Object;
struct Owner;
Owner* QSource_84(Object* object);
void BSTEventSource_RegisterSink_81(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_RegisterForOnSpeechChallengeAvailable(Object* object)
{
    BSTEventSource_RegisterSink_81(QSource_84(object), object);
}
}   // namespace f4m_140438c50

// @f4 0x140438c70
// TESObjectREFR_Events::UnregisterForOnSpeechChallengeAvailable   tesobjectrefr_events.cpp:2075
namespace f4m_140438c80 {
struct Object;
struct Owner;
Owner* QSource_84(Object* object);
void BSTEventSource_UnregisterSink_84(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESObjectREFR_Events_UnregisterForOnSpeechChallengeAvailable(Object* object)
{
    BSTEventSource_UnregisterSink_84(QSource_84(object), object);
}
}   // namespace f4m_140438c80

// @f4 0x140438d90
// <lambda_3a83eca20e46a9b8595ad80c75044e60>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140438da0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3a83eca2_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140438da0

// @f4 0x140438ef0
// <lambda_07fd786cf9ed45c1bffe0a5f2e8ca94a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140438f00 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_07fd786c_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140438f00

// @f4 0x140438f10
// <lambda_07fd786cf9ed45c1bffe0a5f2e8ca94a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140438f20 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_07fd786c(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140438f20

// @f4 0x140441280
// `anonymous namespace'::QSource<BGSEventProcessedEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441290 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7660;
extern uint32_t DAT_1459d76b8;
extern void QSource_2_destroy_eventSource();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_f()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d76b8 & initialized) == 0) {
        DAT_1459d76b8 |= initialized;
        DAT_1459d7660.Initialize();
        atexit_f(&QSource_2_destroy_eventSource);
    }
    return &DAT_1459d7660;
}
}   // namespace f4m_140441290
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441320
// `anonymous namespace'::QSource<BGSLocationLoadedEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441330 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7ae0;
extern uint32_t DAT_1459d7b38;
extern void QSource_2_destroy_eventSource_2();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_17()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7b38 & initialized) == 0) {
        DAT_1459d7b38 |= initialized;
        DAT_1459d7ae0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_2);
    }
    return &DAT_1459d7ae0;
}
}   // namespace f4m_140441330
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404413c0
// `anonymous namespace'::QSource<BGSOnPlayerCompanionDismiss>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404413d0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d9220;
extern uint32_t DAT_1459d9278;
extern void QSource_2_destroy_eventSource_3();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_75()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9278 & initialized) == 0) {
        DAT_1459d9278 |= initialized;
        DAT_1459d9220.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_3);
    }
    return &DAT_1459d9220;
}
}   // namespace f4m_1404413d0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441460
// `anonymous namespace'::QSource<BGSOnPlayerCreateRobotEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441470 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d9340;
extern uint32_t DAT_1459d9398;
extern void QSource_2_destroy_eventSource_4();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_78()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9398 & initialized) == 0) {
        DAT_1459d9398 |= initialized;
        DAT_1459d9340.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_4);
    }
    return &DAT_1459d9340;
}
}   // namespace f4m_140441470
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441500
// `anonymous namespace'::QSource<BGSOnPlayerEnterVertibirdEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441510 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d94c0;
extern uint32_t DAT_1459d9518;
extern void QSource_2_destroy_eventSource_5();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_82()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9518 & initialized) == 0) {
        DAT_1459d9518 |= initialized;
        DAT_1459d94c0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_5);
    }
    return &DAT_1459d94c0;
}
}   // namespace f4m_140441510
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404415a0
// `anonymous namespace'::QSource<BGSOnPlayerFallLongDistances>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404415b0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d9280;
extern uint32_t DAT_1459d92d8;
extern void QSource_2_destroy_eventSource_6();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_76()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d92d8 & initialized) == 0) {
        DAT_1459d92d8 |= initialized;
        DAT_1459d9280.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_6);
    }
    return &DAT_1459d9280;
}
}   // namespace f4m_1404415b0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441640
// `anonymous namespace'::QSource<BGSOnPlayerFireWeaponEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441650 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d9400;
extern uint32_t DAT_1459d9458;
extern void QSource_2_destroy_eventSource_7();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_80()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9458 & initialized) == 0) {
        DAT_1459d9458 |= initialized;
        DAT_1459d9400.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_7);
    }
    return &DAT_1459d9400;
}
}   // namespace f4m_140441650
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404416e0
// `anonymous namespace'::QSource<BGSOnPlayerHealTeammateEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404416f0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d91c0;
extern uint32_t DAT_1459d9218;
extern void QSource_2_destroy_eventSource_8();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_74()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9218 & initialized) == 0) {
        DAT_1459d9218 |= initialized;
        DAT_1459d91c0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_8);
    }
    return &DAT_1459d91c0;
}
}   // namespace f4m_1404416f0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441780
// `anonymous namespace'::QSource<BGSOnPlayerModArmorWeaponEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441790 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d92e0;
extern uint32_t DAT_1459d9338;
extern void QSource_2_destroy_eventSource_9();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_77()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9338 & initialized) == 0) {
        DAT_1459d9338 |= initialized;
        DAT_1459d92e0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_9);
    }
    return &DAT_1459d92e0;
}
}   // namespace f4m_140441790
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441820
// `anonymous namespace'::QSource<BGSOnPlayerModRobotEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441830 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d93a0;
extern uint32_t DAT_1459d93f8;
extern void QSource_2_destroy_eventSource_10();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_79()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d93f8 & initialized) == 0) {
        DAT_1459d93f8 |= initialized;
        DAT_1459d93a0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_10);
    }
    return &DAT_1459d93a0;
}
}   // namespace f4m_140441830
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404418c0
// `anonymous namespace'::QSource<BGSOnPlayerSwimmingEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404418d0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d9460;
extern uint32_t DAT_1459d94b8;
extern void QSource_2_destroy_eventSource_11();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_81()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d94b8 & initialized) == 0) {
        DAT_1459d94b8 |= initialized;
        DAT_1459d9460.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_11);
    }
    return &DAT_1459d9460;
}
}   // namespace f4m_1404418d0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441960
// `anonymous namespace'::QSource<BGSOnPlayerUseWorkBenchEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441970 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d9520;
extern uint32_t DAT_1459d9578;
extern void QSource_2_destroy_eventSource_12();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_83()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9578 & initialized) == 0) {
        DAT_1459d9578 |= initialized;
        DAT_1459d9520.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_12);
    }
    return &DAT_1459d9520;
}
}   // namespace f4m_140441970
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441a00
// `anonymous namespace'::QSource<BGSOnSpeechChallengeAvailable>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441a10 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d9580;
extern uint32_t DAT_1459d95d8;
extern void QSource_2_destroy_eventSource_13();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_84()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d95d8 & initialized) == 0) {
        DAT_1459d95d8 |= initialized;
        DAT_1459d9580.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_13);
    }
    return &DAT_1459d9580;
}
}   // namespace f4m_140441a10
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441aa0
// `anonymous namespace'::QSource<BGSRadiationDamageEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441ab0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d9160;
extern uint32_t DAT_1459d91b8;
extern void QSource_2_destroy_eventSource_14();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_73()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d91b8 & initialized) == 0) {
        DAT_1459d91b8 |= initialized;
        DAT_1459d9160.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_14);
    }
    return &DAT_1459d9160;
}
}   // namespace f4m_140441ab0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441b40
// `anonymous namespace'::QSource<HolotapeChatterEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441b50 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d81a0;
extern uint32_t DAT_1459d81f8;
extern void QSource_2_destroy_eventSource_15();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_31()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d81f8 & initialized) == 0) {
        DAT_1459d81f8 |= initialized;
        DAT_1459d81a0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_15);
    }
    return &DAT_1459d81a0;
}
}   // namespace f4m_140441b50
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441be0
// `anonymous namespace'::QSource<HolotapePlayEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441bf0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8200;
extern uint32_t DAT_1459d8258;
extern void QSource_2_destroy_eventSource_16();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_32()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8258 & initialized) == 0) {
        DAT_1459d8258 |= initialized;
        DAT_1459d8200.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_16);
    }
    return &DAT_1459d8200;
}
}   // namespace f4m_140441bf0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441c80
// `anonymous namespace'::QSource<TESActivateEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441c90 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7720;
extern uint32_t DAT_1459d7778;
extern void QSource_2_destroy_eventSource_17();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_3()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7778 & initialized) == 0) {
        DAT_1459d7778 |= initialized;
        DAT_1459d7720.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_17);
    }
    return &DAT_1459d7720;
}
}   // namespace f4m_140441c90
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441d20
// `anonymous namespace'::QSource<TESActiveEffectApplyRemoveEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441d30 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d77e0;
extern uint32_t DAT_1459d7838;
extern void QSource_2_destroy_eventSource_18();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_5()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7838 & initialized) == 0) {
        DAT_1459d7838 |= initialized;
        DAT_1459d77e0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_18);
    }
    return &DAT_1459d77e0;
}
}   // namespace f4m_140441d30
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441dc0
// `anonymous namespace'::QSource<TESActorLocationChangeEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441dd0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7840;
extern uint32_t DAT_1459d7898;
extern void QSource_2_destroy_eventSource_19();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_6()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7898 & initialized) == 0) {
        DAT_1459d7898 |= initialized;
        DAT_1459d7840.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_19);
    }
    return &DAT_1459d7840;
}
}   // namespace f4m_140441dd0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441e60
// `anonymous namespace'::QSource<TESBookReadEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441e70 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d78a0;
extern uint32_t DAT_1459d78f8;
extern void QSource_2_destroy_eventSource_20();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_7()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d78f8 & initialized) == 0) {
        DAT_1459d78f8 |= initialized;
        DAT_1459d78a0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_20);
    }
    return &DAT_1459d78a0;
}
}   // namespace f4m_140441e70
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441f00
// `anonymous namespace'::QSource<TESCellAttachDetachEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441f10 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7900;
extern uint32_t DAT_1459d7958;
extern void QSource_2_destroy_eventSource_21();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_8()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7958 & initialized) == 0) {
        DAT_1459d7958 |= initialized;
        DAT_1459d7900.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_21);
    }
    return &DAT_1459d7900;
}
}   // namespace f4m_140441f10
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441fa0
// `anonymous namespace'::QSource<TESCellFullyLoadedEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441fb0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7960;
extern uint32_t DAT_1459d79b8;
extern void QSource_2_destroy_eventSource_22();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_9()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d79b8 & initialized) == 0) {
        DAT_1459d79b8 |= initialized;
        DAT_1459d7960.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_22);
    }
    return &DAT_1459d7960;
}
}   // namespace f4m_140441fb0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442040
// `anonymous namespace'::QSource<TESCellReadyToApplyDecalsEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442050 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d79c0;
extern uint32_t DAT_1459d7a18;
extern void QSource_2_destroy_eventSource_23();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_10()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7a18 & initialized) == 0) {
        DAT_1459d7a18 |= initialized;
        DAT_1459d79c0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_23);
    }
    return &DAT_1459d79c0;
}
}   // namespace f4m_140442050
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404420e0
// `anonymous namespace'::QSource<TESCombatEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404420f0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7a20;
extern uint32_t DAT_1459d7a78;
extern void QSource_2_destroy_eventSource_24();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_11()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7a78 & initialized) == 0) {
        DAT_1459d7a78 |= initialized;
        DAT_1459d7a20.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_24);
    }
    return &DAT_1459d7a20;
}
}   // namespace f4m_1404420f0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442180
// `anonymous namespace'::QSource<TESCommandModeCompleteCommandEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442190 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7de0;
extern uint32_t DAT_1459d7e38;
extern void QSource_2_destroy_eventSource_25();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_12()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7e38 & initialized) == 0) {
        DAT_1459d7e38 |= initialized;
        DAT_1459d7de0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_25);
    }
    return &DAT_1459d7de0;
}
}   // namespace f4m_140442190
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442220
// `anonymous namespace'::QSource<TESCommandModeEnterEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442230 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7e40;
extern uint32_t DAT_1459d7e98;
extern void QSource_2_destroy_eventSource_26();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_13()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7e98 & initialized) == 0) {
        DAT_1459d7e98 |= initialized;
        DAT_1459d7e40.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_26);
    }
    return &DAT_1459d7e40;
}
}   // namespace f4m_140442230
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404422c0
// `anonymous namespace'::QSource<TESCommandModeExitEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404422d0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7ea0;
extern uint32_t DAT_1459d7ef8;
extern void QSource_2_destroy_eventSource_27();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_14()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7ef8 & initialized) == 0) {
        DAT_1459d7ef8 |= initialized;
        DAT_1459d7ea0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_27);
    }
    return &DAT_1459d7ea0;
}
}   // namespace f4m_1404422d0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442360
// `anonymous namespace'::QSource<TESCommandModeGiveCommandEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442370 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7f00;
extern uint32_t DAT_1459d7f58;
extern void QSource_2_destroy_eventSource_28();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_15()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7f58 & initialized) == 0) {
        DAT_1459d7f58 |= initialized;
        DAT_1459d7f00.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_28);
    }
    return &DAT_1459d7f00;
}
}   // namespace f4m_140442370
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442400
// `anonymous namespace'::QSource<TESConsciousnessEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442410 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8fe0;
extern uint32_t DAT_1459d9038;
extern void QSource_2_destroy_eventSource_29();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_69()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9038 & initialized) == 0) {
        DAT_1459d9038 |= initialized;
        DAT_1459d8fe0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_29);
    }
    return &DAT_1459d8fe0;
}
}   // namespace f4m_140442410
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404424a0
// `anonymous namespace'::QSource<TESContainerChangedEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404424b0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7a80;
extern uint32_t DAT_1459d7ad8;
extern void QSource_2_destroy_eventSource_30();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_16()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7ad8 & initialized) == 0) {
        DAT_1459d7ad8 |= initialized;
        DAT_1459d7a80.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_30);
    }
    return &DAT_1459d7a80;
}
}   // namespace f4m_1404424b0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442540
// `anonymous namespace'::QSource<TESDeathEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442550 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7ba0;
extern uint32_t DAT_1459d7bf8;
extern void QSource_2_destroy_eventSource_31();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_19()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7bf8 & initialized) == 0) {
        DAT_1459d7bf8 |= initialized;
        DAT_1459d7ba0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_31);
    }
    return &DAT_1459d7ba0;
}
}   // namespace f4m_140442550
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404425e0
// `anonymous namespace'::QSource<TESDeferredKillEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404425f0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7b40;
extern uint32_t DAT_1459d7b98;
extern void QSource_2_destroy_eventSource_32();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_18()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7b98 & initialized) == 0) {
        DAT_1459d7b98 |= initialized;
        DAT_1459d7b40.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_32);
    }
    return &DAT_1459d7b40;
}
}   // namespace f4m_1404425f0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442680
// `anonymous namespace'::QSource<TESDestructionStageChangedEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442690 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7c00;
extern uint32_t DAT_1459d7c58;
extern void QSource_2_destroy_eventSource_33();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_20()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7c58 & initialized) == 0) {
        DAT_1459d7c58 |= initialized;
        DAT_1459d7c00.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_33);
    }
    return &DAT_1459d7c00;
}
}   // namespace f4m_140442690
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442720
// `anonymous namespace'::QSource<TESEnterBleedoutEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442730 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7c60;
extern uint32_t DAT_1459d7cb8;
extern void QSource_2_destroy_eventSource_34();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_21()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7cb8 & initialized) == 0) {
        DAT_1459d7cb8 |= initialized;
        DAT_1459d7c60.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_34);
    }
    return &DAT_1459d7c60;
}
}   // namespace f4m_140442730
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404427c0
// `anonymous namespace'::QSource<TESEnterSneakingEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404427d0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7cc0;
extern uint32_t DAT_1459d7d18;
extern void QSource_2_destroy_eventSource_35();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_22()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7d18 & initialized) == 0) {
        DAT_1459d7d18 |= initialized;
        DAT_1459d7cc0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_35);
    }
    return &DAT_1459d7cc0;
}
}   // namespace f4m_1404427d0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442860
// `anonymous namespace'::QSource<TESEquipEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442870 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7f60;
extern uint32_t DAT_1459d7fb8;
extern void QSource_2_destroy_eventSource_36();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_25()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7fb8 & initialized) == 0) {
        DAT_1459d7fb8 |= initialized;
        DAT_1459d7f60.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_36);
    }
    return &DAT_1459d7f60;
}
}   // namespace f4m_140442870
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442900
// `anonymous namespace'::QSource<TESEscortWaitStartEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442910 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7d20;
extern uint32_t DAT_1459d7d78;
extern void QSource_2_destroy_eventSource_37();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_23()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7d78 & initialized) == 0) {
        DAT_1459d7d78 |= initialized;
        DAT_1459d7d20.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_37);
    }
    return &DAT_1459d7d20;
}
}   // namespace f4m_140442910
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404429a0
// `anonymous namespace'::QSource<TESEscortWaitStopEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404429b0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7d80;
extern uint32_t DAT_1459d7dd8;
extern void QSource_2_destroy_eventSource_38();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_24()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7dd8 & initialized) == 0) {
        DAT_1459d7dd8 |= initialized;
        DAT_1459d7d80.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_38);
    }
    return &DAT_1459d7d80;
}
}   // namespace f4m_1404429b0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442a40
// `anonymous namespace'::QSource<TESExitFurnitureEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442a50 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7780;
extern uint32_t DAT_1459d77d8;
extern void QSource_2_destroy_eventSource_39();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_4()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d77d8 & initialized) == 0) {
        DAT_1459d77d8 |= initialized;
        DAT_1459d7780.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_39);
    }
    return &DAT_1459d7780;
}
}   // namespace f4m_140442a50
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442ae0
// `anonymous namespace'::QSource<TESFormDeleteEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442af0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d7fc0;
extern uint32_t DAT_1459d8018;
extern void QSource_2_destroy_eventSource_40();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_26()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8018 & initialized) == 0) {
        DAT_1459d8018 |= initialized;
        DAT_1459d7fc0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_40);
    }
    return &DAT_1459d7fc0;
}
}   // namespace f4m_140442af0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442b80
// `anonymous namespace'::QSource<TESFormIDRemapEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442b90 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8020;
extern uint32_t DAT_1459d8078;
extern void QSource_2_destroy_eventSource_41();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_27()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8078 & initialized) == 0) {
        DAT_1459d8078 |= initialized;
        DAT_1459d8020.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_41);
    }
    return &DAT_1459d8020;
}
}   // namespace f4m_140442b90
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442c20
// `anonymous namespace'::QSource<TESFurnitureEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442c30 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8080;
extern uint32_t DAT_1459d80d8;
extern void QSource_2_destroy_eventSource_42();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_28()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d80d8 & initialized) == 0) {
        DAT_1459d80d8 |= initialized;
        DAT_1459d8080.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_42);
    }
    return &DAT_1459d8080;
}
}   // namespace f4m_140442c30
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442cc0
// `anonymous namespace'::QSource<TESGrabReleaseEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442cd0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d80e0;
extern uint32_t DAT_1459d8138;
extern void QSource_2_destroy_eventSource_43();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_29()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8138 & initialized) == 0) {
        DAT_1459d8138 |= initialized;
        DAT_1459d80e0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_43);
    }
    return &DAT_1459d80e0;
}
}   // namespace f4m_140442cd0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442d60
// `anonymous namespace'::QSource<TESInitScriptEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442d70 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d82c0;
extern uint32_t DAT_1459d8318;
extern void QSource_2_destroy_eventSource_44();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_34()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8318 & initialized) == 0) {
        DAT_1459d8318 |= initialized;
        DAT_1459d82c0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_44);
    }
    return &DAT_1459d82c0;
}
}   // namespace f4m_140442d70
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442e00
// `anonymous namespace'::QSource<TESLimbCrippleEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442e10 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d9040;
extern uint32_t DAT_1459d9098;
extern void QSource_2_destroy_eventSource_45();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_70()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9098 & initialized) == 0) {
        DAT_1459d9098 |= initialized;
        DAT_1459d9040.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_45);
    }
    return &DAT_1459d9040;
}
}   // namespace f4m_140442e10
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442ea0
// `anonymous namespace'::QSource<TESLoadGameEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442eb0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d83e0;
extern uint32_t DAT_1459d8438;
extern void QSource_2_destroy_eventSource_46();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_37()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8438 & initialized) == 0) {
        DAT_1459d8438 |= initialized;
        DAT_1459d83e0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_46);
    }
    return &DAT_1459d83e0;
}
}   // namespace f4m_140442eb0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442f40
// `anonymous namespace'::QSource<TESLocationClearedEvent>   tesobjectrefr_events.cpp:162
namespace f4m_140442f50 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140442f50 {
public:
    BSTEventSource_140442f50() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_1459d8378;
extern BSTEventSource_140442f50 DAT_1459d8320;
void QSource_2_destroy_eventSource_47();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140442f50* GetEventSource_140442f50()
{
    if (!(DAT_1459d8378 & 1)) {
        DAT_1459d8378 |= 1;
        DAT_1459d8320.BSTEventSource_140442f50::BSTEventSource_140442f50();
        atexit_f(QSource_2_destroy_eventSource_47);
    }
    return &DAT_1459d8320;
}
}   // namespace f4m_140442f50

// @f4 0x140442fe0
// `anonymous namespace'::QSource<TESLockChangedEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442ff0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8380;
extern uint32_t DAT_1459d83d8;
extern void QSource_2_destroy_eventSource_48();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_36()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d83d8 & initialized) == 0) {
        DAT_1459d83d8 |= initialized;
        DAT_1459d8380.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_48);
    }
    return &DAT_1459d8380;
}
}   // namespace f4m_140442ff0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443080
// `anonymous namespace'::QSource<TESMagicEffectApplyEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443090 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8440;
extern uint32_t DAT_1459d8498;
extern void QSource_2_destroy_eventSource_49();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_38()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8498 & initialized) == 0) {
        DAT_1459d8498 |= initialized;
        DAT_1459d8440.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_49);
    }
    return &DAT_1459d8440;
}
}   // namespace f4m_140443090
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443120
// `anonymous namespace'::QSource<TESMagicWardHitEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443130 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d84a0;
extern uint32_t DAT_1459d84f8;
extern void QSource_2_destroy_eventSource_50();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_39()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d84f8 & initialized) == 0) {
        DAT_1459d84f8 |= initialized;
        DAT_1459d84a0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_50);
    }
    return &DAT_1459d84a0;
}
}   // namespace f4m_140443130
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404431c0
// `anonymous namespace'::QSource<TESObjectLoadedEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404431d0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8500;
extern uint32_t DAT_1459d8558;
extern void QSource_2_destroy_eventSource_51();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_40()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8558 & initialized) == 0) {
        DAT_1459d8558 |= initialized;
        DAT_1459d8500.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_51);
    }
    return &DAT_1459d8500;
}
}   // namespace f4m_1404431d0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443260
// `anonymous namespace'::QSource<TESObjectREFRTranslationEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443270 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8c80;
extern uint32_t DAT_1459d8cd8;
extern void QSource_2_destroy_eventSource_52();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_60()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8cd8 & initialized) == 0) {
        DAT_1459d8cd8 |= initialized;
        DAT_1459d8c80.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_52);
    }
    return &DAT_1459d8c80;
}
}   // namespace f4m_140443270
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443300
// `anonymous namespace'::QSource<TESOnPCDialogueTargetEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443310 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d9100;
extern uint32_t DAT_1459d9158;
extern void QSource_2_destroy_eventSource_53();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_72()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9158 & initialized) == 0) {
        DAT_1459d9158 |= initialized;
        DAT_1459d9100.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_53);
    }
    return &DAT_1459d9100;
}
}   // namespace f4m_140443310
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404433a0
// `anonymous namespace'::QSource<TESOpenCloseEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404433b0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8560;
extern uint32_t DAT_1459d85b8;
extern void QSource_2_destroy_eventSource_54();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_41()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d85b8 & initialized) == 0) {
        DAT_1459d85b8 |= initialized;
        DAT_1459d8560.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_54);
    }
    return &DAT_1459d8560;
}
}   // namespace f4m_1404433b0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443440
// `anonymous namespace'::QSource<TESPackageEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443450 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d85c0;
extern uint32_t DAT_1459d8618;
extern void QSource_2_destroy_eventSource_55();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_42()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8618 & initialized) == 0) {
        DAT_1459d8618 |= initialized;
        DAT_1459d85c0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_55);
    }
    return &DAT_1459d85c0;
}
}   // namespace f4m_140443450
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404434e0
// `anonymous namespace'::QSource<TESPerkEntryRunEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404434f0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8620;
extern uint32_t DAT_1459d8678;
extern void QSource_2_destroy_eventSource_56();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_43()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8678 & initialized) == 0) {
        DAT_1459d8678 |= initialized;
        DAT_1459d8620.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_56);
    }
    return &DAT_1459d8620;
}
}   // namespace f4m_1404434f0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443580
// `anonymous namespace'::QSource<TESPickNewIdleEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443590 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d90a0;
extern uint32_t DAT_1459d90f8;
extern void QSource_2_destroy_eventSource_57();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_71()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d90f8 & initialized) == 0) {
        DAT_1459d90f8 |= initialized;
        DAT_1459d90a0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_57);
    }
    return &DAT_1459d90a0;
}
}   // namespace f4m_140443590
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443620
// `anonymous namespace'::QSource<TESPickpocketFailedEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443630 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8680;
extern uint32_t DAT_1459d86d8;
extern void QSource_2_destroy_eventSource_58();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_44()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d86d8 & initialized) == 0) {
        DAT_1459d86d8 |= initialized;
        DAT_1459d8680.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_58);
    }
    return &DAT_1459d8680;
}
}   // namespace f4m_140443630
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404436c0
// `anonymous namespace'::QSource<TESQuestInitEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404436d0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d86e0;
extern uint32_t DAT_1459d8738;
extern void QSource_2_destroy_eventSource_59();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_45()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8738 & initialized) == 0) {
        DAT_1459d8738 |= initialized;
        DAT_1459d86e0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_59);
    }
    return &DAT_1459d86e0;
}
}   // namespace f4m_1404436d0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443760
// `anonymous namespace'::QSource<TESQuestStageEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443770 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8740;
extern uint32_t DAT_1459d8798;
extern void QSource_2_destroy_eventSource_60();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_46()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8798 & initialized) == 0) {
        DAT_1459d8798 |= initialized;
        DAT_1459d8740.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_60);
    }
    return &DAT_1459d8740;
}
}   // namespace f4m_140443770
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443800
// `anonymous namespace'::QSource<TESQuestStageItemDoneEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443810 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d87a0;
extern uint32_t DAT_1459d87f8;
extern void QSource_2_destroy_eventSource_61();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_47()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d87f8 & initialized) == 0) {
        DAT_1459d87f8 |= initialized;
        DAT_1459d87a0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_61);
    }
    return &DAT_1459d87a0;
}
}   // namespace f4m_140443810
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404438a0
// `anonymous namespace'::QSource<TESQuestStartStopEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404438b0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8800;
extern uint32_t DAT_1459d8858;
extern void QSource_2_destroy_eventSource_62();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_48()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8858 & initialized) == 0) {
        DAT_1459d8858 |= initialized;
        DAT_1459d8800.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_62);
    }
    return &DAT_1459d8800;
}
}   // namespace f4m_1404438b0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443940
// `anonymous namespace'::QSource<TESResetEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443950 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8860;
extern uint32_t DAT_1459d88b8;
extern void QSource_2_destroy_eventSource_63();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_49()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d88b8 & initialized) == 0) {
        DAT_1459d88b8 |= initialized;
        DAT_1459d8860.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_63);
    }
    return &DAT_1459d8860;
}
}   // namespace f4m_140443950
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404439e0
// `anonymous namespace'::QSource<TESResolveNPCTemplatesEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404439f0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d88c0;
extern uint32_t DAT_1459d8918;
extern void QSource_2_destroy_eventSource_64();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_50()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8918 & initialized) == 0) {
        DAT_1459d8918 |= initialized;
        DAT_1459d88c0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_64);
    }
    return &DAT_1459d88c0;
}
}   // namespace f4m_1404439f0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443a80
// `anonymous namespace'::QSource<TESSceneActionEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443a90 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8980;
extern uint32_t DAT_1459d89d8;
extern void QSource_2_destroy_eventSource_65();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_52()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d89d8 & initialized) == 0) {
        DAT_1459d89d8 |= initialized;
        DAT_1459d8980.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_65);
    }
    return &DAT_1459d8980;
}
}   // namespace f4m_140443a90
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443b20
// `anonymous namespace'::QSource<TESSceneEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443b30 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8920;
extern uint32_t DAT_1459d8978;
extern void QSource_2_destroy_eventSource_66();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_51()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8978 & initialized) == 0) {
        DAT_1459d8978 |= initialized;
        DAT_1459d8920.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_66);
    }
    return &DAT_1459d8920;
}
}   // namespace f4m_140443b30
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443bc0
// `anonymous namespace'::QSource<TESScenePhaseEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443bd0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d89e0;
extern uint32_t DAT_1459d8a38;
extern void QSource_2_destroy_eventSource_67();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_53()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8a38 & initialized) == 0) {
        DAT_1459d8a38 |= initialized;
        DAT_1459d89e0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_67);
    }
    return &DAT_1459d89e0;
}
}   // namespace f4m_140443bd0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443c60
// `anonymous namespace'::QSource<TESSellEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443c70 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8a40;
extern uint32_t DAT_1459d8a98;
extern void QSource_2_destroy_eventSource_68();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_54()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8a98 & initialized) == 0) {
        DAT_1459d8a98 |= initialized;
        DAT_1459d8a40.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_68);
    }
    return &DAT_1459d8a40;
}
}   // namespace f4m_140443c70
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443d00
// `anonymous namespace'::QSource<TESSleepStartEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443d10 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8aa0;
extern uint32_t DAT_1459d8af8;
extern void QSource_2_destroy_eventSource_69();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_55()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8af8 & initialized) == 0) {
        DAT_1459d8af8 |= initialized;
        DAT_1459d8aa0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_69);
    }
    return &DAT_1459d8aa0;
}
}   // namespace f4m_140443d10
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443da0
// `anonymous namespace'::QSource<TESSleepStopEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443db0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8b00;
extern uint32_t DAT_1459d8b58;
extern void QSource_2_destroy_eventSource_70();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_56()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8b58 & initialized) == 0) {
        DAT_1459d8b58 |= initialized;
        DAT_1459d8b00.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_70);
    }
    return &DAT_1459d8b00;
}
}   // namespace f4m_140443db0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443e40
// `anonymous namespace'::QSource<TESSpellCastEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443e50 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8b60;
extern uint32_t DAT_1459d8bb8;
extern void QSource_2_destroy_eventSource_71();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_57()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8bb8 & initialized) == 0) {
        DAT_1459d8bb8 |= initialized;
        DAT_1459d8b60.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_71);
    }
    return &DAT_1459d8b60;
}
}   // namespace f4m_140443e50
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443ee0
// `anonymous namespace'::QSource<TESSwitchRaceCompleteEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443ef0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8f80;
extern uint32_t DAT_1459d8fd8;
extern void QSource_2_destroy_eventSource_72();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_68()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8fd8 & initialized) == 0) {
        DAT_1459d8fd8 |= initialized;
        DAT_1459d8f80.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_72);
    }
    return &DAT_1459d8f80;
}
}   // namespace f4m_140443ef0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443f80
// `anonymous namespace'::QSource<TESTopicInfoEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443f90 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8bc0;
extern uint32_t DAT_1459d8c18;
extern void QSource_2_destroy_eventSource_73();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_58()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8c18 & initialized) == 0) {
        DAT_1459d8c18 |= initialized;
        DAT_1459d8bc0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_73);
    }
    return &DAT_1459d8bc0;
}
}   // namespace f4m_140443f90
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444020
// `anonymous namespace'::QSource<TESTrackedStatsEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140444030 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8c20;
extern uint32_t DAT_1459d8c78;
extern void QSource_2_destroy_eventSource_74();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_59()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8c78 & initialized) == 0) {
        DAT_1459d8c78 |= initialized;
        DAT_1459d8c20.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_74);
    }
    return &DAT_1459d8c20;
}
}   // namespace f4m_140444030
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404440c0
// `anonymous namespace'::QSource<TESTrapHitEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404440d0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8ce0;
extern uint32_t DAT_1459d8d38;
extern void QSource_2_destroy_eventSource_75();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_61()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8d38 & initialized) == 0) {
        DAT_1459d8d38 |= initialized;
        DAT_1459d8ce0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_75);
    }
    return &DAT_1459d8ce0;
}
}   // namespace f4m_1404440d0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444160
// `anonymous namespace'::QSource<TESTriggerEnterEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140444170 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8da0;
extern uint32_t DAT_1459d8df8;
extern void QSource_2_destroy_eventSource_76();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_63()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8df8 & initialized) == 0) {
        DAT_1459d8df8 |= initialized;
        DAT_1459d8da0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_76);
    }
    return &DAT_1459d8da0;
}
}   // namespace f4m_140444170
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444200
// `anonymous namespace'::QSource<TESTriggerEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140444210 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8d40;
extern uint32_t DAT_1459d8d98;
extern void QSource_2_destroy_eventSource_77();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_62()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8d98 & initialized) == 0) {
        DAT_1459d8d98 |= initialized;
        DAT_1459d8d40.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_77);
    }
    return &DAT_1459d8d40;
}
}   // namespace f4m_140444210
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404442a0
// `anonymous namespace'::QSource<TESTriggerLeaveEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404442b0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8e00;
extern uint32_t DAT_1459d8e58;
extern void QSource_2_destroy_eventSource_78();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_64()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8e58 & initialized) == 0) {
        DAT_1459d8e58 |= initialized;
        DAT_1459d8e00.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_78);
    }
    return &DAT_1459d8e00;
}
}   // namespace f4m_1404442b0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444340
// `anonymous namespace'::QSource<TESUniqueIDChangeEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140444350 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8e60;
extern uint32_t DAT_1459d8eb8;
extern void QSource_2_destroy_eventSource_79();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_65()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8eb8 & initialized) == 0) {
        DAT_1459d8eb8 |= initialized;
        DAT_1459d8e60.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_79);
    }
    return &DAT_1459d8e60;
}
}   // namespace f4m_140444350
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404443e0
// `anonymous namespace'::QSource<TESWaitStartEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404443f0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8ec0;
extern uint32_t DAT_1459d8f18;
extern void QSource_2_destroy_eventSource_80();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_66()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8f18 & initialized) == 0) {
        DAT_1459d8f18 |= initialized;
        DAT_1459d8ec0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_80);
    }
    return &DAT_1459d8ec0;
}
}   // namespace f4m_1404443f0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444480
// `anonymous namespace'::QSource<TESWaitStopEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140444490 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8f20;
extern uint32_t DAT_1459d8f78;
extern void QSource_2_destroy_eventSource_81();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_67()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8f78 & initialized) == 0) {
        DAT_1459d8f78 |= initialized;
        DAT_1459d8f20.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_81);
    }
    return &DAT_1459d8f20;
}
}   // namespace f4m_140444490
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444520
// `anonymous namespace'::QSource<TerminalMenuItemRunEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140444530 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d76c0;
extern uint32_t DAT_1459d7718;
extern void QSource_2_destroy_eventSource_82();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_2()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7718 & initialized) == 0) {
        DAT_1459d7718 |= initialized;
        DAT_1459d76c0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_82);
    }
    return &DAT_1459d76c0;
}
}   // namespace f4m_140444530
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404445c0
// `anonymous namespace'::QSource<WorkshopNPCTransferEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404445d0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8260;
extern uint32_t DAT_1459d82b8;
extern void QSource_2_destroy_eventSource_83();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_33()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d82b8 & initialized) == 0) {
        DAT_1459d82b8 |= initialized;
        DAT_1459d8260.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_83);
    }
    return &DAT_1459d8260;
}
}   // namespace f4m_1404445d0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140444660
// `anonymous namespace'::QSource<TESHitEvent>   tesobjectrefr_events.cpp:162
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140444670 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d8140;
extern uint32_t DAT_1459d8198;
extern void QSource_2_destroy_eventSource_84();
extern int atexit_f(void (*cleanup)());

EventSourceState* QSource_30()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8198 & initialized) == 0) {
        DAT_1459d8198 |= initialized;
        DAT_1459d8140.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_84);
    }
    return &DAT_1459d8140;
}
}   // namespace f4m_140444670
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140448940
// TESHitEvent::TESHitEvent   tesobjectrefr_events.h:592
namespace f4m_140448950 {
// addr: 0x140448950
// src: public symbol (TESHitEvent::TESHitEvent)

extern "C" void* HitData_ctor_2(void* self, const void* other);
extern "C" void* BSFixedString_ctor_3(void* self);

struct HitData_140448950
{
    HitData_140448950(const HitData_140448950& other) { HitData_ctor_2(this, &other); }
    uint8_t pad[0xe0];
};

template <class T>
struct NiPointer_140448950
{
    NiPointer_140448950(T* p = 0) : m_pObject(p) {}
    T* m_pObject;
};

struct BSFixedString_140448950
{
    BSFixedString_140448950() { BSFixedString_ctor_3(this); }
    const char* data;
};

struct TESHitEvent_140448950 : HitData_140448950
{
    NiPointer_140448950<void> target;
    NiPointer_140448950<void> cause;
    BSFixedString_140448950 material;
    uint32_t sourceFormID;
    uint32_t projectileFormID;
    bool usesHitData;

    TESHitEvent_140448950(const HitData_140448950& hitData);
};

TESHitEvent_140448950::TESHitEvent_140448950(const HitData_140448950& hitData)
    : HitData_140448950(hitData)
    , target(0)
    , cause(0)
    , material()
    , sourceFormID(0)
    , projectileFormID(0)
    , usesHitData(true)
{
}
}   // namespace f4m_140448950

// @f4 0x14044afd0
// BSTEventSource<BGSEventProcessedEvent>::~BSTEventSource<BGSEventProcessedEvent>
namespace f4m_14044afe0 {
struct BGSEventProcessedEventSink;  // BSTEventSink<BGSEventProcessedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSEventProcessedEvent>*, BSTArrayHeapAllocator>
struct BGSEventProcessedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSEventProcessedEvent>
struct BGSEventProcessedEventSource {
    BSSpinLock lock;
    BGSEventProcessedEventSinkPtrArray sinks;
    BGSEventProcessedEventSinkPtrArray pendingRegisters;
    BGSEventProcessedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSEventProcessedEventSource::BSTEventSource_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044afe0

// @f4 0x14044b070
// BSTEventSource<BGSLocationLoadedEvent>::~BSTEventSource<BGSLocationLoadedEvent>
namespace f4m_14044b080 {
struct BGSLocationLoadedEventSink;  // BSTEventSink<BGSLocationLoadedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSLocationLoadedEvent>*, BSTArrayHeapAllocator>
struct BGSLocationLoadedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSLocationLoadedEvent>
struct BGSLocationLoadedEventSource {
    BSSpinLock lock;
    BGSLocationLoadedEventSinkPtrArray sinks;
    BGSLocationLoadedEventSinkPtrArray pendingRegisters;
    BGSLocationLoadedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_2();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSLocationLoadedEventSource::BSTEventSource_dtor_2()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b080

// @f4 0x14044b110
// BSTEventSource<BGSOnPlayerCompanionDismiss>::~BSTEventSource<BGSOnPlayerCompanionDismiss>
namespace f4m_14044b120 {
struct BGSOnPlayerCompanionDismissSink;  // BSTEventSink<BGSOnPlayerCompanionDismiss>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerCompanionDismiss>*, BSTArrayHeapAllocator>
struct BGSOnPlayerCompanionDismissSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnPlayerCompanionDismiss>
struct BGSOnPlayerCompanionDismissSource {
    BSSpinLock lock;
    BGSOnPlayerCompanionDismissSinkPtrArray sinks;
    BGSOnPlayerCompanionDismissSinkPtrArray pendingRegisters;
    BGSOnPlayerCompanionDismissSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_3();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnPlayerCompanionDismissSource::BSTEventSource_dtor_3()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b120

// @f4 0x14044b1b0
// BSTEventSource<BGSOnPlayerCreateRobotEvent>::~BSTEventSource<BGSOnPlayerCreateRobotEvent>
namespace f4m_14044b1c0 {
struct BGSOnPlayerCreateRobotEventSink;  // BSTEventSink<BGSOnPlayerCreateRobotEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerCreateRobotEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerCreateRobotEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnPlayerCreateRobotEvent>
struct BGSOnPlayerCreateRobotEventSource {
    BSSpinLock lock;
    BGSOnPlayerCreateRobotEventSinkPtrArray sinks;
    BGSOnPlayerCreateRobotEventSinkPtrArray pendingRegisters;
    BGSOnPlayerCreateRobotEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_4();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnPlayerCreateRobotEventSource::BSTEventSource_dtor_4()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b1c0

// @f4 0x14044b250
// BSTEventSource<BGSOnPlayerEnterVertibirdEvent>::~BSTEventSource<BGSOnPlayerEnterVertibirdEvent>
namespace f4m_14044b260 {
struct BGSOnPlayerEnterVertibirdEventSink;  // BSTEventSink<BGSOnPlayerEnterVertibirdEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerEnterVertibirdEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerEnterVertibirdEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnPlayerEnterVertibirdEvent>
struct BGSOnPlayerEnterVertibirdEventSource {
    BSSpinLock lock;
    BGSOnPlayerEnterVertibirdEventSinkPtrArray sinks;
    BGSOnPlayerEnterVertibirdEventSinkPtrArray pendingRegisters;
    BGSOnPlayerEnterVertibirdEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_5();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnPlayerEnterVertibirdEventSource::BSTEventSource_dtor_5()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b260

// @f4 0x14044b2f0
// BSTEventSource<BGSOnPlayerFallLongDistances>::~BSTEventSource<BGSOnPlayerFallLongDistances>
namespace f4m_14044b300 {
struct BGSOnPlayerFallLongDistancesSink;  // BSTEventSink<BGSOnPlayerFallLongDistances>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerFallLongDistances>*, BSTArrayHeapAllocator>
struct BGSOnPlayerFallLongDistancesSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnPlayerFallLongDistances>
struct BGSOnPlayerFallLongDistancesSource {
    BSSpinLock lock;
    BGSOnPlayerFallLongDistancesSinkPtrArray sinks;
    BGSOnPlayerFallLongDistancesSinkPtrArray pendingRegisters;
    BGSOnPlayerFallLongDistancesSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_6();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnPlayerFallLongDistancesSource::BSTEventSource_dtor_6()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b300

// @f4 0x14044b390
// BSTEventSource<BGSOnPlayerFireWeaponEvent>::~BSTEventSource<BGSOnPlayerFireWeaponEvent>
namespace f4m_14044b3a0 {
struct BGSOnPlayerFireWeaponEventSink;  // BSTEventSink<BGSOnPlayerFireWeaponEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerFireWeaponEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerFireWeaponEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnPlayerFireWeaponEvent>
struct BGSOnPlayerFireWeaponEventSource {
    BSSpinLock lock;
    BGSOnPlayerFireWeaponEventSinkPtrArray sinks;
    BGSOnPlayerFireWeaponEventSinkPtrArray pendingRegisters;
    BGSOnPlayerFireWeaponEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_7();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnPlayerFireWeaponEventSource::BSTEventSource_dtor_7()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b3a0

// @f4 0x14044b430
// BSTEventSource<BGSOnPlayerHealTeammateEvent>::~BSTEventSource<BGSOnPlayerHealTeammateEvent>
namespace f4m_14044b440 {
struct BGSOnPlayerHealTeammateEventSink;  // BSTEventSink<BGSOnPlayerHealTeammateEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerHealTeammateEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerHealTeammateEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnPlayerHealTeammateEvent>
struct BGSOnPlayerHealTeammateEventSource {
    BSSpinLock lock;
    BGSOnPlayerHealTeammateEventSinkPtrArray sinks;
    BGSOnPlayerHealTeammateEventSinkPtrArray pendingRegisters;
    BGSOnPlayerHealTeammateEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_8();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnPlayerHealTeammateEventSource::BSTEventSource_dtor_8()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b440

// @f4 0x14044b4d0
// BSTEventSource<BGSOnPlayerModArmorWeaponEvent>::~BSTEventSource<BGSOnPlayerModArmorWeaponEvent>
namespace f4m_14044b4e0 {
struct BGSOnPlayerModArmorWeaponEventSink;  // BSTEventSink<BGSOnPlayerModArmorWeaponEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerModArmorWeaponEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerModArmorWeaponEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnPlayerModArmorWeaponEvent>
struct BGSOnPlayerModArmorWeaponEventSource {
    BSSpinLock lock;
    BGSOnPlayerModArmorWeaponEventSinkPtrArray sinks;
    BGSOnPlayerModArmorWeaponEventSinkPtrArray pendingRegisters;
    BGSOnPlayerModArmorWeaponEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_9();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnPlayerModArmorWeaponEventSource::BSTEventSource_dtor_9()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b4e0

// @f4 0x14044b570
// BSTEventSource<BGSOnPlayerModRobotEvent>::~BSTEventSource<BGSOnPlayerModRobotEvent>
namespace f4m_14044b580 {
struct BGSOnPlayerModRobotEventSink;  // BSTEventSink<BGSOnPlayerModRobotEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerModRobotEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerModRobotEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnPlayerModRobotEvent>
struct BGSOnPlayerModRobotEventSource {
    BSSpinLock lock;
    BGSOnPlayerModRobotEventSinkPtrArray sinks;
    BGSOnPlayerModRobotEventSinkPtrArray pendingRegisters;
    BGSOnPlayerModRobotEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_10();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnPlayerModRobotEventSource::BSTEventSource_dtor_10()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b580

// @f4 0x14044b610
// BSTEventSource<BGSOnPlayerSwimmingEvent>::~BSTEventSource<BGSOnPlayerSwimmingEvent>
namespace f4m_14044b620 {
struct BGSOnPlayerSwimmingEventSink;  // BSTEventSink<BGSOnPlayerSwimmingEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerSwimmingEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerSwimmingEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnPlayerSwimmingEvent>
struct BGSOnPlayerSwimmingEventSource {
    BSSpinLock lock;
    BGSOnPlayerSwimmingEventSinkPtrArray sinks;
    BGSOnPlayerSwimmingEventSinkPtrArray pendingRegisters;
    BGSOnPlayerSwimmingEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_11();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnPlayerSwimmingEventSource::BSTEventSource_dtor_11()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b620

// @f4 0x14044b6b0
// BSTEventSource<BGSOnPlayerUseWorkBenchEvent>::~BSTEventSource<BGSOnPlayerUseWorkBenchEvent>
namespace f4m_14044b6c0 {
struct BGSOnPlayerUseWorkBenchEventSink;  // BSTEventSink<BGSOnPlayerUseWorkBenchEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnPlayerUseWorkBenchEvent>*, BSTArrayHeapAllocator>
struct BGSOnPlayerUseWorkBenchEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnPlayerUseWorkBenchEvent>
struct BGSOnPlayerUseWorkBenchEventSource {
    BSSpinLock lock;
    BGSOnPlayerUseWorkBenchEventSinkPtrArray sinks;
    BGSOnPlayerUseWorkBenchEventSinkPtrArray pendingRegisters;
    BGSOnPlayerUseWorkBenchEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_12();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnPlayerUseWorkBenchEventSource::BSTEventSource_dtor_12()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b6c0

// @f4 0x14044b750
// BSTEventSource<BGSOnSpeechChallengeAvailable>::~BSTEventSource<BGSOnSpeechChallengeAvailable>
namespace f4m_14044b760 {
struct BGSOnSpeechChallengeAvailableSink;  // BSTEventSink<BGSOnSpeechChallengeAvailable>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSOnSpeechChallengeAvailable>*, BSTArrayHeapAllocator>
struct BGSOnSpeechChallengeAvailableSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSOnSpeechChallengeAvailable>
struct BGSOnSpeechChallengeAvailableSource {
    BSSpinLock lock;
    BGSOnSpeechChallengeAvailableSinkPtrArray sinks;
    BGSOnSpeechChallengeAvailableSinkPtrArray pendingRegisters;
    BGSOnSpeechChallengeAvailableSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_13();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSOnSpeechChallengeAvailableSource::BSTEventSource_dtor_13()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b760

// @f4 0x14044b7f0
// BSTEventSource<BGSRadiationDamageEvent>::~BSTEventSource<BGSRadiationDamageEvent>
namespace f4m_14044b800 {
struct BGSRadiationDamageEventSink;  // BSTEventSink<BGSRadiationDamageEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSRadiationDamageEvent>*, BSTArrayHeapAllocator>
struct BGSRadiationDamageEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSRadiationDamageEvent>
struct BGSRadiationDamageEventSource {
    BSSpinLock lock;
    BGSRadiationDamageEventSinkPtrArray sinks;
    BGSRadiationDamageEventSinkPtrArray pendingRegisters;
    BGSRadiationDamageEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_14();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSRadiationDamageEventSource::BSTEventSource_dtor_14()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b800

// @f4 0x14044b890
// BSTEventSource<HolotapeChatterEvent>::~BSTEventSource<HolotapeChatterEvent>
namespace f4m_14044b8a0 {
struct HolotapeChatterEventSink;  // BSTEventSink<HolotapeChatterEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<HolotapeChatterEvent>*, BSTArrayHeapAllocator>
struct HolotapeChatterEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<HolotapeChatterEvent>
struct HolotapeChatterEventSource {
    BSSpinLock lock;
    HolotapeChatterEventSinkPtrArray sinks;
    HolotapeChatterEventSinkPtrArray pendingRegisters;
    HolotapeChatterEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_15();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void HolotapeChatterEventSource::BSTEventSource_dtor_15()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b8a0

// @f4 0x14044b930
// BSTEventSource<HolotapePlayEvent>::~BSTEventSource<HolotapePlayEvent>
namespace f4m_14044b940 {
struct HolotapePlayEventSink;  // BSTEventSink<HolotapePlayEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<HolotapePlayEvent>*, BSTArrayHeapAllocator>
struct HolotapePlayEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<HolotapePlayEvent>
struct HolotapePlayEventSource {
    BSSpinLock lock;
    HolotapePlayEventSinkPtrArray sinks;
    HolotapePlayEventSinkPtrArray pendingRegisters;
    HolotapePlayEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_16();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void HolotapePlayEventSource::BSTEventSource_dtor_16()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b940

// @f4 0x14044b9d0
// BSTEventSource<TESActivateEvent>::~BSTEventSource<TESActivateEvent>
namespace f4m_14044b9e0 {
struct TESActivateEventSink;  // BSTEventSink<TESActivateEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESActivateEvent>*, BSTArrayHeapAllocator>
struct TESActivateEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESActivateEvent>
struct TESActivateEventSource {
    BSSpinLock lock;
    TESActivateEventSinkPtrArray sinks;
    TESActivateEventSinkPtrArray pendingRegisters;
    TESActivateEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_17();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESActivateEventSource::BSTEventSource_dtor_17()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044b9e0

// @f4 0x14044ba70
// BSTEventSource<TESActiveEffectApplyRemoveEvent>::~BSTEventSource<TESActiveEffectApplyRemoveEvent>
namespace f4m_14044ba80 {
struct TESActiveEffectApplyRemoveEventSink;  // BSTEventSink<TESActiveEffectApplyRemoveEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESActiveEffectApplyRemoveEvent>*, BSTArrayHeapAllocator>
struct TESActiveEffectApplyRemoveEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESActiveEffectApplyRemoveEvent>
struct TESActiveEffectApplyRemoveEventSource {
    BSSpinLock lock;
    TESActiveEffectApplyRemoveEventSinkPtrArray sinks;
    TESActiveEffectApplyRemoveEventSinkPtrArray pendingRegisters;
    TESActiveEffectApplyRemoveEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_18();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESActiveEffectApplyRemoveEventSource::BSTEventSource_dtor_18()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044ba80

// @f4 0x14044bb10
// BSTEventSource<TESActorLocationChangeEvent>::~BSTEventSource<TESActorLocationChangeEvent>
namespace f4m_14044bb20 {
struct TESActorLocationChangeEventSink;  // BSTEventSink<TESActorLocationChangeEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESActorLocationChangeEvent>*, BSTArrayHeapAllocator>
struct TESActorLocationChangeEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESActorLocationChangeEvent>
struct TESActorLocationChangeEventSource {
    BSSpinLock lock;
    TESActorLocationChangeEventSinkPtrArray sinks;
    TESActorLocationChangeEventSinkPtrArray pendingRegisters;
    TESActorLocationChangeEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_19();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESActorLocationChangeEventSource::BSTEventSource_dtor_19()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044bb20

// @f4 0x14044bbb0
// BSTEventSource<TESBookReadEvent>::~BSTEventSource<TESBookReadEvent>
namespace f4m_14044bbc0 {
struct TESBookReadEventSink;  // BSTEventSink<TESBookReadEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESBookReadEvent>*, BSTArrayHeapAllocator>
struct TESBookReadEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESBookReadEvent>
struct TESBookReadEventSource {
    BSSpinLock lock;
    TESBookReadEventSinkPtrArray sinks;
    TESBookReadEventSinkPtrArray pendingRegisters;
    TESBookReadEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_20();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESBookReadEventSource::BSTEventSource_dtor_20()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044bbc0

// @f4 0x14044bc50
// BSTEventSource<TESCellAttachDetachEvent>::~BSTEventSource<TESCellAttachDetachEvent>
namespace f4m_14044bc60 {
struct TESCellAttachDetachEventSink;  // BSTEventSink<TESCellAttachDetachEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct TESCellAttachDetachEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESCellAttachDetachEvent>
struct TESCellAttachDetachEventSource {
    BSSpinLock lock;
    TESCellAttachDetachEventSinkPtrArray sinks;
    TESCellAttachDetachEventSinkPtrArray pendingRegisters;
    TESCellAttachDetachEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_21();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESCellAttachDetachEventSource::BSTEventSource_dtor_21()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044bc60

// @f4 0x14044bcf0
// BSTEventSource<TESCellFullyLoadedEvent>::~BSTEventSource<TESCellFullyLoadedEvent>
namespace f4m_14044bd00 {
struct TESCellFullyLoadedEventSink;  // BSTEventSink<TESCellFullyLoadedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCellFullyLoadedEvent>*, BSTArrayHeapAllocator>
struct TESCellFullyLoadedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESCellFullyLoadedEvent>
struct TESCellFullyLoadedEventSource {
    BSSpinLock lock;
    TESCellFullyLoadedEventSinkPtrArray sinks;
    TESCellFullyLoadedEventSinkPtrArray pendingRegisters;
    TESCellFullyLoadedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_22();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESCellFullyLoadedEventSource::BSTEventSource_dtor_22()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044bd00

// @f4 0x14044bd90
// BSTEventSource<TESCellReadyToApplyDecalsEvent>::~BSTEventSource<TESCellReadyToApplyDecalsEvent>
namespace f4m_14044bda0 {
struct TESCellReadyToApplyDecalsEventSink;  // BSTEventSink<TESCellReadyToApplyDecalsEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCellReadyToApplyDecalsEvent>*, BSTArrayHeapAllocator>
struct TESCellReadyToApplyDecalsEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESCellReadyToApplyDecalsEvent>
struct TESCellReadyToApplyDecalsEventSource {
    BSSpinLock lock;
    TESCellReadyToApplyDecalsEventSinkPtrArray sinks;
    TESCellReadyToApplyDecalsEventSinkPtrArray pendingRegisters;
    TESCellReadyToApplyDecalsEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_23();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESCellReadyToApplyDecalsEventSource::BSTEventSource_dtor_23()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044bda0

// @f4 0x14044be30
// BSTEventSource<TESCombatEvent>::~BSTEventSource<TESCombatEvent>
namespace f4m_14044be40 {
struct TESCombatEventSink;  // BSTEventSink<TESCombatEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCombatEvent>*, BSTArrayHeapAllocator>
struct TESCombatEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESCombatEvent>
struct TESCombatEventSource {
    BSSpinLock lock;
    TESCombatEventSinkPtrArray sinks;
    TESCombatEventSinkPtrArray pendingRegisters;
    TESCombatEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_24();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESCombatEventSource::BSTEventSource_dtor_24()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044be40

// @f4 0x14044bed0
// BSTEventSource<TESCommandModeCompleteCommandEvent>::~BSTEventSource<TESCommandModeCompleteCommandEvent>
namespace f4m_14044bee0 {
struct TESCommandModeCompleteCommandEventSink;  // BSTEventSink<TESCommandModeCompleteCommandEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCommandModeCompleteCommandEvent>*, BSTArrayHeapAllocator>
struct TESCommandModeCompleteCommandEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESCommandModeCompleteCommandEvent>
struct TESCommandModeCompleteCommandEventSource {
    BSSpinLock lock;
    TESCommandModeCompleteCommandEventSinkPtrArray sinks;
    TESCommandModeCompleteCommandEventSinkPtrArray pendingRegisters;
    TESCommandModeCompleteCommandEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_25();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESCommandModeCompleteCommandEventSource::BSTEventSource_dtor_25()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044bee0

// @f4 0x14044bf70
// BSTEventSource<TESCommandModeEnterEvent>::~BSTEventSource<TESCommandModeEnterEvent>
namespace f4m_14044bf80 {
struct TESCommandModeEnterEventSink;  // BSTEventSink<TESCommandModeEnterEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCommandModeEnterEvent>*, BSTArrayHeapAllocator>
struct TESCommandModeEnterEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESCommandModeEnterEvent>
struct TESCommandModeEnterEventSource {
    BSSpinLock lock;
    TESCommandModeEnterEventSinkPtrArray sinks;
    TESCommandModeEnterEventSinkPtrArray pendingRegisters;
    TESCommandModeEnterEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_26();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESCommandModeEnterEventSource::BSTEventSource_dtor_26()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044bf80

// @f4 0x14044c010
// BSTEventSource<TESCommandModeExitEvent>::~BSTEventSource<TESCommandModeExitEvent>
namespace f4m_14044c020 {
struct TESCommandModeExitEventSink;  // BSTEventSink<TESCommandModeExitEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCommandModeExitEvent>*, BSTArrayHeapAllocator>
struct TESCommandModeExitEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESCommandModeExitEvent>
struct TESCommandModeExitEventSource {
    BSSpinLock lock;
    TESCommandModeExitEventSinkPtrArray sinks;
    TESCommandModeExitEventSinkPtrArray pendingRegisters;
    TESCommandModeExitEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_27();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESCommandModeExitEventSource::BSTEventSource_dtor_27()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044c020

// @f4 0x14044c0b0
// BSTEventSource<TESCommandModeGiveCommandEvent>::~BSTEventSource<TESCommandModeGiveCommandEvent>
namespace f4m_14044c0c0 {
struct TESCommandModeGiveCommandEventSink;  // BSTEventSink<TESCommandModeGiveCommandEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESCommandModeGiveCommandEvent>*, BSTArrayHeapAllocator>
struct TESCommandModeGiveCommandEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESCommandModeGiveCommandEvent>
struct TESCommandModeGiveCommandEventSource {
    BSSpinLock lock;
    TESCommandModeGiveCommandEventSinkPtrArray sinks;
    TESCommandModeGiveCommandEventSinkPtrArray pendingRegisters;
    TESCommandModeGiveCommandEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_28();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESCommandModeGiveCommandEventSource::BSTEventSource_dtor_28()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044c0c0

// @f4 0x14044c150
// BSTEventSource<TESConsciousnessEvent>::~BSTEventSource<TESConsciousnessEvent>
namespace f4m_14044c160 {
struct TESConsciousnessEventSink;  // BSTEventSink<TESConsciousnessEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESConsciousnessEvent>*, BSTArrayHeapAllocator>
struct TESConsciousnessEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESConsciousnessEvent>
struct TESConsciousnessEventSource {
    BSSpinLock lock;
    TESConsciousnessEventSinkPtrArray sinks;
    TESConsciousnessEventSinkPtrArray pendingRegisters;
    TESConsciousnessEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_29();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESConsciousnessEventSource::BSTEventSource_dtor_29()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044c160

// @f4 0x14044c1f0
// BSTEventSource<TESContainerChangedEvent>::~BSTEventSource<TESContainerChangedEvent>
namespace f4m_14044c200 {
struct TESContainerChangedEventSink;  // BSTEventSink<TESContainerChangedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESContainerChangedEvent>*, BSTArrayHeapAllocator>
struct TESContainerChangedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESContainerChangedEvent>
struct TESContainerChangedEventSource {
    BSSpinLock lock;
    TESContainerChangedEventSinkPtrArray sinks;
    TESContainerChangedEventSinkPtrArray pendingRegisters;
    TESContainerChangedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_30();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESContainerChangedEventSource::BSTEventSource_dtor_30()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044c200

// @f4 0x14044c290
// BSTEventSource<TESDeathEvent>::~BSTEventSource<TESDeathEvent>
namespace f4m_14044c2a0 {
struct TESDeathEventSink;  // BSTEventSink<TESDeathEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESDeathEvent>*, BSTArrayHeapAllocator>
struct TESDeathEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESDeathEvent>
struct TESDeathEventSource {
    BSSpinLock lock;
    TESDeathEventSinkPtrArray sinks;
    TESDeathEventSinkPtrArray pendingRegisters;
    TESDeathEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_31();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESDeathEventSource::BSTEventSource_dtor_31()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044c2a0

// @f4 0x14044c330
// BSTEventSource<TESDeferredKillEvent>::~BSTEventSource<TESDeferredKillEvent>
namespace f4m_14044c340 {
struct TESDeferredKillEventSink;  // BSTEventSink<TESDeferredKillEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESDeferredKillEvent>*, BSTArrayHeapAllocator>
struct TESDeferredKillEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESDeferredKillEvent>
struct TESDeferredKillEventSource {
    BSSpinLock lock;
    TESDeferredKillEventSinkPtrArray sinks;
    TESDeferredKillEventSinkPtrArray pendingRegisters;
    TESDeferredKillEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_32();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESDeferredKillEventSource::BSTEventSource_dtor_32()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044c340

// @f4 0x14044c3d0
// BSTEventSource<TESDestructionStageChangedEvent>::~BSTEventSource<TESDestructionStageChangedEvent>
namespace f4m_14044c3e0 {
struct TESDestructionStageChangedEventSink;  // BSTEventSink<TESDestructionStageChangedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESDestructionStageChangedEvent>*, BSTArrayHeapAllocator>
struct TESDestructionStageChangedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESDestructionStageChangedEvent>
struct TESDestructionStageChangedEventSource {
    BSSpinLock lock;
    TESDestructionStageChangedEventSinkPtrArray sinks;
    TESDestructionStageChangedEventSinkPtrArray pendingRegisters;
    TESDestructionStageChangedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_33();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESDestructionStageChangedEventSource::BSTEventSource_dtor_33()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044c3e0

// @f4 0x14044c470
// BSTEventSource<TESEnterBleedoutEvent>::~BSTEventSource<TESEnterBleedoutEvent>
namespace f4m_14044c480 {
struct TESEnterBleedoutEventSink;  // BSTEventSink<TESEnterBleedoutEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESEnterBleedoutEvent>*, BSTArrayHeapAllocator>
struct TESEnterBleedoutEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESEnterBleedoutEvent>
struct TESEnterBleedoutEventSource {
    BSSpinLock lock;
    TESEnterBleedoutEventSinkPtrArray sinks;
    TESEnterBleedoutEventSinkPtrArray pendingRegisters;
    TESEnterBleedoutEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_34();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESEnterBleedoutEventSource::BSTEventSource_dtor_34()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044c480

// @f4 0x14044c510
// BSTEventSource<TESEnterSneakingEvent>::~BSTEventSource<TESEnterSneakingEvent>
namespace f4m_14044c520 {
struct TESEnterSneakingEventSink;  // BSTEventSink<TESEnterSneakingEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESEnterSneakingEvent>*, BSTArrayHeapAllocator>
struct TESEnterSneakingEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESEnterSneakingEvent>
struct TESEnterSneakingEventSource {
    BSSpinLock lock;
    TESEnterSneakingEventSinkPtrArray sinks;
    TESEnterSneakingEventSinkPtrArray pendingRegisters;
    TESEnterSneakingEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_35();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESEnterSneakingEventSource::BSTEventSource_dtor_35()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044c520

// @f4 0x14044c5b0
// BSTEventSource<TESEquipEvent>::~BSTEventSource<TESEquipEvent>
namespace f4m_14044c5c0 {
struct TESEquipEventSink;  // BSTEventSink<TESEquipEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESEquipEvent>*, BSTArrayHeapAllocator>
struct TESEquipEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESEquipEvent>
struct TESEquipEventSource {
    BSSpinLock lock;
    TESEquipEventSinkPtrArray sinks;
    TESEquipEventSinkPtrArray pendingRegisters;
    TESEquipEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_36();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESEquipEventSource::BSTEventSource_dtor_36()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044c5c0

// @f4 0x14044c650
// BSTEventSource<TESEscortWaitStartEvent>::~BSTEventSource<TESEscortWaitStartEvent>
namespace f4m_14044c660 {
struct TESEscortWaitStartEventSink;  // BSTEventSink<TESEscortWaitStartEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESEscortWaitStartEvent>*, BSTArrayHeapAllocator>
struct TESEscortWaitStartEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESEscortWaitStartEvent>
struct TESEscortWaitStartEventSource {
    BSSpinLock lock;
    TESEscortWaitStartEventSinkPtrArray sinks;
    TESEscortWaitStartEventSinkPtrArray pendingRegisters;
    TESEscortWaitStartEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_37();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESEscortWaitStartEventSource::BSTEventSource_dtor_37()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044c660

// @f4 0x14044c6f0
// BSTEventSource<TESEscortWaitStopEvent>::~BSTEventSource<TESEscortWaitStopEvent>
namespace f4m_14044c700 {
struct TESEscortWaitStopEventSink;  // BSTEventSink<TESEscortWaitStopEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESEscortWaitStopEvent>*, BSTArrayHeapAllocator>
struct TESEscortWaitStopEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESEscortWaitStopEvent>
struct TESEscortWaitStopEventSource {
    BSSpinLock lock;
    TESEscortWaitStopEventSinkPtrArray sinks;
    TESEscortWaitStopEventSinkPtrArray pendingRegisters;
    TESEscortWaitStopEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_38();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESEscortWaitStopEventSource::BSTEventSource_dtor_38()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044c700

// @f4 0x14044c790
// BSTEventSource<TESExitFurnitureEvent>::~BSTEventSource<TESExitFurnitureEvent>
namespace f4m_14044c7a0 {
struct TESExitFurnitureEventSink;  // BSTEventSink<TESExitFurnitureEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESExitFurnitureEvent>*, BSTArrayHeapAllocator>
struct TESExitFurnitureEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESExitFurnitureEvent>
struct TESExitFurnitureEventSource {
    BSSpinLock lock;
    TESExitFurnitureEventSinkPtrArray sinks;
    TESExitFurnitureEventSinkPtrArray pendingRegisters;
    TESExitFurnitureEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_39();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESExitFurnitureEventSource::BSTEventSource_dtor_39()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044c7a0

// @f4 0x14044c830
// BSTEventSource<TESFormDeleteEvent>::~BSTEventSource<TESFormDeleteEvent>
namespace f4m_14044c840 {
struct TESFormDeleteEventSink;  // BSTEventSink<TESFormDeleteEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESFormDeleteEvent>*, BSTArrayHeapAllocator>
struct TESFormDeleteEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESFormDeleteEvent>
struct TESFormDeleteEventSource {
    BSSpinLock lock;
    TESFormDeleteEventSinkPtrArray sinks;
    TESFormDeleteEventSinkPtrArray pendingRegisters;
    TESFormDeleteEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_40();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESFormDeleteEventSource::BSTEventSource_dtor_40()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044c840

// @f4 0x14044c8d0
// BSTEventSource<TESFormIDRemapEvent>::~BSTEventSource<TESFormIDRemapEvent>
namespace f4m_14044c8e0 {
struct TESFormIDRemapEventSink;  // BSTEventSink<TESFormIDRemapEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESFormIDRemapEvent>*, BSTArrayHeapAllocator>
struct TESFormIDRemapEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESFormIDRemapEvent>
struct TESFormIDRemapEventSource {
    BSSpinLock lock;
    TESFormIDRemapEventSinkPtrArray sinks;
    TESFormIDRemapEventSinkPtrArray pendingRegisters;
    TESFormIDRemapEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_41();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESFormIDRemapEventSource::BSTEventSource_dtor_41()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044c8e0

// @f4 0x14044c970
// BSTEventSource<TESFurnitureEvent>::~BSTEventSource<TESFurnitureEvent>
namespace f4m_14044c980 {
struct TESFurnitureEventSink;  // BSTEventSink<TESFurnitureEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESFurnitureEvent>*, BSTArrayHeapAllocator>
struct TESFurnitureEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESFurnitureEvent>
struct TESFurnitureEventSource {
    BSSpinLock lock;
    TESFurnitureEventSinkPtrArray sinks;
    TESFurnitureEventSinkPtrArray pendingRegisters;
    TESFurnitureEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_42();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESFurnitureEventSource::BSTEventSource_dtor_42()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044c980

// @f4 0x14044ca10
// BSTEventSource<TESGrabReleaseEvent>::~BSTEventSource<TESGrabReleaseEvent>
namespace f4m_14044ca20 {
struct TESGrabReleaseEventSink;  // BSTEventSink<TESGrabReleaseEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESGrabReleaseEvent>*, BSTArrayHeapAllocator>
struct TESGrabReleaseEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESGrabReleaseEvent>
struct TESGrabReleaseEventSource {
    BSSpinLock lock;
    TESGrabReleaseEventSinkPtrArray sinks;
    TESGrabReleaseEventSinkPtrArray pendingRegisters;
    TESGrabReleaseEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_43();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESGrabReleaseEventSource::BSTEventSource_dtor_43()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044ca20

// @f4 0x14044cab0
// BSTEventSource<TESInitScriptEvent>::~BSTEventSource<TESInitScriptEvent>
namespace f4m_14044cac0 {
struct TESInitScriptEventSink;  // BSTEventSink<TESInitScriptEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESInitScriptEvent>*, BSTArrayHeapAllocator>
struct TESInitScriptEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESInitScriptEvent>
struct TESInitScriptEventSource {
    BSSpinLock lock;
    TESInitScriptEventSinkPtrArray sinks;
    TESInitScriptEventSinkPtrArray pendingRegisters;
    TESInitScriptEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_44();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESInitScriptEventSource::BSTEventSource_dtor_44()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044cac0

// @f4 0x14044cb50
// BSTEventSource<TESLimbCrippleEvent>::~BSTEventSource<TESLimbCrippleEvent>
namespace f4m_14044cb60 {
struct TESLimbCrippleEventSink;  // BSTEventSink<TESLimbCrippleEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESLimbCrippleEvent>*, BSTArrayHeapAllocator>
struct TESLimbCrippleEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESLimbCrippleEvent>
struct TESLimbCrippleEventSource {
    BSSpinLock lock;
    TESLimbCrippleEventSinkPtrArray sinks;
    TESLimbCrippleEventSinkPtrArray pendingRegisters;
    TESLimbCrippleEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_45();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESLimbCrippleEventSource::BSTEventSource_dtor_45()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044cb60

// @f4 0x14044cbf0
// BSTEventSource<TESLoadGameEvent>::~BSTEventSource<TESLoadGameEvent>
namespace f4m_14044cc00 {
struct TESLoadGameEventSink;  // BSTEventSink<TESLoadGameEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESLoadGameEvent>*, BSTArrayHeapAllocator>
struct TESLoadGameEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESLoadGameEvent>
struct TESLoadGameEventSource {
    BSSpinLock lock;
    TESLoadGameEventSinkPtrArray sinks;
    TESLoadGameEventSinkPtrArray pendingRegisters;
    TESLoadGameEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_46();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESLoadGameEventSource::BSTEventSource_dtor_46()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044cc00

// @f4 0x14044cc90
// BSTEventSource<TESLocationClearedEvent>::~BSTEventSource<TESLocationClearedEvent>
namespace f4m_14044cca0 {
struct TESLocationClearedEventSink;  // BSTEventSink<TESLocationClearedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESLocationClearedEvent>*, BSTArrayHeapAllocator>
struct TESLocationClearedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESLocationClearedEvent>
struct TESLocationClearedEventSource {
    BSSpinLock lock;
    TESLocationClearedEventSinkPtrArray sinks;
    TESLocationClearedEventSinkPtrArray pendingRegisters;
    TESLocationClearedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_47();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESLocationClearedEventSource::BSTEventSource_dtor_47()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044cca0

// @f4 0x14044cd30
// BSTEventSource<TESLockChangedEvent>::~BSTEventSource<TESLockChangedEvent>
namespace f4m_14044cd40 {
struct TESLockChangedEventSink;  // BSTEventSink<TESLockChangedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESLockChangedEvent>*, BSTArrayHeapAllocator>
struct TESLockChangedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESLockChangedEvent>
struct TESLockChangedEventSource {
    BSSpinLock lock;
    TESLockChangedEventSinkPtrArray sinks;
    TESLockChangedEventSinkPtrArray pendingRegisters;
    TESLockChangedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_48();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESLockChangedEventSource::BSTEventSource_dtor_48()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044cd40

// @f4 0x14044cdd0
// BSTEventSource<TESMagicEffectApplyEvent>::~BSTEventSource<TESMagicEffectApplyEvent>
namespace f4m_14044cde0 {
struct TESMagicEffectApplyEventSink;  // BSTEventSink<TESMagicEffectApplyEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESMagicEffectApplyEvent>*, BSTArrayHeapAllocator>
struct TESMagicEffectApplyEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESMagicEffectApplyEvent>
struct TESMagicEffectApplyEventSource {
    BSSpinLock lock;
    TESMagicEffectApplyEventSinkPtrArray sinks;
    TESMagicEffectApplyEventSinkPtrArray pendingRegisters;
    TESMagicEffectApplyEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_49();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESMagicEffectApplyEventSource::BSTEventSource_dtor_49()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044cde0

// @f4 0x14044ce70
// BSTEventSource<TESMagicWardHitEvent>::~BSTEventSource<TESMagicWardHitEvent>
namespace f4m_14044ce80 {
struct TESMagicWardHitEventSink;  // BSTEventSink<TESMagicWardHitEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESMagicWardHitEvent>*, BSTArrayHeapAllocator>
struct TESMagicWardHitEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESMagicWardHitEvent>
struct TESMagicWardHitEventSource {
    BSSpinLock lock;
    TESMagicWardHitEventSinkPtrArray sinks;
    TESMagicWardHitEventSinkPtrArray pendingRegisters;
    TESMagicWardHitEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_50();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESMagicWardHitEventSource::BSTEventSource_dtor_50()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044ce80

// @f4 0x14044cf10
// BSTEventSource<TESObjectLoadedEvent>::~BSTEventSource<TESObjectLoadedEvent>
namespace f4m_14044cf20 {
struct TESObjectLoadedEventSink;  // BSTEventSink<TESObjectLoadedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESObjectLoadedEvent>*, BSTArrayHeapAllocator>
struct TESObjectLoadedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESObjectLoadedEvent>
struct TESObjectLoadedEventSource {
    BSSpinLock lock;
    TESObjectLoadedEventSinkPtrArray sinks;
    TESObjectLoadedEventSinkPtrArray pendingRegisters;
    TESObjectLoadedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_51();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESObjectLoadedEventSource::BSTEventSource_dtor_51()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044cf20

// @f4 0x14044cfb0
// BSTEventSource<TESObjectREFRTranslationEvent>::~BSTEventSource<TESObjectREFRTranslationEvent>
namespace f4m_14044cfc0 {
struct TESObjectREFRTranslationEventSink;  // BSTEventSink<TESObjectREFRTranslationEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESObjectREFRTranslationEvent>*, BSTArrayHeapAllocator>
struct TESObjectREFRTranslationEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESObjectREFRTranslationEvent>
struct TESObjectREFRTranslationEventSource {
    BSSpinLock lock;
    TESObjectREFRTranslationEventSinkPtrArray sinks;
    TESObjectREFRTranslationEventSinkPtrArray pendingRegisters;
    TESObjectREFRTranslationEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_52();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESObjectREFRTranslationEventSource::BSTEventSource_dtor_52()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044cfc0

// @f4 0x14044d050
// BSTEventSource<TESOnPCDialogueTargetEvent>::~BSTEventSource<TESOnPCDialogueTargetEvent>
namespace f4m_14044d060 {
struct TESOnPCDialogueTargetEventSink;  // BSTEventSink<TESOnPCDialogueTargetEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESOnPCDialogueTargetEvent>*, BSTArrayHeapAllocator>
struct TESOnPCDialogueTargetEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESOnPCDialogueTargetEvent>
struct TESOnPCDialogueTargetEventSource {
    BSSpinLock lock;
    TESOnPCDialogueTargetEventSinkPtrArray sinks;
    TESOnPCDialogueTargetEventSinkPtrArray pendingRegisters;
    TESOnPCDialogueTargetEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_53();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESOnPCDialogueTargetEventSource::BSTEventSource_dtor_53()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044d060

// @f4 0x14044d0f0
// BSTEventSource<TESOpenCloseEvent>::~BSTEventSource<TESOpenCloseEvent>
namespace f4m_14044d100 {
struct TESOpenCloseEventSink;  // BSTEventSink<TESOpenCloseEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESOpenCloseEvent>*, BSTArrayHeapAllocator>
struct TESOpenCloseEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESOpenCloseEvent>
struct TESOpenCloseEventSource {
    BSSpinLock lock;
    TESOpenCloseEventSinkPtrArray sinks;
    TESOpenCloseEventSinkPtrArray pendingRegisters;
    TESOpenCloseEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_54();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESOpenCloseEventSource::BSTEventSource_dtor_54()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044d100

// @f4 0x14044d190
// BSTEventSource<TESPackageEvent>::~BSTEventSource<TESPackageEvent>
namespace f4m_14044d1a0 {
struct TESPackageEventSink;  // BSTEventSink<TESPackageEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESPackageEvent>*, BSTArrayHeapAllocator>
struct TESPackageEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESPackageEvent>
struct TESPackageEventSource {
    BSSpinLock lock;
    TESPackageEventSinkPtrArray sinks;
    TESPackageEventSinkPtrArray pendingRegisters;
    TESPackageEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_55();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESPackageEventSource::BSTEventSource_dtor_55()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044d1a0

// @f4 0x14044d230
// BSTEventSource<TESPerkEntryRunEvent>::~BSTEventSource<TESPerkEntryRunEvent>
namespace f4m_14044d240 {
struct TESPerkEntryRunEventSink;  // BSTEventSink<TESPerkEntryRunEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESPerkEntryRunEvent>*, BSTArrayHeapAllocator>
struct TESPerkEntryRunEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESPerkEntryRunEvent>
struct TESPerkEntryRunEventSource {
    BSSpinLock lock;
    TESPerkEntryRunEventSinkPtrArray sinks;
    TESPerkEntryRunEventSinkPtrArray pendingRegisters;
    TESPerkEntryRunEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_56();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESPerkEntryRunEventSource::BSTEventSource_dtor_56()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044d240

// @f4 0x14044d2d0
// BSTEventSource<TESPickNewIdleEvent>::~BSTEventSource<TESPickNewIdleEvent>
namespace f4m_14044d2e0 {
struct TESPickNewIdleEventSink;  // BSTEventSink<TESPickNewIdleEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESPickNewIdleEvent>*, BSTArrayHeapAllocator>
struct TESPickNewIdleEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESPickNewIdleEvent>
struct TESPickNewIdleEventSource {
    BSSpinLock lock;
    TESPickNewIdleEventSinkPtrArray sinks;
    TESPickNewIdleEventSinkPtrArray pendingRegisters;
    TESPickNewIdleEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_57();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESPickNewIdleEventSource::BSTEventSource_dtor_57()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044d2e0

// @f4 0x14044d370
// BSTEventSource<TESPickpocketFailedEvent>::~BSTEventSource<TESPickpocketFailedEvent>
namespace f4m_14044d380 {
struct TESPickpocketFailedEventSink;  // BSTEventSink<TESPickpocketFailedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESPickpocketFailedEvent>*, BSTArrayHeapAllocator>
struct TESPickpocketFailedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESPickpocketFailedEvent>
struct TESPickpocketFailedEventSource {
    BSSpinLock lock;
    TESPickpocketFailedEventSinkPtrArray sinks;
    TESPickpocketFailedEventSinkPtrArray pendingRegisters;
    TESPickpocketFailedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_58();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESPickpocketFailedEventSource::BSTEventSource_dtor_58()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044d380

// @f4 0x14044d410
// BSTEventSource<TESQuestInitEvent>::~BSTEventSource<TESQuestInitEvent>
namespace f4m_14044d420 {
struct TESQuestInitEventSink;  // BSTEventSink<TESQuestInitEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESQuestInitEvent>*, BSTArrayHeapAllocator>
struct TESQuestInitEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESQuestInitEvent>
struct TESQuestInitEventSource {
    BSSpinLock lock;
    TESQuestInitEventSinkPtrArray sinks;
    TESQuestInitEventSinkPtrArray pendingRegisters;
    TESQuestInitEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_59();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESQuestInitEventSource::BSTEventSource_dtor_59()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044d420

// @f4 0x14044d4b0
// BSTEventSource<TESQuestStageEvent>::~BSTEventSource<TESQuestStageEvent>
namespace f4m_14044d4c0 {
struct TESQuestStageEventSink;  // BSTEventSink<TESQuestStageEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESQuestStageEvent>*, BSTArrayHeapAllocator>
struct TESQuestStageEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESQuestStageEvent>
struct TESQuestStageEventSource {
    BSSpinLock lock;
    TESQuestStageEventSinkPtrArray sinks;
    TESQuestStageEventSinkPtrArray pendingRegisters;
    TESQuestStageEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_60();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESQuestStageEventSource::BSTEventSource_dtor_60()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044d4c0

// @f4 0x14044d550
// BSTEventSource<TESQuestStageItemDoneEvent>::~BSTEventSource<TESQuestStageItemDoneEvent>
namespace f4m_14044d560 {
struct TESQuestStageItemDoneEventSink;  // BSTEventSink<TESQuestStageItemDoneEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESQuestStageItemDoneEvent>*, BSTArrayHeapAllocator>
struct TESQuestStageItemDoneEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESQuestStageItemDoneEvent>
struct TESQuestStageItemDoneEventSource {
    BSSpinLock lock;
    TESQuestStageItemDoneEventSinkPtrArray sinks;
    TESQuestStageItemDoneEventSinkPtrArray pendingRegisters;
    TESQuestStageItemDoneEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_61();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESQuestStageItemDoneEventSource::BSTEventSource_dtor_61()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044d560

// @f4 0x14044d5f0
// BSTEventSource<TESQuestStartStopEvent>::~BSTEventSource<TESQuestStartStopEvent>
namespace f4m_14044d600 {
struct TESQuestStartStopEventSink;  // BSTEventSink<TESQuestStartStopEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESQuestStartStopEvent>*, BSTArrayHeapAllocator>
struct TESQuestStartStopEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESQuestStartStopEvent>
struct TESQuestStartStopEventSource {
    BSSpinLock lock;
    TESQuestStartStopEventSinkPtrArray sinks;
    TESQuestStartStopEventSinkPtrArray pendingRegisters;
    TESQuestStartStopEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_62();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESQuestStartStopEventSource::BSTEventSource_dtor_62()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044d600

// @f4 0x14044d690
// BSTEventSource<TESResetEvent>::~BSTEventSource<TESResetEvent>
namespace f4m_14044d6a0 {
struct TESResetEventSink;  // BSTEventSink<TESResetEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESResetEvent>*, BSTArrayHeapAllocator>
struct TESResetEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESResetEvent>
struct TESResetEventSource {
    BSSpinLock lock;
    TESResetEventSinkPtrArray sinks;
    TESResetEventSinkPtrArray pendingRegisters;
    TESResetEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_63();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESResetEventSource::BSTEventSource_dtor_63()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044d6a0

// @f4 0x14044d730
// BSTEventSource<TESResolveNPCTemplatesEvent>::~BSTEventSource<TESResolveNPCTemplatesEvent>
namespace f4m_14044d740 {
struct TESResolveNPCTemplatesEventSink;  // BSTEventSink<TESResolveNPCTemplatesEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESResolveNPCTemplatesEvent>*, BSTArrayHeapAllocator>
struct TESResolveNPCTemplatesEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESResolveNPCTemplatesEvent>
struct TESResolveNPCTemplatesEventSource {
    BSSpinLock lock;
    TESResolveNPCTemplatesEventSinkPtrArray sinks;
    TESResolveNPCTemplatesEventSinkPtrArray pendingRegisters;
    TESResolveNPCTemplatesEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_64();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESResolveNPCTemplatesEventSource::BSTEventSource_dtor_64()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044d740

// @f4 0x14044d7d0
// BSTEventSource<TESSceneActionEvent>::~BSTEventSource<TESSceneActionEvent>
namespace f4m_14044d7e0 {
struct TESSceneActionEventSink;  // BSTEventSink<TESSceneActionEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESSceneActionEvent>*, BSTArrayHeapAllocator>
struct TESSceneActionEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESSceneActionEvent>
struct TESSceneActionEventSource {
    BSSpinLock lock;
    TESSceneActionEventSinkPtrArray sinks;
    TESSceneActionEventSinkPtrArray pendingRegisters;
    TESSceneActionEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_65();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESSceneActionEventSource::BSTEventSource_dtor_65()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044d7e0

// @f4 0x14044d870
// BSTEventSource<TESSceneEvent>::~BSTEventSource<TESSceneEvent>
namespace f4m_14044d880 {
struct TESSceneEventSink;  // BSTEventSink<TESSceneEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESSceneEvent>*, BSTArrayHeapAllocator>
struct TESSceneEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESSceneEvent>
struct TESSceneEventSource {
    BSSpinLock lock;
    TESSceneEventSinkPtrArray sinks;
    TESSceneEventSinkPtrArray pendingRegisters;
    TESSceneEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_66();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESSceneEventSource::BSTEventSource_dtor_66()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044d880

// @f4 0x14044d910
// BSTEventSource<TESScenePhaseEvent>::~BSTEventSource<TESScenePhaseEvent>
namespace f4m_14044d920 {
struct TESScenePhaseEventSink;  // BSTEventSink<TESScenePhaseEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESScenePhaseEvent>*, BSTArrayHeapAllocator>
struct TESScenePhaseEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESScenePhaseEvent>
struct TESScenePhaseEventSource {
    BSSpinLock lock;
    TESScenePhaseEventSinkPtrArray sinks;
    TESScenePhaseEventSinkPtrArray pendingRegisters;
    TESScenePhaseEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_67();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESScenePhaseEventSource::BSTEventSource_dtor_67()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044d920

// @f4 0x14044d9b0
// BSTEventSource<TESSellEvent>::~BSTEventSource<TESSellEvent>
namespace f4m_14044d9c0 {
struct TESSellEventSink;  // BSTEventSink<TESSellEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESSellEvent>*, BSTArrayHeapAllocator>
struct TESSellEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESSellEvent>
struct TESSellEventSource {
    BSSpinLock lock;
    TESSellEventSinkPtrArray sinks;
    TESSellEventSinkPtrArray pendingRegisters;
    TESSellEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_68();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESSellEventSource::BSTEventSource_dtor_68()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044d9c0

// @f4 0x14044da50
// BSTEventSource<TESSleepStartEvent>::~BSTEventSource<TESSleepStartEvent>
namespace f4m_14044da60 {
struct TESSleepStartEventSink;  // BSTEventSink<TESSleepStartEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESSleepStartEvent>*, BSTArrayHeapAllocator>
struct TESSleepStartEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESSleepStartEvent>
struct TESSleepStartEventSource {
    BSSpinLock lock;
    TESSleepStartEventSinkPtrArray sinks;
    TESSleepStartEventSinkPtrArray pendingRegisters;
    TESSleepStartEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_69();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESSleepStartEventSource::BSTEventSource_dtor_69()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044da60

// @f4 0x14044daf0
// BSTEventSource<TESSleepStopEvent>::~BSTEventSource<TESSleepStopEvent>
namespace f4m_14044db00 {
struct TESSleepStopEventSink;  // BSTEventSink<TESSleepStopEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESSleepStopEvent>*, BSTArrayHeapAllocator>
struct TESSleepStopEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESSleepStopEvent>
struct TESSleepStopEventSource {
    BSSpinLock lock;
    TESSleepStopEventSinkPtrArray sinks;
    TESSleepStopEventSinkPtrArray pendingRegisters;
    TESSleepStopEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_70();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESSleepStopEventSource::BSTEventSource_dtor_70()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044db00

// @f4 0x14044db90
// BSTEventSource<TESSpellCastEvent>::~BSTEventSource<TESSpellCastEvent>
namespace f4m_14044dba0 {
struct TESSpellCastEventSink;  // BSTEventSink<TESSpellCastEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESSpellCastEvent>*, BSTArrayHeapAllocator>
struct TESSpellCastEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESSpellCastEvent>
struct TESSpellCastEventSource {
    BSSpinLock lock;
    TESSpellCastEventSinkPtrArray sinks;
    TESSpellCastEventSinkPtrArray pendingRegisters;
    TESSpellCastEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_71();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESSpellCastEventSource::BSTEventSource_dtor_71()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044dba0

// @f4 0x14044dc30
// BSTEventSource<TESSwitchRaceCompleteEvent>::~BSTEventSource<TESSwitchRaceCompleteEvent>
namespace f4m_14044dc40 {
struct TESSwitchRaceCompleteEventSink;  // BSTEventSink<TESSwitchRaceCompleteEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESSwitchRaceCompleteEvent>*, BSTArrayHeapAllocator>
struct TESSwitchRaceCompleteEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESSwitchRaceCompleteEvent>
struct TESSwitchRaceCompleteEventSource {
    BSSpinLock lock;
    TESSwitchRaceCompleteEventSinkPtrArray sinks;
    TESSwitchRaceCompleteEventSinkPtrArray pendingRegisters;
    TESSwitchRaceCompleteEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_72();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESSwitchRaceCompleteEventSource::BSTEventSource_dtor_72()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044dc40

// @f4 0x14044dcd0
// BSTEventSource<TESTopicInfoEvent>::~BSTEventSource<TESTopicInfoEvent>
namespace f4m_14044dce0 {
struct TESTopicInfoEventSink;  // BSTEventSink<TESTopicInfoEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESTopicInfoEvent>*, BSTArrayHeapAllocator>
struct TESTopicInfoEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESTopicInfoEvent>
struct TESTopicInfoEventSource {
    BSSpinLock lock;
    TESTopicInfoEventSinkPtrArray sinks;
    TESTopicInfoEventSinkPtrArray pendingRegisters;
    TESTopicInfoEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_73();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESTopicInfoEventSource::BSTEventSource_dtor_73()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044dce0

// @f4 0x14044dd70
// BSTEventSource<TESTrackedStatsEvent>::~BSTEventSource<TESTrackedStatsEvent>
namespace f4m_14044dd80 {
struct TESTrackedStatsEventSink;  // BSTEventSink<TESTrackedStatsEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESTrackedStatsEvent>*, BSTArrayHeapAllocator>
struct TESTrackedStatsEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESTrackedStatsEvent>
struct TESTrackedStatsEventSource {
    BSSpinLock lock;
    TESTrackedStatsEventSinkPtrArray sinks;
    TESTrackedStatsEventSinkPtrArray pendingRegisters;
    TESTrackedStatsEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_74();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESTrackedStatsEventSource::BSTEventSource_dtor_74()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044dd80

// @f4 0x14044de10
// BSTEventSource<TESTrapHitEvent>::~BSTEventSource<TESTrapHitEvent>
namespace f4m_14044de20 {
struct TESTrapHitEventSink;  // BSTEventSink<TESTrapHitEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESTrapHitEvent>*, BSTArrayHeapAllocator>
struct TESTrapHitEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESTrapHitEvent>
struct TESTrapHitEventSource {
    BSSpinLock lock;
    TESTrapHitEventSinkPtrArray sinks;
    TESTrapHitEventSinkPtrArray pendingRegisters;
    TESTrapHitEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_75();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESTrapHitEventSource::BSTEventSource_dtor_75()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044de20

// @f4 0x14044deb0
// BSTEventSource<TESTriggerEnterEvent>::~BSTEventSource<TESTriggerEnterEvent>
namespace f4m_14044dec0 {
struct TESTriggerEnterEventSink;  // BSTEventSink<TESTriggerEnterEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESTriggerEnterEvent>*, BSTArrayHeapAllocator>
struct TESTriggerEnterEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESTriggerEnterEvent>
struct TESTriggerEnterEventSource {
    BSSpinLock lock;
    TESTriggerEnterEventSinkPtrArray sinks;
    TESTriggerEnterEventSinkPtrArray pendingRegisters;
    TESTriggerEnterEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_76();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESTriggerEnterEventSource::BSTEventSource_dtor_76()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044dec0

// @f4 0x14044df50
// BSTEventSource<TESTriggerEvent>::~BSTEventSource<TESTriggerEvent>
namespace f4m_14044df60 {
struct TESTriggerEventSink;  // BSTEventSink<TESTriggerEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESTriggerEvent>*, BSTArrayHeapAllocator>
struct TESTriggerEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESTriggerEvent>
struct TESTriggerEventSource {
    BSSpinLock lock;
    TESTriggerEventSinkPtrArray sinks;
    TESTriggerEventSinkPtrArray pendingRegisters;
    TESTriggerEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_77();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESTriggerEventSource::BSTEventSource_dtor_77()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044df60

// @f4 0x14044dff0
// BSTEventSource<TESTriggerLeaveEvent>::~BSTEventSource<TESTriggerLeaveEvent>
namespace f4m_14044e000 {
struct TESTriggerLeaveEventSink;  // BSTEventSink<TESTriggerLeaveEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESTriggerLeaveEvent>*, BSTArrayHeapAllocator>
struct TESTriggerLeaveEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESTriggerLeaveEvent>
struct TESTriggerLeaveEventSource {
    BSSpinLock lock;
    TESTriggerLeaveEventSinkPtrArray sinks;
    TESTriggerLeaveEventSinkPtrArray pendingRegisters;
    TESTriggerLeaveEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_78();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESTriggerLeaveEventSource::BSTEventSource_dtor_78()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044e000

// @f4 0x14044e090
// BSTEventSource<TESUniqueIDChangeEvent>::~BSTEventSource<TESUniqueIDChangeEvent>
namespace f4m_14044e0a0 {
struct TESUniqueIDChangeEventSink;  // BSTEventSink<TESUniqueIDChangeEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESUniqueIDChangeEvent>*, BSTArrayHeapAllocator>
struct TESUniqueIDChangeEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESUniqueIDChangeEvent>
struct TESUniqueIDChangeEventSource {
    BSSpinLock lock;
    TESUniqueIDChangeEventSinkPtrArray sinks;
    TESUniqueIDChangeEventSinkPtrArray pendingRegisters;
    TESUniqueIDChangeEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_79();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESUniqueIDChangeEventSource::BSTEventSource_dtor_79()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044e0a0

// @f4 0x14044e130
// BSTEventSource<TESWaitStartEvent>::~BSTEventSource<TESWaitStartEvent>
namespace f4m_14044e140 {
struct TESWaitStartEventSink;  // BSTEventSink<TESWaitStartEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESWaitStartEvent>*, BSTArrayHeapAllocator>
struct TESWaitStartEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESWaitStartEvent>
struct TESWaitStartEventSource {
    BSSpinLock lock;
    TESWaitStartEventSinkPtrArray sinks;
    TESWaitStartEventSinkPtrArray pendingRegisters;
    TESWaitStartEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_80();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESWaitStartEventSource::BSTEventSource_dtor_80()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044e140

// @f4 0x14044e1d0
// BSTEventSource<TESWaitStopEvent>::~BSTEventSource<TESWaitStopEvent>
namespace f4m_14044e1e0 {
struct TESWaitStopEventSink;  // BSTEventSink<TESWaitStopEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESWaitStopEvent>*, BSTArrayHeapAllocator>
struct TESWaitStopEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESWaitStopEvent>
struct TESWaitStopEventSource {
    BSSpinLock lock;
    TESWaitStopEventSinkPtrArray sinks;
    TESWaitStopEventSinkPtrArray pendingRegisters;
    TESWaitStopEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_81();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESWaitStopEventSource::BSTEventSource_dtor_81()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044e1e0

// @f4 0x14044e270
// BSTEventSource<TerminalMenuItemRunEvent>::~BSTEventSource<TerminalMenuItemRunEvent>
namespace f4m_14044e280 {
struct TerminalMenuItemRunEventSink;  // BSTEventSink<TerminalMenuItemRunEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>
struct TerminalMenuItemRunEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TerminalMenuItemRunEvent>
struct TerminalMenuItemRunEventSource {
    BSSpinLock lock;
    TerminalMenuItemRunEventSinkPtrArray sinks;
    TerminalMenuItemRunEventSinkPtrArray pendingRegisters;
    TerminalMenuItemRunEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_82();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TerminalMenuItemRunEventSource::BSTEventSource_dtor_82()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044e280

// @f4 0x14044e310
// BSTEventSource<WorkshopNPCTransferEvent>::~BSTEventSource<WorkshopNPCTransferEvent>
namespace f4m_14044e320 {
struct WorkshopNPCTransferEventSink;  // BSTEventSink<WorkshopNPCTransferEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>
struct WorkshopNPCTransferEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<WorkshopNPCTransferEvent>
struct WorkshopNPCTransferEventSource {
    BSSpinLock lock;
    WorkshopNPCTransferEventSinkPtrArray sinks;
    WorkshopNPCTransferEventSinkPtrArray pendingRegisters;
    WorkshopNPCTransferEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_83();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void WorkshopNPCTransferEventSource::BSTEventSource_dtor_83()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044e320

// @f4 0x14044e3b0
// BSTEventSource<TESHitEvent>::~BSTEventSource<TESHitEvent>
namespace f4m_14044e3c0 {
struct TESHitEventSink;  // BSTEventSink<TESHitEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>
struct TESHitEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESHitEvent>
struct TESHitEventSource {
    BSSpinLock lock;
    TESHitEventSinkPtrArray sinks;
    TESHitEventSinkPtrArray pendingRegisters;
    TESHitEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_84();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESHitEventSource::BSTEventSource_dtor_84()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14044e3c0

// @f4 0x140450ed0
// REFREventCallbacks::IEventCallback::`scalar deleting destructor'
namespace f4m_140450ee0 {
// REFREventCallbacks_IEventCallback_scalar_deleting_destructor: REFREventCallbacks::IEventCallback, virtual function slot 0 (the deleting
// destructor). Returns the object to its pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

namespace REFREventCallbacks
{
    class IEventCallback
    {
    public:
        virtual ~IEventCallback() {}

        IEventCallback* REFREventCallbacks_IEventCallback_scalar_deleting_destructor(unsigned int a_flags);
    };
}

REFREventCallbacks::IEventCallback* REFREventCallbacks::IEventCallback::REFREventCallbacks_IEventCallback_scalar_deleting_destructor(unsigned int a_flags)
{
    this->IEventCallback::~IEventCallback();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140450ee0

// @f4 0x140450f20
// REFREventCallbacks::IEventCallbackFactory::`scalar deleting destructor'
namespace f4m_140450f30 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c89aa8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* REFREventCallbacks_IEventCallbackFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c89aa8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}



}   // namespace f4m_140450f30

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

// @f4 0x1429ce240
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429ce250 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429ce250

// @f4 0x1429ce2a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429ce2b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429ce2b0

// @f4 0x1429ce2c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429ce2d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429ce2d0

// @f4 0x1429ce2e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429ce2f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429ce2f0

// @f4 0x1429ce300
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429ce310 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429ce310

// @f4 0x1429ce320
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429ce330 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1459d7654;
extern "C" float DAT_1459d7658;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1459d7654 = v;
    DAT_1459d7658 = v;
}
}   // namespace f4m_1429ce330

// @f4 0x1429ce350
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429ce360 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459d7644;
extern float DAT_1459d7648;

// Stores one shared float constant into three consecutive float globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_1459d7644 = fHk2BSScaleSC;
    DAT_1459d7648 = fHk2BSScaleSC;
}
}   // namespace f4m_1429ce360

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

// @f4 0x142b6a4b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6a4c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b6a4c0

// @f4 0x142b6a4c0
// ``anonymous namespace'::QSource<BGSEventProcessedEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a4d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7660;
void BSTEventSource_dtor(void *object);

void QSource_2_destroy_eventSource() { BSTEventSource_dtor(&DAT_1459d7660); }
}   // namespace f4m_142b6a4d0

// @f4 0x142b6a4d0
// ``anonymous namespace'::QSource<BGSLocationLoadedEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a4e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7ae0;
void BSTEventSource_dtor_2(void *object);

void QSource_2_destroy_eventSource_2() { BSTEventSource_dtor_2(&DAT_1459d7ae0); }
}   // namespace f4m_142b6a4e0

// @f4 0x142b6a4e0
// ``anonymous namespace'::QSource<BGSOnPlayerCompanionDismiss>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a4f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9220;
void BSTEventSource_dtor_3(void *object);

void QSource_2_destroy_eventSource_3() { BSTEventSource_dtor_3(&DAT_1459d9220); }
}   // namespace f4m_142b6a4f0

// @f4 0x142b6a4f0
// ``anonymous namespace'::QSource<BGSOnPlayerCreateRobotEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9340;
void BSTEventSource_dtor_4(void *object);

void QSource_2_destroy_eventSource_4() { BSTEventSource_dtor_4(&DAT_1459d9340); }
}   // namespace f4m_142b6a500

// @f4 0x142b6a500
// ``anonymous namespace'::QSource<BGSOnPlayerEnterVertibirdEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d94c0;
void BSTEventSource_dtor_5(void *object);

void QSource_2_destroy_eventSource_5() { BSTEventSource_dtor_5(&DAT_1459d94c0); }
}   // namespace f4m_142b6a510

// @f4 0x142b6a510
// ``anonymous namespace'::QSource<BGSOnPlayerFallLongDistances>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9280;
void BSTEventSource_dtor_6(void *object);

void QSource_2_destroy_eventSource_6() { BSTEventSource_dtor_6(&DAT_1459d9280); }
}   // namespace f4m_142b6a520

// @f4 0x142b6a520
// ``anonymous namespace'::QSource<BGSOnPlayerFireWeaponEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9400;
void BSTEventSource_dtor_7(void *object);

void QSource_2_destroy_eventSource_7() { BSTEventSource_dtor_7(&DAT_1459d9400); }
}   // namespace f4m_142b6a530

// @f4 0x142b6a530
// ``anonymous namespace'::QSource<BGSOnPlayerHealTeammateEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d91c0;
void BSTEventSource_dtor_8(void *object);

void QSource_2_destroy_eventSource_8() { BSTEventSource_dtor_8(&DAT_1459d91c0); }
}   // namespace f4m_142b6a540

// @f4 0x142b6a540
// ``anonymous namespace'::QSource<BGSOnPlayerModArmorWeaponEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d92e0;
void BSTEventSource_dtor_9(void *object);

void QSource_2_destroy_eventSource_9() { BSTEventSource_dtor_9(&DAT_1459d92e0); }
}   // namespace f4m_142b6a550

// @f4 0x142b6a550
// ``anonymous namespace'::QSource<BGSOnPlayerModRobotEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d93a0;
void BSTEventSource_dtor_10(void *object);

void QSource_2_destroy_eventSource_10() { BSTEventSource_dtor_10(&DAT_1459d93a0); }
}   // namespace f4m_142b6a560

// @f4 0x142b6a560
// ``anonymous namespace'::QSource<BGSOnPlayerSwimmingEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9460;
void BSTEventSource_dtor_11(void *object);

void QSource_2_destroy_eventSource_11() { BSTEventSource_dtor_11(&DAT_1459d9460); }
}   // namespace f4m_142b6a570

// @f4 0x142b6a570
// ``anonymous namespace'::QSource<BGSOnPlayerUseWorkBenchEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9520;
void BSTEventSource_dtor_12(void *object);

void QSource_2_destroy_eventSource_12() { BSTEventSource_dtor_12(&DAT_1459d9520); }
}   // namespace f4m_142b6a580

// @f4 0x142b6a580
// ``anonymous namespace'::QSource<BGSOnSpeechChallengeAvailable>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9580;
void BSTEventSource_dtor_13(void *object);

void QSource_2_destroy_eventSource_13() { BSTEventSource_dtor_13(&DAT_1459d9580); }
}   // namespace f4m_142b6a590

// @f4 0x142b6a590
// ``anonymous namespace'::QSource<BGSRadiationDamageEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a5a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9160;
void BSTEventSource_dtor_14(void *object);

void QSource_2_destroy_eventSource_14() { BSTEventSource_dtor_14(&DAT_1459d9160); }
}   // namespace f4m_142b6a5a0

// @f4 0x142b6a5a0
// ``anonymous namespace'::QSource<HolotapeChatterEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a5b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d81a0;
void BSTEventSource_dtor_15(void *object);

void QSource_2_destroy_eventSource_15() { BSTEventSource_dtor_15(&DAT_1459d81a0); }
}   // namespace f4m_142b6a5b0

// @f4 0x142b6a5b0
// ``anonymous namespace'::QSource<HolotapePlayEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a5c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8200;
void BSTEventSource_dtor_16(void *object);

void QSource_2_destroy_eventSource_16() { BSTEventSource_dtor_16(&DAT_1459d8200); }
}   // namespace f4m_142b6a5c0

// @f4 0x142b6a5c0
// ``anonymous namespace'::QSource<TESActivateEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a5d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7720;
void BSTEventSource_dtor_17(void *object);

void QSource_2_destroy_eventSource_17() { BSTEventSource_dtor_17(&DAT_1459d7720); }
}   // namespace f4m_142b6a5d0

// @f4 0x142b6a5d0
// ``anonymous namespace'::QSource<TESActiveEffectApplyRemoveEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a5e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d77e0;
void BSTEventSource_dtor_18(void *object);

void QSource_2_destroy_eventSource_18() { BSTEventSource_dtor_18(&DAT_1459d77e0); }
}   // namespace f4m_142b6a5e0

// @f4 0x142b6a5e0
// ``anonymous namespace'::QSource<TESActorLocationChangeEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a5f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7840;
void BSTEventSource_dtor_19(void *object);

void QSource_2_destroy_eventSource_19() { BSTEventSource_dtor_19(&DAT_1459d7840); }
}   // namespace f4m_142b6a5f0

// @f4 0x142b6a5f0
// ``anonymous namespace'::QSource<TESBookReadEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d78a0;
void BSTEventSource_dtor_20(void *object);

void QSource_2_destroy_eventSource_20() { BSTEventSource_dtor_20(&DAT_1459d78a0); }
}   // namespace f4m_142b6a600

// @f4 0x142b6a600
// ``anonymous namespace'::QSource<TESCellAttachDetachEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7900;
void BSTEventSource_dtor_21(void *object);

void QSource_2_destroy_eventSource_21() { BSTEventSource_dtor_21(&DAT_1459d7900); }
}   // namespace f4m_142b6a610

// @f4 0x142b6a610
// ``anonymous namespace'::QSource<TESCellFullyLoadedEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7960;
void BSTEventSource_dtor_22(void *object);

void QSource_2_destroy_eventSource_22() { BSTEventSource_dtor_22(&DAT_1459d7960); }
}   // namespace f4m_142b6a620

// @f4 0x142b6a620
// ``anonymous namespace'::QSource<TESCellReadyToApplyDecalsEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d79c0;
void BSTEventSource_dtor_23(void *object);

void QSource_2_destroy_eventSource_23() { BSTEventSource_dtor_23(&DAT_1459d79c0); }
}   // namespace f4m_142b6a630

// @f4 0x142b6a630
// ``anonymous namespace'::QSource<TESCombatEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7a20;
void BSTEventSource_dtor_24(void *object);

void QSource_2_destroy_eventSource_24() { BSTEventSource_dtor_24(&DAT_1459d7a20); }
}   // namespace f4m_142b6a640

// @f4 0x142b6a640
// ``anonymous namespace'::QSource<TESCommandModeCompleteCommandEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7de0;
void BSTEventSource_dtor_25(void *object);

void QSource_2_destroy_eventSource_25() { BSTEventSource_dtor_25(&DAT_1459d7de0); }
}   // namespace f4m_142b6a650

// @f4 0x142b6a650
// ``anonymous namespace'::QSource<TESCommandModeEnterEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7e40;
void BSTEventSource_dtor_26(void *object);

void QSource_2_destroy_eventSource_26() { BSTEventSource_dtor_26(&DAT_1459d7e40); }
}   // namespace f4m_142b6a660

// @f4 0x142b6a660
// ``anonymous namespace'::QSource<TESCommandModeExitEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7ea0;
void BSTEventSource_dtor_27(void *object);

void QSource_2_destroy_eventSource_27() { BSTEventSource_dtor_27(&DAT_1459d7ea0); }
}   // namespace f4m_142b6a670

// @f4 0x142b6a670
// ``anonymous namespace'::QSource<TESCommandModeGiveCommandEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7f00;
void BSTEventSource_dtor_28(void *object);

void QSource_2_destroy_eventSource_28() { BSTEventSource_dtor_28(&DAT_1459d7f00); }
}   // namespace f4m_142b6a680

// @f4 0x142b6a680
// ``anonymous namespace'::QSource<TESConsciousnessEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8fe0;
void BSTEventSource_dtor_29(void *object);

void QSource_2_destroy_eventSource_29() { BSTEventSource_dtor_29(&DAT_1459d8fe0); }
}   // namespace f4m_142b6a690

// @f4 0x142b6a690
// ``anonymous namespace'::QSource<TESContainerChangedEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a6a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7a80;
void BSTEventSource_dtor_30(void *object);

void QSource_2_destroy_eventSource_30() { BSTEventSource_dtor_30(&DAT_1459d7a80); }
}   // namespace f4m_142b6a6a0

// @f4 0x142b6a6a0
// ``anonymous namespace'::QSource<TESDeathEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a6b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7ba0;
void BSTEventSource_dtor_31(void *object);

void QSource_2_destroy_eventSource_31() { BSTEventSource_dtor_31(&DAT_1459d7ba0); }
}   // namespace f4m_142b6a6b0

// @f4 0x142b6a6b0
// ``anonymous namespace'::QSource<TESDeferredKillEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a6c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7b40;
void BSTEventSource_dtor_32(void *object);

void QSource_2_destroy_eventSource_32() { BSTEventSource_dtor_32(&DAT_1459d7b40); }
}   // namespace f4m_142b6a6c0

// @f4 0x142b6a6c0
// ``anonymous namespace'::QSource<TESDestructionStageChangedEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a6d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7c00;
void BSTEventSource_dtor_33(void *object);

void QSource_2_destroy_eventSource_33() { BSTEventSource_dtor_33(&DAT_1459d7c00); }
}   // namespace f4m_142b6a6d0

// @f4 0x142b6a6d0
// ``anonymous namespace'::QSource<TESEnterBleedoutEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a6e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7c60;
void BSTEventSource_dtor_34(void *object);

void QSource_2_destroy_eventSource_34() { BSTEventSource_dtor_34(&DAT_1459d7c60); }
}   // namespace f4m_142b6a6e0

// @f4 0x142b6a6e0
// ``anonymous namespace'::QSource<TESEnterSneakingEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a6f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7cc0;
void BSTEventSource_dtor_35(void *object);

void QSource_2_destroy_eventSource_35() { BSTEventSource_dtor_35(&DAT_1459d7cc0); }
}   // namespace f4m_142b6a6f0

// @f4 0x142b6a6f0
// ``anonymous namespace'::QSource<TESEquipEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7f60;
void BSTEventSource_dtor_36(void *object);

void QSource_2_destroy_eventSource_36() { BSTEventSource_dtor_36(&DAT_1459d7f60); }
}   // namespace f4m_142b6a700

// @f4 0x142b6a700
// ``anonymous namespace'::QSource<TESEscortWaitStartEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7d20;
void BSTEventSource_dtor_37(void *object);

void QSource_2_destroy_eventSource_37() { BSTEventSource_dtor_37(&DAT_1459d7d20); }
}   // namespace f4m_142b6a710

// @f4 0x142b6a710
// ``anonymous namespace'::QSource<TESEscortWaitStopEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7d80;
void BSTEventSource_dtor_38(void *object);

void QSource_2_destroy_eventSource_38() { BSTEventSource_dtor_38(&DAT_1459d7d80); }
}   // namespace f4m_142b6a720

// @f4 0x142b6a720
// ``anonymous namespace'::QSource<TESExitFurnitureEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7780;
void BSTEventSource_dtor_39(void *object);

void QSource_2_destroy_eventSource_39() { BSTEventSource_dtor_39(&DAT_1459d7780); }
}   // namespace f4m_142b6a730

// @f4 0x142b6a730
// ``anonymous namespace'::QSource<TESFormDeleteEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d7fc0;
void BSTEventSource_dtor_40(void *object);

void QSource_2_destroy_eventSource_40() { BSTEventSource_dtor_40(&DAT_1459d7fc0); }
}   // namespace f4m_142b6a740

// @f4 0x142b6a740
// ``anonymous namespace'::QSource<TESFormIDRemapEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a750 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8020;
void BSTEventSource_dtor_41(void *object);

void QSource_2_destroy_eventSource_41() { BSTEventSource_dtor_41(&DAT_1459d8020); }
}   // namespace f4m_142b6a750

// @f4 0x142b6a750
// ``anonymous namespace'::QSource<TESFurnitureEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8080;
void BSTEventSource_dtor_42(void *object);

void QSource_2_destroy_eventSource_42() { BSTEventSource_dtor_42(&DAT_1459d8080); }
}   // namespace f4m_142b6a760

// @f4 0x142b6a760
// ``anonymous namespace'::QSource<TESGrabReleaseEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d80e0;
void BSTEventSource_dtor_43(void *object);

void QSource_2_destroy_eventSource_43() { BSTEventSource_dtor_43(&DAT_1459d80e0); }
}   // namespace f4m_142b6a770

// @f4 0x142b6a770
// ``anonymous namespace'::QSource<TESInitScriptEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d82c0;
void BSTEventSource_dtor_44(void *object);

void QSource_2_destroy_eventSource_44() { BSTEventSource_dtor_44(&DAT_1459d82c0); }
}   // namespace f4m_142b6a780

// @f4 0x142b6a780
// ``anonymous namespace'::QSource<TESLimbCrippleEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9040;
void BSTEventSource_dtor_45(void *object);

void QSource_2_destroy_eventSource_45() { BSTEventSource_dtor_45(&DAT_1459d9040); }
}   // namespace f4m_142b6a790

// @f4 0x142b6a790
// ``anonymous namespace'::QSource<TESLoadGameEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a7a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d83e0;
void BSTEventSource_dtor_46(void *object);

void QSource_2_destroy_eventSource_46() { BSTEventSource_dtor_46(&DAT_1459d83e0); }
}   // namespace f4m_142b6a7a0

// @f4 0x142b6a7a0
// ``anonymous namespace'::QSource<TESLocationClearedEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a7b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8320;
void BSTEventSource_dtor_47(void *object);

void QSource_2_destroy_eventSource_85() { BSTEventSource_dtor_47(&DAT_1459d8320); }
}   // namespace f4m_142b6a7b0

// @f4 0x142b6a7b0
// ``anonymous namespace'::QSource<TESLockChangedEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a7c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8380;
void BSTEventSource_dtor_48(void *object);

void QSource_2_destroy_eventSource_48() { BSTEventSource_dtor_48(&DAT_1459d8380); }
}   // namespace f4m_142b6a7c0

// @f4 0x142b6a7c0
// ``anonymous namespace'::QSource<TESMagicEffectApplyEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a7d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8440;
void BSTEventSource_dtor_49(void *object);

void QSource_2_destroy_eventSource_49() { BSTEventSource_dtor_49(&DAT_1459d8440); }
}   // namespace f4m_142b6a7d0

// @f4 0x142b6a7d0
// ``anonymous namespace'::QSource<TESMagicWardHitEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a7e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d84a0;
void BSTEventSource_dtor_50(void *object);

void QSource_2_destroy_eventSource_50() { BSTEventSource_dtor_50(&DAT_1459d84a0); }
}   // namespace f4m_142b6a7e0

// @f4 0x142b6a7e0
// ``anonymous namespace'::QSource<TESObjectLoadedEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a7f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8500;
void BSTEventSource_dtor_51(void *object);

void QSource_2_destroy_eventSource_51() { BSTEventSource_dtor_51(&DAT_1459d8500); }
}   // namespace f4m_142b6a7f0

// @f4 0x142b6a7f0
// ``anonymous namespace'::QSource<TESObjectREFRTranslationEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8c80;
void BSTEventSource_dtor_52(void *object);

void QSource_2_destroy_eventSource_52() { BSTEventSource_dtor_52(&DAT_1459d8c80); }
}   // namespace f4m_142b6a800

// @f4 0x142b6a800
// ``anonymous namespace'::QSource<TESOnPCDialogueTargetEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9100;
void BSTEventSource_dtor_53(void *object);

void QSource_2_destroy_eventSource_53() { BSTEventSource_dtor_53(&DAT_1459d9100); }
}   // namespace f4m_142b6a810

// @f4 0x142b6a810
// ``anonymous namespace'::QSource<TESOpenCloseEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8560;
void BSTEventSource_dtor_54(void *object);

void QSource_2_destroy_eventSource_54() { BSTEventSource_dtor_54(&DAT_1459d8560); }
}   // namespace f4m_142b6a820

// @f4 0x142b6a820
// ``anonymous namespace'::QSource<TESPackageEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d85c0;
void BSTEventSource_dtor_55(void *object);

void QSource_2_destroy_eventSource_55() { BSTEventSource_dtor_55(&DAT_1459d85c0); }
}   // namespace f4m_142b6a830

// @f4 0x142b6a830
// ``anonymous namespace'::QSource<TESPerkEntryRunEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8620;
void BSTEventSource_dtor_56(void *object);

void QSource_2_destroy_eventSource_56() { BSTEventSource_dtor_56(&DAT_1459d8620); }
}   // namespace f4m_142b6a840

// @f4 0x142b6a840
// ``anonymous namespace'::QSource<TESPickNewIdleEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d90a0;
void BSTEventSource_dtor_57(void *object);

void QSource_2_destroy_eventSource_57() { BSTEventSource_dtor_57(&DAT_1459d90a0); }
}   // namespace f4m_142b6a850

// @f4 0x142b6a850
// ``anonymous namespace'::QSource<TESPickpocketFailedEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8680;
void BSTEventSource_dtor_58(void *object);

void QSource_2_destroy_eventSource_58() { BSTEventSource_dtor_58(&DAT_1459d8680); }
}   // namespace f4m_142b6a860

// @f4 0x142b6a860
// ``anonymous namespace'::QSource<TESQuestInitEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d86e0;
void BSTEventSource_dtor_59(void *object);

void QSource_2_destroy_eventSource_59() { BSTEventSource_dtor_59(&DAT_1459d86e0); }
}   // namespace f4m_142b6a870

// @f4 0x142b6a870
// ``anonymous namespace'::QSource<TESQuestStageEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8740;
void BSTEventSource_dtor_60(void *object);

void QSource_2_destroy_eventSource_60() { BSTEventSource_dtor_60(&DAT_1459d8740); }
}   // namespace f4m_142b6a880

// @f4 0x142b6a880
// ``anonymous namespace'::QSource<TESQuestStageItemDoneEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d87a0;
void BSTEventSource_dtor_61(void *object);

void QSource_2_destroy_eventSource_61() { BSTEventSource_dtor_61(&DAT_1459d87a0); }
}   // namespace f4m_142b6a890

// @f4 0x142b6a890
// ``anonymous namespace'::QSource<TESQuestStartStopEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a8a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8800;
void BSTEventSource_dtor_62(void *object);

void QSource_2_destroy_eventSource_62() { BSTEventSource_dtor_62(&DAT_1459d8800); }
}   // namespace f4m_142b6a8a0

// @f4 0x142b6a8a0
// ``anonymous namespace'::QSource<TESResetEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a8b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8860;
void BSTEventSource_dtor_63(void *object);

void QSource_2_destroy_eventSource_63() { BSTEventSource_dtor_63(&DAT_1459d8860); }
}   // namespace f4m_142b6a8b0

// @f4 0x142b6a8b0
// ``anonymous namespace'::QSource<TESResolveNPCTemplatesEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a8c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d88c0;
void BSTEventSource_dtor_64(void *object);

void QSource_2_destroy_eventSource_64() { BSTEventSource_dtor_64(&DAT_1459d88c0); }
}   // namespace f4m_142b6a8c0

// @f4 0x142b6a8c0
// ``anonymous namespace'::QSource<TESSceneActionEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a8d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8980;
void BSTEventSource_dtor_65(void *object);

void QSource_2_destroy_eventSource_65() { BSTEventSource_dtor_65(&DAT_1459d8980); }
}   // namespace f4m_142b6a8d0

// @f4 0x142b6a8d0
// ``anonymous namespace'::QSource<TESSceneEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a8e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8920;
void BSTEventSource_dtor_66(void *object);

void QSource_2_destroy_eventSource_66() { BSTEventSource_dtor_66(&DAT_1459d8920); }
}   // namespace f4m_142b6a8e0

// @f4 0x142b6a8e0
// ``anonymous namespace'::QSource<TESScenePhaseEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a8f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d89e0;
void BSTEventSource_dtor_67(void *object);

void QSource_2_destroy_eventSource_67() { BSTEventSource_dtor_67(&DAT_1459d89e0); }
}   // namespace f4m_142b6a8f0

// @f4 0x142b6a8f0
// ``anonymous namespace'::QSource<TESSellEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8a40;
void BSTEventSource_dtor_68(void *object);

void QSource_2_destroy_eventSource_68() { BSTEventSource_dtor_68(&DAT_1459d8a40); }
}   // namespace f4m_142b6a900

// @f4 0x142b6a900
// ``anonymous namespace'::QSource<TESSleepStartEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8aa0;
void BSTEventSource_dtor_69(void *object);

void QSource_2_destroy_eventSource_69() { BSTEventSource_dtor_69(&DAT_1459d8aa0); }
}   // namespace f4m_142b6a910

// @f4 0x142b6a910
// ``anonymous namespace'::QSource<TESSleepStopEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8b00;
void BSTEventSource_dtor_70(void *object);

void QSource_2_destroy_eventSource_70() { BSTEventSource_dtor_70(&DAT_1459d8b00); }
}   // namespace f4m_142b6a920

// @f4 0x142b6a920
// ``anonymous namespace'::QSource<TESSpellCastEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8b60;
void BSTEventSource_dtor_71(void *object);

void QSource_2_destroy_eventSource_71() { BSTEventSource_dtor_71(&DAT_1459d8b60); }
}   // namespace f4m_142b6a930

// @f4 0x142b6a930
// ``anonymous namespace'::QSource<TESSwitchRaceCompleteEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8f80;
void BSTEventSource_dtor_72(void *object);

void QSource_2_destroy_eventSource_72() { BSTEventSource_dtor_72(&DAT_1459d8f80); }
}   // namespace f4m_142b6a940

// @f4 0x142b6a940
// ``anonymous namespace'::QSource<TESTopicInfoEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8bc0;
void BSTEventSource_dtor_73(void *object);

void QSource_2_destroy_eventSource_73() { BSTEventSource_dtor_73(&DAT_1459d8bc0); }
}   // namespace f4m_142b6a950

// @f4 0x142b6a950
// ``anonymous namespace'::QSource<TESTrackedStatsEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8c20;
void BSTEventSource_dtor_74(void *object);

void QSource_2_destroy_eventSource_74() { BSTEventSource_dtor_74(&DAT_1459d8c20); }
}   // namespace f4m_142b6a960

// @f4 0x142b6a960
// ``anonymous namespace'::QSource<TESTrapHitEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8ce0;
void BSTEventSource_dtor_75(void *object);

void QSource_2_destroy_eventSource_75() { BSTEventSource_dtor_75(&DAT_1459d8ce0); }
}   // namespace f4m_142b6a970

// @f4 0x142b6a970
// ``anonymous namespace'::QSource<TESTriggerEnterEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8da0;
void BSTEventSource_dtor_76(void *object);

void QSource_2_destroy_eventSource_76() { BSTEventSource_dtor_76(&DAT_1459d8da0); }
}   // namespace f4m_142b6a980

// @f4 0x142b6a980
// ``anonymous namespace'::QSource<TESTriggerEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8d40;
void BSTEventSource_dtor_77(void *object);

void QSource_2_destroy_eventSource_77() { BSTEventSource_dtor_77(&DAT_1459d8d40); }
}   // namespace f4m_142b6a990

// @f4 0x142b6a990
// ``anonymous namespace'::QSource<TESTriggerLeaveEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a9a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8e00;
void BSTEventSource_dtor_78(void *object);

void QSource_2_destroy_eventSource_78() { BSTEventSource_dtor_78(&DAT_1459d8e00); }
}   // namespace f4m_142b6a9a0

// @f4 0x142b6a9a0
// ``anonymous namespace'::QSource<TESUniqueIDChangeEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a9b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8e60;
void BSTEventSource_dtor_79(void *object);

void QSource_2_destroy_eventSource_79() { BSTEventSource_dtor_79(&DAT_1459d8e60); }
}   // namespace f4m_142b6a9b0

// @f4 0x142b6a9b0
// ``anonymous namespace'::QSource<TESWaitStartEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a9c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8ec0;
void BSTEventSource_dtor_80(void *object);

void QSource_2_destroy_eventSource_80() { BSTEventSource_dtor_80(&DAT_1459d8ec0); }
}   // namespace f4m_142b6a9c0

// @f4 0x142b6a9c0
// ``anonymous namespace'::QSource<TESWaitStopEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a9d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8f20;
void BSTEventSource_dtor_81(void *object);

void QSource_2_destroy_eventSource_81() { BSTEventSource_dtor_81(&DAT_1459d8f20); }
}   // namespace f4m_142b6a9d0

// @f4 0x142b6a9d0
// ``anonymous namespace'::QSource<TerminalMenuItemRunEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a9e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d76c0;
void BSTEventSource_dtor_82(void *object);

void QSource_2_destroy_eventSource_82() { BSTEventSource_dtor_82(&DAT_1459d76c0); }
}   // namespace f4m_142b6a9e0

// @f4 0x142b6a9e0
// ``anonymous namespace'::QSource<WorkshopNPCTransferEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6a9f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8260;
void BSTEventSource_dtor_83(void *object);

void QSource_2_destroy_eventSource_83() { BSTEventSource_dtor_83(&DAT_1459d8260); }
}   // namespace f4m_142b6a9f0

// @f4 0x142b6a9f0
// ``anonymous namespace'::QSource<TESHitEvent>'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142b6aa00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d8140;
void BSTEventSource_dtor_84(void *object);

void QSource_2_destroy_eventSource_84() { BSTEventSource_dtor_84(&DAT_1459d8140); }
}   // namespace f4m_142b6aa00
