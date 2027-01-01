#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x1409dd160
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1409dd170 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1409dd170

// @f4 0x1409dd180
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1409dd190 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1409dd190

// @f4 0x1409dd1c0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1409dd1d0 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& lambda_3917b636_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::lambda_3917b636_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1409dd1d0

// @f4 0x1409dd1d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409dd1e0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409dd1e0

// @f4 0x1409dd220
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409dd230 {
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
}   // namespace f4m_1409dd230

// @f4 0x1409dd280
// <lambda_f29837976dd886e118739505a7b36472>::operator()   aiprocess.h:1380
namespace f4m_1409dd290 {
class VisitedItem;

void BSTArray_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_f2983797_op_call(VisitedItem* const& item)
{
    BSTArray_Add(item);
    return 1;
}
}   // namespace f4m_1409dd290

// @f4 0x1409dd2b0
// <lambda_c41512d4c80c4511c3beee76c98a5558>::operator()   aiprocess.h:1395
namespace f4m_1409dd2c0 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_c41512d4_op_call(VisitedItem* const& item)
{
    BSTArray_Add_2(item);
    return 1;
}
}   // namespace f4m_1409dd2c0

// @f4 0x1409dd2d0
// FaceEmotionalIdles::InitVATSFaceIdles   vatsemotions.cpp:89
namespace f4m_1409dd2e0 {
void VATSEvents_RegisterForCommandEvent(void* object);
void VATSEvents_RegisterForModeChange(void (*callback)());
void DAT_143758c28();
extern uint64_t DAT_143758c30;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FaceEmotionalIdles_InitVATSFaceIdles() {
    VATSEvents_RegisterForCommandEvent(&DAT_143758c30);
    VATSEvents_RegisterForModeChange(DAT_143758c28);
}
}   // namespace f4m_1409dd2e0

// @f4 0x1409dd300
// FaceEmotionalIdles::KillVATSFaceIdles   vatsemotions.cpp:95
namespace f4m_1409dd310 {
struct RegistryEntry;
extern RegistryEntry DAT_143758c30;
extern RegistryEntry DAT_143758c28;

void VATSEvents_UnregisterForCommandEvent(RegistryEntry* entry);
void VATSEvents_UnregisterForModeChange(RegistryEntry* entry);

void FaceEmotionalIdles_KillVATSFaceIdles()
{
    VATSEvents_UnregisterForCommandEvent(&DAT_143758c30);
    return VATSEvents_UnregisterForModeChange(&DAT_143758c28);
}
}   // namespace f4m_1409dd310

// @f4 0x1409dd340
// <lambda_2959e1a805a53454b8124a912aa4e12d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409dd350 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_2959e1a8_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409dd350

// @f4 0x1409dd3c0
// <lambda_169c4059592022f74d4697c45f3ce29f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409dd3d0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_169c4059_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409dd3d0

// @f4 0x1409dd450
// <lambda_f5da435dfb7fa5048e8ddb10d48c0aed>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409dd460 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f5da435d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409dd460

// @f4 0x1409dd470
// <lambda_f5da435dfb7fa5048e8ddb10d48c0aed>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409dd480 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_f5da435d(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409dd480

// @f4 0x1409dd4c0
// <lambda_f4cfb301c197223e006d00b0c53c650b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409dd4d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f4cfb301_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409dd4d0

// @f4 0x1409dd510
// <lambda_f4cfb301c197223e006d00b0c53c650b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409dd520 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f4cfb301(ManagedObject* const& object)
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
}   // namespace f4m_1409dd520

// @f4 0x1409dd5b0
// <lambda_5d33b36061dec2f677afa1cad1156303>::operator()   aiprocess.h:1441
namespace f4m_1409dd5c0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_5d33b360_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1409dd5c0

// @f4 0x1409dd5f0
// <lambda_40d54f6f85005a7bf0f554039fbabc81>::operator()   aiprocess.h:1453
namespace f4m_1409dd600 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t lambda_40d54f6f_op_call(VisitedItem* const* const& holder)
{
    BSTArray_Add_2(*holder);
    return 1;
}
}   // namespace f4m_1409dd600

// @f4 0x1409dd630
// <lambda_1f952b8945f668999ad9cd6cf394303f>::operator()   aiprocess.h:1441
namespace f4m_1409dd640 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_1f952b89_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1409dd640

// @f4 0x1409dd6f0
// BSTEventSink<VATSEvents::ModeChange>::`scalar deleting destructor'
namespace f4m_1409dd700 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d11408[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d11408;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1409dd700

// @f4 0x1409dd740
// BSTEventSink<VATSCommand>::`scalar deleting destructor'
namespace f4m_1409dd750 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class VATSCommand;

// src: RTTI (BSTEventSink<VATSCommand>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<VATSCommand>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409dd750

// @f4 0x1409dd790
// `anonymous namespace'::VATSFaceEmotionManager::`scalar deleting destructor'
namespace f4m_1409dd7a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d11408[];
extern uint8_t DAT_142d11420[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* VATSFaceEmotionManager_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[1] = DAT_142d11420;
    self[0] = DAT_142d11408;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1409dd7a0

// @f4 0x1409dd7f0
// `anonymous namespace'::VATSFaceEmotionManager::ProcessEvent   vatsemotions.cpp:24
namespace f4m_1409dd800 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

struct Object2
{
    uint8_t pad0[0x98];
    Object3* m98; // +0x98
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    int m28; // +0x28
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern Object2* DAT_1458e2a30;
extern void* pPlayer;
void* Actor_SetFaceToArchetypeExpression(void*);

int VATSFaceEmotionManager_ProcessEvent(void* apArg1, Object* apArg2)
{
    if (apArg2->m4 == 0)
    {
        Object3* value3 = DAT_1458e2a30->m98;
        if (DAT_1458e2a30->m98 != 0)
        {
            void* value = DAT_1458e2a30->m98;
            _InterlockedIncrement((long*)&DAT_1458e2a30->m98->m28);
            Actor_SetFaceToArchetypeExpression(value);
            value3 = (Object3*)value;
        }
        if ((void*)value3 != (void*)pPlayer)
        {
            Actor_SetFaceToArchetypeExpression(pPlayer);
        }
        if (value3 != 0)
        {
            Object4* sub = (Object4*)&value3->m20;
            long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result3 - 1) & 0x3ff) == 0)
            {
                sub->vf1();
            }
        }
    }
    return 0;
}
}   // namespace f4m_1409dd800

