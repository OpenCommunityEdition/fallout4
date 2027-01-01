#include "f4_common.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include <new>

// @f4 0x140fba9b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fba9c0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fba9c0

// @f4 0x140fbaa00
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fbaa10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fbaa10

// @f4 0x140fbaa50
// SpawnData::InheritAndScale   hazard.cpp:60
namespace f4m_140fbaa60 {
struct Info_140fbaa60 {
    uint8_t unk00[0x14];          
    uint32_t flags;               
};

struct Self_140fbaa60 {
    void* entry;                  
    uint8_t unk08[0x38];          
    float field40;                
    float field44;                
    float field48;                
};

struct Object_140fbaa60 {
    uint8_t unk00[0x70];          
    uint32_t flags;               
};

Info_140fbaa60* BGSHazard_GetData(void* entry);
int MagicItem_GetLongestDuration(void* arg);
int MagicItem_GetLargestArea(void* arg);

void SpawnData_InheritAndScale(Self_140fbaa60* self, void* arg, Object_140fbaa60* mod, bool flag, float multiplier)
{
    if (self->entry != 0 && arg != 0)
    {
        void* entry = self->entry;
        Info_140fbaa60* info = BGSHazard_GetData(entry);
        if (((uint8_t)(info->flags >> 1) & 1) != 0)
            self->field40 = (float)MagicItem_GetLongestDuration(arg);

        info = BGSHazard_GetData(self->entry);
        if (((uint8_t)(info->flags >> 3) & 1) != 0)
            self->field44 = (float)MagicItem_GetLargestArea(arg);

        if (flag && mod != 0)
        {
            if (((uint8_t)(mod->flags >> 0x16) & 1) != 0)
                self->field40 = multiplier * self->field40;
            if (((uint8_t)(mod->flags >> 0x15) & 1) != 0)
                self->field48 = multiplier * self->field48;
        }
    }
}
}   // namespace f4m_140fbaa60

// @f4 0x140fbab30
// Hazard::Manager::Add   hazard.cpp:91
namespace f4m_140fbab40 {
// addr: 0x140fbab40
// src: PC_PDB_2019 0x140fbab40 (Hazard::Manager::Add)

// The engine's per-thread memory context, at offset 0x9c0 of the thread-local block.
// src: reasoned name
extern "C" __declspec(thread) unsigned int etMemContextS;

// The value a pointer handle holds when it names nothing.
extern const unsigned int BSUntypedPointerHandle_hNull;

// A handle to one hazard: only the number the handle manager gave it.
// src: PC_PDB_2019 (BSPointerHandle<Hazard>)
class HazardHandle_140fbab40
{
public:
    HazardHandle_140fbab40();

    unsigned int handle;
};

// The engine's dynamic array of hazard handles over the heap allocator:
// the allocator's block comes first, then the count.
class HazardHandleArray_140fbab40
{
public:
    unsigned int Find(const HazardHandle_140fbab40& arItem) const
    {
        unsigned int uiIndex = static_cast<unsigned int>(-1);
        for (unsigned int i = 0; i < base.size && uiIndex == static_cast<unsigned int>(-1); ++i)
        {
            if (static_cast<HazardHandle_140fbab40*>(allocator.data)[i].handle == arItem.handle)
                uiIndex = i;
        }
        return uiIndex;
    }

    void Push(const HazardHandle_140fbab40& arItem)
    {
        unsigned int uiAdded = base.AddUninitialized(
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&allocator), allocator.capacity,
            sizeof(HazardHandle_140fbab40));
        if (uiAdded != static_cast<unsigned int>(-1))
        {
            HazardHandle_140fbab40* pItem =
                &static_cast<HazardHandle_140fbab40*>(allocator.data)[uiAdded];
            if (pItem)
                pItem->handle = arItem.handle;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A hazard reference: the form part, then the handle-counted part.
// src: PC_PDB_2019 (Hazard)
class Hazard_140fbab40
{
public:
    unsigned char formData[0x20];    // 0x00
    void* pRefObjectVtable;          // 0x20
    unsigned int uiRefCount;         // 0x28
};

// The hazard manager.
// src: PC_PDB_2019 (Hazard::Manager)
class HazardManager_140fbab40
{
public:
    void Hazard_Manager_Add(Hazard_140fbab40* apHazard);

    void* pUnk00;                                // 0x00
    HazardHandleArray_140fbab40 listData;        // 0x08
};

// Creates a handle for a hazard through its handle manager.
// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Hazard>::CreateHandle)
HazardHandle_140fbab40 BSPointerHandleManagerInterface_CreateHandle(Hazard_140fbab40* apHazard);

// Sets the thread's memory context until it is put back.
// src: reasoned name
class ThreadMemoryContextScope_140fbab40
{
public:
    explicit ThreadMemoryContextScope_140fbab40(unsigned int aContext)
        : m_savedContext(etMemContextS) { etMemContextS = aContext; }
    void Leave() { etMemContextS = m_savedContext; }

private:
    unsigned int m_savedContext;
};

// Registers a hazard with the manager: it takes a handle for the hazard and puts it in the list, once.
// src: PC_PDB_2019 0x140fbab40
void HazardManager_140fbab40::Hazard_Manager_Add(Hazard_140fbab40* apHazard)
{
    ThreadMemoryContextScope_140fbab40 contextScope(0x5B);
    if (apHazard && (apHazard->uiRefCount & 0x3FF) != 0)
    {
        HazardHandle_140fbab40 hHandle = BSPointerHandleManagerInterface_CreateHandle(apHazard);
        const HazardHandle_140fbab40 hCopy = hHandle;
        if (hCopy.handle != BSUntypedPointerHandle_hNull &&
            listData.Find(hCopy) == static_cast<unsigned int>(-1))
            listData.Push(hCopy);
    }
    contextScope.Leave();
}
}   // namespace f4m_140fbab40

// @f4 0x140fbac40
// Hazard::Manager::Remove   hazard.cpp:116
namespace f4m_140fbac50 {
// src: RTTI and modding community
class BSHandleRefObject : public NiRefObject
{
public:
    uint32_t GetRefCount() const { return NiRefObject::GetRefCount() & 0x3FF; }
};

// src: PC_PDB_2019 base of Hazard
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 0x140fbac50
class Hazard : public TESObjectREFR
{
public:
    class Manager;
};

// src: PC_PDB_2019 0x140c5ee30
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t value; // src: reasoned name for the encoded handle
};

// src: PC_PDB_2019 0x140c5ee30
template <class T, class UntypedHandle>
class BSPointerHandle
{
public:
    explicit BSPointerHandle(uint32_t value) { handle.value = value; }
    bool operator==(const BSPointerHandle& other) const
    {
        return handle.value == other.handle.value;
    }

private:
    UntypedHandle handle; // src: reasoned name for handle storage
};

class HandleManager; // src: PC_PDB_2019 0x140c5ee30

// src: PC_PDB_2019 0x140c5ee30
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* object) throw(); // Q14: The scoped memory context has no exception cleanup.
};

extern const uint32_t BSUntypedPointerHandle_hNull;

// src: PC_PDB_2019 0x140fbac50
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](size_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// src: PC_PDB_2019 0x140fbac50
struct BSTSingletonSDMOpStaticBuffer;

template <class T, class Policy>
struct BSTSingletonSDM
{
    bool singletonInitialized; // src: reasoned name for singleton state
};

// src: PC_PDB_2019 0x140fbac50
class Hazard::Manager : public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void Remove(Hazard* apHazard);

private:
    // src: reasoned name for the bounds-checked array removal
    void RemoveAt(uint32_t index)
    {
        if (index < listData.size)
            RemoveAtChecked(index);
    }

    // src: PC_PDB_2019 0x140fbb120
    void RemoveAtChecked(uint32_t index) throw(); // Q14: The scoped memory context has no exception cleanup.
    BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> listData;
};

// src: PC_PDB_2019 0x1400078e0
class AutoMemContext
{
public:
    explicit AutoMemContext(uint32_t context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    uint32_t previousContext;
};

// src: reasoned name for the handle lookup with a null-handle fallback
template <class T>
inline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetPointerHandle(T* object)
{
    if (object->BSHandleRefObject::GetRefCount() == 0)
        return BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >(BSUntypedPointerHandle_hNull);
    return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(object);
}

// src: PC_PDB_2019 0x140fbcce0
template <class Element, class Key>
struct ArrayEqualFunctor
{
    bool operator()(const Element& element, const Key& key) const
    {
        const Element listedHandle = element;
        const Element& keyHandle = GetPointerHandle(key);
        return keyHandle == listedHandle;
    }
};

// src: PC_PDB_2019 0x140fbcce0
template <class Element, class Equal, class Allocator, class Key>
inline uint32_t Find(const BSTArray<Element, Allocator>& array, const Key& key,
                     uint32_t start, const Equal& equal)
{
    const uint32_t count = array.size;
    uint32_t foundIndex = UINT32_MAX;
    for (uint32_t index = start; index < count && foundIndex == UINT32_MAX; ++index)
    {
        if (equal(array[index], key))
            foundIndex = index;
    }
    return foundIndex;
}

// src: PC_PDB_2019 0x140fbac50
void Hazard::Manager::Remove(Hazard* apHazard)
{
    AutoMemContext memoryContext(0x5B);
    if (apHazard)
    {
        typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;
        RemoveAt(Find(listData, apHazard, 0, ArrayEqualFunctor<HazardHandle, Hazard*>()));
    }
}
}   // namespace f4m_140fbac50

// @f4 0x140fbadb0
// Hazard::Manager::Update   hazard.cpp:157
namespace f4m_140fbadc0 {
extern float DAT_145b5b6d0;
void Hazard_Manager_Update(void*, float);

void Hazard_Manager_Update_2(void* apArg1)
{
    Hazard_Manager_Update(apArg1, DAT_145b5b6d0);
}
}   // namespace f4m_140fbadc0

// @f4 0x140fbb110
// Hazard::Manager::RemoveAtChecked   hazard.cpp:146
namespace f4m_140fbb120 {
// The thread-local allocation tag at .tls offset 0x9c0.  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS;

// Releases the sound handle held by one element.  src: traced callee
extern "C" void BSPointerHandleManagerInterface_Destroy(uint32_t* pHandle);

// One 4-byte array element.  src: reasoned name
struct Element {
    uint32_t m_uHandle;   // +0x00
};

// The array: data at +0x08, capacity at +0x10, size at +0x18.
// src: reasoned name
struct ElementArray {
    uint8_t m_pad00[0x08];
    BSTArrayHeapAllocator m_kAllocator;   // +0x08
    BSTArrayBase m_kBase;                 // +0x18
};

// Saves the thread's allocation tag for the duration of the call.
// src: reasoned name
struct TagScope {
    int32_t savedTag;
};

// Erases the element at the given index, compacting the tail.
// src: reasoned name
void Hazard_Manager_RemoveAtChecked(ElementArray* self, uint32_t index)
{
    TagScope scope;
    scope.savedTag = etMemContextS;
    etMemContextS = 0x5b;

    BSPointerHandleManagerInterface_Destroy(&((Element*)self->m_kAllocator.data)[index].m_uHandle);

    uint32_t size = self->m_kBase.size;
    uint32_t count = 1;
    uint32_t remaining = size - index - 1;
    if (remaining < count)
        count = remaining;

    self->m_kBase.MoveItems(self->m_kAllocator.data, index, size - count, count,
                            sizeof(Element));
    --self->m_kBase.size;

    etMemContextS = scope.savedTag;
}
}   // namespace f4m_140fbb120

