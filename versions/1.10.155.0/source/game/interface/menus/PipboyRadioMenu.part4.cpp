#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140b9b0a0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b9b0b0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9b0b0

// @f4 0x140b9b0f0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b9b100 {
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
}   // namespace f4m_140b9b100

// @f4 0x140b9b140
// PipboyRadioMenu::PipboyRadioMenu   pipboyradiomenu.cpp:29
namespace f4m_140b9b150 {
void PipboySubMenu_ctor(char*);
extern char DAT_142d23668[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PipboyRadioMenu_ctor(char* arg0)
{
    PipboySubMenu_ctor(arg0);
    *reinterpret_cast<char**>(arg0) = DAT_142d23668;
    *reinterpret_cast<uint8_t*>((arg0 + 0x18)) = 0x0;
    return arg0;
}
}   // namespace f4m_140b9b150

// @f4 0x140b9b650
// <lambda_035a00d6efbc790290182db9104b65b8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b9b660 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_035a00d6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9b660

// @f4 0x140b9b6d0
// <lambda_62a103a0a5dfe1adf27ab188e8bc017b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b9b6e0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_62a103a0_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9b6e0

// @f4 0x140b9b750
// <lambda_877fedccc651261eaf2ab5c161138a9f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b9b760 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_877fedcc_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9b760

// @f4 0x140b9b7d0
// <lambda_da8f90c36eef56b8aa0dd4a82ffbc834>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b9b7e0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_da8f90c3_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9b7e0

// @f4 0x140b9b850
// <lambda_b196c1008637198e7923ede2b7748992>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b9b860 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b196c100_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b9b860

// @f4 0x140b9b8e0
// <lambda_534726811e615a3683c650223a782e16>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b9b8f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_53472681_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b9b8f0

// @f4 0x140b9b900
// <lambda_534726811e615a3683c650223a782e16>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b9b910 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_53472681(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b9b910

// @f4 0x140b9b950
// <lambda_b9cfeb5fd8a0cdaf18cd68a30529d866>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b9b960 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b9cfeb5f_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b9b960

// @f4 0x140b9b9a0
// <lambda_b9cfeb5fd8a0cdaf18cd68a30529d866>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b9b9b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b9cfeb5f(ManagedObject* const& object)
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
}   // namespace f4m_140b9b9b0

// @f4 0x140b9ba00
// <lambda_d70823ec1e15a3099a2adae9186d27ee>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b9ba10 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b9ba10 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b9ba10 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b9ba10* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140b9ba10* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_d70823ec_op_call(void* context, Entry140b9ba10** item)
{
    EntryManager140b9ba10* manager = DAT_1458cd0a0;
    Entry140b9ba10* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b9ba10

// @f4 0x140b9ba50
// <lambda_d70823ec1e15a3099a2adae9186d27ee>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b9ba60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d70823ec(ManagedObject* const& object)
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
}   // namespace f4m_140b9ba60

// @f4 0x140b9bab0
// <lambda_a8f9c4c70348501828255d547a4f4d08>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b9bac0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_a8f9c4c7_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140b9bac0

// @f4 0x140b9bad0
// <lambda_a8f9c4c70348501828255d547a4f4d08>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b9bae0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void BSResource_EntryDB_Force_2(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_a8f9c4c7(EventSink* sink)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140b9bae0

// @f4 0x140b9bb00
// <lambda_73831e6f1e01099ad006ea56ffdf8b80>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b9bb10 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_73831e6f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b9bb10

// @f4 0x140b9bb20
// <lambda_73831e6f1e01099ad006ea56ffdf8b80>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b9bb30 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_3(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_73831e6f(EventSink* sink)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b9bb30

// @f4 0x140b9bf80
// PipboyObject::GetPrimitiveMember<float>   pipboyobject.h:126
namespace f4m_140b9bf90 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140b9bf90 { uint64_t key; void* value; ScatterEntry_140b9bf90* next; };

struct ScatterTable_140b9bf90 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140b9bf90* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140b9bf90* entries;

    __forceinline ScatterEntry_140b9bf90* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140b9bf90* result = 0;
        if (entries) {
            ScatterEntry_140b9bf90* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140b9bf90 {
    uint8_t pad0[0x20];
    ScatterTable_140b9bf90 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140b9bf90(Owner_140b9bf90* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140b9bf90* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140b9bf90

// @f4 0x140b9c010
// PipboyRadioMenu::`scalar deleting destructor'
namespace f4m_140b9c020 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct PipboyValueChangedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPipboyValueChangedEvent@@@@)
template <>
class BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPipboySubMenu@@)
class PipboySubMenu : public BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~PipboySubMenu() {}
};

// src: RTTI (.?AVPipboyRadioMenu@@)
class PipboyRadioMenu : public PipboySubMenu {
public:
    virtual ~PipboyRadioMenu() {}
};

// src: RTTI (slot 0 of PipboyRadioMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyRadioMenu* object, unsigned int flags)
{
    object->PipboyRadioMenu::~PipboyRadioMenu();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b9c020

// @f4 0x142a88b70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a88b80 {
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
}   // namespace f4m_142a88b80

// @f4 0x142a88ba0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a88bb0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a88bb0

// @f4 0x142a88bb0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a88bc0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a88bc0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a88bc0

// @f4 0x142a88c00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a88c10 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a88c10

// @f4 0x142a88c10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a88c20 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a88c20

// @f4 0x142a88c20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142a88c30 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a88c30

// @f4 0x142a88c30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a88c40 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a88c40

// @f4 0x142a88c40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a88c50 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a88c50

// @f4 0x142a88c50
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a88c60 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a88c60

// @f4 0x142a88c70
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a88c80 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a88c80

// @f4 0x142a88c90
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a88ca0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a88ca0

// @f4 0x142a88ca0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a88cb0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a88cb0

// @f4 0x142a88cc0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a88cd0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a88cd0

// @f4 0x142a88ce0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a88cf0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a88cf0

// @f4 0x142a88d00
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a88d10 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a88d10

// @f4 0x142a88d20
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a88d30 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a683f4;
extern float DAT_145a683f8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a683f4 = fBS2HkScaleSC_f;
    DAT_145a683f8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a88d30

// @f4 0x142a88d50
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a88d60 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a683e4;
extern float DAT_145a683e8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a683e4 = fHk2BSScaleSC;
    DAT_145a683e8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a88d60

// @f4 0x142bcf4d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcf4e0 {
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
}   // namespace f4m_142bcf4e0

// @f4 0x142bcf530
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcf540 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcf540

// @f4 0x142bcf540
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcf550 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bcf550

// @f4 0x142bcf550
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bcf560 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bcf560

// @f4 0x142bcf560
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bcf570 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bcf570

// @f4 0x142bcf570
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bcf580 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bcf580