// @f4 0x142a74890
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a748a0 {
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
}   // namespace f4m_142a748a0

// @f4 0x142a748c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a748d0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a748d0

// @f4 0x142a748d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a748e0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a748e0

// @f4 0x142a748e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a748f0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a748f0

// @f4 0x142a748f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a74900 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a74900

// @f4 0x142a74900
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a74910 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_4;

void init_MaxKeyValue_4()
{
    atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a74910

// @f4 0x142a74910
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a74920 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a74920

// @f4 0x142a74930
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a74940 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a74940

// @f4 0x142a74950
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a74960 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a74960

// @f4 0x142a74960
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a74970 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a74970

// @f4 0x142a74980
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a74990 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a74990

// @f4 0x142a749a0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a749b0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a749b0

// @f4 0x142a749c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a749d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a749d0

// @f4 0x142a749e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a749f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a749f0

// @f4 0x142a74a00
// `anonymous namespace'::`dynamic initializer for 'mgr''   vatsemotions.cpp:84
namespace f4m_142a74a10 {
void destroy_mgr();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143758c28 is statically initialised with the `anonymous namespace'::VATSFaceEmotionManager vtable)
// Registers the exit-time destructor of that `anonymous namespace'::VATSFaceEmotionManager object.
int RegisterExitDestructor_VATSFaceEmotionManager()
{
    return atexit_f(destroy_mgr);
}
}   // namespace f4m_142a74a10

// @f4 0x142a74a10
// `anonymous namespace'::`dynamic initializer for 'sShooting''   vatsemotions.cpp:19
namespace f4m_142a74a20 {
class BSFixedString;

extern BSFixedString sShooting_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_sShooting();
extern int atexit_f(void (*cleanup)());

void init_sShooting()
{
    BSFixedString_ctor(&sShooting_f, "CombatShooting");
    atexit_f(destroy_sShooting);
}
}   // namespace f4m_142a74a20

// @f4 0x142a74a40
// `anonymous namespace'::`dynamic initializer for 'sSighting''   vatsemotions.cpp:18
namespace f4m_142a74a50 {
class BSFixedString;

extern BSFixedString sSighting_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_sSighting();
extern int atexit_f(void (*cleanup)());

void init_sSighting()
{
    BSFixedString_ctor(&sSighting_f, "CombatSighting");
    atexit_f(destroy_sSighting);
}
}   // namespace f4m_142a74a50

// @f4 0x142a74a70
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a74a80 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5f6c4;
extern float DAT_145a5f6c8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5f6c4 = fBS2HkScaleSC_f;
	DAT_145a5f6c8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a74a80

// @f4 0x142a74aa0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a74ab0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5f6b4;
extern float DAT_145a5f6b8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5f6b4 = fHk2BSScaleSC;
	DAT_145a5f6b8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a74ab0

// @f4 0x142bc6740
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc6750 {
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
void DestroyNiPtrArray_142bc6750() {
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
}   // namespace f4m_142bc6750

// @f4 0x142bc67a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc67b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc67b0

// @f4 0x142bc67b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc67c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc67c0

// @f4 0x142bc67c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bc67d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bc67d0

// @f4 0x142bc67d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc67e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bc67e0

// @f4 0x142bc67e0
// `anonymous namespace'::`dynamic atexit destructor for 'mgr''
namespace f4m_142bc67f0 {
namespace VATSEvents { struct ModeChange; }
class VATSCommand;

// Receiver of one kind of game event.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class VATSFaceEmotionManager :
    public BSTEventSink<VATSEvents::ModeChange>,
    public BSTEventSink<VATSCommand>
{
};
extern VATSFaceEmotionManager DAT_143758c28;

// Exit-time destructor of the global object: every base class is destroyed, the last one first.
void destroy_mgr_2()
{
    DAT_143758c28.VATSFaceEmotionManager::~VATSFaceEmotionManager();
}
}   // namespace f4m_142bc67f0

// @f4 0x142bc6800
// `anonymous namespace'::`dynamic atexit destructor for 'sShooting''
namespace f4m_142bc6810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sShooting_f;
void BSFixedString_dtor(void *object);

void destroy_sShooting() { BSFixedString_dtor(&sShooting_f); }
}   // namespace f4m_142bc6810

// @f4 0x142bc6810
// `anonymous namespace'::`dynamic atexit destructor for 'sSighting''
namespace f4m_142bc6820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSighting_f;
void BSFixedString_dtor(void *object);

void destroy_sSighting() { BSFixedString_dtor(&sSighting_f); }
}   // namespace f4m_142bc6820