// @f4 0x140fbb1c0
// operator==   hazard.cpp:301
namespace f4m_140fbb1d0 {
// A hazard keeps a live handle target in the low bits of its reference count.
// src: PDB 1.10.155
struct Hazard {
    char pad[0x28];
    unsigned int m_uiRefCount;
};

// Null bit pattern shared by untyped pointer handles.
extern unsigned BSUntypedPointerHandle_hNull;

// Builds a pointer handle for a live object.
// src: PDB 1.10.155 (BSPointerHandleManagerInterface<Hazard,HandleManager>::CreateHandle)
void BSPointerHandleManagerInterface_CreateHandle(unsigned int* outHandle, Hazard* hazard);

// Compares a stored handle against a hazard object.
// src: PDB 1.10.155 (operator==)
bool op_equals(unsigned int* aHandle, Hazard* apHazard)
{
    unsigned int iBits;

    if (apHazard != nullptr) {
        if ((apHazard->m_uiRefCount & 0x3FF) == 0)
            iBits = BSUntypedPointerHandle_hNull;
        else
            BSPointerHandleManagerInterface_CreateHandle(&iBits, apHazard);
        if (iBits == *aHandle)
            goto equal;
    } else if (*aHandle == BSUntypedPointerHandle_hNull) {
        goto equal;
    }
    return false;

equal:
    return true;
}
}   // namespace f4m_140fbb1d0

// @f4 0x140fbb220
// Hazard::Hazard   hazard.cpp:310
namespace f4m_140fbb230 {
// src: RTTI (??_7Hazard@@6B... secondary vftables at 0x142d56e50..0x142d56fb8) —
// default constructor of the Hazard reference object.

extern "C" void TESObjectREFR_ctor(void* self);

extern "C" char DAT_142d56818[];  // ??_7Hazard@@6B@
extern "C" char DAT_142d56e50[];  // ??_7Hazard@@6BBSHandleRefObject@@@
extern "C" char DAT_142d56e68[];  // ??_7Hazard@@6B?$BSTEventSink@UBSActiveGraphIfInactiveEvent@@@@@
extern "C" char DAT_142d56e80[];  // ??_7Hazard@@6B?$BSTEventSink@UBSAnimationGraphEvent@@@@@
extern "C" char DAT_142d56e98[];  // ??_7Hazard@@6B?$BSTEventSink@UEvent@BGSInventoryListEvent@@@@@
extern "C" char DAT_142d56eb8[];  // ??_7Hazard@@6BIAnimationGraphManagerHolder@@@
extern "C" char DAT_142d56f90[];  // ??_7Hazard@@6BIKeywordFormBase@@@
extern "C" char DAT_142d56fb8[];  // ??_7Hazard@@6BActorValueOwner@@@

struct Hazard
{
    void* m_pVtable;              // 0x00 primary vftable
    uint8_t m_auPad08[0x12];      // 0x08
    uint8_t m_uFormSubtype;       // 0x1a
    uint8_t m_auPad1b[0x05];      // 0x1b
    void* m_pVtableHandleRef;     // 0x20 BSHandleRefObject
    uint8_t m_auPad28[0x08];      // 0x28
    void* m_pVtableSinkActive;    // 0x30 BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* m_pVtableSinkAnim;      // 0x38 BSTEventSink<BSAnimationGraphEvent>
    void* m_pVtableSinkInventory; // 0x40 BSTEventSink<BGSInventoryListEvent::Event>
    void* m_pVtableAnimHolder;    // 0x48 IAnimationGraphManagerHolder
    void* m_pVtableKeywordForm;   // 0x50 IKeywordFormBase
    void* m_pVtableActorValue;    // 0x58 ActorValueOwner
    uint8_t m_auPad60[0x110 - 0x60];
    void* m_p110;                 // 0x110
    void* m_p118;                 // 0x118
    void* m_p120;                 // 0x120
    void* m_p128;                 // 0x128
    void* m_p130;                 // 0x130
    void* m_p138;                 // 0x138
    int32_t m_i140;               // 0x140
    uint8_t m_u144;               // 0x144
    uint8_t m_u145;               // 0x145
    uint8_t m_auPad146[2];        // 0x146
    int32_t m_i148;               // 0x148
    uint8_t m_auTail[4];          // 0x14c

    Hazard();
};

Hazard::Hazard()
{
    TESObjectREFR_ctor(this);

    m_pVtable = DAT_142d56818;
    m_pVtableHandleRef = DAT_142d56e50;
    m_pVtableSinkActive = DAT_142d56e68;
    m_pVtableSinkAnim = DAT_142d56e80;
    m_pVtableSinkInventory = DAT_142d56e98;
    m_pVtableAnimHolder = DAT_142d56eb8;
    m_pVtableKeywordForm = DAT_142d56f90;
    m_pVtableActorValue = DAT_142d56fb8;

    m_p110 = 0;
    m_p118 = 0;
    m_p120 = 0;
    m_p128 = 0;
    m_p130 = 0;
    m_p138 = 0;
    m_u144 = 0;
    m_u145 = 0;
    {
        int32_t& none = m_i140;
        none = -1;
    }
    m_i148 = 0;
    m_uFormSubtype = 0x49;
}
}   // namespace f4m_140fbb230

// @f4 0x140fbb420
// Hazard::~Hazard   hazard.cpp:352
namespace f4m_140fbb430 {
// addr: 0x140fbb430
// src: PC_PDB_2019 0x140fbb430
// src: public symbol name, PC_PDB_2019 0x140fbb430 (Hazard destructor)

extern void* DAT_142d56818[];   // Hazard vftable for TESForm
extern void* DAT_142d56e50[];   // Hazard vftable for BSHandleRefObject
extern void* DAT_142d56e68[];   // Hazard vftable for BSTEventSink of BSActiveGraphIfInactiveEvent
extern void* DAT_142d56e80[];   // Hazard vftable for BSTEventSink of BSAnimationGraphEvent
extern void* DAT_142d56e98[];   // Hazard vftable for BSTEventSink of BGSInventoryListEvent
extern void* DAT_142d56eb8[];   // Hazard vftable for IAnimationGraphManagerHolder
extern void* DAT_142d56f90[];   // Hazard vftable for IKeywordFormBase
extern void* DAT_142d56fb8[];   // Hazard vftable for ActorValueOwner

// BSResource::EntryBase
struct EntryBase_140fbb430;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase_140fbb430* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_140fbb430
{
    EntryBase_140fbb430* pHead;
    EntryBase_140fbb430* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void BSResource_EntryQueue_Push(EntryBase_140fbb430* apEntry) throw();
};

// BSResource::EntryDB for models
struct EntryDB_140fbb430
{
    uint8_t pad00000[0x88700];
    EntryQueue_140fbb430 queues[512];
    uint32_t uiQueueIndex;
};

extern EntryDB_140fbb430* DAT_1458cd0a0;

// BSResource::RHandleType
struct RHandle_140fbb430
{
    EntryBase_140fbb430* pEntry;

    ~RHandle_140fbb430()
    {
        EntryBase_140fbb430* pOld = pEntry;
        if (pOld)
        {
            EntryDB_140fbb430* pDB = DAT_1458cd0a0;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 511;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~511u);
                ((EntryQueue_140fbb430*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->BSResource_EntryQueue_Push(pOld);
            }
        }
    }
};

// NiRefObject
struct NiRefObject_140fbb430
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

// NiPointer
struct NiPointer_140fbb430
{
    NiRefObject_140fbb430* m_pObject;

    ~NiPointer_140fbb430()
    {
        NiRefObject_140fbb430* pObject = m_pObject;
        if (pObject != 0)
        {
            long lNewCount = _InterlockedDecrement(&pObject->m_uiRefCount);
            if (lNewCount == 0)
                pObject->DeleteThis();
        }
    }
};

// TESObjectREFR
struct TESObjectREFR_140fbb430
{
    void* vftable;          // 0x00
    char pad08[0x18];
    void* vftable20;        // 0x20
    char pad28[0x8];
    void* vftable30;        // 0x30
    void* vftable38;        // 0x38
    void* vftable40;        // 0x40
    void* vftable48;        // 0x48
    void* vftable50;        // 0x50
    void* vftable58;        // 0x58
    char pad60[0x110 - 0x60];

    // destructor
    void TESObjectREFR_dtor() throw();
};

// Hazard
struct Hazard_140fbb430 : TESObjectREFR_140fbb430
{
    RHandle_140fbb430 spArt;            // 0x110
    uint32_t hOwner;                    // 0x118
    float fAge;                         // 0x11c
    float fLifetime;                    // 0x120
    float fTargetTimer;                 // 0x124
    float fRadius;                      // 0x128
    float fMagnitude;                   // 0x12c
    void* pHazard;                      // 0x130
    NiPointer_140fbb430 spLight;        // 0x138

    void Hazard_dtor();
};

void Hazard_140fbb430::Hazard_dtor()
{
    vftable = DAT_142d56818;
    vftable20 = DAT_142d56e50;
    vftable30 = DAT_142d56e68;
    vftable38 = DAT_142d56e80;
    vftable40 = DAT_142d56e98;
    vftable48 = DAT_142d56eb8;
    vftable50 = DAT_142d56f90;
    vftable58 = DAT_142d56fb8;
    spLight.~NiPointer_140fbb430();
    spArt.~RHandle_140fbb430();
    TESObjectREFR_dtor();
}
}   // namespace f4m_140fbb430

// @f4 0x140fbb800
// Hazard::Kill   hazard.cpp:387
namespace f4m_140fbb810 {
uint64_t TaskQueueInterface_QueueKillHazard(uint64_t, uint64_t);

extern uint64_t TaskQueueInterface_pInstance;

void Hazard_Kill(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x148);
    if ((static_cast<uint8_t>((value1 >> 3)) & 1) != 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x148) = (value1 | 8);
    const uint64_t value3 = TaskQueueInterface_pInstance;
    TaskQueueInterface_QueueKillHazard(value3, arg1);
    return;
}
}   // namespace f4m_140fbb810

