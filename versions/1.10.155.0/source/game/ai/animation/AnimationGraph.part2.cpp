#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140f8c360
// AnimationGraph::AnimationGraph   animationgraph.cpp:20
namespace f4m_140f8c370 {
extern void* DAT_145ac72f8;

void* AnimationGraph_ctor(void* object)
{
    DAT_145ac72f8 = object;
    return object;
}
}   // namespace f4m_140f8c370

// @f4 0x140f8c380
// AnimationGraph::~AnimationGraph   animationgraph.cpp:24
namespace f4m_140f8c390 {
extern void* DAT_145ac72f8;

void AnimationGraph_dtor()
{
    DAT_145ac72f8 = 0;
}
}   // namespace f4m_140f8c390

// @f4 0x140f8c3a0
// AnimationGraph::ProcessEvent   animationgraph.cpp:29
namespace f4m_140f8c3b0 {
// The thing being consulted: every owner carries one inline at +0x48, and a question put to it
// is answered by whichever handler that entry installs at +0x08 of its own table.
class Entry
{
public:
    virtual bool unknown0();
    virtual bool matches(const void* subject);
};

// Whose entry does the asking.
class Owner
{
public:
    char unknown00[0x48];
    Entry entry;
};

// What the caller is working through: the owner to ask, and the thing to ask it about, held
// inline from +0x28.
class Request
{
public:
    char unknown00[0x8];
    Owner* owner;
    char unknown10[0x18];
    uint64_t subject;
};

// AnimationGraph_ProcessEvent  // src: unknown
//
// A request that names no owner has no answer to give. The caller's own identity, which arrives
// ahead of the request, does not enter into the answer.
bool AnimationGraph_ProcessEvent(void* context, Request* request)
{
    Owner* owner = request->owner;

    if (owner != 0) {
        return owner->entry.matches(&request->subject);
    }

    return false;
}
}   // namespace f4m_140f8c3b0

// @f4 0x140f8c3d0
// <lambda_eccae57689c0447da3286cc9693fbbea>::<lambda_eccae57689c0447da3286cc9693fbbea>   bsqueuedresourcecollection.h:216
namespace f4m_140f8c3e0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_eccae576_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140f8c3e0

// @f4 0x140f8c3e0
// <lambda_eccae57689c0447da3286cc9693fbbea>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f8c3f0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_eccae576_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140f8c3f0

// @f4 0x140f8c460
// <lambda_7bf5cd20ac59ce2d8ac93ba8a2a743dc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f8c470 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7bf5cd20_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f8c470

// @f4 0x140f8c4f0
// <lambda_129b7f311f73d580b42b53a80d586135>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f8c500 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f8c500 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f8c500 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f8c500* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140f8c500* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_129b7f31_op_call(void* context, Entry140f8c500** item)
{
    EntryManager140f8c500* manager = DAT_1438ccfd0;
    Entry140f8c500* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f8c500

// @f4 0x140f8c540
// <lambda_129b7f311f73d580b42b53a80d586135>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f8c550 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_129b7f31(ManagedObject* const& object)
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
}   // namespace f4m_140f8c550

// @f4 0x140f8c5c0
// <lambda_714fcfa68b3fb4bbc720b7b38635d208>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f8c5d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_714fcfa6_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f8c5d0

// @f4 0x140f8c5e0
// <lambda_714fcfa68b3fb4bbc720b7b38635d208>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f8c5f0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_714fcfa6(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f8c5f0

// @f4 0x142ab3710
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab3720 {
// Global instance whose address is handed to atexit_f.  src: referenced
// directly by this thunk in the executable at 0x142be7d80.
extern unsigned char destroy_MaxKeyValue;

// Consumes the global instance passed in rcx.  src: call target of this thunk.
void atexit_f(unsigned char* instance);

// Forwards the global instance to atexit_f without building a stack frame.
// Name unknown; this is the address-only placeholder.
void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142ab3720

// @f4 0x142ab3720
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab3730 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab3730

// @f4 0x142ab3730
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab3740 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab3740

// @f4 0x142be7d70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be7d80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be7d80

// @f4 0x142be7d80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be7d90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be7d90
