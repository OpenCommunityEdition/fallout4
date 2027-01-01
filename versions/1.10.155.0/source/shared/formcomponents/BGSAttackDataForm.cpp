#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSTArray.h"

// @f4 0x140138040
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140138050 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140138050

// @f4 0x140138090
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401380a0 {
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
}   // namespace f4m_1401380a0

// @f4 0x1401380e0
// BGSAttackDataForm::BGSAttackDataForm   bgsattackdataform.cpp:19
namespace f4m_1401380f0 {
struct Object
{
	void** pVtable;
	volatile unsigned __int64 u8;
};
extern void* DAT_142c57c48[];

Object* BGSAttackDataForm_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142c57c48;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_1401380f0

// @f4 0x140138100
// BGSAttackDataForm::~BGSAttackDataForm   bgsattackdataform.cpp:24
namespace f4m_140138110 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	NiRefObject* p8;
};
extern void* DAT_142c57c48[];
extern void* DAT_142c4bf38[];

void BGSAttackDataForm_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c57c48;
	if (NiRefObject* p8 = apThis->p8)
	{
		if (_InterlockedDecrement(&p8->m_uiRefCount) == 0)
			p8->DeleteThis();
	}
	apThis->pVtable = DAT_142c4bf38;
}
}   // namespace f4m_140138110

// @f4 0x140138140
// BGSAttackDataForm::InitializeDataComponent   bgsattackdataform.cpp:29
namespace f4m_140138150 {
// Does nothing (an empty override or callback).
void BGSAttackDataForm_InitializeDataComponent()
{
}
}   // namespace f4m_140138150

// @f4 0x140138150
// BGSAttackDataForm::ClearDataComponent   bgsattackdataform.cpp:34
namespace f4m_140138160 {
// Clears an attack data component's data: releases its attack data map.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// Gamebryo's reference-counted base (after CommonLibF4 NiRefObject.h).
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0)
            DeleteThis();
    }

    uint32_t refCount;
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h).
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* previous = _ptr;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            _ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* _ptr;
};

// src: RTTI (BGSAttackDataMap)
class BGSAttackDataMap : public NiRefObject
{
};

// src: RTTI (BGSAttackDataForm); attackDataMap after CommonLibF4 FormComponents.h.
class BGSAttackDataForm
{
public:
    virtual ~BGSAttackDataForm();

    void BGSAttackDataForm_ClearDataComponent();

    NiPointer<BGSAttackDataMap> attackDataMap;
};

void BGSAttackDataForm::BGSAttackDataForm_ClearDataComponent()
{
    attackDataMap = 0;
}
}   // namespace f4m_140138160

// @f4 0x140138180
// BGSAttackDataForm::CopyComponent   bgsattackdataform.cpp:41
namespace f4m_140138190 {
class AttackData {
public:
    virtual void V00();
    virtual void DeleteThis();
    int32_t refCount;
};

class BaseFormComponent {
public:
    virtual void V00();
};

class BGSAttackDataForm : public BaseFormComponent {
public:
    AttackData* data;
};

struct AttackHolder {
    void* unk00;
    AttackData* data;
};

void BGSAttackDataForm_CopyComponent(AttackHolder* self, BaseFormComponent* component)
{
    BGSAttackDataForm* form = dynamic_cast<BGSAttackDataForm*>(component);
    if (form) {
        AttackData* source = form->data;
        AttackData* old = self->data;
        if (source) {
            if (old == source)
                return;
            _InterlockedIncrement((long*)&source->refCount);
            self->data = source;
        } else {
            if (!old)
                return;
            self->data = 0;
        }
        if (old) {
            if (_InterlockedDecrement((long*)&old->refCount) == 0)
                old->DeleteThis();
        }
    }
}
}   // namespace f4m_140138190

// @f4 0x140138200
// BGSAttackDataForm::Load   bgsattackdataform.cpp:64
namespace f4m_140138210 {
extern "C" void BGSAttackDataForm_AllocateData(void* self);
extern "C" void BGSAttackDataMap_Load(void* self, void* a, void* b);

extern "C" void BGSAttackDataForm_Load(void* self, void* a, void* b)
{
    if (b == nullptr) {
        return;
    }
    BGSAttackDataForm_AllocateData(self);
    BGSAttackDataMap_Load(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8), a, b);
}
}   // namespace f4m_140138210

// @f4 0x140138370
// BGSAttackDataForm::AllocateData   bgsattackdataform.cpp:105
namespace f4m_140138380 {
// A reference-counted object whose second virtual slot releases it.  src: reasoned name
struct RefCounted {
    virtual void slot0();
    virtual void Release();   // +0x08
    int32_t refCount;         // +0x08
};

// The owner holding one reference-counted slot.  src: reasoned name
struct Owner {
    char pad00[8];
    RefCounted* object;       // +0x08
};

extern "C" char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void* memoryManager, int32_t* state);
extern "C" RefCounted* BGSAttackDataMap_ctor(void* memory);

