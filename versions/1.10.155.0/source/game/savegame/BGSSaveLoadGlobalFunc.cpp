#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140ce8930
// ListChildren   bgssaveloadglobalfunc.cpp:19
namespace f4m_140ce8940 {
extern "C" void BSStringT_op_add(void* self, const char* str);
extern "C" const char* BSFixedString_QString(void* self);
extern "C" const char DAT_142d37534;
extern "C" const char DAT_142c55330;

struct Cls_140ce8940 {
    void* data;
    uint32_t size;
};

struct Src_140ce8940 {
    uint8_t unk00[0x128];
    void** items;
    uint8_t unk130[4];
    uint16_t count;
};

extern "C" Cls_140ce8940* ListChildren_f(Cls_140ce8940* self, void* arg)
{
    self->data = nullptr;
    self->size = 0;
    void** vtbl = *reinterpret_cast<void***>(arg);
    Src_140ce8940* src = reinterpret_cast<Src_140ce8940*>(
        reinterpret_cast<void*(*)(void*)>(vtbl[4])(arg));
    if (src != nullptr && 0 < src->count) {
        uint32_t i = 0;
        do {
            void* item = src->items[i];
            if (item != nullptr) {
                BSStringT_op_add(self, &DAT_142d37534);
                const char* s = BSFixedString_QString(reinterpret_cast<uint8_t*>(item) + 0x10);
                BSStringT_op_add(self, s);
                BSStringT_op_add(self, &DAT_142c55330);
            }
            ++i;
        } while (i < src->count);
    }
    return self;
}
}   // namespace f4m_140ce8940

// @f4 0x140ce89f0
// <lambda_cedbb329e3de57c4f1d619c98a7ff9f3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ce8a00 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_cedbb329_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ce8a00

// @f4 0x140ce8a70
// <lambda_bc44678c4e3612a6412551aa7a76b5ca>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ce8a80 {
// BSResource::Entry<BSStaticTriShapeDB::CpuBuffer*, ...> // src: PDB 1.10.155
struct TriShapeEntry;

// BSResource::RHandleType: a load handle whose first member is the entry it resolves to // src: PDB 1.10.155
struct TriShapeHandle {
    TriShapeEntry* pEntry;
};

extern unsigned __int64 DAT_1438ccfd8; // EntryDB singleton instance pointer

void BSResource_Streamer_RescheduleEntry_2(void* streamer, TriShapeEntry* entry, unsigned int id);

// Reschedules the entry behind aHandle with the streamer so it is retried; a null entry does nothing.
// <lambda_bc44678c4e3612a6412551aa7a76b5ca>::operator() // src: PDB 1.10.155
bool lambda_bc44678c_op_call(const TriShapeHandle* aHandle, TriShapeEntry** aEntry)
{
    TriShapeEntry* entry = *aEntry;
    if (entry != nullptr) {
        // The streamer lives at offset 0x200 in the EntryDB singleton instance.
        BSResource_Streamer_RescheduleEntry_2((void*)(DAT_1438ccfd8 + 0x200), entry, (unsigned int)aHandle->pEntry);
    }
    return false;
}
}   // namespace f4m_140ce8a80

// @f4 0x140ce8b00
// <lambda_f68f35c612a9a925d85e8f9e1148eca9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ce8b10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f68f35c6_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ce8b10

// @f4 0x140ce8b50
// <lambda_f68f35c612a9a925d85e8f9e1148eca9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ce8b60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f68f35c6(ManagedObject* const& object)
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
}   // namespace f4m_140ce8b60

// @f4 0x140ce8bd0
// <lambda_f826b89187b4ae1055f757bf0d8cb331>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ce8be0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f826b891_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ce8be0

// @f4 0x140ce8bf0
// <lambda_f826b89187b4ae1055f757bf0d8cb331>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ce8c00 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_f826b891(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140ce8c00

// @f4 0x142a9c9a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9c9b0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9c9b0

// @f4 0x142a9c9b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9c9c0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9c9c0

// @f4 0x142a9c9c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9c9d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9c9d0

// @f4 0x142bd81a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd81b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd81b0

// @f4 0x142bd81b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd81c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd81c0
