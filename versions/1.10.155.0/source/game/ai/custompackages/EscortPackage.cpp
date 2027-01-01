#include "f4_common.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSTArray.h"

// @f4 0x140f532d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f532e0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f532e0

// @f4 0x140f53320
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f53330 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f53330 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f53330 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f53330* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140f53330* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140f53330** item)
{
    EntryManager140f53330* manager = DAT_1458cd0a0;
    Entry140f53330* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f53330

// @f4 0x140f53370
// EscortActorPackageData::EscortActorPackageData   escortpackage.cpp:30
namespace f4m_140f53380 {
struct ObjectRefHandle
{
    uint32_t handle;
    ObjectRefHandle() : handle(0) {}
    ObjectRefHandle& operator=(const ObjectRefHandle& other) { handle = other.handle; return *this; }
};

extern ObjectRefHandle BSUntypedPointerHandle_hNull;

class ActorPackageData
{
public:
    ActorPackageData() {}
    virtual ~ActorPackageData();
};

struct ZeroDword
{
    uint32_t value;
    ZeroDword() : value(0) {}
};

struct ZeroQword
{
    uint64_t value;
    ZeroQword() : value(0) {}
};

// src: RTTI
class EscortActorPackageData : public ActorPackageData
{
public:
    EscortActorPackageData();
    virtual ~EscortActorPackageData();

    ObjectRefHandle target;
    uint64_t unk10;
    uint64_t unk18;
    ZeroDword unk20;
    ZeroQword unk28;
};

EscortActorPackageData::EscortActorPackageData()
{
    target = BSUntypedPointerHandle_hNull;
    unk10 = 0;
    unk18 = 0;
}
}   // namespace f4m_140f53380

// @f4 0x140f533b0
// EscortActorPackageData::~EscortActorPackageData   escortpackage.cpp:40
namespace f4m_140f533c0 {
struct MemoryManager;
struct ActorPackageData;
struct EscortActorLink;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSSimpleList_dtor(EscortActorLink* link) throw();
void ActorPackageData_dtor(ActorPackageData* data) throw();
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned) throw();

struct EscortActorLink
{
    uint32_t actorHandle;
    EscortActorLink* next;

    ~EscortActorLink() throw() { BSSimpleList_dtor(this); }
};

inline void ReleaseActorLink(EscortActorLink* link) throw()
{
    if (link)
    {
        link->~EscortActorLink();
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, link, false);
    }
}

struct EscortActorList
{
    EscortActorLink head;

    __forceinline ~EscortActorList() throw()
    {
        EscortActorLink* const empty = 0;
        if (head.next != empty)
        {
            EscortActorLink* next;
            do
            {
                next = head.next->next;
                head.next->next = empty;
                ReleaseActorLink(head.next);
                head.next = next;
            }
            while (next != empty);
        }
        head.actorHandle = 0;
    }
};

struct __declspec(novtable) ActorPackageData
{
    virtual ~ActorPackageData() throw() { ActorPackageData_dtor(this); }

    void* package;
    void* owner;
    uint64_t runtimeState;
};

struct EscortActorPackageData : ActorPackageData
{
    EscortActorList actors;

    __forceinline ~EscortActorPackageData() throw() {}
    void EscortActorPackageData_dtor();
};

void EscortActorPackageData::EscortActorPackageData_dtor()
{
    this->EscortActorPackageData::~EscortActorPackageData();
}
}   // namespace f4m_140f533c0

// @f4 0x140f53470
// EscortActorPackageData::Init   escortpackage.cpp:104
namespace f4m_140f53480 {
struct SourceForm;
void* TESPackage_GetEscortPackageData(SourceForm* source);

struct LinkId {
    __forceinline LinkId(const uint32_t& value) : value(value) {}

    uint32_t value;
};

struct LinkData {
    __forceinline LinkData(const uint32_t& id, SourceForm* source) : id(id), source(source) {}

    LinkId id;
    SourceForm* source;
};

struct FormLink {
    void EscortActorPackageData_Init(const uint32_t& id, SourceForm* source);

    uint64_t unk00;
    LinkData data;
    void* resolved;
};

// Initialises the link and resolves its source.
void FormLink::EscortActorPackageData_Init(const uint32_t& id, SourceForm* source) {
    data.LinkData::LinkData(id, source);
    resolved = TESPackage_GetEscortPackageData(source);
}
}   // namespace f4m_140f53480

// @f4 0x140f534a0
// EscortActorPackageData::AddEscortedActor   escortpackage.cpp:46
namespace f4m_140f534b0 {
// src: PC_PDB_2019 0x140f534b0

class Actor;
class EscortedActorNode;

// The engine's heap: Allocate is the instance entry point the game's objects use.
class MemoryManager
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abUnknown);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);

    friend class EscortedActorNode;
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    unsigned int m_uiHandle;

    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRHS) : m_uiHandle(arRHS.m_uiHandle) {}
};

