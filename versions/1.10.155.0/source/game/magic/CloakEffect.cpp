#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <windows.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"

// @f4 0x140c57070
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c57080 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c57080

// @f4 0x140c570c0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c570d0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c570d0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c570d0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c570d0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c570d0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140c570d0** item)
{
    EntryManager140c570d0* manager = DAT_1458cd0a0;
    Entry140c570d0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c570d0

// @f4 0x140c57110
// CloakEffect::CloakEffect   cloakeffect.cpp:44
namespace f4m_140c57120 {
struct Object
{
	void** pVtable;
	char pad08[0x90];
	unsigned __int64 uiValue;
};
extern void* DAT_142d2daf8[];
void ActiveEffect_ctor(Object* apThis);

Object* CloakEffect_ctor(Object* apThis)
{
	ActiveEffect_ctor(apThis);
	apThis->pVtable = DAT_142d2daf8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_140c57120

// @f4 0x140c57150
// CloakEffect::Instantiate   cloakeffect.cpp:53
namespace f4m_140c57160 {
struct MemoryManager {
    void* Allocate(size_t size, uint32_t align, bool aligned) throw();
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142d2daf8[];
extern __declspec(thread) int etMemContextS;
void ActiveEffect_ctor(void*, void*, void*, void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

void* CloakEffect_Instantiate(void* actor, void* magicItem, void* effectItem)
{
    ContextGuard guard(0x5c);
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* obj = DAT_1438cc980.Allocate(0xa0, 0, false);
    if (obj)
    {
        ActiveEffect_ctor(obj, actor, magicItem, effectItem);
        *(void**)((uint8_t*)obj + 0x98) = 0;
        ((void**)obj)[0] = (void*)DAT_142d2daf8;
        return obj;
    }
    return obj;
}
}   // namespace f4m_140c57160

// @f4 0x140c57220
// CloakEffect::Start   cloakeffect.cpp:62
namespace f4m_140c57230 {
class CloakEffect;

// src: RTTI (slot 22 of CloakEffect's vtable); the function's name is not known. It does nothing (an empty virtual function).
void CloakEffect_Start(CloakEffect* object)
{
}
}   // namespace f4m_140c57230

// @f4 0x140c57230
// CloakEffect::Update   cloakeffect.cpp:69
namespace f4m_140c57240 {
// Updates the cloak: once the tick count reaches the next check time at +0x98, it looks for targets.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActiveEffect; BSIntrusiveRefCounted at +8)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    unsigned char unknown008[0x8];
};

// src: RTTI (CloakEffect); the check time is named in our own words
class CloakEffect : public ActiveEffect
{
public:
    void CloakEffect_Update(float elapsed);   // the cloak's Update
    void CloakEffect_FindTargets(float elapsed);   // looks for targets

    unsigned char unknown010[0x88];
    ULONGLONG nextCheckTick;   // 098
};

void CloakEffect::CloakEffect_Update(float elapsed)
{
    if (GetTickCount64() >= nextCheckTick)
        CloakEffect_FindTargets(elapsed);
}
}   // namespace f4m_140c57240

// @f4 0x140c57680
// <lambda_e91a370d58413ae98416f581f8fda18f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c57690 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e91a370d_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c57690

// @f4 0x140c57700
// <lambda_177cc764d782d9280dff788bd6ee241b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c57710 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_177cc764_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c57710

// @f4 0x140c57780
// <lambda_adf91ab5738386da839d4593378ff81d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c57790 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_adf91ab5_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c57790

// @f4 0x140c57810
// <lambda_ec34e0b99db4080a736007681d56a41a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c57820 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ec34e0b9_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c57820

// @f4 0x140c57830
// <lambda_ec34e0b99db4080a736007681d56a41a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c57840 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_ec34e0b9(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c57840

// @f4 0x140c57880
// <lambda_77f1fb5440d4c8dcdb78aded153ffcb7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c57890 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c57890 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c57890 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c57890* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140c57890* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_77f1fb54_op_call(void* context, Entry140c57890** item)
{
    EntryManager140c57890* manager = DAT_1438ccfd0;
    Entry140c57890* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c57890

// @f4 0x140c578d0
// <lambda_77f1fb5440d4c8dcdb78aded153ffcb7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c578e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_77f1fb54(ManagedObject* const& object)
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
}   // namespace f4m_140c578e0

// @f4 0x140c57930
// <lambda_27489beb0928a4b209b4ecf3c22a0910>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c57940 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_27489beb_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c57940

// @f4 0x140c57980
// <lambda_27489beb0928a4b209b4ecf3c22a0910>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c57990 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_27489beb(ManagedObject* const& object)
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
}   // namespace f4m_140c57990

// @f4 0x140c579e0
// BSScrapArray<NiPointer<Actor> >::BSScrapArray<NiPointer<Actor> >   bsscraparray.inl:35
namespace f4m_140c579f0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<NiPointer<Actor>>: a BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>.
class NiPointerActorScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    NiPointerActorScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
NiPointerActorScrapArray* NiPointerActorScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(NiPointer<Actor>) */);
    return this;
}
}   // namespace f4m_140c579f0