// Creates the owner's object once and stores it with an added reference.
// src: reasoned name
void BGSAttackDataForm_AllocateData(Owner* self)
{
    if (self->object != NULL)
        return;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    RefCounted* object = (RefCounted*)((MemoryManager*)DAT_1438cc980)->Allocate(0x48, 0, false);
    if (object != NULL)
        object = BGSAttackDataMap_ctor(object);

    RefCounted* previous = self->object;
    if (previous != object) {
        if (object != NULL)
            _InterlockedIncrement((long*)&object->refCount);

        self->object = object;

        if (previous != NULL && _InterlockedDecrement((long*)&previous->refCount) == 0)
            previous->Release();
    }
}
}   // namespace f4m_140138380

// @f4 0x140138400
// BGSAttackDataForm::SetAttackDataMap   bgsattackdataform.cpp:113
namespace f4m_140138410 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x8.  src: reasoned name
struct Holder {
    char unknown000[0x8];
    RefObject* object;

    void BGSAttackDataForm_SetAttackDataMap(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::BGSAttackDataForm_SetAttackDataMap(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_140138410

// @f4 0x140138440
// <lambda_3cae48f07184553e71d08b7a9465940b>::<lambda_3cae48f07184553e71d08b7a9465940b>   bsqueuedresourcecollection.h:216
namespace f4m_140138450 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3cae48f0_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140138450

// @f4 0x140138450
// <lambda_3cae48f07184553e71d08b7a9465940b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140138460 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3cae48f0_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140138460

// @f4 0x1401384d0
// <lambda_e72898a3f806241e0c918688768f23a8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401384e0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_e72898a3_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401384e0

// @f4 0x140138560
// <lambda_cc7662cea0d6bcb86c87e5456d723915>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140138570 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_cc7662ce_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140138570

// @f4 0x140138580
// <lambda_cc7662cea0d6bcb86c87e5456d723915>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140138590 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_cc7662ce(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140138590

// @f4 0x1401385d0
// <lambda_f6c4be987f83f1c3e9b057277fbb3f8c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401385e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f6c4be98_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401385e0

// @f4 0x140138620
// <lambda_f6c4be987f83f1c3e9b057277fbb3f8c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140138630 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry;
struct AssetManager
{
    uint8_t managerState[0x100];
    AssetRegistry* registry;
};

extern AssetManager* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry_2(AssetRegistry** registry, Asset* asset);

inline void NotifyChangedAsset(Asset* asset, AssetManager* manager)
{
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(&manager->registry, asset);
        (void)asset->referenceState;
    }
}

bool lambda_f6c4be98(Asset* const& entry)
{
    NotifyChangedAsset(entry, DAT_1438ccfd0);
    return true;
}
}   // namespace f4m_140138630

// @f4 0x1401386f0
// NiPointer<BGSAttackDataMap>::operator=   nismartpointer.h:143
namespace f4m_140138700 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140138700

// @f4 0x140138730
// NiPointer<BGSAttackDataMap>::operator=   nismartpointer.h:155
namespace f4m_140138740 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140138740

// @f4 0x140138790
// BGSAttackDataForm::`scalar deleting destructor'
namespace f4m_1401387a0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct RefObject1401387a0 {
    virtual ~RefObject1401387a0();
    virtual void DeleteThis();

    volatile long refCount;
};

// src: RTTI
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() throw() {}
};

// src: RTTI
class BGSAttackDataForm : public BaseFormComponent {
public:
    virtual ~BGSAttackDataForm() throw()
    {
        RefObject1401387a0* map = attackDataMap;
        if (map && _InterlockedDecrement(&map->refCount) == 0)
            map->DeleteThis();
    }

    RefObject1401387a0* attackDataMap;
};

// Deleting destructor: drops the attack data map and frees the component when asked to.
BGSAttackDataForm* BGSAttackDataForm_scalar_deleting_destructor(BGSAttackDataForm* form, uint32_t flags)
{
    form->BGSAttackDataForm::~BGSAttackDataForm();
    if (flags & 1)
        MemoryManager_Deallocate(GetMemoryManager(), form, false);
    return form;
}
}   // namespace f4m_1401387a0

// @f4 0x1429aa6d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429aa6e0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429aa6e0

// @f4 0x1429aa6e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429aa6f0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429aa6f0

// @f4 0x1429aa6f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429aa700 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429aa700

// @f4 0x1429aa700
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429aa710 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429aa710

// @f4 0x1429aa720
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429aa730 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429aa730

// @f4 0x1429aa740
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429aa750 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429aa750

// @f4 0x1429aa750
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429aa760 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429aa760

// @f4 0x1429aa770
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429aa780 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429aa780

// @f4 0x1429aa790
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429aa7a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429aa7a0

// @f4 0x142b570d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b570e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b570e0

// @f4 0x142b570e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b570f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b570f0

// @f4 0x142b570f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b57100 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b57100
