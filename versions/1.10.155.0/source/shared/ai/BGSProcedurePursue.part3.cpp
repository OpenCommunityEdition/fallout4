#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1406f2220
// BGSProcedurePursue::GetNumParamsExpected   bgsprocedurepursue.cpp:66
namespace f4m_1406f2230 {
// src: RTTI .?AVBGSProcedurePursue@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedurePursue {
public:
    virtual uint32_t BGSProcedurePursue_GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 4 for this class.
uint32_t BGSProcedurePursue::BGSProcedurePursue_GetNumParamsExpected()
{
    return 4;
}
}   // namespace f4m_1406f2230

// @f4 0x1406f2230
// BGSProcedurePursue::CreateExecState   bgsprocedurepursue.cpp:85
namespace f4m_1406f2240 {
// addr: 0x1406e8500
// src: public symbol name, PC_PDB_2019 0x1406e8500
// BGSProcedureLock::CreateExecState

class BGSLoadGameBuffer_1406e8500;
class IProcedureTreeExecState_1406e8500;

// BSFixedString::BSFixedString
void BSFixedString_ctor(void* apString) throw();
// BSFixedString::~BSFixedString
void BSFixedString_dtor(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer_1406e8500* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void BGSLoadGameBuffer_LoadStringA(BGSLoadGameBuffer_1406e8500* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void BSCRC32_GenerateCRC(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class BSFixedString_1406e8500
{
public:
    BSFixedString_1406e8500() { BSFixedString_ctor(this); }
    ~BSFixedString_1406e8500() { BSFixedString_dtor(this); }

    const char* m_pData;
};

class IProcedureTreeExecState_1406e8500
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void LoadGame(BGSLoadGameBuffer_1406e8500* apLoadGameBuffer, void* apCustomData) throw();
};

struct IBSTCreator_1406e8500
{
    virtual void Unk00();
    virtual IProcedureTreeExecState_1406e8500* Create() const throw();
};

struct FactoryEntry_1406e8500
{
    BSFixedString_1406e8500 key;
    IBSTCreator_1406e8500* value;
    FactoryEntry_1406e8500* next;
};

class BSTFactoryManager_1406e8500
{
public:
    const FactoryEntry_1406e8500* FindEntry(const BSFixedString_1406e8500& arKey, unsigned int& uiHash) const
    {
        BSCRC32_GenerateCRC(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry_1406e8500* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry_1406e8500* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry_1406e8500* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
BSTFactoryManager_1406e8500& BSTSingletonImplicit_QInstance() throw();

extern BSFixedString_1406e8500 BGSTypedItem_TypeName;

struct BGSProcedureLock_1406e8500 { void* pad[7]; IProcedureTreeExecState_1406e8500* BGSProcedurePursue_CreateExecState(); };
IProcedureTreeExecState_1406e8500* BGSProcedureLock_1406e8500::BGSProcedurePursue_CreateExecState()
{
    unsigned int uiHash;
    IProcedureTreeExecState_1406e8500* pState = 0;
    const FactoryEntry_1406e8500* pEntry = BSTSingletonImplicit_QInstance().FindEntry(BGSTypedItem_TypeName, uiHash);
    if (pEntry)
    {
        IBSTCreator_1406e8500* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace f4m_1406f2240

// @f4 0x1406f24a0
// BGSProcedurePursue::InitActorLocation   bgsprocedurepursue.cpp:182
namespace f4m_1406f24b0 {
extern "C" void* BGSProcedureBase_ParameterArray_GetParam(void* self, uint64_t key, void* arg);
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialTarget(void* self, void* arg);

extern "C" void BGSProcedurePursue_InitActorLocation(void* self, void* keyPtr, void* out)
{
    void* vtable = *reinterpret_cast<void**>(keyPtr);
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x10);
    void* result = BGSProcedureBase_ParameterArray_GetParam(reinterpret_cast<uint8_t*>(self) + 8, 0, arg);
    if (result != nullptr) {
        void* obj = reinterpret_cast<uint8_t*>(result) - 8;
        if (obj != nullptr) {
            BGSVisitProceduresInitActorLocation_SetInitialTarget(out, obj);
        }
    }
}
}   // namespace f4m_1406f24b0

// @f4 0x1406f25a0
// BGSProcedurePursue::InitSDM   bgsprocedurepursue.cpp:73
namespace f4m_1406f25b0 {
class IProcedure;
class BGSProcedurePursue;

class BSFixedString
{
public:
    const char* data;
};

BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
void BSFixedString_dtor(BSFixedString* string);
BSFixedString* BSFixedString_op_assign(BSFixedString* string, BSFixedString* source);
void BSCRC32_GenerateCRC(uint32_t* hash, const char* key, uint32_t seed);

inline uint32_t HashKey(const BSFixedString& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key.data, 0);
    return hash;
}

template<class Derived, class Base>
struct BSTDerivedCreator
{
};

struct FactoryEntry
{
    BSFixedString key;
    void* factory;
    FactoryEntry* next;
};

template<class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        uint32_t allocatorFlags;
        uint32_t capacity;
        uint32_t freeCount;
        uint32_t freeHint;
        FactoryEntry* chainEnd;
        FactoryEntry localEntries[Buckets];
        FactoryEntry* entries;

        bool BSTScatterTableKernel_SetAt(FactoryEntry* table, uint32_t hash, const Key& key, void* const& factory,
                           bool& inserted);
        void BSTScatterTableBase_Rehash();

        __forceinline void Insert(const Key& key, void* const& factory)
        {
            const uint32_t hash = HashKey(key);
            bool inserted;
            while (!BSTScatterTableKernel_SetAt(entries, hash, key, factory, inserted))
                BSTScatterTableBase_Rehash();
        }
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_2();

    void* vtable;
    FactoryMap factories;
};

template<class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    __forceinline AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        typename Manager::FactoryMap* map = &Manager::BSTSingletonImplicit_QInstance_2()->factories;
        map->Insert(key, factory);
    }
};

template<class Product, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, Manager>
{
public:
    virtual ~AutoRegisterCreator() {}

    __forceinline AutoRegisterCreator(const BSFixedString& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, Manager>(key)
    {
    }
};

typedef AutoRegisterCreator<BGSProcedurePursue, BSTCreateFactoryManager<BSFixedString, IProcedure, 256> >
    PursueCreator;

extern BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern PursueCreator autoRegBGSProcedurePursue_f;
extern uint32_t DAT_145a05778;

void InitSDM_2_destroy_autoRegBGSProcedurePursue();
int atexit_f(void (*function)());

void BGSProcedurePursue_InitSDM()
{
    {
        BSFixedString name;
        BSFixedString_op_assign(&BGSProcedureTyped_ProcedureTypeName, BSFixedString_ctor_2(&name, "Pursue"));
        BSFixedString_dtor(&name);
    }
    if (!(DAT_145a05778 & 1))
    {
        DAT_145a05778 |= 1;
        autoRegBGSProcedurePursue_f.AutoRegisterCreator::AutoRegisterCreator(BGSProcedureTyped_ProcedureTypeName);
        atexit_f(InitSDM_2_destroy_autoRegBGSProcedurePursue);
    }
}
}   // namespace f4m_1406f25b0

// @f4 0x1406f2730
// UnitTestBGSProcedurePursue   bgsprocedurepursue.cpp:234
namespace f4m_1406f2740 {
struct BSFixedString_1406f2740 {
    const char* data;
};

struct _Obj_1406f2740 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406f2740 {
    void** vtbl;
    _Obj_1406f2740* GetObj() {
        typedef _Obj_1406f2740* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406f2740 {
    const char* key;
    _Val_1406f2740* val;
    _Entry_1406f2740* next;
};

extern "C" {
    extern BSFixedString_1406f2740 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406f2740 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406f2740* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406f2740* entries;

    _Entry_1406f2740* Find(uint32_t h, const BSFixedString_1406f2740& key) {
        _Entry_1406f2740* res = 0;
        if (entries) {
            _Entry_1406f2740* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_1406f2740* BSTSingletonImplicit_QInstance_2();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406f2740() {
    _Table_1406f2740* tbl = BSTSingletonImplicit_QInstance_2();
    const BSFixedString_1406f2740& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_1406f2740* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406f2740* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406f2740

// @f4 0x1406f27f0
// <lambda_60bb6460c67b3219619f503fc03b3ef8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406f2800 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_60bb6460_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406f2800

// @f4 0x1406f2870
// <lambda_38e8263d1d2dd31a40a048f8e42c0c3d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406f2880 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_38e8263d_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406f2880

// @f4 0x1406f2920
// <lambda_36e75037715023ee6cf7037f3f5687d0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406f2930 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_36e75037_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406f2930

// @f4 0x1406f2940
// <lambda_36e75037715023ee6cf7037f3f5687d0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406f2950 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_36e75037(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406f2950

// @f4 0x1406f2990
// <lambda_a94a8536f17399c2556bb8f80d6f6738>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406f29a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1406f29a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1406f29a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1406f29a0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1406f29a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_a94a8536_op_call(void* context, Entry1406f29a0** item)
{
    EntryManager1406f29a0* manager = DAT_1438ccfd0;
    Entry1406f29a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1406f29a0

// @f4 0x1406f29e0
// <lambda_a94a8536f17399c2556bb8f80d6f6738>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406f29f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a94a8536(ManagedObject* const& object)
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
}   // namespace f4m_1406f29f0

// @f4 0x1406f2fb0
// BGSProcedureTyped<BGSProcedureBase,&kProcedurePursueParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406f2fc0 {
// Returns the address of the static data object bound at this address.
extern "C" const char BGSProcedureTyped_ProcedureTypeName;

const char* BGSProcedureTyped_QTypeS()
{
    return &BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406f2fc0

// @f4 0x142a5e450
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a5e460 {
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
}   // namespace f4m_142a5e460

// @f4 0x142a5e480
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a5e490 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a5e490

// @f4 0x142a5e4b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a5e4c0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a5e4c0

// @f4 0x142a5e4c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a5e4d0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a5e4d0

// @f4 0x142a5e4f0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5e500 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_3[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_3);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a5e500

// @f4 0x142a5e510
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowToParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5e520 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_4[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_3();

void init_ProcedureTypeName_3()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_4);
    atexit_f(destroy_ProcedureTypeName_3);
}
}   // namespace f4m_142a5e520

// @f4 0x142a5e570
// `dynamic initializer for 'BGSTypedItem<BGSProcedureFollowExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5e580 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName_2()
{
    BSFixedString_ctor(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a5e580

// @f4 0x142a5e590
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5e5a0 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor(void* string);
void destroy_TypeName_3();
int atexit_f(void (*callback)());

// src: REASONED; Initializes the fixed string and registers its release.
int init_TypeName_3() {
    BSFixedString_ctor(BGSTypedItem_TypeName_3);
    return atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a5e5a0

// @f4 0x142a5e5b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5e5c0 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_4()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a5e5c0

// @f4 0x142a5e5d0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5e5e0 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_5()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a5e5e0

// @f4 0x142a5e5f0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5e600 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_6()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a5e600

// @f4 0x142a5e610
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5e620 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_7()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a5e620

// @f4 0x142a5e630
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5e640 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_8()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a5e640

// @f4 0x142a5e650
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5e660 {
extern unsigned char BGSTypedItem_TypeName_9[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_9();

void init_TypeName_9()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a5e660

// @f4 0x142a5e670
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5e680 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_10()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a5e680

// @f4 0x142a5e690
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5e6a0 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_11()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a5e6a0

// @f4 0x142a5e6f0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a5e700 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a5e700

// @f4 0x142a5e700
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a5e710 {
extern const float DAT_142c48d60;
extern float       fHk2BSScaleSC;
extern float       fBS2HkScaleSC_f;

// Static initialiser: a constant divided by a setting's value.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = DAT_142c48d60 / fHk2BSScaleSC;
}
}   // namespace f4m_142a5e710

// @f4 0x142a5e720
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a5e730 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a5e730

// @f4 0x142a5e740
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a5e750 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a5e750

// @f4 0x142a5e760
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a5e770 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a5e770

// @f4 0x142a5e780
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a5e790 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a5e790

// @f4 0x142a5e7a0
// `dynamic initializer for 'kProcedurePursueParamTypes''   bgsprocedurepursue.cpp:57
namespace f4m_142a5e7b0 {
extern void* DAT_143740268;
extern void* DAT_143740280;
extern void* DAT_143740298;
extern void* DAT_1437402b0;
extern void* pTypeCheckTarget_f;
extern void* pTypeCheckLocation_f;
extern void* pTypeCheckBool_f;

void* init_kProcedurePursueParamTypes()
{
    DAT_143740268 = pTypeCheckTarget_f;
    DAT_143740280 = pTypeCheckLocation_f;
    DAT_143740298 = pTypeCheckLocation_f;
    DAT_1437402b0 = pTypeCheckBool_f;
    return pTypeCheckBool_f;
}
}   // namespace f4m_142a5e7b0

// @f4 0x142a5e7e0
// `dynamic initializer for 'pTypeCheckBool''   bgsprocedurepursue.cpp:53
namespace f4m_142a5e7f0 {
extern int DAT_1458cd1c0;
extern unsigned char DAT_142c49cc8[];
extern void* DAT_1458cd1b8;
extern void* pTypeCheckBool_f;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance();

void* init_pTypeCheckBool()
{
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        DAT_1458cd1b8 = DAT_142c49cc8;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    pTypeCheckBool_f = &DAT_1458cd1b8;
    return &DAT_1458cd1b8;
}
}   // namespace f4m_142a5e7f0

// @f4 0x142a5e830
// `dynamic initializer for 'pTypeCheckLocation''   bgsprocedurepursue.cpp:52
namespace f4m_142a5e840 {
extern int DAT_145a053e8;
extern unsigned char DAT_142cf5050[];
extern void* DAT_145a053e0;
extern void* pTypeCheckLocation_f;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance_2();

void* init_pTypeCheckLocation()
{
    if ((DAT_145a053e8 & 1) == 0)
    {
        DAT_145a053e8 = DAT_145a053e8 | 1;
        DAT_145a053e0 = DAT_142cf5050;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    pTypeCheckLocation_f = &DAT_145a053e0;
    return &DAT_145a053e0;
}
}   // namespace f4m_142a5e840

// @f4 0x142a5e880
// `dynamic initializer for 'pTypeCheckTarget''   bgsprocedurepursue.cpp:51
namespace f4m_142a5e890 {
extern int DAT_1458cd1b0;
extern unsigned char DAT_142c49c98[];
extern void* DAT_1458cd1a8;
extern void* pTypeCheckTarget_f;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance_3();

void* init_pTypeCheckTarget()
{
    if ((DAT_1458cd1b0 & 1) == 0)
    {
        DAT_1458cd1b0 = DAT_1458cd1b0 | 1;
        DAT_1458cd1a8 = DAT_142c49c98;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    pTypeCheckTarget_f = &DAT_1458cd1a8;
    return &DAT_1458cd1a8;
}
}   // namespace f4m_142a5e890

// @f4 0x142a5e8d0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a5e8e0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05764;
extern float DAT_145a05768;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a05764 = fBS2HkScaleSC_f;
	DAT_145a05768 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a5e8e0

// @f4 0x142a5e900
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a5e910 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05754;
extern float DAT_145a05758;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a05754 = fHk2BSScaleSC;
	DAT_145a05758 = fHk2BSScaleSC;
}
}   // namespace f4m_142a5e910

// @f4 0x142bbb390
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbb3a0 {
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
void DestroyNiPtrArray_142bbb3a0() {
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
}   // namespace f4m_142bbb3a0

// @f4 0x142bbb410
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbb420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbb420

// @f4 0x142bbb420
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbb430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbb430

// @f4 0x142bbb440
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowParamTypes>::ProcedureTypeName''
namespace f4m_142bbb450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace f4m_142bbb450

// @f4 0x142bbb450
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFollowToParamTypes>::ProcedureTypeName''
namespace f4m_142bbb460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_4;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_4); }
}   // namespace f4m_142bbb460

// @f4 0x142bbb480
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureFollowExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbb490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bbb490

// @f4 0x142bbb490
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bbb4a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bbb4a0

// @f4 0x142bbb4a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbb4b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bbb4b0

// @f4 0x142bbb4b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbb4c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bbb4c0

// @f4 0x142bbb4c0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbb4d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bbb4d0

// @f4 0x142bbb4d0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbb4e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bbb4e0

// @f4 0x142bbb4e0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbb4f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bbb4f0

// @f4 0x142bbb4f0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbb500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bbb500

// @f4 0x142bbb500
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbb510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bbb510

// @f4 0x142bbb510
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbb520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bbb520

// @f4 0x142bbb520
// `BGSProcedurePursue::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedurePursue''
namespace f4m_142bbb530 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedurePursue_f;

void InitSDM_2_destroy_autoRegBGSProcedurePursue_2()
{
    autoRegBGSProcedurePursue_f = &DAT_142c49d38;
}
}   // namespace f4m_142bbb530
