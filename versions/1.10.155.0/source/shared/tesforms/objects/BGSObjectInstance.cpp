#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x1402f7b40
// BGSObjectInstance::BGSObjectInstance   bgsobjectinstance.cpp:24
namespace f4m_1402f7b50 {
class RefObject_1402f7b50
{
public:
    virtual void* Delete(uint32_t flags);
    volatile long refCount;         // 0x08 (low dword at +8)
};

struct Sub_1402f7b50
{
    char pad00[0x100];
    void* node;                     // 0x100
};

class Target_1402f7b50
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual Sub_1402f7b50* GetSub();
};

RefObject_1402f7b50* ExtraDataList_GetInstanceData(void* node);

struct Link_1402f7b50
{
    Target_1402f7b50* target;       // 0x00
    RefObject_1402f7b50* ref;       // 0x08

    Link_1402f7b50* BGSObjectInstance_ctor(Target_1402f7b50* t, RefObject_1402f7b50* r);
};

Link_1402f7b50* Link_1402f7b50::BGSObjectInstance_ctor(Target_1402f7b50* t, RefObject_1402f7b50* r)
{
    Target_1402f7b50** p = &target;
    *p = t;
    ref = r;
    if (r)
        _InterlockedIncrement(&r->refCount);
    if (t && t->GetSub() && !r)
    {
        RefObject_1402f7b50* newRef = ExtraDataList_GetInstanceData(t->GetSub()->node);
        RefObject_1402f7b50* old = ref;
        if (newRef != old)
        {
            if (newRef)
                _InterlockedIncrement(&newRef->refCount);
            ref = newRef;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Delete(1);
        }
    }
    return this;
}
}   // namespace f4m_1402f7b50

// @f4 0x1402f7be0
// BGSObjectInstance::BGSObjectInstance   bgsobjectinstance.cpp:37
namespace f4m_1402f7bf0 {
struct FUN_1402f7bf0_Object
{
    uint64_t      unk00;
    volatile long refCount; // 0x08
};

// Reasoned: copy constructor; copies the key and takes a reference to the object.
struct FUN_1402f7bf0_Ref
{
    FUN_1402f7bf0_Ref(const FUN_1402f7bf0_Ref& other);

    void*                 key;    // 0x00
    FUN_1402f7bf0_Object* object; // 0x08
};

FUN_1402f7bf0_Ref::FUN_1402f7bf0_Ref(const FUN_1402f7bf0_Ref& other) : key(other.key), object(other.object)
{
    if (other.object)
        _InterlockedIncrement(&other.object->refCount);
}
}   // namespace f4m_1402f7bf0

// @f4 0x1402f7c10
// BGSObjectInstance::operator=   bgsobjectinstance.cpp:44
namespace f4m_1402f7c20 {
struct SharedCounted_1402f7c20 {
    virtual void unk00(int flags) = 0;

    long refCount;
    uint32_t unkPad;
    uint64_t unk10;
};

struct SharedPair_1402f7c20 {
    uint64_t value;
    SharedCounted_1402f7c20* owner;
};

SharedPair_1402f7c20* BGSObjectInstance_op_assign(SharedPair_1402f7c20* dest, const SharedPair_1402f7c20* src)
{
    dest->value = src->value;
    SharedCounted_1402f7c20* incoming = src->owner;
    SharedCounted_1402f7c20* previous = dest->owner;
    if (incoming != previous) {
        if (incoming != 0) {
            _InterlockedIncrement(&incoming->refCount);
        }
        dest->owner = incoming;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0) {
            previous->unk00(1);
        }
    }
    return dest;
}
}   // namespace f4m_1402f7c20

// @f4 0x1402f7ce0
// BGSObjectInstance::LoadGame   bgsobjectinstance.cpp:63
namespace f4m_1402f7cf0 {
// BGSObjectInstance_LoadGame: resolves a reference handle and passes the reference (or null) on to the
// owner, keeping it alive for the call.

class HandleRefCounted
{
public:
    virtual ~HandleRefCounted() throw();
    virtual void DeleteThis() throw();

