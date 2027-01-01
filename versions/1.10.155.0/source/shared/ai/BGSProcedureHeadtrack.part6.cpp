#include "f4_common.h"
#include <new>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include <stdlib.h>

// @f4 0x14000f4b0
// BGSProcedureHeadtrack::GetNumParamsExpected   bgsprocedureheadtrack.cpp:64
namespace f4m_14000f4b0 {
class BGSProcedureHeadtrack;

unsigned int BGSProcedureHeadtrack_GetNumParamsExpected(const BGSProcedureHeadtrack*)
{
    return 0x5u;
}
}   // namespace f4m_14000f4b0

// @f4 0x14000f870
// BGSProcedureHeadtrack::InitSDM   bgsprocedureheadtrack.cpp:71
namespace f4m_14000f870 {
class BGSProcedureHeadtrack; // src: RTTI
class IProcedure;            // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_op_assign( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash( ProcedureFactoryTable* table );
extern "C" int  atexit_f( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_op_assign( this, BSFixedString_ctor( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>    ProcedureHeadtrackCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureHeadtrack_f;
extern "C" uint32_t      DAT_1458cd1a0;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureHeadtrack();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureHeadtrackFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "Headtrack" );

    if ( ( DAT_1458cd1a0 & 1 ) == 0 )
    {
        DAT_1458cd1a0 |= 1;
        void* self = new ( &autoRegBGSProcedureHeadtrack_f )
            AutoRegisterFactory<ProcedureHeadtrackCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureHeadtrack_f ) AutoRegisterCreator<BGSProcedureHeadtrack, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureHeadtrack );
    }
}
}   // namespace f4m_14000f870

// @f4 0x14000f9a0
// BGSProcedureHeadtrackExecState::BGSProcedureHeadtrackExecState   bgsprocedureheadtrack.cpp:210
namespace f4m_14000f9a0 {
extern char DAT_142c49c48;
void* BGSProcedureHeadtrackExecState_ctor(void* self) {
    void** p = (void**)self;
    *p++ = &DAT_142c49c48;
    *(float*)p = -3.402823466e38f;
    *((char*)p + 4) = 0;
    return self;
}
}   // namespace f4m_14000f9a0

// @f4 0x14000f9c0
// BGSProcedureHeadtrackExecState::~BGSProcedureHeadtrackExecState   bgsprocedureheadtrack.cpp:214
namespace f4m_14000f9c0 {
// Object whose vtable is installed here (src: RTTI IProcedureTreeExecState).
struct IProcedureTreeExecState {
    const void* const* vtable;
};

// vtable of IProcedureTreeExecState (src: RTTI .?AVIProcedureTreeExecState@@)
extern const void* const DAT_142c49808[];

// src: RTTI (constructor of IProcedureTreeExecState with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIProcedureTreeExecState_14000f9c0(IProcedureTreeExecState* object)
{
    object->vtable = DAT_142c49808;
}
}   // namespace f4m_14000f9c0

// @f4 0x14000f9e0
// BGSProcedureHeadtrackExecState::RecycleChildren   bgsprocedureheadtrack.cpp:238
namespace f4m_14000f9e0 {
// BGSProcedureHeadtrackExecState vtable slot 2 (RTTI): an empty handler that does nothing and returns.
void BGSProcedureHeadtrackExecState_RecycleChildren()
{
}
}   // namespace f4m_14000f9e0

// @f4 0x14000f9f0
// BGSProcedureHeadtrackExecState::CleanUp   bgsprocedureheadtrack.cpp:224
namespace f4m_14000f9f0 {
extern "C" void AIProcess_ClearProcedureHeadTrackTarget(void*, void*, uint32_t);
struct T_f9f0 {
    char pad[0x2d0];
    uint32_t flags;
    char pad2[0x2c];
    void* p300;
};
void BGSProcedureHeadtrackExecState_CleanUp(int a1, T_f9f0** a2)
{
    T_f9f0* t = *a2;
    if (t->p300) {
        AIProcess_ClearProcedureHeadTrackTarget(t->p300, t, 0);
        t->flags &= 0xffbfffffu;
    }
}
}   // namespace f4m_14000f9f0

