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