    volatile long refCountAndFlags;
};

class RefObjectBase
{
public:
    virtual ~RefObjectBase() throw();

    unsigned char pad08[0x18];
};

class TESObjectREFR : public RefObjectBase, public HandleRefCounted
{
};

struct RefPtr
{
    RefPtr() throw() : object(0) {}

    ~RefPtr() throw()
    {
        if (object) {
            HandleRefCounted* counted = object;
            if ((_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
                counted->DeleteThis();
            }
        }
    }

    TESObjectREFR* object;
};

struct RefHandle
{
    uint32_t value;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const RefHandle* a_handle, TESObjectREFR** a_ref) throw();

struct HandleUser
{
    void BGSObjectInstance_LoadGame(void* a_arg, const RefHandle* a_handle);
    void BGSObjectInstance_LoadGame_2(void* a_arg, TESObjectREFR* a_ref) throw();
};

void HandleUser::BGSObjectInstance_LoadGame(void* a_arg, const RefHandle* a_handle)
{
    TESObjectREFR* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(a_handle, &found);
    RefPtr ref;
    ref.object = found;
    BGSObjectInstance_LoadGame_2(a_arg, found);
}
}   // namespace f4m_1402f7cf0

// @f4 0x1402f7d60
// BGSObjectInstance::SaveGame   bgsobjectinstance.cpp:72
namespace f4m_1402f7d70 {
// BGSObjectInstance::SaveGame (0x1402f7d70)
// src: PDB symbol ?SaveGame@BGSObjectInstance@@QEBAXPEAVBGSSaveGameBuffer@@PEAVTESObjectREFR@@_N@Z


// src: PDB symbol ?GetInventoryItem@TESObjectREFR@@QEBAPEBVBGSInventoryItem@@PEBVTESBoundObject@@@Z
class TESBoundObject : public TESForm {};
class TBO_InstanceData;

// src: PDB symbol ?GetInstanceDataStack@BGSInventoryItem@@QEBAIPEBVTBO_InstanceData@@@Z
class BGSInventoryItem {
public:
    unsigned int GetInstanceDataStack(const TBO_InstanceData* apData) const;
};

// src: PDB symbol ?GetInventoryItem@TESObjectREFR@@QEBAPEBVBGSInventoryItem@@PEBVTESBoundObject@@@Z
class TESObjectREFR : public TESForm {
public:
    const BGSInventoryItem* GetInventoryItem(const TESBoundObject* apObject) const;
};

// src: PDB symbols ?SaveFormID@BGSSaveGameBuffer@@QEAAXPEBVTESForm@@I@Z, ?ExpandBuffer@BGSSaveGameBuffer@@IEAAXI@Z
class BGSSaveGameBuffer {
protected:
    void ExpandBuffer(unsigned int auiSize);

public:
    virtual ~BGSSaveGameBuffer();
    unsigned char* pBuffer;
    unsigned int uiSize;
    unsigned int uiPosition;

    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);

    void SaveDataBuffer(const void* apData, unsigned int auiSize) {
        if (auiSize == 4) {
            unsigned int uiVal = *(const unsigned int*)apData;
            unsigned int uiNewPos = uiPosition + auiSize;
            if (uiNewPos > uiSize) {
                ExpandBuffer(uiNewPos);
            }
            *(unsigned int*)(pBuffer + uiPosition) = uiVal;
            uiPosition = uiNewPos;
        } else {
            memmove(pBuffer + uiPosition, apData, auiSize);
        }
    }

    template <class T>
    void SaveData(const T& aData) {
        SaveDataBuffer(&aData, sizeof(T));
    }
};

// src: PDB symbol ?SaveGameWarning@@YAXPEBDZZ
void SaveGameWarning(const char* apFormat, ...);

template <class T>
class BSTSmartPointer {
public:
    T* pPointer;

    T* get() const { return pPointer; }
    operator bool() const { return pPointer != nullptr; }
};

// src: PDB symbol ?SaveGame@BGSObjectInstance@@QEBAXPEAVBGSSaveGameBuffer@@PEAVTESObjectREFR@@_N@Z
class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;