// @f4 0x14000fa30
// BGSProcedureHeadtrackExecState::SaveGame   bgsprocedureheadtrack.cpp:184
namespace f4m_14000fa30 {
extern "C" void AITimeStamp_SaveGame(void*);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void*, uint32_t);

struct Src_fa30 { char pad[0xc]; uint8_t val; };
struct Arr_fa30 { char pad[8]; uint8_t* data; uint32_t cap; uint32_t pos; };

void BGSProcedureHeadtrackExecState_SaveGame(Src_fa30* src, Arr_fa30* arr)
{
    AITimeStamp_SaveGame((char*)src + 8);
    uint8_t v = src->val;
    uint32_t n = arr->pos + 1;
    if (n > arr->cap)
        BGSSaveGameBuffer_ExpandBuffer(arr, n);
    arr->data[arr->pos] = v;
    arr->pos = n;
}
}   // namespace f4m_14000fa30

// @f4 0x14000fa90
// BGSProcedureHeadtrackExecState::LoadGame   bgsprocedureheadtrack.cpp:192
namespace f4m_14000fa90 {
extern "C" void AITimeStamp_LoadGame(void*);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

struct Src_fa90 { char pad[0xc]; uint8_t val; };

void BGSProcedureHeadtrackExecState_LoadGame(Src_fa90* src, void* arr)
{
    AITimeStamp_LoadGame((char*)src + 8);
    BGSLoadGameBuffer_LoadDataEndian(arr, (char*)src + 0xc, 1, 1);
}
}   // namespace f4m_14000fa90

// @f4 0x14000fad0
// BGSProcedureHeadtrackExecState::InitLoadGame   bgsprocedureheadtrack.cpp:200
namespace f4m_14000fad0 {
// Does nothing (an empty override or callback).
void BGSProcedureHeadtrackExecState_InitLoadGame()
{
}
}   // namespace f4m_14000fad0