// @f4 0x140c57a50
// BSTArray<NiPointer<Actor>,BSScrapArrayAllocator>::BSTArray<NiPointer<Actor>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140c57a60 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>
class NiPointerActorScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    NiPointerActorScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
NiPointerActorScrapBSTArray* NiPointerActorScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(NiPointer<Actor>) */);
    return this;
}
}   // namespace f4m_140c57a60

// @f4 0x140c57b70
// BSTArray<NiPointer<Actor>,BSScrapArrayAllocator>::~BSTArray<NiPointer<Actor>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140c57b80 {
// src: PC_PDB_2019 0x140c57b80
// BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::~BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>()
// Original source file: Game/Magic/CloakEffect.cpp

class BSReferredObject
{
public:
	virtual ~BSReferredObject();
	virtual void Destroy();

	unsigned int uiReferenceCount;
};

class Actor
{
public:
	virtual void Function0();

	void* pPad[3];

	BSReferredObject referred;
};

class BSTArrayScrapBase
{
public:
	unsigned int uiSize;
};

class BSScrapArrayAllocator
{
public:
	void* pPad0;
	void* pData;
	void* pPad1;

	void Deallocate();
};

extern "C" void BSTArrayBase_dtor(void* pBase);

class BSTArray : public BSScrapArrayAllocator, public BSTArrayScrapBase
{
public:
	~BSTArray();
};

BSTArray::~BSTArray()
{
	if (pData) {
		
		if (uiSize) {
			Actor** iter = (Actor**)pData;
			for (size_t i = uiSize; i > 0; --i) {
				Actor* pObj = *iter;
				if (pObj) {
					BSReferredObject* pRef = &pObj->referred;
					if ((_InterlockedDecrement((long*)&pRef->uiReferenceCount) & 0x3ff) == 0) {
						pRef->Destroy();
					}
				}
				++iter;
			}
		}
		Deallocate();
		uiSize = 0;
	}
	BSTArrayBase_dtor(&uiSize);
}
}   // namespace f4m_140c57b80

// @f4 0x140c57c20
// CloakEffect::`scalar deleting destructor'
namespace f4m_140c57c30 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CloakEffect;

void ActiveEffect_dtor(CloakEffect* object);  // CloakEffect's destructor

// src: RTTI (slot 0 of CloakEffect's vtable, .?AVCloakEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CloakEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c57c30

// @f4 0x140c57c80
// `anonymous namespace'::CloakEffectCallbackFunctor::`scalar deleting destructor'
namespace f4m_140c57c90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct CloakEffectCallbackFunctor;

void MagicTarget_IPostCreationModification_dtor(CloakEffectCallbackFunctor* object);  // CloakEffectCallbackFunctor's destructor

// src: RTTI (slot 0 of CloakEffectCallbackFunctor's vtable, .?AUCloakEffectCallbackFunctor@?A0x917278aa@@ (in an anonymous namespace in the original): its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CloakEffectCallbackFunctor* object, unsigned int flags)
{
    MagicTarget_IPostCreationModification_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c57c90

// @f4 0x140c57ce0
// MagicTarget::IPostCreationModification::`scalar deleting destructor'
namespace f4m_140c57cf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MagicTarget_IPostCreationModification_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MagicTarget_IPostCreationModification_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MagicTarget_IPostCreationModification_dtor(apArg1, apArg2);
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
}   // namespace f4m_140c57cf0

// @f4 0x140c57d40
// BSTArray<NiPointer<Actor>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140c57d50 {
struct RefCountedObject {
    virtual void vslot_0();
    virtual void vslot_1();
    uint32_t refCount;
};