// @f4 0x140fbb8c0
// Hazard::Release3DRelatedData   hazard.cpp:669
namespace f4m_140fbb8d0 {
class ProcessLists;
class HazardCell;

// src: reasoned layout from this function: the hazard's 3D node (slot 4 gives its controller)
class HazardNode {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void* v04();
};

// src: RTTI (.?AVHazard@@, a TESObjectREFR); fields from this function; slot 140 gives its 3D node
class HazardView {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual HazardNode* v140();

    uint8_t unk008[0xb0];
    void* unkB8;          // B8 (its cell data)
    uint8_t unk0C0[0x80];
    uint8_t sound[8];     // 140 (a BSSoundHandle)
};

extern ProcessLists* TaskQueueInterface_pInstance;                          // the process lists (modding-community name)
void TESObjectREFR_Release3DRelatedData(HazardView* hazard);                      // the base reference's step
bool TESObjectREFR_HasAddonFlags(void* controller);                        // whether the controller is active
void TESObjectREFR_RemoveMasterParticleAddonNodes(void* controller);                        // stops the controller
void TaskQueueInterface_QueueDetachHazardLight(ProcessLists* lists, HazardView* hazard); // removes the hazard from the lists
void BSSoundHandle_Stop(void* sound);                             // releases the sound handle (declared as in this unit)
HazardCell* TESObjectCELL_GetPortalGraph(void* data);                       // the hazard's cell
void BSPortalGraph_DetachAlwaysRenderChild(HazardCell* cell, HazardNode* node);      // detaches the node from the cell

// src: RTTI (slot 135 of Hazard's vtable); the function's name is not known. Runs the base step; with a 3D node,
// stops its active controller, removes the hazard from the process lists, releases its sound and detaches the node
// from its cell.
void Hazard_Release3DRelatedData(HazardView* hazard)
{
    TESObjectREFR_Release3DRelatedData(hazard);
    HazardNode* node = hazard->v140();
    if (node) {
        void* controller = node->v04();
        if (controller && TESObjectREFR_HasAddonFlags(controller)) {
            TESObjectREFR_RemoveMasterParticleAddonNodes(controller);
        }
        TaskQueueInterface_QueueDetachHazardLight(TaskQueueInterface_pInstance, hazard);
        BSSoundHandle_Stop(hazard->sound);
        if (hazard->unkB8) {
            HazardCell* cell = TESObjectCELL_GetPortalGraph(hazard->unkB8);
            if (cell) {
                BSPortalGraph_DetachAlwaysRenderChild(cell, node);
            }
        }
    }
}
}   // namespace f4m_140fbb8d0

// @f4 0x140fbb970
// Hazard::Update   hazard.cpp:702
namespace f4m_140fbb980 {
extern "C" bool Hazard_CheckInit3D(void* self);
extern "C" void TaskQueueInterface_QueueUpdateHazardLight(void* queue, void* hazard, float delta);
extern "C" void Hazard_Kill(void* self);
extern "C" void Hazard_FindTargets(void* self);
extern "C" void* TaskQueueInterface_pInstance;

union HazardFlags {
    uint32_t raw;
    struct {
        uint32_t bit0 : 1;
        uint32_t bit1 : 1;
        uint32_t rest : 30;
    } bits;
};

struct Hazard {
    char pad0[0x10];
    uint32_t flags10;
    char pad1[0xa4];
    void* pParentCell;
    char pad2[0x5c];
    float fAge;
    float fLifetime;
    float fTargetTimer;
    char pad3[8];
    void* pHazard;
    char pad4[0x10];
    HazardFlags flags;

    inline bool IsBit1() const { return (flags.raw >> 1) & 1; }
    inline bool IsFlag20() const { return (flags10 >> 5) & 1; }
};

struct VTable {
    char gap[0x140];
    void (*Virtual)(void* self, bool arg);
};

// src: PC_PDB_2019 0x140fbb980
void Hazard_Update(Hazard* self, float afDelta)
{
    if (!Hazard_CheckInit3D(self))
        return;

    if (self->IsBit1()) {
        if (self->IsFlag20())
            return;
        VTable* vt = *(VTable**)self;
        vt->Virtual(self, true);
        return;
    }

    TaskQueueInterface_QueueUpdateHazardLight(TaskQueueInterface_pInstance, self, afDelta);

    if ((bool)(self->flags.raw & 1)) {
        self->fAge += afDelta;
        if (self->fAge > self->fLifetime)
            self->flags.bits.bit1 = 1;
        return;
    }

    if (self->fLifetime > 0.0f && !(self->fLifetime >= self->fAge))
        Hazard_Kill(self);

    float delta = afDelta;
    self->fAge = delta + self->fAge;
    self->fTargetTimer = delta + self->fTargetTimer;

    if (!(self->fTargetTimer >= *(float*)((char*)self->pHazard + 0xd0)))
        return;

    void* cell = self->pParentCell;
    if (!cell)
        return;
    if (*(uint8_t*)((char*)cell + 0x44) != 8)
        return;
    self->fTargetTimer = 0.0f;
    Hazard_FindTargets(self);
}
}   // namespace f4m_140fbb980

// @f4 0x140fbbaa0
// Hazard::GetAllowPromoteToPersistent   hazard.cpp:755
namespace f4m_140fbbab0 {
class Hazard;

bool Hazard_GetAllowPromoteToPersistent(const Hazard*)
{
    return false;
}
}   // namespace f4m_140fbbab0

// @f4 0x140fbbab0
// Hazard::InitItemImpl   hazard.cpp:317
namespace f4m_140fbbac0 {
uint64_t TESObjectREFR_InitItemImpl();
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t Hazard_Manager_Add(uint64_t, uint64_t);

extern unsigned char DAT_1436e1af8[];
extern unsigned char DAT_1436cecb8[];
extern uint64_t DAT_145a6bd90;

uint64_t Hazard_InitItemImpl(uint64_t arg1)
{
    TESObjectREFR_InitItemImpl();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint64_t callResult2 = RTDynamicCast(value2, 0, reinterpret_cast<uintptr_t>(DAT_1436cecb8), reinterpret_cast<uintptr_t>(DAT_1436e1af8), 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x120) = 0xbf800000u;
    *reinterpret_cast<uint64_t*>(arg1 + 0x130) = callResult2;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(callResult2 + 0xc4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x128) = value6;
    const uint64_t value8 = DAT_145a6bd90;
    return Hazard_Manager_Add(value8, arg1);
}
}   // namespace f4m_140fbbac0

// @f4 0x140fbbb20
// Hazard::SaveGame   hazard.cpp:939
namespace f4m_140fbbb30 {
extern "C" unsigned char DAT_f4d_fold[];

class TESForm;
struct Actor;
struct BGSSaveGameBuffer;
struct BGSSaveFormBuffer;
struct BGSSaveLoadFormHeader;
struct TESObjectREFR;
struct Hazard;

extern "C" void TESObjectREFR_SaveGame(void* self, void* buffer);              // TESObjectREFR::SaveGame
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* buffer, unsigned int size);       // ExpandBuffer
extern "C" void BGSSaveGameBuffer_SaveFormID(void* buffer, const TESForm* form, unsigned int flags);
extern "C" __declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer(void* handle, void* pointer);           // GetSmartPointer

struct BSIntrusiveRefCounted {
    virtual void Destroy();
    virtual void ReleaseRef();
    volatile long refCount;
    void DecRefCount() {
        const uint32_t previous = static_cast<uint32_t>(_InterlockedExchangeAdd(&refCount, -1)) - 1;
        if ((previous & 0x3ffu) == 0) {
            ReleaseRef();
        }
    }
};

class TESForm {
public:
    uint8_t padding[0x20];
    BSIntrusiveRefCounted refObj;
};

struct Actor : TESForm {};

struct BSPointerHandleValue {
    uint32_t value;
};

struct NiPointerActor {
    Actor* ptr;
    NiPointerActor() : ptr(0) {}
};

struct BGSSaveGameBuffer {
    void* vftable;
    void* Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

    void SaveFormID(const TESForm* form, unsigned int flags);

    void WriteFloat(float value) {
        const unsigned int end = iBufferPosition + 4;
        if (end > iBufferSize) {
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        }
        *(float*)((char*)Buffer + iBufferPosition) = value;
        iBufferPosition = end;
    }

    void WriteUInt(unsigned int value) {
        const unsigned int end = iBufferPosition + 4;
        if (end > iBufferSize) {
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        }
        *(unsigned int*)((char*)Buffer + iBufferPosition) = value;
        iBufferPosition = end;
    }
};

struct BGSSaveFormBuffer : BGSSaveGameBuffer {
    BGSSaveLoadFormHeader* Header;
    TESForm* pForm;
};

struct BGSSaveLoadFormHeader {
    uint8_t data[16];
};

struct TESObjectREFR {
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    uint8_t padding[0x108];
};

struct Hazard : TESObjectREFR {
    uint64_t hHazardDBHandle;
    BSPointerHandleValue hOwnerActor;
    float fAge;
    float fLifetime;
    float fTargetTimer;
    float fRadius;
    float fMagnitude;
    TESForm* pHazard;
    uint8_t padding2[0x10];
    unsigned int uiFlags;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer); // src: PC_PDB_2019 0x140fbbb30
};

void Hazard::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) // src: PC_PDB_2019 0x140fbbb30
{
    BGSSaveGameBuffer* buffer = 0;
    if (&DAT_f4d_fold) { buffer = (BGSSaveGameBuffer*)apSaveGameBuffer; }
    TESObjectREFR_SaveGame(this, apSaveGameBuffer);
    buffer->WriteFloat(fAge);
    buffer->WriteFloat(fLifetime);
    buffer->WriteFloat(fTargetTimer);
    buffer->WriteFloat(fRadius);
    buffer->WriteFloat(fMagnitude);
    buffer->WriteUInt(uiFlags);
    buffer->SaveFormID(pHazard, 0);

    BSPointerHandleValue handle = hOwnerActor;
    NiPointerActor pointer;
    BSPointerHandleManagerInterface_GetSmartPointer(&handle, &pointer);
    Actor* owner = pointer.ptr;
    buffer->SaveFormID(owner, 0);
    if (owner) {
        owner->refObj.DecRefCount();
    }
}
}   // namespace f4m_140fbbb30

