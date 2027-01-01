#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <type_traits>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <utility>

// @f4 0x140b8d4e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b8d4f0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b8d4f0

// @f4 0x140b8d530
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b8d540 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b8d540 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b8d540 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b8d540* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140b8d540* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140b8d540** item)
{
    EntryManager140b8d540* manager = DAT_1458cd0a0;
    Entry140b8d540* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b8d540

// @f4 0x140b91ef0
// <lambda_d59a570eae7960a772e6d7029a7cc03e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b91f00 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_d59a570e_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140b91f00

// @f4 0x140b91f70
// <lambda_d30fe839858d11766519a5d1be9d5706>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b91f80 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d30fe839_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b91f80

// @f4 0x140b91ff0
// <lambda_ce097a8aaf6f8072fc8a2f15fefe2bc5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b92000 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ce097a8a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b92000

// @f4 0x140b921b0
// <lambda_c04efd607df9bf8293ed2227ef5888eb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b921c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c04efd60_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b921c0

// @f4 0x140b92200
// <lambda_c04efd607df9bf8293ed2227ef5888eb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b92210 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c04efd60(ManagedObject* const& object)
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
}   // namespace f4m_140b92210

// @f4 0x140b922b0
// <lambda_2d7a78dee8c549f6328f5066d54feb51>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b922c0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_2d7a78de_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b922c0

// @f4 0x140b922d0
// <lambda_2d7a78dee8c549f6328f5066d54feb51>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b922e0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_2(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_2d7a78de(EventSink* sink)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b922e0

// @f4 0x142a87890
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a878a0 {
extern char destroy_MaxKeyValue_4;
void atexit_f(void *object);

void init_MaxKeyValue_4() { atexit_f(&destroy_MaxKeyValue_4); }
}   // namespace f4m_142a878a0

// @f4 0x142a878a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a878b0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a878b0

// @f4 0x142a878b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a878c0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a878c0

// @f4 0x142bced60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bced70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bced70

// @f4 0x142bced70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bced80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bced80

// @f4 0x142bced80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bced90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bced90