struct ContainedItem {
    uint8_t field_000[0x20];
    RefCountedObject ref;
};

struct ItemContainer {
    uint8_t field_000[8];
    ContainedItem** items;
    uint8_t field_010[8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(ItemContainer* container);

void BSTArray_Clear(ItemContainer* container, bool releaseContainer) {
    if (container->items != nullptr) {
        if (container->count != 0) {
            ContainedItem** item = container->items;
            for (uint64_t remaining = container->count; remaining != 0; --remaining, ++item) {
                ContainedItem* contained = *item;
                if (contained != nullptr) {
                    RefCountedObject* ref = &contained->ref;
                    uint32_t remainingReferences = static_cast<uint32_t>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&ref->refCount), -1)) - 1;
                    if ((remainingReferences & 0x3ff) == 0) {
                        ref->vslot_1();
                    }
                }
            }
        }
        if (releaseContainer) {
            BSScrapArrayAllocator_Deallocate(container);
        }
        container->count = 0;
    }
}
}   // namespace f4m_140c57d50

// @f4 0x140c57dd0
// BSTArray<NiPointer<Actor>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140c57de0 {
// src: PC_PDB_2019 0x140c57de0
// void BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
// (Game/Magic/CloakEffect.cpp): releases aiCount actor references starting at aiStartIndex.

class Actor : public TESObjectREFR
{
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSScrapArrayAllocator, reduced)
class BSScrapArrayAllocator
{
public:
    void* pAllocator;        // 00
    void* pBuffer;           // 08
    unsigned int uiBufferSize;   // 10
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* pItems = (T*)this->pBuffer + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
            pItems[i].~T();
    }
};

template void BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
}   // namespace f4m_140c57de0

// @f4 0x140c57e30
// BSTArray<NiPointer<Actor>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140c57e40 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140c57e40 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140c57e40::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140c57e40

// @f4 0x140c57e70
// `anonymous namespace'::CloakEffectCallbackFunctor::ModifyActiveEffect   cloakeffect.cpp:80
namespace f4m_140c57e80 {
void ActiveEffect_EnableAudioVisuals(char*, uint32_t);
void ActiveEffect_Adjust(char*, float, uint32_t);
extern float DAT_142c48d60;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void CloakEffectCallbackFunctor_ModifyActiveEffect(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
        if (value2 != value1) {
            ActiveEffect_EnableAudioVisuals(arg1, 0);
        }
        float value5 = DAT_142c48d60;
        ActiveEffect_Adjust(arg1, value5, 0);
    }
}
}   // namespace f4m_140c57e80

// @f4 0x142a948d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a948e0 {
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
}   // namespace f4m_142a948e0

// @f4 0x142a94900
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a94910 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a94910

// @f4 0x142a94910
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a94920 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a94920

// @f4 0x142a94920
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a94930 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a94930

// @f4 0x142a94930
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a94940 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a94940

// @f4 0x142a94940
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a94950 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a94950

// @f4 0x142a94960
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a94970 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a94970

// @f4 0x142a94980
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a94990 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a94990

// @f4 0x142a94990
// `anonymous namespace'::`dynamic initializer for 'cloakRegistrar''   cloakeffect.cpp:36
namespace f4m_142a949a0 {
extern unsigned char DAT_145a69fc0[];

void CloakEffect_Instantiate();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, int64_t);

void init_cloakRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a69fc0, 35, CloakEffect_Instantiate, 0, 0);
}
}   // namespace f4m_142a949a0

// @f4 0x142a949c0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a949d0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a949d0

// @f4 0x142a94a50
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a94a60 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a94a60

// @f4 0x142a94a70
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a94a80 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a94a80

// @f4 0x142a94a90
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a94aa0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a94aa0

// @f4 0x142a94ab0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a94ac0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a69fe4;
extern float DAT_145a69fe8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a69fe4 = fBS2HkScaleSC_f;
	DAT_145a69fe8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a94ac0

// @f4 0x142a94ae0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a94af0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a69fd4;
extern float DAT_145a69fd8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a69fd4 = fHk2BSScaleSC;
	DAT_145a69fd8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a94af0

// @f4 0x142bd4a00
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd4a10 {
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
}   // namespace f4m_142bd4a10

// @f4 0x142bd4a60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd4a70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd4a70

// @f4 0x142bd4a70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd4a80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd4a80

// @f4 0x142bd4a80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd4a90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd4a90
