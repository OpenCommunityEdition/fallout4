#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include <emmintrin.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1416fd4f0
// BSiStateTaggingListenerSingleton::BSiStateTaggingListenerSingleton   bsistatetagginglistenersingleton.cpp:14
namespace f4m_1416fd500 {
// BSiStateTaggingListenerSingleton::BSiStateTaggingListenerSingleton  // src: PDB 1.10.155
// Singleton constructor: when self == -8 (static init sentinel), clears the instance pointer;
// otherwise stores self as the instance. Both paths set the vtable.

struct BSiStateTaggingListenerSingleton {  // src: PDB 1.10.155
    void* vftable;
};

extern "C" unsigned __int64 DAT_145a58608;
extern "C" const unsigned __int8 DAT_142dc1a60[];

BSiStateTaggingListenerSingleton* BSiStateTaggingListenerSingleton_ctor(BSiStateTaggingListenerSingleton* self)
{
    __int64 base = (__int64)self + 8;
    if (base != 0) {
        DAT_145a58608 = (unsigned __int64)(base - 8);
        self->vftable = (void*)DAT_142dc1a60;
        return self;
    }
    DAT_145a58608 = 0;
    self->vftable = (void*)DAT_142dc1a60;
    return self;
}
}   // namespace f4m_1416fd500

// @f4 0x1416fd540
// BSiStateTaggingListenerSingleton::~BSiStateTaggingListenerSingleton   bsistatetagginglistenersingleton.cpp:18
namespace f4m_1416fd550 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_145a58608;
extern void* DAT_142dc1a60[];
unsigned __int64 IiStateTaggingListenerSingleton_dtor();

void BSiStateTaggingListenerSingleton_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142dc1a60;
	unsigned __int64 r0 = IiStateTaggingListenerSingleton_dtor();
	unsigned __int64 v0 = r0;
	DAT_145a58608 = 0;
}
}   // namespace f4m_1416fd550

// @f4 0x1416fd570
// BSiStateTaggingListenerSingleton::OnStateListenerEnterImpl   bsistatetagginglistenersingleton.cpp:24
namespace f4m_1416fd580 {
struct Node
{
    uint8_t unknown000[0x30];
    Node* next;
};

struct Manager
{
    uint8_t unknown000[0x80];
    Node* target;
};

struct Holder
{
    Manager* manager;
    Node* node;
};

void BShkbAnimationGraph_PushiState(Node* node, uint32_t value, uint32_t index, void* data);

void BSiStateTaggingListenerSingleton_OnStateListenerEnterImpl(void* object, Holder* holder, void* data, uint32_t value, uint32_t index)
{
    Node* node = holder->node;
    uint32_t saved = value;
    if (node == 0)
    {
        node = holder->manager->target;
        if (node == 0)
            return;
    }
    Node* current = node->next;
    if (current == 0)
        return;
    BShkbAnimationGraph_PushiState(current, saved, index, data);
}
}   // namespace f4m_1416fd580

// @f4 0x1416fd5b0
// BSiStateTaggingListenerSingleton::OnStateListenerExitImpl   bsistatetagginglistenersingleton.cpp:34
namespace f4m_1416fd5c0 {
struct Node
{
    uint8_t unknown000[0x30];
    Node* next;
};

struct Manager
{
    uint8_t unknown000[0x80];
    Node* target;
};

struct Holder
{
    Manager* manager;
    Node* node;
};

void BShkbAnimationGraph_PopiState(Node* node, uint32_t value, uint32_t index, void* data);

void BSiStateTaggingListenerSingleton_OnStateListenerExitImpl(void* object, Holder* holder, void* data, uint32_t value, uint32_t index)
{
    Node* node = holder->node;
    uint32_t saved = value;
    if (node == 0)
    {
        node = holder->manager->target;
        if (node == 0)
            return;
    }
    Node* current = node->next;
    if (current == 0)
        return;
    BShkbAnimationGraph_PopiState(current, saved, index, data);
}
}   // namespace f4m_1416fd5c0

// @f4 0x1416fd5f0
// <lambda_c4abaa04d6aa5a2bb2341241b5699a16>::<lambda_c4abaa04d6aa5a2bb2341241b5699a16>   bsqueuedresourcecollection.h:216
namespace f4m_1416fd600 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_c4abaa04_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1416fd600

// @f4 0x1416fd600
// <lambda_c4abaa04d6aa5a2bb2341241b5699a16>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1416fd610 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c4abaa04_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1416fd610

// @f4 0x1416fd690
// <lambda_de6effbadd6ae8f4f8f6b4a57daab9bf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1416fd6a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_de6effba_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1416fd6a0

// @f4 0x1416fd6e0
// <lambda_de6effbadd6ae8f4f8f6b4a57daab9bf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1416fd6f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_de6effba(ManagedObject* const& object)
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
}   // namespace f4m_1416fd6f0

// @f4 0x1416fd7f0
// BSiStateTaggingListenerSingleton::`scalar deleting destructor'
namespace f4m_1416fd800 {
// The singleton's virtual interface.  src: reasoned name
struct BSiStateTaggingListenerSingletonVtable {
    void* slot0;
};

// The singleton object.  src: RTTI (BSiStateTaggingListenerSingleton)
struct BSiStateTaggingListenerSingleton {
    BSiStateTaggingListenerSingletonVtable* vtable;  // +0x00
};

// The BSiStateTaggingListenerSingleton vtable.  src: RTTI
extern "C" char DAT_142dc1a60[];

// Restores the base interface's vtable.  src: reasoned name
extern "C" void IiStateTaggingListenerSingleton_dtor(void* self);

// Clears the process-wide singleton pointer.  src: reasoned name
extern "C" void* DAT_145a58608;

// The engine memory manager and its one-time-init state.  src: reasoned name
extern "C" int32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* manager, int32_t* state);

// Releases a block through the manager.  src: symbol
// (?Deallocate@MemoryManager@@QEAAXPEAX_N@Z)
extern "C" void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

// Destroys the singleton and frees it when the scalar-deleting flag is set.
// src: reasoned name (BSiStateTaggingListenerSingleton, virtual slot 0)
BSiStateTaggingListenerSingleton* DestroySingleton(BSiStateTaggingListenerSingleton* self,
                                                   uint32_t flags)
{
    *(void**)self = DAT_142dc1a60;
    IiStateTaggingListenerSingleton_dtor(self);
    DAT_145a58608 = NULL;

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_1416fd800

// @f4 0x1416fd860
// IiStateTaggingListenerSingleton::`scalar deleting destructor'
namespace f4m_1416fd870 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void IiStateTaggingListenerSingleton_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IiStateTaggingListenerSingleton_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    IiStateTaggingListenerSingleton_dtor(apArg1, apArg2);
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
}   // namespace f4m_1416fd870

// @f4 0x142ae0fe0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ae0ff0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ae0ff0

// @f4 0x142ae0ff0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ae1000 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ae1000

// @f4 0x142bfc880
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bfc890 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfc890