// @f4 0x140fbbcb0
// Hazard::LoadGame   hazard.cpp:955
namespace f4m_140fbbcc0 {
class BGSHazard : public TESForm
{
};

struct LoadSource;

void BGSLoadGameBuffer_LoadDataEndian(LoadSource* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);
bool BGSLoadGameBuffer_LoadFormID(LoadSource* a_source, unsigned int* a_formID);
TESForm* TESForm_GetFormByNumericID(unsigned int a_formID);
void BGSLoadGameBuffer_LoadFormID_2(LoadSource* a_source, void* a_data);

// Reads a form ID and looks the form up as the wanted type.
template <class T>
inline void LoadFormPointer(LoadSource* a_source, T** a_form)
{
	unsigned int formID = 0;
	BGSLoadGameBuffer_LoadFormID(a_source, &formID);
	*a_form = dynamic_cast<T*>(TESForm_GetFormByNumericID(formID));
}

struct HazardRecord;

void TESObjectREFR_LoadGame(HazardRecord* a_record, LoadSource* a_source);

// The base part (loaded by TESObjectREFR_LoadGame) to +0x118, then a part loaded last, six values and the hazard form.
struct HazardRecord
{
	uint64_t   unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;  // 000-03F
	uint64_t   unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;  // 040-07F
	uint64_t   unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;  // 080-0BF
	uint64_t   unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;  // 0C0-0FF
	uint64_t   unk100, unk108, unk110;                                          // 100-117
	uint32_t   m_data118;   // 118
	uint32_t   m_value11C;  // 11C
	uint32_t   m_value120;  // 120
	uint32_t   m_value124;  // 124
	uint32_t   m_value128;  // 128
	uint32_t   m_value12C;  // 12C
	BGSHazard* m_hazard;    // 130
	uint64_t   unk138;      // 138
	uint64_t   unk140;      // 140
	uint32_t   m_value148;  // 148

	void Hazard_LoadGame(LoadSource* a_source);
};

void HazardRecord::Hazard_LoadGame(LoadSource* a_source)
{
	TESObjectREFR_LoadGame(this, a_source);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value11C, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value120, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value124, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value128, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value12C, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value148, 4, 4);
	LoadFormPointer(a_source, &m_hazard);
	BGSLoadGameBuffer_LoadFormID_2(a_source, &m_data118);
}
}   // namespace f4m_140fbbcc0

// @f4 0x140fbbdc0
// Hazard::FinishLoadGame   hazard.cpp:971
namespace f4m_140fbbdd0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	char pad08[0x8];
	unsigned int u10;
};

extern unsigned __int64 DAT_145a6bd90;
extern unsigned __int64 TaskQueueInterface_pInstance;
void Hazard_Manager_Add(unsigned __int64, Object*);
void TaskQueueInterface_QueueAttachHazardLight(unsigned __int64, Object*);
void Hazard_StartSounds(Object*);

void Hazard_FinishLoadGame(Object* apThis)
{
	Hazard_Manager_Add(DAT_145a6bd90, apThis);
	unsigned int v0 = apThis->u10;
	if (!((unsigned char)(v0 >> 0xb) & 1))
	{
	if (!((unsigned char)(v0 >> 5) & 1))
	{
	TaskQueueInterface_QueueAttachHazardLight(TaskQueueInterface_pInstance, apThis);
	Hazard_StartSounds(apThis);
	return;
	}
	}
	apThis->V135();
}
}   // namespace f4m_140fbbdd0

// @f4 0x140fbbe20
// Hazard::Revert   hazard.cpp:991
namespace f4m_140fbbe30 {
extern int BSUntypedPointerHandle_hNull;  // a global value each hazard starts from (read once per reset)

// src: modding community (Gamebryo NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class HazardRefObject {
public:
    virtual ~HazardRefObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: modding community (Gamebryo NiPointer: assignment releases the old object)
struct HazardRefPointer {
    HazardRefObject* object;

    HazardRefPointer& operator=(HazardRefObject* other)
    {
        if (object != other) {
            if (other) {
                _InterlockedIncrement(&other->refCount);
            }
            HazardRefObject* old = object;
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }
};

// src: RTTI (.?AVHazard@@, a TESObjectREFR); fields from this function
struct HazardView {
    uint8_t unk000[0x118];
    int unk118;                  // 118
    uint32_t unk11C[4];          // 11C
    uint32_t unk12C;             // 12C
    uint8_t unk130[8];
    HazardRefPointer unk138;     // 138 (a reference-counted pointer)
    uint8_t unk140[8];           // 140
    uint32_t unk148;             // 148
};

void TESObjectREFR_Revert(HazardView* hazard);  // the same slot of the base reference class
void BSSoundHandle_Stop(void* field);         // resets the member at +0x140

// src: RTTI (slot 21 of Hazard's vtable); the function's name is not known. It runs the base reference's version,
// then clears the hazard's own state: the value at +0x118 from a global, the block at +0x11C, the counter at +0x148,
// the reference-counted pointer at +0x138, and the member at +0x140.
void Hazard_Revert(HazardView* hazard)
{
    TESObjectREFR_Revert(hazard);
    hazard->unk118 = BSUntypedPointerHandle_hNull;
    hazard->unk11C[0] = 0;
    hazard->unk11C[1] = 0;
    hazard->unk11C[2] = 0;
    hazard->unk11C[3] = 0;
    hazard->unk12C = 0;
    hazard->unk148 = 0;
    hazard->unk138 = 0;
    BSSoundHandle_Stop(hazard->unk140);
}
}   // namespace f4m_140fbbe30

// @f4 0x140fbbe90
// Hazard::ProcessEvent   hazard.cpp:1011
namespace f4m_140fbbea0 {
extern void* FixedStrings_strEndAnim; // the watched object

struct FUN_140fbbea0_Event
{
    uint64_t unk00;
    void*    source; // 0x08
};

// Reasoned: an event sink: flags this object when the event comes from the watched object; continues.
struct FUN_140fbbea0_Sink
{
    int32_t Hazard_ProcessEvent(const FUN_140fbbea0_Event* event);

    uint8_t  unk000[0x110];
    uint32_t flags; // 0x110
};

int32_t FUN_140fbbea0_Sink::Hazard_ProcessEvent(const FUN_140fbbea0_Event* event)
{
    if (event->source == FixedStrings_strEndAnim)
        flags |= 2;
    return 0;
}
}   // namespace f4m_140fbbea0

// @f4 0x140fbbeb0
// Hazard::SetActorCause   hazard.cpp:358
namespace f4m_140fbbec0 {
// Sets the hazard's actor cause: its owner becomes the cause's actor (the null handle without a cause), then the cause is set as on any reference.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// Handles after CommonLibF4 BSPointerHandle.h.
class Actor;

class BSUntypedPointerHandle
{
public:
    uint32_t _handle;
};

template <class T>
class BSPointerHandle
{
public:
    BSPointerHandle& operator=(BSPointerHandle other)
    {
        _handle = other._handle;
        return *this;
    }

    BSUntypedPointerHandle _handle;
};

typedef BSPointerHandle<Actor> ActorHandle;

extern ActorHandle BSUntypedPointerHandle_hNull;   // the null handle

// src: RTTI (ActorCause); the actor field is named in our own words
class ActorCause
{
public:
    ActorHandle actor;   // 000
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    void TESObjectREFR_SetActorCause(ActorCause* cause);   // TESObjectREFR's SetActorCause (src: CommonLibF4 TESObjectREFRs.h, slot 65)
};

// src: RTTI (Hazard); ownerActor after CommonLibF4 TESObjectREFRs.h
class Hazard : public TESObjectREFR
{
public:
    void Hazard_SetActorCause(ActorCause* cause);

    unsigned char unknown008[0x110];
    ActorHandle ownerActor;   // 118
};

void Hazard::Hazard_SetActorCause(ActorCause* cause)
{
    if (cause)
        ownerActor = cause->actor;
    else
        ownerActor = BSUntypedPointerHandle_hNull;
    TESObjectREFR::TESObjectREFR_SetActorCause(cause);
}
}   // namespace f4m_140fbbec0

// @f4 0x140fbbee0
// Hazard::AttachLight   hazard.cpp:884
namespace f4m_140fbbef0 {
// src: PC_PDB_2019 0x140fbbef0

class NiAVObject {
public:
    virtual void Unk0();
    virtual void Unk1();
    volatile long refCount;
    uint8_t pad[8];
};
extern "C" NiAVObject* TESObjectLIGH_GenDynamic(void* self, void* refr, void* parent, bool a, bool b, bool c, void* light, float f, bool d);

class Hazard {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiAVObject* GetLight();
    uint8_t pad[0x128];
    void* field130;
    NiAVObject* field138;
    void AttachLight();
};

void Hazard::AttachLight()
{
    NiAVObject* obj = GetLight();
    if (obj == nullptr) return;
    void* lightdata = *(void**)((uint8_t*)field130 + 0xe0);
    if (lightdata == nullptr) return;
    NiAVObject* result = TESObjectLIGH_GenDynamic(lightdata, this, obj, true, true, false, nullptr, 0.0f, false);
    NiAVObject* old = field138;
    if (old != result) {
        if (result) _InterlockedIncrement(&result->refCount);
        field138 = result;
        if (old) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void* ovt = *(void**)old;
                ((void (*)(NiAVObject*))((void**)ovt)[1])(old);
            }
        }
    }
}
}   // namespace f4m_140fbbef0

// @f4 0x140fbbf80
// Hazard::UpdateLight   hazard.cpp:908
namespace f4m_140fbbf90 {
struct ControllerOwner;
struct TimedTarget;
struct TimedController;

void TESObjectLIGH_Update(void* handler, TimedTarget** target, TimedController* controller, float delta);
void TaskQueueInterface_QueueDetachHazardLight(void* manager, TimedController* controller);

extern void* TaskQueueInterface_pInstance;

// Owner object: only the handler pointer at +0xE0 is used here.
struct ControllerOwner {
    void* Handler() const { return *(void* const*)((const char*)this + 0xE0); }
};

// Target object: only the countdown at +0x144 is used here.
struct TimedTarget {
    float& Remaining() { return *(float*)((char*)this + 0x144); }
};

// Controller: owner at +0x130, target at +0x138, flags at +0x148.
struct TimedController {
    ControllerOwner* Owner() const { return *(ControllerOwner* const*)((const char*)this + 0x130); }
    TimedTarget** TargetSlot() { return (TimedTarget**)((char*)this + 0x138); }
    uint8_t Flags() const { return *((const uint8_t*)this + 0x148); }

    void Hazard_UpdateLight(float delta);
};

// Counts the target's timer down while bit 0 is set and notifies the manager when it runs out; otherwise hands
// the target to the owner's handler.
void TimedController::Hazard_UpdateLight(float delta)
{
    TimedTarget** slot = TargetSlot();
    TimedTarget* target = *slot;
    if (target) {
        if (Flags() & 1) {
            float remaining = target->Remaining() - delta;
            if (!(remaining > 0.0f))
                TaskQueueInterface_QueueDetachHazardLight(TaskQueueInterface_pInstance, this);
            else
                target->Remaining() = remaining;
            return;
        }
        void* handler = Owner()->Handler();
        if (handler)
            TESObjectLIGH_Update(handler, slot, this, delta);
    }
}
}   // namespace f4m_140fbbf90