// @f4 0x14000fb40
// UnitTestBGSProcedureHeadtrack   bgsprocedureheadtrack.cpp:245
namespace f4m_14000fb40 {
struct BSFixedString_14000fb40 {
    const char* data;
};

struct _Obj_14000fb40 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_14000fb40 {
    void** vtbl;
    _Obj_14000fb40* GetObj() {
        typedef _Obj_14000fb40* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_14000fb40 {
    const char* key;
    _Val_14000fb40* val;
    _Entry_14000fb40* next;
};

extern "C" {
    extern BSFixedString_14000fb40 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_14000fb40 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_14000fb40* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_14000fb40* entries;

    _Entry_14000fb40* Find(uint32_t h, const BSFixedString_14000fb40& key) {
        _Entry_14000fb40* res = 0;
        if (entries) {
            _Entry_14000fb40* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_14000fb40* BSTSingletonImplicit_QInstance();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_14000fb40() {
    _Table_14000fb40* tbl = BSTSingletonImplicit_QInstance();
    const BSFixedString_14000fb40& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_14000fb40* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_14000fb40* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_14000fb40

// @f4 0x14000fc00
// <lambda_1d99b1bcfc91781ae3500b3fe4247ac6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14000fc00 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_1d99b1bc_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14000fc00

// @f4 0x14000fc80
// <lambda_b8d25e573453b1868b4a07db68d85038>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14000fc80 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b8d25e57_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14000fc80

// @f4 0x14000fd30
// <lambda_7f2560cddf4c7a36b396ce1664e23e5c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14000fd30 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_7f2560cd_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14000fd30

// @f4 0x14000fd50
// <lambda_7f2560cddf4c7a36b396ce1664e23e5c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14000fd50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_7f2560cd(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14000fd50

// @f4 0x14000fda0
// <lambda_de05d20052f6d2ea77e7593854da6f7b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14000fda0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_de05d200_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14000fda0

// @f4 0x14000fdf0
// <lambda_de05d20052f6d2ea77e7593854da6f7b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14000fdf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_de05d200(ManagedObject* const& object)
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
}   // namespace f4m_14000fdf0

// @f4 0x1400110a0
// BGSTypedItem<BGSProcedureHeadtrackExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1400110a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1400110a0

// @f4 0x140011360
// BGSProcedureHeadtrackExecState::`scalar deleting destructor'
namespace f4m_140011360 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSProcedureHeadtrackExecState_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140011360

// @f4 0x140011700
// BSGetCurrentThreadID   bscoreutils_win32.inl:31
namespace f4m_140011700 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: PC_PDB_2019 0x140011700
unsigned int BSGetCurrentThreadID()
{
    return GetCurrentThreadId();
}
}   // namespace f4m_140011700

// @f4 0x140011b60
// Actor::GetCurrentAIProcess   actor.h:791
namespace f4m_140011b60 {
// Object with a pointer member at offset 0x300.
struct Owner140011b60 {
    uint8_t unk000[0x300];
    void* unk300;

    void* Actor_GetCurrentAIProcess();
};

// Returns the pointer stored at offset 0x300.
void* Owner140011b60::Actor_GetCurrentAIProcess()
{
    return unk300;
}
}   // namespace f4m_140011b60

// @f4 0x140011e30
// BGSProcedureBase::InitActorLocation   bgsprocedure.h:154
namespace f4m_140011e30 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
};


void BGSProcedureBase_InitActorLocation(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s9();
    return;
}
}   // namespace f4m_140011e30

// @f4 0x1429a01a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429a01b0 {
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
}   // namespace f4m_1429a01b0

// @f4 0x1429a01d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429a01e0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429a01e0

// @f4 0x1429a0200
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429a0210 {
void destroy_MaxKeyValue_3();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_3()
{
    return atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429a0210

// @f4 0x1429a0210
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429a0220 {
void destroy_MaxKeyValue_4();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_4()
{
    return atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429a0220

// @f4 0x1429a02a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a02b0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_3();
extern uint64_t BGSTypedItem_TypeName_3;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_3() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_1429a02b0

// @f4 0x1429a02c0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a02d0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_4();
extern uint64_t BGSTypedItem_TypeName_4;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_4() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_1429a02d0

// @f4 0x1429a02e0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a02f0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_5();
extern uint64_t BGSTypedItem_TypeName_5;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_5() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_1429a02f0

// @f4 0x1429a0300
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0310 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_6();
extern uint64_t BGSTypedItem_TypeName_6;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_6() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_1429a0310

// @f4 0x1429a0320
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0330 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_7();
extern uint64_t BGSTypedItem_TypeName_7;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_7() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_1429a0330

// @f4 0x1429a0340
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0350 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_8();
extern uint64_t BGSTypedItem_TypeName_8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_8() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_1429a0350

// @f4 0x1429a0360
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0370 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_9();
extern uint64_t BGSTypedItem_TypeName_9;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_9() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_1429a0370

// @f4 0x1429a0380
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0390 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_10();
extern uint64_t BGSTypedItem_TypeName_10;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_10() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_1429a0390

// @f4 0x1429a03a0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a03b0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_11();
extern uint64_t BGSTypedItem_TypeName_11;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_11() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_1429a03b0

// @f4 0x1429a0400
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a0410 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a0410

// @f4 0x1429a0410
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429a0420 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429a0420

// @f4 0x1429a0430
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429a0440 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429a0440

// @f4 0x1429a0450
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429a0460 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429a0460

// @f4 0x1429a0470
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429a0480 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429a0480

// @f4 0x1429a0490
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429a04a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429a04a0

// @f4 0x1429a04b0
// `dynamic initializer for 'kProcedureHeadtrackParamTypes''   bgsprocedureheadtrack.cpp:54
namespace f4m_1429a04c0 {
extern const char* DAT_1436cb5e8;
extern const char* DAT_1436cb600;
extern const char* DAT_1436cb618;
extern const char* DAT_1436cb630;
extern int DAT_1458cd1b0;
extern int DAT_1458cd1c0;
extern int DAT_1458cd1d0;
extern unsigned char DAT_142c49c98[];
extern unsigned char DAT_142c49cc8[];
extern unsigned char DAT_142c49cf0[];
extern unsigned char DAT_1436cb5e0;
extern unsigned char DAT_1436cb5f8;
extern unsigned char DAT_1436cb610;
extern unsigned char DAT_1436cb628;
extern unsigned char DAT_1436cb640;
extern void* DAT_1436cb5d8;
extern void* DAT_1436cb5f0;
extern void* DAT_1436cb608;
extern void* DAT_1436cb620;
extern void* DAT_1436cb638;
extern void* DAT_1458cd1a8;
extern void* DAT_1458cd1b8;
extern void* DAT_1458cd1c8;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance_4();
void QInstanceS_2_destroy_Instance_5();
void QInstanceS_2_destroy_Instance_6();

void init_kProcedureHeadtrackParamTypes()
{
    if ((DAT_1458cd1b0 & 1) == 0)
    {
        DAT_1458cd1b0 = DAT_1458cd1b0 | 1;
        DAT_1458cd1a8 = DAT_142c49c98;
        atexit_f(QInstanceS_2_destroy_Instance_6);
    }
    DAT_1436cb5e0 = 1;
    DAT_1436cb5d8 = &DAT_1458cd1a8;
    DAT_1436cb5e8 = "RotateToTrack";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    DAT_1436cb5f8 = 0;
    DAT_1436cb600 = "MinTime";
    DAT_1436cb5f0 = &DAT_1458cd1b8;
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_5);
    }
    DAT_1436cb610 = 0;
    DAT_1436cb608 = &DAT_1458cd1c8;
    DAT_1436cb618 = "MaxTime";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_5);
    }
    DAT_1436cb620 = &DAT_1458cd1c8;
    DAT_1436cb628 = 0;
    DAT_1436cb630 = "FullBodyTurn";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    DAT_1436cb638 = &DAT_1458cd1b8;
    DAT_1436cb640 = 0;
}
}   // namespace f4m_1429a04c0

// @f4 0x1429a0650
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429a0660 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458cd114;
extern "C" float DAT_1458cd118;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458cd114 = v;
    DAT_1458cd118 = v;
}
}   // namespace f4m_1429a0660

