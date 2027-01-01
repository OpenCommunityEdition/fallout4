#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409f9ac0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409f9ad0 {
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
}   // namespace f4m_1409f9ad0

// @f4 0x1409f9b10
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409f9b20 {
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
}   // namespace f4m_1409f9b20

// @f4 0x1409f9b60
// RemoveCustomMapMarkerCommand::RemoveCustomMapMarkerCommand   removecustommapmarkercommand.cpp:31
namespace f4m_1409f9b70 {
extern char DAT_142d12618;

struct VtableObject {
    void* vtable;
};

void PipboyCommand_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* RemoveCustomMapMarkerCommand_ctor(VtableObject* object)
{
    PipboyCommand_ctor(object);
    object->vtable = &DAT_142d12618;
    return object;
}
}   // namespace f4m_1409f9b70

// @f4 0x1409f9b90
// RemoveCustomMapMarkerCommand::DoExecute   removecustommapmarkercommand.cpp:37
namespace f4m_1409f9ba0 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
};

extern unsigned __int64 pPlayer;
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void PlayerCharacter_RemovePlayerMapMarker(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
void PipboyCommandResult_ctor(unsigned __int64, unsigned int, unsigned char, unsigned int);

void RemoveCustomMapMarkerCommand_DoExecute(Object* apThis)
{
	PlayerCharacter_RemovePlayerMapMarker(pPlayer);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x10, 0, false);
	if (r2)
	{
	PipboyCommandResult_ctor(r2, apThis->u8, 1, 0);
	return;
	}
}
}   // namespace f4m_1409f9ba0

// @f4 0x1409f9c10
// <lambda_ee239789e13a610ed82c2c5cf4a4bc1d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409f9c20 {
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
bool lambda_ee239789_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f9c20

// @f4 0x1409f9c90
// <lambda_988ef5b7deda51dddc2707afc38fefa6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409f9ca0 {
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
bool lambda_988ef5b7_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f9ca0

// @f4 0x1409f9d20
// <lambda_c4ddab74350ea7cdd1df28ff44352ea2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409f9d30 {
struct ResourceRegistry;
struct ResourceHandle;

extern ResourceRegistry* DAT_1438ccfd8;
bool BSResource_EntryDB_Force(ResourceRegistry* registry, const ResourceHandle& handle);

struct ResourceReleaseVisitor
{
    bool lambda_c4ddab74_op_call(const ResourceHandle& handle);
};

bool ResourceReleaseVisitor::lambda_c4ddab74_op_call(const ResourceHandle& handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409f9d30

// @f4 0x1409f9d40
// <lambda_c4ddab74350ea7cdd1df28ff44352ea2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409f9d50 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_c4ddab74(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409f9d50

// @f4 0x1409f9d90
// <lambda_fafb79c1cdea37e8a81a759592b7fcad>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409f9da0 {
struct Item_1409f9da0
{
    uint8_t  unk00[0x0C];
    volatile uint32_t flags; // 0x0C, bits 28-30: state
};

struct Manager_1409f9da0
{
    uint8_t unk000[0x100];
    uint8_t queue[1]; // 0x100
};

extern Manager_1409f9da0* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* queue, Item_1409f9da0* item);

struct Visitor_1409f9da0
{
    bool lambda_fafb79c1_op_call(Item_1409f9da0* const& item);
};

// Queues items in state 1 or 2; always asks to continue.
bool Visitor_1409f9da0::lambda_fafb79c1_op_call(Item_1409f9da0* const& item)
{
    Item_1409f9da0* current = item;
    Manager_1409f9da0* manager = DAT_1438ccfd0;
    uint32_t state = current->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->queue, current);
        current->flags; // read again and dropped in the original
    }
    return true;
}
}   // namespace f4m_1409f9da0

// @f4 0x1409f9de0
// <lambda_fafb79c1cdea37e8a81a759592b7fcad>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409f9df0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fafb79c1(ManagedObject* const& object)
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
}   // namespace f4m_1409f9df0

// @f4 0x1409f9e50
// RemoveCustomMapMarkerCommand::`scalar deleting destructor'
namespace f4m_1409f9e60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PipboyCommand_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* RemoveCustomMapMarkerCommand_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PipboyCommand_dtor(apArg1, apArg2);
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
}   // namespace f4m_1409f9e60

// @f4 0x142a76580
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a76590 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a76590

// @f4 0x142a765a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a765b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a765b0

// @f4 0x142a765c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a765d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a765d0

// @f4 0x142a765d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a765e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a765e0

// @f4 0x142a765f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a76600 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a76600

// @f4 0x142a76610
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a76620 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a76620

// @f4 0x142a76630
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a76640 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a76640

// @f4 0x142a76650
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a76660 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5fc04;
extern float DAT_145a5fc08;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5fc04 = fBS2HkScaleSC_f;
	DAT_145a5fc08 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a76660

// @f4 0x142a76680
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a76690 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5fbf4;
extern float DAT_145a5fbf8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5fbf4 = fHk2BSScaleSC;
	DAT_145a5fbf8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a76690

// @f4 0x142bc74f0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc7500 {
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
void DestroyNiPtrArray_142bc7500() {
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
}   // namespace f4m_142bc7500