// @f4 0x140fbbff0
// Hazard::DetachLight   hazard.cpp:896
namespace f4m_140fbc000 {
extern "C" void* BSShaderManager_St;
extern "C" void ShadowSceneNode_RemoveLight(void* a, void* b);

struct Cls_140fbc000 {
    uint8_t unk00[0x138];
    void* ptr138;
};

struct Vtable_140fbc000 {
    void* slot0;
    void (*dtor)(void*);
};

struct RefCounted_140fbc000 {
    Vtable_140fbc000* vtable;
    volatile long refCount;
};

extern "C" void Hazard_DetachLight(Cls_140fbc000* self)
{
    void* p = self->ptr138;
    if (p != nullptr) {
        ShadowSceneNode_RemoveLight(BSShaderManager_St, p);
        RefCounted_140fbc000* q = static_cast<RefCounted_140fbc000*>(self->ptr138);
        if (q != nullptr) {
            self->ptr138 = nullptr;
            if (_InterlockedDecrement(&q->refCount) == 0) {
                q->vtable->dtor(q);
            }
        }
    }
}
}   // namespace f4m_140fbc000

// @f4 0x140fbc050
// Hazard::IsEditorCreated   hazard.cpp:1035
namespace f4m_140fbc060 {
extern uint64_t DAT_1458cf080;

bool TESDataHandler_IsFormIDCreated(void* registry, int index);

bool Hazard_IsEditorCreated(void* object)
{
    return !TESDataHandler_IsFormIDCreated((void*)DAT_1458cf080, *(int*)((uint8_t*)object + 0x14));
}
}   // namespace f4m_140fbc060

// @f4 0x140fbc080
// Hazard::IsPermanent   hazard.cpp:370
namespace f4m_140fbc090 {
extern uint64_t DAT_1458cf080;

bool TESDataHandler_IsFormIDCreated(void* registry, int index);

bool Hazard_IsPermanent(void* object)
{
    return !TESDataHandler_IsFormIDCreated((void*)DAT_1458cf080, *(int*)((uint8_t*)object + 0x14));
}
}   // namespace f4m_140fbc090

// @f4 0x140fbc110
// Hazard::HandleInitializeHazard3D   hazard.cpp:603
namespace f4m_140fbc120 {

struct Object;
struct Object2;
struct Object3;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xb0];
    Object* mb8; // +0xb8
    uint8_t padc0[0x10];
    float md0; // +0xd0
    float md4; // +0xd4
    float md8; // +0xd8
    uint8_t paddc[0x54];
    Object2* m130; // +0x130
    uint8_t pad138[0x10];
    unsigned int m148; // +0x148
};

struct Object2
{
    uint8_t pad0[0x14];
    unsigned int m14; // +0x14
};

struct Object3
{
    uint8_t pad0[0x60];
    float m60; // +0x60
    float m64; // +0x64
    float m68; // +0x68
};

struct Object5
{
    uint8_t pad0[0x360];
    unsigned int m360; // +0x360
};

struct Point
{
    float x; // +0x0
    float y; // +0x4
    float z; // +0x8
};

struct UpdateData
{
    float m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
};

struct PickData
{
    uint8_t pad0[0xc0];
    hkReferencedObject* mc0; // +0xc0
    uint64_t mc8; // +0xc8
    uint8_t pad[0x10];
};

extern Object5* pSaveLoadGame;
extern __m128 DAT_142d56720;
extern __m128 DAT_142d56730;
extern __m128 DAT_142d56750;
extern float DAT_14372bec8;
extern float fHk2BSScaleSC;
extern void* tes_f;
extern void* TaskQueueInterface_pInstance;

void* TES_AttachModel(void*, Object*, Object*, int, bool, void*);
void* TES_Pick(void*, void*);
void* bhkPickData_ctor(void*, int, void*, void*);
Object2* BGSHazard_GetData(void*);
void* TESObjectREFR_SetLocationOnReference(void*, void*);
void* TaskQueueInterface_QueueAttachHazardLight(void*, Object*);
void Hazard_StartSounds(Object*);
void* NiAVObject_Update(void*, void*);
bool bhkPickData_HasHit(void*);

static inline float Reduce(__m128 v, __m128 mask)
{
    __m128 a = _mm_and_ps(v, mask);
    a = _mm_or_ps(_mm_shuffle_ps(a, a, 0x4e), a);
    a = _mm_or_ps(_mm_shuffle_ps(a, a, 0xb1), a);
    return _mm_cvtss_f32(a);
}

static inline void ReleaseRef(hkReferencedObject* obj)
{
    if (obj->getMemorySizeAndFlags() != 0)
    {
        hkUint32* addr = (hkUint32*)((uint8_t*)obj + 8);
        hkUint32 oldVal, newVal;
        do
        {
            oldVal = *addr;
            newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
        } while (!hkAtomic::compareAndSwap<hkUint32>(addr, oldVal, newVal));
        if ((newVal & 0xFFFF) == 0)
        {
            void** vt = *(void***)obj;
            ((void (*)(hkReferencedObject*))vt[3])(obj);
        }
    }
}

typedef Object3* (*Get3DFn)(Object*);

void Hazard_HandleInitializeHazard3D(Object* apThis)
{
    apThis->m148 |= 4;
    Object* cell = apThis->mb8;
    Object3* p3D = ((Get3DFn)(*(void***)apThis)[0x8c])(apThis);
    if (cell == 0 || p3D == 0)
    {
        return;
    }
    Object2* pData = BGSHazard_GetData(apThis->m130);
    if (((uint8_t)(pData->m14 >> 4) & 1) != 0)
    {
        Point location;
        location.x = apThis->md0;
        location.y = apThis->md4;
        location.z = apThis->md8;
        Point from;
        from.x = location.x;
        from.y = location.y;
        from.z = location.z + 32.0f;
        Point to;
        to.x = location.x;
        to.y = location.y;
        to.z = location.z - DAT_14372bec8;
        PickData pd;
        bhkPickData_ctor(&pd, 0x60000, &from, &to);
        pd.mc8 = 0x22802;
        TES_Pick(tes_f, &pd);
        if (bhkPickData_HasHit(&pd))
        {
            __m128 hit = *(const __m128*)((const uint8_t*)&pd + 0x60);
            location.x = Reduce(hit, DAT_142d56720) * fHk2BSScaleSC;
            location.y = Reduce(hit, DAT_142d56730) * fHk2BSScaleSC;
            location.z = Reduce(hit, DAT_142d56750) * fHk2BSScaleSC;
            TESObjectREFR_SetLocationOnReference(apThis, &location);
            p3D->m60 = location.x;
            p3D->m64 = location.y;
            (&p3D->m68)[0] = location.z;
            UpdateData update;
            update.m0 = 0.0f;
            update.m8 = 0;
            update.m10 = 0;
            update.m18 = 0;
            NiAVObject_Update(p3D, &update);
        }
        if (pd.mc0 != 0)
        {
            ReleaseRef(pd.mc0);
        }
    }
    TES_AttachModel(tes_f, apThis, cell, 0, false, 0);
    TaskQueueInterface_QueueAttachHazardLight(TaskQueueInterface_pInstance, apThis);
    if (((uint8_t)(pSaveLoadGame->m360 >> 1) & 1) == 0)
    {
        Hazard_StartSounds(apThis);
    }
}
}   // namespace f4m_140fbc120

// @f4 0x140fbc420
// Hazard::OnAddCellPerformQueueReference   hazard.cpp:1023
namespace f4m_140fbc430 {
class Hazard;

bool Hazard_OnAddCellPerformQueueReference(const Hazard*)
{
    return false;
}
}   // namespace f4m_140fbc430

// @f4 0x140fbc430
// Hazard::StartSounds   hazard.cpp:843
namespace f4m_140fbc440 {
struct Object_140fbc440 {
    uint8_t unk00[0x10]; 
};

struct SubObject_140fbc440 {
    uint8_t unk00[0x20]; 
    void* unk20;         
};

struct Result_140fbc440 {
    uint8_t unk00[0xa0]; 
    void* unkA0;         
};

struct Source_140fbc440 {
    uint8_t unk00[0xf0];        
    SubObject_140fbc440* sub;   
};

struct Context_140fbc440 {
    uint8_t unk00[0x130];       
    Source_140fbc440* source;   
    uint8_t unk138[8];          
    Object_140fbc440 buffer;    
};
void BSSoundHandle_Stop(void**);
Result_140fbc440* TESObjectREFR_Get3D(Context_140fbc440* context);
void* BSAudioManager_QInstance();
float BSAudioManager_GetListenerDistance(void* context, void* value);
void BSAudioManager_GetSoundHandle(void* context, Object_140fbc440* buffer, void* field, float value, int count, uint64_t flags);
void BSSoundHandle_SetObjectToFollow(Object_140fbc440* buffer, Result_140fbc440* result);
void BSSoundHandle_Play(Object_140fbc440* buffer);

void Hazard_StartSounds(Context_140fbc440* context)
{
    BSSoundHandle_Stop((void**)&context->buffer);

    Source_140fbc440* source = context->source;
    if (!source)
        return;

    SubObject_140fbc440* sub = source->sub;
    if (!sub)
        return;

    Result_140fbc440* result = TESObjectREFR_Get3D(context);

    float value;
    if (result) {
        value = BSAudioManager_GetListenerDistance(BSAudioManager_QInstance(), &result->unkA0);
    } else {
        value = 0.0f;
    }

    BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), &context->buffer, &sub->unk20, value, 0x10, 0);

    if (result)
        BSSoundHandle_SetObjectToFollow(&context->buffer, result);

    BSSoundHandle_Play(&context->buffer);
}
}   // namespace f4m_140fbc440

// @f4 0x140fbc530
// Hazard::FindTargets   hazard.cpp:828
namespace f4m_140fbc540 {
struct ReferenceCount
{
    virtual ~ReferenceCount();
    virtual void DeleteThis();

    volatile long packedCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Reference
{
    uint8_t formHeader[0x20];
    ReferenceCount count;
};

struct QueryTemplate;
struct QueryManager;
struct QuerySink;

struct QueryFlags
{
    uint8_t formHeader[0x14];
    uint8_t flags;
};

struct SearchOrigin
{
    uint8_t objectHeader[0x118];
    uint32_t referenceHandle;
    uint8_t referenceState[0xc];
    float scale;
    QueryTemplate* queryTemplate;
};

extern float DAT_14372a8d8;
extern QueryManager* DAT_1458cee98;
extern QuerySink hPlayer;

bool BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t& handle, Reference** reference) throw();
QueryFlags* BGSHazard_GetData(QueryTemplate* queryTemplate);

struct ResolvedReference
{
    Reference* pointer;