template <class T, class TUntyped>
class BSPointerHandle : public TUntyped
{
public:
    BSPointerHandle() : TUntyped() {}
    BSPointerHandle(const BSPointerHandle& arRHS) : TUntyped(arRHS) {}
};

class ActorPackageData
{
public:
    unsigned int m_uiFormID;
    unsigned int m_uiFlags;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSSimpleList<ActorHandle> ActorHandleList;

// A node of the escorted list: the item it carries, then the link.
class EscortedActorNode
{
public:
    ActorHandle m_item;
    ActorHandleList* m_pkNext;

    explicit EscortedActorNode(const ActorHandle& arItem) : m_item(arItem), m_pkNext(0) {}

    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);

        return DAT_1438cc980.Allocate(auiSize, 0, false);
    }
};

class EscortActorPackageData : public ActorPackageData
{
public:
    ActorHandle hActor;
    void* pPackage;
    const void* pPackageData;
    ActorHandleList EscortedActors;

    void AddEscortedActor(ActorHandle ahActor);
};

void EscortActorPackageData::AddEscortedActor(ActorHandle ahActor)
{
    ActorHandleList* const pHead = &EscortedActors;
    ActorHandleList* pList = pHead;
    while (pList)
    {
        if (pList->m_item.m_uiHandle == ahActor.m_uiHandle)
            return;

        pList = pList->m_pkNext;
    }

    if (!ahActor.m_uiHandle)
        return;

    if (!pHead->m_item.m_uiHandle)
    {
        pHead->m_item = ahActor;
        return;
    }

    EscortedActorNode* pNode = new EscortedActorNode(pHead->m_item);
    pNode->m_pkNext = pHead->m_pkNext;
    pHead->m_pkNext = reinterpret_cast<ActorHandleList*>(pNode);
    pHead->m_item = ahActor;
}
}   // namespace f4m_140f534b0

// @f4 0x140f53570
// EscortActorPackageData::SaveGame   escortpackage.cpp:117
namespace f4m_140f53580 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void BGSSaveGameBuffer_SaveFormID(unsigned __int64, unsigned __int64, unsigned int);

void EscortActorPackageData_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSSaveGameBuffer_SaveFormID(auiArg1, apThis->u10, 0);
}
}   // namespace f4m_140f53580

// @f4 0x140f53590
// EscortActorPackageData::LoadGame   escortpackage.cpp:146
namespace f4m_140f535a0 {
class EscortPackageBuffer;

class TESPackage : public TESForm {
};

// src: modding community (TESObjectREFR: its BSHandleRefObject count, low 10 bits, at +0x28)
struct EscortReference {
    uint8_t unk00[0x28];
    uint32_t handleRefCount;   // 28
};

// src: modding community (ObjectRefHandle: a 32-bit handle; a reference with no handle count gets the null handle)
struct EscortRefHandle {
    uint32_t value;
};

// src: reasoned layout from this function: the load context, the buffer first; the buffer's +0x28 holds the reference
struct EscortPackageContext {
    EscortPackageBuffer* buffer;
};

void BGSLoadGameBuffer_LoadFormID(EscortPackageBuffer* buffer, uint32_t* formID);                       // reads a form ID
void* TESForm_GetFormByNumericID(uint32_t formID);                                                    // TESForm::GetFormByID (modding-community name)
void* TESPackage_GetEscortPackageData(TESPackage* package);                                                // the package's value kept at +0x18
EscortReference* BGSLoadFormData_GetActor(void* value);                                             // the reference the buffer holds
void BSPointerHandleManagerInterface_CreateHandle(EscortRefHandle* handle, EscortReference* reference);                 // makes a handle for the reference
extern uint32_t BSUntypedPointerHandle_hNull;                                                           // the null reference handle

// src: RTTI (.?AVEscortActorPackageData@@); fields from this function
struct EscortActorPackageDataView {
    void* vtable;
    uint32_t handle;         // 08
    uint32_t unk0C;
    TESPackage* package;     // 10
    void* unk18;             // 18
};

// src: RTTI (slot 6 of EscortActorPackageData's vtable); the function's name is not known. Reads the package (as a
// form ID, cast to TESPackage), keeps TESPackage_GetEscortPackageData's value for it at +0x18, and stores the handle of the reference
// the buffer holds at +0x08 (the null handle when it has none).
void EscortActorPackageData_LoadGame(EscortActorPackageDataView* data, EscortPackageContext* context)
{
    EscortPackageBuffer* buffer = context->buffer;
    {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(buffer, &formID);
        data->package = dynamic_cast<TESPackage*>(static_cast<TESForm*>(TESForm_GetFormByNumericID(formID)));
    }
    data->unk18 = data->package ? TESPackage_GetEscortPackageData(data->package) : 0;
    EscortReference* reference = BGSLoadFormData_GetActor(reinterpret_cast<char*>(buffer) + 0x28);
    if (reference && !(reference->handleRefCount & 0x3FF)) {
        data->handle = BSUntypedPointerHandle_hNull;
    } else {
        EscortRefHandle handle;
        BSPointerHandleManagerInterface_CreateHandle(&handle, reference);
        data->handle = handle.value;
    }
}
}   // namespace f4m_140f535a0