// @f4 0x1429a0680
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429a0690 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458cd104;
extern "C" float DAT_1458cd108;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458cd104 = v;
    DAT_1458cd108 = v;
}
}   // namespace f4m_1429a0690

// @f4 0x142b51850
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b51860 {
struct HandleObject
{
    virtual ~HandleObject();
    virtual void DeleteThis();

    volatile long referencesAndIndex;

    void Release()
    {
        if ((_InterlockedDecrement(&referencesAndIndex) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct HandleEntry
{
    uint32_t state;
    HandleObject* object;
};

const int entryCount = 0x200000;
extern HandleEntry BSPointerHandleManager_HandleEntries[entryCount];

void destroy_HandleEntries()
{
    HandleEntry* entry = BSPointerHandleManager_HandleEntries + entryCount;
    for (int index = entryCount - 1; index >= 0; --index)
    {
        HandleObject* object = (--entry)->object;
        if (object)
            object->Release();
    }
}
}   // namespace f4m_142b51860

// @f4 0x142b518d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b518e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b518e0

// @f4 0x142b518e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b518f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b518f0

// @f4 0x142b51930
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142b51940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_14() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142b51940

// @f4 0x142b51940
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b51950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_15() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142b51950

// @f4 0x142b51950
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142b51960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_16() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142b51960

// @f4 0x142b51960
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b51970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_17() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142b51970

// @f4 0x142b51970
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142b51980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_18() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142b51980

// @f4 0x142b51980
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b51990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_19() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142b51990

// @f4 0x142b51990
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142b519a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_20() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142b519a0

// @f4 0x142b519a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b519b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_21() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142b519b0

// @f4 0x142b519b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142b519c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_22() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142b519c0

// @f4 0x142b519f0
// `BGSProcedureHeadtrack::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureHeadtrack''
namespace f4m_142b51a00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureHeadtrack_f;

void InitSDM_2_destroy_autoRegBGSProcedureHeadtrack_2()
{
    autoRegBGSProcedureHeadtrack_f = &DAT_142c49d38;
}
}   // namespace f4m_142b51a00