    ResolvedReference() : pointer(0) {}
    ~ResolvedReference()
    {
        if (pointer)
            pointer->count.Release();
    }
};

struct SearchQuery
{
    Reference* reference;
    SearchOrigin* origin;
    float radius;
    float radiusSquared;

    explicit SearchQuery(SearchOrigin* source) : reference(0), origin(source), radiusSquared(0.0f)
    {
        if (source)
        {
            radius = DAT_14372a8d8 * source->scale;
            radiusSquared = radius * radius;

            uint32_t handle = source->referenceHandle;
            ResolvedReference resolved;
            BSPointerHandleManagerInterface_GetSmartPointer_2(handle, &resolved.pointer);
            reference = resolved.pointer;
        }
    }
};

void ProcessLists_ForHighProcessArray(QueryManager* manager, SearchQuery& query);
void FindTargetsHighProcessVisitor_op_call(SearchQuery& query, QuerySink* sink);

void Hazard_FindTargets(SearchOrigin* origin)
{
    SearchQuery query(origin);
    if ((BGSHazard_GetData(origin->queryTemplate)->flags & 1) == 0)
        ProcessLists_ForHighProcessArray(DAT_1458cee98, query);
    FindTargetsHighProcessVisitor_op_call(query, &hPlayer);
}
}   // namespace f4m_140fbc540

// @f4 0x140fbc600
// Hazard::GetHazardArtReady   hazard.cpp:556
namespace f4m_140fbc610 {
// addr: 0x140fbc610
// src: public PC_PDB_2019 0x140fbc610

struct HazardArtEntry_140fbc610 {
    char pad00[0xc];
    uint32_t uiFlags;
};

struct Hazard_140fbc610 {
    virtual void vf000(); virtual void vf001(); virtual void vf002(); virtual void vf003();
    virtual void vf004(); virtual void vf005(); virtual void vf006(); virtual void vf007();
    virtual void vf008(); virtual void vf009(); virtual void vf010(); virtual void vf011();
    virtual void vf012(); virtual void vf013(); virtual void vf014(); virtual void vf015();
    virtual void vf016(); virtual void vf017(); virtual void vf018(); virtual void vf019();
    virtual void vf020(); virtual void vf021(); virtual void vf022(); virtual void vf023();
    virtual void vf024(); virtual void vf025(); virtual void vf026(); virtual void vf027();
    virtual void vf028(); virtual void vf029(); virtual void vf030(); virtual void vf031();
    virtual void vf032(); virtual void vf033(); virtual void vf034(); virtual void vf035();
    virtual void vf036(); virtual void vf037(); virtual void vf038(); virtual void vf039();
    virtual void vf040(); virtual void vf041(); virtual void vf042(); virtual void vf043();
    virtual void vf044(); virtual void vf045(); virtual void vf046(); virtual void vf047();
    virtual void vf048(); virtual void vf049(); virtual void vf050(); virtual void vf051();
    virtual void vf052(); virtual void vf053(); virtual void vf054(); virtual void vf055();
    virtual void vf056(); virtual void vf057(); virtual void vf058(); virtual void vf059();
    virtual void vf060(); virtual void vf061(); virtual void vf062(); virtual void vf063();
    virtual void vf064(); virtual void vf065(); virtual void vf066(); virtual void vf067();
    virtual void vf068(); virtual void vf069(); virtual void vf070(); virtual void vf071();
    virtual void vf072(); virtual void vf073(); virtual void vf074(); virtual void vf075();
    virtual void vf076(); virtual void vf077(); virtual void vf078(); virtual void vf079();
    virtual void vf080(); virtual void vf081(); virtual void vf082(); virtual void vf083();
    virtual void vf084(); virtual void vf085(); virtual void vf086(); virtual void vf087();
    virtual void vf088(); virtual void vf089(); virtual void vf090(); virtual void vf091();
    virtual void vf092(); virtual void vf093(); virtual void vf094(); virtual void vf095();
    virtual void vf096(); virtual void vf097(); virtual void vf098(); virtual void vf099();
    virtual void vf100(); virtual void vf101(); virtual void vf102(); virtual void vf103();
    virtual void vf104(); virtual void vf105(); virtual void vf106(); virtual void vf107();
    virtual void vf108(); virtual void vf109(); virtual void vf110(); virtual void vf111();
    virtual void vf112(); virtual void vf113(); virtual void vf114(); virtual void vf115();
    virtual void vf116(); virtual void vf117(); virtual void vf118(); virtual void vf119();
    virtual void vf120(); virtual void vf121(); virtual void vf122(); virtual void vf123();
    virtual void vf124(); virtual void vf125(); virtual void vf126(); virtual void vf127();
    virtual void vf128(); virtual void vf129(); virtual void vf130(); virtual void vf131();
    virtual void vf132(); virtual void vf133();
    virtual void Load3D(bool bBackgroundLoading);
    virtual void vf135(); virtual void vf136(); virtual void vf137(); virtual void vf138();
    virtual void vf139();
    virtual void* Get3D();

    char pad008[0x110 - 0x8];
    HazardArtEntry_140fbc610* spArt;

    bool IsArtLoaded()
    {
        HazardArtEntry_140fbc610* pEntry = spArt;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            return state == 0x30000000u || state == 0x40000000u;
        }
        return false;
    }

    bool GetHazardArtReady();
};

bool Hazard_140fbc610::GetHazardArtReady()
{
    if (spArt && !Get3D()) {
        if (!IsArtLoaded()) {
            return false;
        }
        Load3D(false);
    }
    return true;
}

extern "C" bool Hazard_GetHazardArtReady(Hazard_140fbc610* self) { return self->GetHazardArtReady(); }
}   // namespace f4m_140fbc610

// @f4 0x140fbc670
// Hazard::KillNow   hazard.cpp:399
namespace f4m_140fbc680 {
extern char FixedStrings_strStopEffect;
extern float DAT_14372e030;

struct Provider_140fbc680 {
	virtual void Dummy0();
	virtual bool Query(const void* key);
};

struct Sub_141ac8110 {
	void BSSoundHandle_Stop();
};

struct Object_140fbc680 {
	char pad0[0x48];
	Provider_140fbc680 provider;
	char pad1[0x11c - 0x50];
	float f11c;
	float f120;
	char pad2[0x140 - 0x124];
	Sub_141ac8110 sub;
	char pad3[0x148 - 0x141];
	uint32_t flags;

	bool IsFirst() const { return (flags & 1) != 0; }
	bool IsSecond() const { return (flags >> 1) & 1; }
	void Hazard_KillNow();
};

void Object_140fbc680::Hazard_KillNow()
{
	if (!IsFirst() && !IsSecond()) {
		sub.BSSoundHandle_Stop();
		if (provider.Query(&FixedStrings_strStopEffect)) {
			flags |= 1;
			float value = DAT_14372e030;
			f11c = 0.0f;
			f120 = value;
		} else {
			flags |= 2;
		}
	}
}
}   // namespace f4m_140fbc680

// @f4 0x140fbc6f0
// Hazard::CheckInit3D   hazard.cpp:579
namespace f4m_140fbc700 {
// src: PC_PDB_2019 0x140fbc700 (Hazard::CheckInit3D, Game/AI/Combat/Hazard.cpp)

class NiAVObject;
class TESObjectCELL;
class Hazard;

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* pCell, bool bIgnoreBuffered);
};

class TaskQueueInterface
{
public:
    void QueueInitializeHazard3D(Hazard* pHazard);
};

extern TES* tes_f;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

namespace BSModelDB
{
    struct Entry
    {
        unsigned char pad[0xc];
        unsigned int uiCtrl;

        bool IsLoaded() const
        {
            unsigned int uiState = uiCtrl & 0x70000000;
            return uiState == 0x30000000 || uiState == 0x40000000;
        }
    };
}

class TESObjectREFR
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual NiAVObject* Load3D(bool bBackgroundLoading);
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* Get3D() const;

    unsigned char unk08[0xb8 - 0x8];
    TESObjectCELL* parentCell;
};

class Hazard : public TESObjectREFR
{
public:
    bool CheckInit3D();
    bool IsFlagSet(unsigned int uiBit) const { return (uiFlags >> uiBit) & 1; }

    unsigned char unkC0[0x110 - 0xc0];
    BSModelDB::Entry* hHazardDBHandle;
    unsigned char unk118[0x148 - 0x118];
    unsigned int uiFlags;
};

bool Hazard::CheckInit3D()
{
    TESObjectCELL* pCell = parentCell;
    if (hHazardDBHandle && !Get3D())
    {
        if (!hHazardDBHandle || !hHazardDBHandle->IsLoaded())
            return false;
        Load3D(false);
    }
    if (!pCell || !tes_f->IsCellLoaded(pCell, false))
        return false;

    bool bInited = IsFlagSet(2);
    NiAVObject* p3D = Get3D();
    if (!bInited && p3D && !IsFlagSet(4))
    {
        TaskQueueInterface_pInstance->QueueInitializeHazard3D(this);
        uiFlags |= 0x10;
    }
    return bInited;
}
}   // namespace f4m_140fbc700

// @f4 0x140fbc7d0
// `anonymous namespace'::GetTimeSinceLastSpawn   hazard.cpp:433
namespace f4m_140fbc7e0 {
extern "C" {
    float ProcessLists_GetSystemTimeClock(void* param);
}

extern "C" void* DAT_1458cee98;
extern "C" float fLastSpawnTime;

float GetTimeSinceLastSpawn_f()
{
    float res = ProcessLists_GetSystemTimeClock(DAT_1458cee98);
    res -= fLastSpawnTime;
    return res;
}
}   // namespace f4m_140fbc7e0