// @f4 0x140f53880
// <lambda_7895b954d8098354ab38734ea8d83be6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f53890 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7895b954_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f53890

// @f4 0x140f53900
// <lambda_541f6a39f249cae605c17d4b3f5e524c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f53910 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_541f6a39_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f53910

// @f4 0x140f53990
// <lambda_85403eeba558ca208fee62bc100179fc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f539a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_85403eeb_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f539a0

// @f4 0x140f539e0
// <lambda_85403eeba558ca208fee62bc100179fc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f539f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_85403eeb(ManagedObject* const& object)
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
}   // namespace f4m_140f539f0

// @f4 0x140f53a60
// <lambda_48c60ffbc695f2782ca993a1a4d9c8b4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f53a70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_48c60ffb_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f53a70

// @f4 0x140f53a80
// <lambda_48c60ffbc695f2782ca993a1a4d9c8b4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f53a90 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_48c60ffb(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f53a90

// @f4 0x140f53ab0
// EscortActorPackageData::`scalar deleting destructor'
namespace f4m_140f53ac0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class EscortActorPackageData;

void EscortActorPackageData_dtor(EscortActorPackageData* object);  // EscortActorPackageData's destructor

// src: RTTI (slot 0 of EscortActorPackageData's vtable, .?AVEscortActorPackageData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(EscortActorPackageData* object, unsigned int flags)
{
    EscortActorPackageData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f53ac0

// @f4 0x140f53b10
// EscortActorPackageData::GetPackageType   escortpackage.h:58
namespace f4m_140f53b20 {
class EscortActorPackageData;

unsigned int EscortActorPackageData_GetPackageType(const EscortActorPackageData*)
{
    return 0x2u;
}
}   // namespace f4m_140f53b20

// @f4 0x142ab1b60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab1b70 {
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
}   // namespace f4m_142ab1b70

// @f4 0x142ab1b90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab1ba0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab1ba0

// @f4 0x142ab1ba0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab1bb0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab1bb0

// @f4 0x142ab1bb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab1bc0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab1bc0

// @f4 0x142ab1bc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab1bd0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab1bd0

// @f4 0x142ab1bd0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab1be0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab1be0

// @f4 0x142ab1bf0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab1c00 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab1c00

// @f4 0x142ab1c10
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab1c20 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab1c20

// @f4 0x142ab1c20
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab1c30 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab1c30

// @f4 0x142ab1c40
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab1c50 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab1c50

// @f4 0x142ab1c60
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab1c70 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab1c70

// @f4 0x142ab1c80
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab1c90 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab1c90

// @f4 0x142ab1ca0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab1cb0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad46c4;
extern float DAT_145ad46c8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad46c4 = fBS2HkScaleSC_f;
    DAT_145ad46c8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab1cb0

// @f4 0x142ab1cd0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab1ce0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad46b4;
extern float DAT_145ad46b8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad46b4 = fHk2BSScaleSC;
    DAT_145ad46b8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab1ce0

// @f4 0x142be66f0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be6700 {
// destroy_HandleEntries: exit-time teardown of the global handle table. Walks the 0x200000 entries from
// last to first and drops each entry's reference.

class HandleRefCounted
{
public:
    virtual ~HandleRefCounted();
    virtual void DeleteThis();

    volatile long refCountAndFlags;
};

struct HandleEntry
{
    ~HandleEntry()
    {
        HandleRefCounted* counted = object;
        if (counted && (_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
            counted->DeleteThis();
        }
    }

    HandleRefCounted* object;
    unsigned __int64 unk08;
};

extern HandleEntry DAT_1438cd038[0x200000];

void destroy_HandleEntries()
{
    int remaining = 0x1fffff;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; remaining >= 0; --remaining) {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace f4m_142be6700

// @f4 0x142be6750
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be6760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be6760

// @f4 0x142be6760
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be6770 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be6770

// @f4 0x142be6770
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be6780 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be6780