    void SaveGame(BGSSaveGameBuffer* apBuffer, TESObjectREFR* apRef, bool abUnused) const;
};

// src: PDB symbol ?SaveGame@BGSObjectInstance@@QEBAXPEAVBGSSaveGameBuffer@@PEAVTESObjectREFR@@_N@Z
void BGSObjectInstance::SaveGame(BGSSaveGameBuffer* apBuffer, TESObjectREFR* apRef, bool abUnused) const {
    apBuffer->SaveFormID(pObject, 0);
    unsigned int uiStack = 0xFFFFFFFF;
    if (pObject && spInstanceData.get()) {
        const TESBoundObject* pBoundObject = pObject->IsBoundObject() ? static_cast<const TESBoundObject*>(pObject) : nullptr;
        if (apRef && pBoundObject) {
            const BGSInventoryItem* pItem = apRef->GetInventoryItem(pBoundObject);
            uiStack = pItem ? pItem->GetInstanceDataStack(spInstanceData.get()) : 0xFFFFFFFF;
            if (uiStack == 0xFFFFFFFF) {
                SaveGameWarning(
                    "Stack or inventory item not found when saving object instance '%s' (%08X): Ref: '%s' (%08X) Item: %p Stack: %08X",
                    pObject->GetFormEditorID(), pObject->GetFormID(),
                    apRef->GetFormEditorID(), apRef->GetFormID(),
                    pItem, uiStack);
            }
        } else {
            SaveGameWarning(
                "Ref or bound object not found when saving object instance '%s' (%08X): Ref: '%s' (%08X) Bound Object: %p",
                pObject->GetFormEditorID(), pObject->GetFormID(),
                apRef ? apRef->GetFormEditorID() : "Not Found",
                apRef ? apRef->GetFormID() : 0,
                pBoundObject);
        }
    }
    apBuffer->SaveData(uiStack);
}
}   // namespace f4m_1402f7d70

// @f4 0x1402f80b0
// BGSObjectInstance::SaveGame   bgsobjectinstance.cpp:133
namespace f4m_1402f80c0 {
class DispatchInterface1402f80c0_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BGSObjectInstance_SaveGame(uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t BGSObjectInstance_SaveGame_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1402f80c0_16*>(arg2)->Invoke();
    return BGSObjectInstance_SaveGame(arg1, arg2, callResult1, 0);
}
}   // namespace f4m_1402f80c0

// @f4 0x1402f80f0
// BGSObjectInstance::LoadGame   bgsobjectinstance.cpp:140
namespace f4m_1402f8100 {
struct Arg1;

struct Member28_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x28];
	Member28_Arg1 k28;
};

unsigned __int64 BGSLoadFormData_GetReference(void*);
void BGSObjectInstance_LoadGame_2(unsigned __int64, Arg1*, unsigned __int64);

void BGSObjectInstance_LoadGame_3(unsigned __int64 auiArg0, Arg1* apArg1)
{
	unsigned __int64 r0 = BGSLoadFormData_GetReference(&apArg1->k28);
	BGSObjectInstance_LoadGame_2(auiArg0, apArg1, r0);
}
}   // namespace f4m_1402f8100

// @f4 0x1402f8140
// <lambda_9ed7844123936958b109346d33be5498>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402f8150 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_9ed78441_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402f8150

// @f4 0x1402f81c0
// <lambda_55462cb7a3de8d8d2e0df275dbaf5c13>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402f81d0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_55462cb7_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402f81d0

// @f4 0x1402f8250
// <lambda_296779ebda612c7411c7e42c0e56c839>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402f8260 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_296779eb_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402f8260

// @f4 0x1402f82a0
// <lambda_296779ebda612c7411c7e42c0e56c839>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402f82b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_296779eb(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402f82b0

// @f4 0x1402f8320
// <lambda_56461a606ca0827db1d763b41dfac8e7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402f8330 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_56461a60_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402f8330

// @f4 0x1402f8340
// <lambda_56461a606ca0827db1d763b41dfac8e7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402f8350 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_56461a60(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402f8350

// @f4 0x1429c2150
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c2160 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c2160

// @f4 0x142b632d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b632e0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b632e0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b632e0