// @f4 0x140fbc800
// `anonymous namespace'::SetLastSpawnTime   hazard.cpp:440
namespace f4m_140fbc810 {
float ProcessLists_GetSystemTimeClock(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1458cee98;
extern float fLastSpawnTime;

float SetLastSpawnTime_f(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = DAT_1458cee98;
    const float value2 = ProcessLists_GetSystemTimeClock(value1, arg2, arg3, arg4);
    fLastSpawnTime = value2;
    return value2;
}
}   // namespace f4m_140fbc810

// @f4 0x140fbc830
// `anonymous namespace'::PerformRadiusCheck   hazard.cpp:449
namespace f4m_140fbc840 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class ActorCause;
class BGSHazard;
class TESObjectCELL;

// src: PC_PDB_2019 (Hazard::Manager by name; its layout here is only what this function reads: the handles of the
// placed hazards at 0x08)
class Hazard
{
public:
    class Manager
    {
    public:
        void* unknown_0000;
        BSTArray<BSPointerHandle<Hazard> > Hazards;   // 0x08
    };
};

// Hazard::Manager's instance pointer (pinstanceS).
// Q14: __restrict lets the array's size load move above the store of the visitor's result, as in the game
extern Hazard::Manager* __restrict DAT_145a6bd90;

// src: PC_PDB_2019 (SpawnData, 80 bytes)
struct SpawnData
{
    BGSHazard* pHazard;         // 0x00
    TESObjectCELL* pCell;       // 0x08
    NiPoint3 Location;          // 0x10
    NiPoint3 ImpactNormal;      // 0x1c
    NiPoint3 ForwardVector;     // 0x28
    ActorCause* pActorCause;    // 0x38
    float fDuration;            // 0x40
    float fRadius;              // 0x44
    float fMagnitude;           // 0x48
    bool bMustSpawn;            // 0x4c
    bool bPersistent;           // 0x4d
    bool bIgnoreRadiusCheck;    // 0x4e
};

namespace
{
    // src: PC_PDB_2019 (RadiusCheckVisitor: notes whether a placed hazard of the same kind is within its radius)
    class RadiusCheckVisitor
    {
    public:
        RadiusCheckVisitor(const SpawnData& arSpawnData) : rSpawnData(arSpawnData), bFound(false) {}
        BSContainer::ForEachResult operator()(BSPointerHandle<Hazard> aHazard);

        const SpawnData& rSpawnData;   // 0x00
        bool bFound;                   // 0x08
    };

    // src: PC_PDB_2019 0x140fbc840
    bool PerformRadiusCheck(const SpawnData& arSpawnData)
    {
        if (arSpawnData.pActorCause && !arSpawnData.bIgnoreRadiusCheck)
        {
            RadiusCheckVisitor visitor(arSpawnData);
            DAT_145a6bd90->Hazards.ForEach(visitor);
            return visitor.bFound;
        }
        return false;
    }
}
}   // namespace f4m_140fbc840

// @f4 0x140fbc8e0
// <lambda_775c0392eed97cd913a38e9f50a68c2d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fbc8f0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_775c0392_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fbc8f0

// @f4 0x140fbc960
// <lambda_d5b7ebdabdda3a7591d0694056877490>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fbc970 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d5b7ebda_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fbc970

// @f4 0x140fbc9e0
// <lambda_eaf2eac6eba8d0ec3f4301faae173805>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fbc9f0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_eaf2eac6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fbc9f0

// @f4 0x140fbca70
// <lambda_cf73f06bc3fc675ac936fa2f51c3117f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fbca80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140fbca80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140fbca80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140fbca80* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140fbca80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_cf73f06b_op_call(void* context, Entry140fbca80** item)
{
    EntryManager140fbca80* manager = DAT_1438ccfd0;
    Entry140fbca80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140fbca80

// @f4 0x140fbcac0
// <lambda_cf73f06bc3fc675ac936fa2f51c3117f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fbcad0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cf73f06b(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fbcad0

// @f4 0x140fbcb40
// <lambda_c159825e5e635d7d914e1f2912566b74>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fbcb50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c159825e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fbcb50

// @f4 0x140fbcb60
// <lambda_c159825e5e635d7d914e1f2912566b74>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fbcb70 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_c159825e(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fbcb70

// @f4 0x140fbcbb0
// <lambda_f83d673596f2c5eb6039ca5d07cbd94c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fbcbc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f83d6735_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fbcbc0

// @f4 0x140fbcc00
// <lambda_f83d673596f2c5eb6039ca5d07cbd94c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fbcc10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f83d6735(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fbcc10

// @f4 0x140fbccd0
// Find<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,ArrayEqualFunctor<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,Hazard *>,BSTArrayHeapAllocator,Hazard *>   bstarrayalg.h:197
namespace f4m_140fbcce0 {
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class Hazard : public TESObjectREFR {};
template<unsigned IndexBits, unsigned AgeBits>
struct BSUntypedPointerHandle {
    unsigned value;
};
template<class T, class Handle>
struct BSPointerHandle : Handle {
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { value = other.value; }
};
typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21,5> > HazardHandle;
extern HazardHandle BSUntypedPointerHandle_hNull;
extern HazardHandle BSPointerHandleManagerInterface_CreateHandle(Hazard* apPtr);

template<class T, class A> struct BSTArray : A, BSTArrayBase {};
static inline HazardHandle GetHandle(Hazard* ptr) {
    if (!(ptr->m_uiRefCount & 0x3ff))
        return BSUntypedPointerHandle_hNull;
    return BSPointerHandleManagerInterface_CreateHandle(ptr);
}
template<class T, class U> struct ArrayEqualFunctor {
    bool operator()(T handle, U ptr) const {
        return (ptr && GetHandle(ptr).value == handle.value) ||
               (!ptr && handle.value == BSUntypedPointerHandle_hNull.value);
    }
};
template<class T, class F, class A, class U>
unsigned Find(const BSTArray<T,A>&, const U&, unsigned, const F&);
typedef ArrayEqualFunctor<HazardHandle, Hazard*> HazardEqual;
template<>
// src: PC_PDB_2019 0x140fbcce0
unsigned Find<HazardHandle, HazardEqual, BSTArrayHeapAllocator, Hazard*>(
    const BSTArray<HazardHandle,BSTArrayHeapAllocator>& arArray, Hazard* const& arValue,
    unsigned aiStartIndex, const HazardEqual& arFunctor)
{
    unsigned found = -1;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == -1; ++i)
        if (arFunctor(static_cast<const HazardHandle*>(arArray.data)[i], arValue))
            found = i;
    return found;
}
}   // namespace f4m_140fbcce0

// @f4 0x140fbcd90
// Find<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,ArrayEqualFunctor<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapA   bstarrayalg.h:197
namespace f4m_140fbcda0 {
// Linear search of a dynamic array for a 32-bit key, returning its index or -1.
// src: reasoned name (shape found on 530 template instantiations)

struct Arr140fbcda0 : BSTArrayHeapAllocator, BSTArrayBase {};

int Find_f(const Arr140fbcda0* self, const uint32_t* key, uint32_t start)
{
    int index = -1;
    for (uint32_t i = start; i < self->size && index == -1; ++i) {
        if (((const uint32_t*)self->data)[i] == *key)
            index = i;
    }
    return index;
}
}   // namespace f4m_140fbcda0

