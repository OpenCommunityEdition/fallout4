#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <functional>
#include <memory>
#include <stdint.h>
#include <xutility>
#include <vector>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdlib.h>
#include <atomic>

// @f4 0x1412a7a40
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412a7a50 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412a7a50

// @f4 0x1412a7a90
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412a7aa0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412a7aa0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412a7aa0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412a7aa0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1412a7aa0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1412a7aa0** item)
{
    EntryManager1412a7aa0* manager = DAT_1458cd0a0;
    Entry1412a7aa0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412a7aa0

// @f4 0x1412a8a60
// <lambda_0b8d429f039cab3dd7edb59d3f469c97>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412a8a70 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0b8d429f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412a8a70

// @f4 0x1412a8ae0
// <lambda_dd88321ae6a936d4582f139bc0e74c4c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412a8af0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_dd88321a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412a8af0

// @f4 0x1412a8b60
// <lambda_21809fd9d50587262ef7b1a4db0ba68d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412a8b70 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_21809fd9_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412a8b70

// @f4 0x1412a8d10
// <lambda_e22cfb0b2ca328c5bdc81f536ae8343f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412a8d20 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412a8d20 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412a8d20 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412a8d20* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1412a8d20* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_e22cfb0b_op_call(void* context, Entry1412a8d20** item)
{
    EntryManager1412a8d20* manager = DAT_1458cd0a0;
    Entry1412a8d20* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412a8d20

// @f4 0x1412a8d60
// <lambda_e22cfb0b2ca328c5bdc81f536ae8343f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412a8d70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e22cfb0b(ManagedObject* const& object)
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
}   // namespace f4m_1412a8d70

// @f4 0x1412a8e10
// <lambda_85a8e6581064058d13af308afde1aac2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412a8e20 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_85a8e658_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1412a8e20

// @f4 0x1412a8e30
// <lambda_85a8e6581064058d13af308afde1aac2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412a8e40 {
// Global object pointer and the forwarding call target (src: executable data/callee at the referenced addresses).
extern "C" {
    extern void* DAT_1458cf070;
    void BSResource_EntryDB_Force_3(void* object, void* value);
}

// 26 bytes: forwards the supplied value to the global object's handler, then reports success.
bool lambda_85a8e658(void* value)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, value);
    return true;
}
}   // namespace f4m_1412a8e40

// @f4 0x142ace490
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ace4a0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ace4a0

// @f4 0x142ace4a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ace4b0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ace4b0

// @f4 0x142ace4b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142ace4c0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ace4c0

// @f4 0x142bf4f70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf4f80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf4f80

// @f4 0x142bf4f80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf4f90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf4f90

// @f4 0x142bf4f90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bf4fa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bf4fa0