// @f4 0x140fbcdf0
// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::CheckHazardLimitVisitor>   bstarray.h:676
namespace f4m_140fbce00 {
class Visitor
{
public:
    uint32_t CheckHazardLimitVisitor_op_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->CheckHazardLimitVisitor_op_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140fbce00

// @f4 0x140fbce80
// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::RadiusCheckVisitor>   bstarray.h:676
namespace f4m_140fbce90 {
class Visitor
{
public:
    uint32_t RadiusCheckVisitor_op_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_2(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_2(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->RadiusCheckVisitor_op_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140fbce90

// @f4 0x140fbd1b0
// IsInArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,ArrayEqualFunctor<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> > >,BSTArray   bstarrayalg.h:305
namespace f4m_140fbd1c0 {
// IsInArray_f: reports whether an array of 32-bit values contains a_item.

struct UIntArray
{
    bool IsInArray_f(const uint32_t& a_item) const;

    uint32_t* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};

bool UIntArray::IsInArray_f(const uint32_t& a_item) const
{
    unsigned int count = size;
    int found = -1;
    for (unsigned int i = 0; i < count && found == -1; ++i) {
        if (data[i] == a_item) {
            found = i;
        }
    }
    return found != -1;
}
}   // namespace f4m_140fbd1c0

// @f4 0x140fbd210
// IsInArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator,BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:310
namespace f4m_140fbd220 {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride4_140fbd220(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace f4m_140fbd220

// @f4 0x140fbd270
// BGSLoadGameBuffer::LoadFormID<BGSHazard>   bgsloadgamebuffer.h:123
namespace f4m_140fbd280 {
// src: RTTI
class BGSHazard : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSHazard; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_3(Reader* reader, BGSHazard** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSHazard*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140fbd280

// @f4 0x140fbd3f0
// ArrayEqualFunctor<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,Hazard *>::operator()   bstarrayalg.h:184
namespace f4m_140fbd400 {
// The part of a handle-bearing object this comparison inspects.  src: reasoned
// name (BSHandleRefObject and its handle word)
struct HandleRefObject {
    unsigned char pad00[0x28];
    uint32_t handleBits;             // 0x28
};

// The handle value that means "no object".  src: modded community
extern "C" uint32_t BSUntypedPointerHandle_hNull;

// Gets the object's handle, creating one when it does not have it yet.
// src: reasoned name (handle get-or-create)
extern "C" void BSPointerHandleManagerInterface_CreateHandle(uint32_t* apHandle, HandleRefObject* apObject);

// Compares a stored handle with the handle of the given object.  src: reasoned
// name (handle equality test)
bool ArrayEqualFunctor_op_call(void* unused, const uint32_t* value, HandleRefObject** objectPtr)
{
    (void)unused;

    uint32_t stored = *value;
    HandleRefObject* object = *objectPtr;

    if (object) {
        uint32_t handle;
        if ((object->handleBits & 0x3ff) == 0)
            handle = BSUntypedPointerHandle_hNull;
        else
            BSPointerHandleManagerInterface_CreateHandle(&handle, object);

        if (handle == stored)
            goto pass;
    } else if (stored == BSUntypedPointerHandle_hNull) {
        // A null object only matches the "no object" handle.
        goto pass;
    }

    return false;

pass:
    return true;
}
}   // namespace f4m_140fbd400

// @f4 0x140fbd450
// `anonymous namespace'::CheckHazardLimitVisitor::operator()   hazard.cpp:208
namespace f4m_140fbd460 {
// src: PC_PDB_2019 0x140fbd460

class Hazard;
class HandleManager;

template <int N, int M>
class BSUntypedPointerHandle {};

template <class T, class U>
class BSPointerHandle {
public:
    unsigned int m_bits;
};

struct RefObj {
    void** m_vtable;             // +0x00
    volatile long m_refCount;    // +0x08
};

class Hazard {
public:
    uint8_t pad0[0x20];
    RefObj m_refObj;             // +0x20
    uint8_t pad1[0x118 - 0x30];
    int m_118;                   // +0x118
    float m_11c;                 // +0x11c
    uint8_t pad2[0x130 - 0x120];
    void* m_130;                 // +0x130
    uint8_t pad3[0x148 - 0x138];
    unsigned int m_148;          // +0x148
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};

static inline void releaseHazard(Hazard* p) throw() {
    RefObj* rc = (RefObj*)((char*)p + 0x20);
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0) {
        typedef void (*ReleaseFn)(RefObj*) throw();
        ((ReleaseFn)rc->m_vtable[1])(rc);
    }
}

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& aOut) throw();
};

struct HolderTarget {
    int m_0;                     // +0x00
};

struct Holder {
    void* m_0;                   // +0x00
    uint8_t pad0[0x38 - 0x08];
    HolderTarget* m_38;          // +0x38
};

class CheckHazardLimitVisitor {
public:
    Holder* m_holder;            // +0x00
    Hazard* m_bestHazard;        // +0x08
    int m_count;                 // +0x10
};

int CheckHazardLimitVisitor_op_call(CheckHazardLimitVisitor* self,
                  BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >& ahHazard)
{
    NiPointer<Hazard> sphazard;
    BSPointerHandleManagerInterface<Hazard, HandleManager>::GetSmartPointer(ahHazard, sphazard);

    Hazard* hazard = sphazard.m_pObject;
    if (hazard) {
        Holder* holder = self->m_holder;
        HolderTarget* target = holder->m_38;
        if (target &&
            target->m_0 == hazard->m_118 &&
            hazard->m_130 == holder->m_0) {
            bool bit = ((hazard->m_148 >> 3) & 1) != 0;
            if (!bit) {
                Hazard* best = self->m_bestHazard;
                ++self->m_count;
                if (!best || hazard->m_11c > best->m_11c)
                    self->m_bestHazard = hazard;
            }
        }
        releaseHazard(hazard);
    }
    return 1;
}
}   // namespace f4m_140fbd460

// @f4 0x140fbd750
// `anonymous namespace'::RadiusCheckVisitor::operator()   hazard.cpp:244
namespace f4m_140fbd760 {
struct NiRefObject
{
    void* __vftable;             // +0x00
    volatile long m_uiRefCount;  // +0x08
};

struct BGSHazard;
struct Hazard;

struct BSPointerHandle_Hazard
{
    unsigned int iBits;
};

struct BSPointerHandleSmartPointer_Hazard
{
    Hazard* m_pObject;
};

struct BSPointerHandle_Actor
{
    unsigned int iBits;
};

struct ActorCause
{
    BSPointerHandle_Actor hActor;  // +0x00
};

struct SpawnData
{
    BGSHazard* pHazard;      // +0x00
    void* pCell;             // +0x08
    NiPoint3 Location;       // +0x10
    NiPoint3 ImpactNormal;   // +0x1c
    NiPoint3 ForwardVector;  // +0x28
    char pad_34[4];          // +0x34
    ActorCause* pActorCause; // +0x38
};

struct Hazard
{
    char pad_00[0x20];                  // +0x00
    NiRefObject BSHandleRefObject;      // +0x20
    char pad_30[0xA0];                  // +0x30
    NiPoint3 data_Location;             // +0xd0
    char pad_dc[0x3C];                  // +0xdc
    BSPointerHandle_Actor hOwnerActor;  // +0x118
    char pad_11c[0xC];                  // +0x11c
    float fRadius;                      // +0x128
    char pad_12c[4];                    // +0x12c
    BGSHazard* pHazard;                 // +0x130
};

struct RadiusCheckVisitor
{
    const SpawnData* pSpawnData;  // +0x00
    bool bResult;                 // +0x08
};

extern float DAT_14372a8d8;
extern float DAT_14372e048;

// BSPointerHandleManagerInterface<Hazard,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_3(const BSPointerHandle_Hazard* handle, BSPointerHandleSmartPointer_Hazard* spRef);

int RadiusCheckVisitor_op_call(RadiusCheckVisitor* visitor, const BSPointerHandle_Hazard* ahHazard)
{
    BSPointerHandleSmartPointer_Hazard spHazard;
    int result = 1;

    spHazard.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_3(ahHazard, &spHazard);
    Hazard* hazard = spHazard.m_pObject;
    if (hazard != nullptr)
    {
        const SpawnData* spawn = visitor->pSpawnData;
        ActorCause* cause = spawn->pActorCause;
        if (cause != nullptr
            && hazard->hOwnerActor.iBits == cause->hActor.iBits
            && hazard->pHazard == spawn->pHazard)
        {
            float dx = spawn->Location.x - hazard->data_Location.x;
            float threshold =
                (DAT_14372a8d8 * hazard->fRadius) * (DAT_14372a8d8 * hazard->fRadius) * DAT_14372e048;
            float dy = spawn->Location.y - hazard->data_Location.y;
            float dz = spawn->Location.z - hazard->data_Location.z;
            float distSquared = (dy * dy + dx * dx) + dz * dz;
            if (!(distSquared >= threshold))
            {
                visitor->bResult = true;
                result = 0;
            }
        }

        NiRefObject* refObj = &hazard->BSHandleRefObject;
        if ((_InterlockedDecrement(&refObj->m_uiRefCount) & 0x3FF) == 0)
        {
            void** vtable = (void**)refObj->__vftable;
            ((void(__fastcall*)(void*))vtable[1])(refObj);
        }
    }
    return result;
}
}   // namespace f4m_140fbd760

// @f4 0x140fbd890
// Hazard::`scalar deleting destructor'
namespace f4m_140fbd8a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Hazard;

void Hazard_dtor(Hazard* object);  // Hazard's destructor

// src: RTTI (slot 0 of Hazard's vtable, .?AVHazard@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(Hazard* object, unsigned int flags)
{
    Hazard_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, true);
    }
    return object;
}
}   // namespace f4m_140fbd8a0

// @f4 0x140fbd8f0
// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140fbd900 {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t BSTArray_Add(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}
}   // namespace f4m_140fbd900

// @f4 0x140fbd950
// BSPointerHandleManagerInterface<Hazard,HandleManager>::Destroy   bspointerhandlemanager.h:383
namespace f4m_140fbd960 {
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);

struct RefObj_140fbd960 {
    union {
        volatile long refCountRaw;
        struct {
            uint32_t refCount : 10;
            uint32_t flags : 22;
        };
    };
    virtual ~RefObj_140fbd960();
    virtual void Destroy();
};

struct PoolEntry_140fbd960 {
    uint32_t next : 21;
    uint32_t gen : 5;
    uint32_t valid : 1;
    uint32_t pad : 5;
    RefObj_140fbd960* obj;
};

struct Handle_140fbd960 {
    uint32_t value;
    void Release();
};

extern "C" uint32_t BSPointerHandleManager_iFreeListHead;
extern "C" volatile uint32_t BSPointerHandleManager_iFreeListTail;
extern "C" uint64_t BSPointerHandleManager_HandleManagerLock;
extern "C" PoolEntry_140fbd960 BSPointerHandleManager_HandleEntries[];

// Releases a pooled handle and pushes its slot onto the free list under the pool write lock.
// src: reasoned name
void Handle_140fbd960::Release() {
    if (value != 0) {
        BSReadWriteLock_LockForWrite(&BSPointerHandleManager_HandleManagerLock);
        uint32_t h = value;
        uint32_t idx = h & 0x1fffff;
        PoolEntry_140fbd960* entry = &BSPointerHandleManager_HandleEntries[idx];
        if (entry->valid && ((entry->gen ^ (h >> 21)) & 0x1f) == 0) {
            entry->obj->flags = 0;
            RefObj_140fbd960* obj = entry->obj;
            if (obj) {
                entry->obj = NULL;
                if ((_InterlockedDecrement(&obj->refCountRaw) & 0x3ff) == 0) {
                    obj->Destroy();
                }
            }
            entry->valid = 0;
            if (BSPointerHandleManager_iFreeListTail == 0xffffffffu) {
                BSPointerHandleManager_iFreeListHead = idx;
            } else {
                BSPointerHandleManager_HandleEntries[BSPointerHandleManager_iFreeListTail].next = idx;
            }
            entry->next = idx;
            BSPointerHandleManager_iFreeListTail = idx;
        }
        value = 0;
        BSReadWriteLock_UnlockWrite(&BSPointerHandleManager_HandleManagerLock);
    }
}
}   // namespace f4m_140fbd960

// @f4 0x140fbda50
// BGSHazard::IsFlagSet   bgshazard.h:179
namespace f4m_140fbda60 {
struct FUN_140fbda60_Data
{
    uint8_t  unk00[0x14];
    uint32_t flags; // 0x14
};

// Reasoned: whether any of the mask's flags are set in this object's data.
struct FUN_140fbda60_Object
{
    FUN_140fbda60_Data* BGSHazard_GetData();
    bool BGSHazard_IsFlagSet(uint32_t mask);
};

bool FUN_140fbda60_Object::BGSHazard_IsFlagSet(uint32_t mask)
{
    return (BGSHazard_GetData()->flags & mask) != 0;
}
}   // namespace f4m_140fbda60

// @f4 0x140fbda80
// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140fbda90 {
struct BSPointerHandleHazardBSUntypedPointerHandle215;  // BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleHazardBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPointerHandleHazardBSUntypedPointerHandle215Array::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_140fbda90

// @f4 0x140fbdbf0
// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140fbdc00 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 4);
    array->elements.size -= count;
}
}   // namespace f4m_140fbdc00

// @f4 0x142ab5370
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab5380 {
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
}   // namespace f4m_142ab5380

// @f4 0x142ab53a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab53b0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab53b0

// @f4 0x142ab53b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab53c0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab53c0

// @f4 0x142ab53c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142ab53d0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab53d0

// @f4 0x142ab53d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab53e0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab53e0

// @f4 0x142ab53e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab53f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab53f0

// @f4 0x142ab53f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142ab5400 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142ab5400

// @f4 0x142ab5400
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab5410 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142ab5410

// @f4 0x142ab5410
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab5420 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab5420

// @f4 0x142ab5430
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab5440 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab5440

// @f4 0x142ab5450
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab5460 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab5460

// @f4 0x142ab54c0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab54d0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab54d0

// @f4 0x142ab54e0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab54f0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab54f0

// @f4 0x142ab5500
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab5510 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab5510

// @f4 0x142ab5520
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab5530 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab5530

// @f4 0x142ab5540
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab5550 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad6df4;
extern float DAT_145ad6df8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad6df4 = fBS2HkScaleSC_f;
    DAT_145ad6df8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab5550

// @f4 0x142ab5570
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab5580 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad6de4;
extern float DAT_145ad6de8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad6de4 = fHk2BSScaleSC;
    DAT_145ad6de8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab5580

// @f4 0x142be8880
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be8890 {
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
}   // namespace f4m_142be8890

// @f4 0x142be88e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be88f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be88f0

// @f4 0x142be88f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142be8900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be8900

// @f4 0x142be8900
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be8910 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be8910

// @f4 0x142be8910
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142be8920 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be8920

// @f4 0x142be8920
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142be8930 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142be8930

// @f4 0x142be8930
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be8940 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142be8940
