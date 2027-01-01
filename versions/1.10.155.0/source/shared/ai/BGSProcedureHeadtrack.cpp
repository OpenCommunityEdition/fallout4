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

// @f4 0x14000f410
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14000f410 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14000f410

// @f4 0x14000f460
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14000f460 {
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
}   // namespace f4m_14000f460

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

// @f4 0x14000fae0
// <lambda_f0ccfaf5b2a0fefbfd978607b8ab03f1>::<lambda_f0ccfaf5b2a0fefbfd978607b8ab03f1>   aiprocess.h:1380
namespace f4m_14000fae0 {
void* lambda_f0ccfaf5_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14000fae0

// @f4 0x14000faf0
// <lambda_f0ccfaf5b2a0fefbfd978607b8ab03f1>::operator()   aiprocess.h:1380
namespace f4m_14000faf0 {
extern "C" void BSTArray_Add(void*);
uint32_t lambda_f0ccfaf5_op_call(void** p)
{
    BSTArray_Add(*p);
    return 1;
}
}   // namespace f4m_14000faf0

// @f4 0x14000fb20
// <lambda_e688dbfbc02ac94924b670578a054672>::operator()   aiprocess.h:1395
namespace f4m_14000fb20 {
extern "C" void BSTArray_Add_2(void*);
uint32_t lambda_e688dbfb_op_call(void** p)
{
    BSTArray_Add_2(*p);
    return 1;
}
}   // namespace f4m_14000fb20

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

// @f4 0x14000fe70
// <lambda_dc5ef6a7c8b28a7ac621890b95a125fc>::operator()   aiprocess.h:1441
namespace f4m_14000fe70 {
// A form visitor: adds each visited form whose form type is the wanted one to a list. Always asks to continue.

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

class TESForm  // src: RTTI; a private stand-in until include/ has the type
{
public:
    unsigned char unknown000[0x1A];
    uint8_t formType;  // src: modding community (TESForm::formType at +0x1A)
};

class FormList;
void BSTArray_Add(FormList* list, TESForm* const& form);  // appends a form

class FormTypeCollector
{
public:
    uint32_t lambda_dc5ef6a7_op_call(TESForm* const& form);

    const uint8_t* wantedType;
    FormList** list;
};

uint32_t FormTypeCollector::lambda_dc5ef6a7_op_call(TESForm* const& form)
{
    if (form->formType == *wantedType)
        BSTArray_Add(*list, form);
    return 1;
}
}   // namespace f4m_14000fe70

// @f4 0x14000feb0
// <lambda_813de76c478eb8434d1d67af82180503>::operator()   aiprocess.h:1453
namespace f4m_14000feb0 {
struct Node
{
    Node* next;
};

void BSTArray_Add_2(Node* node);

int lambda_813de76c_op_call(Node* node)
{
    BSTArray_Add_2(node->next->next);
    return 1;
}
}   // namespace f4m_14000feb0

// @f4 0x14000fef0
// <lambda_38ec6f9a53be358905e29ac4df2fc59c>::operator()   aiprocess.h:1441
namespace f4m_14000fef0 {
struct Form14000fef0 {
    char pad00[0x1a];
    uint8_t formType;  // 1A
};
// Handle a form of the wanted type.
void BSTArray_Add_2(void* target, Form14000fef0* const* form);

// Visitor functor: pass every form of the wanted type to the target; always continue.
struct Visitor14000fef0 {
    const uint8_t* formType;  // 00
    void** const* target;     // 08

    uint32_t lambda_38ec6f9a_op_call(Form14000fef0* const* form);
};

uint32_t Visitor14000fef0::lambda_38ec6f9a_op_call(Form14000fef0* const* form)
{
    if ((*form)->formType == *formType)
    {
        BSTArray_Add_2(**target, form);
    }
    return 1;
}
}   // namespace f4m_14000fef0

// @f4 0x14000ff60
// BSTArray<EquippedItem,BSScrapArrayAllocator>::ConstructItems<EquippedItem const &>   bstarray.inl:1352
namespace f4m_14000ff60 {
class BGSEquipSlot;
class TESForm;
class TBO_InstanceData;
class BGSObjectInstance;
extern void BGSObjectInstance_ctor(BGSObjectInstance*, const BGSObjectInstance&) throw();
class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(const BGSObjectInstance& other) { BGSObjectInstance_ctor(this, other); }
};
class EquippedItemData {
public:
    virtual ~EquippedItemData();
    long refCount;
};
template<class T>
class NiPointer {
    T* pointer;
public:
    NiPointer(const NiPointer& other) : pointer(other.pointer) {
        T* object = other.pointer;
        if (object)
            _InterlockedIncrement(&object->refCount);
        pointer = object;
    }
};
class EquippedItem {
public:
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    unsigned equipIndex;
    NiPointer<EquippedItemData> data;
};
class ScrapHeap;
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned, unsigned, Arg);
};
template<> template<>
// src: PC_PDB_2019 0x14000ff60
void BSTArray<EquippedItem,BSScrapArrayAllocator>::ConstructItems<const EquippedItem&>(
    unsigned aiStartIndex, unsigned aiCount, const EquippedItem& aP0)
{
    EquippedItem* next = static_cast<EquippedItem*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) EquippedItem(aP0);
}
}   // namespace f4m_14000ff60

// @f4 0x14000ffe0
// BSTArray<EquippedWeapon,BSScrapArrayAllocator>::ConstructItems<EquippedWeapon const &>   bstarray.inl:1352
namespace f4m_14000ffe0 {
class BGSEquipSlot;
class TESForm;
class TBO_InstanceData;
class BGSObjectInstance;
extern void BGSObjectInstance_ctor(BGSObjectInstance*, const BGSObjectInstance&) throw();
class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(const BGSObjectInstance& other) { BGSObjectInstance_ctor(this, other); }
};
class EquippedWeaponData {
public:
    virtual ~EquippedWeaponData();
    long refCount;
};
template<class T>
class NiPointer {
    T* pointer;
public:
    NiPointer(const NiPointer& other) : pointer(other.pointer) {
        T* object = other.pointer;
        if (object)
            _InterlockedIncrement(&object->refCount);
        pointer = object;
    }
};
class EquippedWeapon {
public:
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    unsigned equipIndex;
    NiPointer<EquippedWeaponData> data;
};
class ScrapHeap;
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned, unsigned, Arg);
};
template<> template<>
// src: PC_PDB_2019 0x14000ffe0
void BSTArray<EquippedWeapon,BSScrapArrayAllocator>::ConstructItems<const EquippedWeapon&>(
    unsigned aiStartIndex, unsigned aiCount, const EquippedWeapon& aP0)
{
    EquippedWeapon* next = static_cast<EquippedWeapon*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) EquippedWeapon(aP0);
}
}   // namespace f4m_14000ffe0

// @f4 0x140010060
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedSt   bstscattertable.h:342
namespace f4m_140010060 {
struct HashNode
{
    uint64_t key;
    uint64_t value;
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t bucketCount;
    uint8_t unknown008[8];
    HashNode* endMarker;
};

bool BSTScatterTableKernel_GetAt(HashTable* table, HashNode* buckets, uint32_t index, uint64_t* key, uint64_t* valueOut)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint64_t slot = (uint64_t)(table->bucketCount - 1) & index;
        HashNode* node = &buckets[slot];
        if (node != NULL && node->next != NULL)
        {
            uint64_t searchKey = *key;
            do
            {
                if (node->key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->endMarker);
        }
    }
    bool result = (found != NULL);
    if (result)
        *valueOut = found->value;
    return result;
}
}   // namespace f4m_140010060

// @f4 0x1400100d0
// BGSProcedureBase::GetParam<BGSPackageDataBool,bool>   bgsprocedure.h:192
namespace f4m_1400100d0 {
extern "C" void* BGSProcedureBase_ParameterArray_GetParam(void*, uint32_t, void*);

struct Inner_100d0 { char pad[0x10]; void* f10; };
struct Holder_100d0 { Inner_100d0* p; };
struct Flags_100d0 { uint8_t b0 : 1; uint8_t b1 : 1; uint8_t rest : 6; };

bool BGSProcedureBase_GetParam(void* a1, Holder_100d0* a2, uint32_t count, bool def)
{
    void* p10 = a2->p->f10;
    void* r = BGSProcedureBase_ParameterArray_GetParam((char*)a1 + 8, count, p10);
    if (r)
        return ((Flags_100d0*)((char*)r + 8))->b1;
    return def;
}
}   // namespace f4m_1400100d0

// @f4 0x140010110
// BGSProcedureBase::GetParam<BGSPackageDataFloat,float>   bgsprocedure.h:192
namespace f4m_140010110 {
extern "C" void* BGSProcedureBase_ParameterArray_GetParam(void*, int, void*);

struct A_140010110 { char pad[8]; char field8; };
struct B_140010110 { char pad[0x10]; void* field10; };
struct C_140010110 { char pad[0x10]; float field10; };

inline void* getField10(B_140010110* b)
{
    return b->field10;
}

float BGSProcedureBase_GetParam_2(A_140010110* a1, B_140010110** a2, int a3, float f4)
{
    void* p = BGSProcedureBase_ParameterArray_GetParam(&a1->field8, a3, getField10(*a2));
    return p ? ((C_140010110*)p)->field10 : f4;
}
}   // namespace f4m_140010110

// @f4 0x140010160
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedStri   bstscattertable.h:962
namespace f4m_140010160 {
extern "C" void BSFixedString_dtor(void*);

struct Item_140010160 { char pad0[8]; void* f8; void* f10; };
struct Self_140010160 {
    char pad0[4];
    int f4;
    int f8;
    int fc;
    char pad10[0x1804];
    Item_140010160* f1818;
};

void BSTScatterTableBase_KillTable(Self_140010160* self, void (*cb)(Item_140010160*, void*), bool clear)
{
    Item_140010160* p = self->f1818;
    if (p) {
        int n = self->f4;
        while (n--) {
            if (p->f10) {
                cb(p, &p->f8);
                p->f10 = 0;
                BSFixedString_dtor(p);
            }
            p = (Item_140010160*)((char*)p + 0x18);
        }
        if (clear) {
            self->f4 = 0;
            self->f1818 = 0;
        }
    } else {
        self->f4 = 0;
    }
    int v = self->f4;
    self->f8 = v;
    self->fc = v;
}
}   // namespace f4m_140010160

// @f4 0x140010200
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedSt   bstscattertable.h:438
namespace f4m_140010200 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry10200
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry10200* m_next;     // 10

	ScatterEntry10200(const BSFixedString& a_key, void* const& a_value, ScatterEntry10200* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry10200* a_entry, ScatterEntry10200* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable10200
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry10200* m_eolPtr;   // 10

	ScatterEntry10200* BSTScatterTableKernel_GetNewEntry(ScatterEntry10200* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry10200* Find(ScatterEntry10200* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry10200* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry10200* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable10200::BSTScatterTableKernel_SetAt(ScatterEntry10200* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry10200* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry10200(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry10200* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry10200* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry10200* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry10200* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry10200), entry, sizeof(ScatterEntry10200));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_140010200

// @f4 0x140010370
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedStri   bstscattertable.h:1058
namespace f4m_140010370 {
struct MapEntry;

// Hash map whose entry block sits at 0x1818.
struct LargeHashMap
{
    uint8_t headerData[0x1818];
    MapEntry* entries;  // 0x1818
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(LargeHashMap* map, MapEntry* entries, uint32_t hash, const uint64_t* key, void* value, void* extra);
void BSTScatterTableBase_Rehash(LargeHashMap* map);

// Hashes a 64-bit key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// Inserts key, growing the map until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(LargeHashMap* map, const uint64_t* key, void* value, void* extra)
{
    uint32_t hash = HashKey(*key);
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, extra))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140010370

// @f4 0x140010530
// AutoRegisterCreator<BGSProcedureHeadtrack,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureHeadtrack,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_140010530 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>,
// BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c49d78;
// vtable of AutoRegisterCreator<BGSProcedureHeadtrack, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c49d98;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureHeadtrack, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its name with the procedure factory
// manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureHeadtrack(const void** creator, const BSFixedString& name)
{
    *creator = &DAT_142c49d78;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_2(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, name, &self);
    *creator = &DAT_142c49d98;
    return creator;
}
}   // namespace f4m_140010530

// @f4 0x140010580
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack,IProcedure>   bstfactory.h:205
namespace f4m_140010580 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c49d78;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): registers the creator under its key with the IProcedure factory manager.
const void** AutoRegisterFactory_BGSProcedureHeadtrack(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c49d78;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_2(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_140010580

// @f4 0x140010600
// BGSProcedureTyped<BGSProcedureBase,&kProcedureHeadtrackParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureHeadtrackParamTypes>
namespace f4m_140010600 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};

extern const BGSProcedureParamInfo kProcedureHeadtrackParamTypes[];

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

template <class Base, const BGSProcedureParamInfo* ParamTypes>
class BGSProcedureTyped : public Base
{
public:
    BGSProcedureTyped() {}
};

template BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::BGSProcedureTyped();
}   // namespace f4m_140010600

// @f4 0x140010660
// BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140010660 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140010660

// @f4 0x140010750
// BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<IProcedure> const *>::BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<IProcedure> const *>   bstscattertable.h:1611
namespace f4m_140010750 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

struct Source
{
    uint64_t unknown000;
};

void BSFixedString_ctor_2(Object* object, void* context, Source* source);

Object* BSTScatterTableDefaultKVStorage_ctor(Object* object, void* context, Source* source)
{
    BSFixedString_ctor_2(object, context, source);
    object->unknown008 = source->unknown000;
    return object;
}
}   // namespace f4m_140010750

// @f4 0x140010780
// BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_140010780 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
    uint64_t unknown010;
};

void BSFixedString_ctor_2(Object* object, uint64_t source);

Object* BSTScatterTableEntry_ctor(Object* object, uint64_t value, uint64_t source, uint64_t* result)
{
    BSFixedString_ctor_2(object, source);
    object->unknown008 = *result;
    object->unknown010 = value;
    return object;
}
}   // namespace f4m_140010780

// @f4 0x140010880
// BGSProcedureBase::BGSProcedureBase   bgsprocedure.h:138
namespace f4m_140010880 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *allocator);
extern void BSTArrayBase_ctor(BSTArrayBase *array);

struct ProcedureArrayStorage {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;

  ProcedureArrayStorage() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&elements);
  }
};

struct ProcedureRuntimeState {
  ProcedureRuntimeState() : state(0), target(nullptr) {}
  uint32_t state;
  void *target;
};

class BGSProcedureBase {
public:
  BGSProcedureBase();
  virtual ~BGSProcedureBase();
  ProcedureArrayStorage storage;
  bool enabled;
  ProcedureRuntimeState runtime;
};

// src: RTTI
BGSProcedureBase::BGSProcedureBase() : enabled(false) {}
}   // namespace f4m_140010880

// @f4 0x1400108d0
// BGSProcedureHeadtrack::BGSProcedureHeadtrack   bgsprocedureheadtrack.h:53
namespace f4m_1400108d0 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureHeadtrack)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureHeadtrack : public BGSProcedureBase
{
public:
    BGSProcedureHeadtrack();
};

BGSProcedureHeadtrack::BGSProcedureHeadtrack()
{
}
}   // namespace f4m_1400108d0

// @f4 0x140010920
// EquippedItem::EquippedItem
namespace f4m_140010920 {
struct RefCountedObject {
    void* vtable;
    long refCount;
};

struct CopyState {
    uint8_t base[0x10];
    uint64_t value;
    uint32_t flags;
    RefCountedObject* object;
};

extern "C" void BGSObjectInstance_ctor(CopyState* destination, const CopyState* source);

// src: target disassembly
CopyState* CopyStateAndRetain(CopyState* destination, const CopyState* source)
{
    BGSObjectInstance_ctor(destination, source);
    destination->value = source->value;
    destination->flags = source->flags;
    destination->object = source->object;

    RefCountedObject* object = source->object;
    if (object)
        _InterlockedIncrement(&object->refCount);

    destination->object = object;
    return destination;
}
}   // namespace f4m_140010920

// @f4 0x140010970
// EquippedWeapon::EquippedWeapon
namespace f4m_140010970 {
extern "C" void BGSObjectInstance_ctor(void*);

struct S_140010920 {
    char pad0[0x10];
    void* f10;
    int f18;
    char pad1c[4];
    void* f20;
};

S_140010920* EquippedWeapon_ctor(S_140010920* self, S_140010920* src)
{
    BGSObjectInstance_ctor(self);
    self->f10 = src->f10;
    self->f18 = src->f18;
    self->f20 = src->f20;
    void* p = src->f20;
    if (p)
        _InterlockedIncrement((long*)((char*)p + 8));
    self->f20 = p;
    return self;
}
}   // namespace f4m_140010970

// @f4 0x140010a00
// BGSProcedureBase::ParameterArray::ParameterArray   bgsprocedure.h:233
namespace f4m_140010a00 {
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);

struct S_140010a00 { char pad[0x10]; char field10; char pad2[7]; char field18; };

S_140010a00* BGSProcedureBase_ParameterArray_ctor(S_140010a00* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->field10);
    self->field18 = 0;
    return self;
}
}   // namespace f4m_140010a00

// @f4 0x140010ad0
// BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140010ad0 {
struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140010ad0

// @f4 0x140010b10
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::~BSTArrayAllocatorFunctor<BSScrapArrayAllocator>   bstarray.h:835
namespace f4m_140010b10 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142c496c8[];
}

void BSTArrayBase_IAllocatorFunctor_Ctor(void* self)
{
    *(void**)self = DAT_142c496c8;
}
}   // namespace f4m_140010b10

// @f4 0x140010b20
// BSTDerivedCreator<BGSProcedureHeadtrack,IProcedure>::~BSTDerivedCreator<BGSProcedureHeadtrack,IProcedure>
namespace f4m_140010b20 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const DAT_142c49d38[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure_140010b20(IBSTCreator_IProcedure* object)
{
    object->vtable = DAT_142c49d38;
}
}   // namespace f4m_140010b20

// @f4 0x140010b30
// BSTFactoryManager<BSFixedString,IBSTCreator<IProcedure>,256,BSTSingletonImplicit>::~BSTFactoryManager<BSFixedString,IBSTCreator<IProcedure>,256,BSTSingletonImplicit>
namespace f4m_140010b30 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor(void*);

void BSTFactoryManager_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor(&apArg1->m8);
}
}   // namespace f4m_140010b30

// @f4 0x140010b40
// BSTHashMap<BSFixedString,IBSTCreator<IProcedure> const *,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure> const *,256,BSTScatterTableDefaultHashPolicy>::ScatterTableType>::~BSTHashMap<BSFixe   bsthashmap.h:460
namespace f4m_140010b40 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor(void*);

void BSTHashMap_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor(&apArg1->m8);
}
}   // namespace f4m_140010b40

// @f4 0x140010b50
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure> const *,256,BSTScatterTableDefaultHashPolicy>::ScatterTableType   bsthashmap.h:163
namespace f4m_140010b50 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor(void*);

void BSTHashMapBase_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor(&apArg1->m8);
}
}   // namespace f4m_140010b50

// @f4 0x140010b60
// BSTScatterTable<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure> const *,256,BS
namespace f4m_140010b60 {
extern "C" void BSTScatterTableBase_dtor(void* self);
// src: PC_PDB_2019 0x140010b60
void BSTScatterTable_dtor(void* self) { BSTScatterTableBase_dtor(self); }
}   // namespace f4m_140010b60

// @f4 0x140010b70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedStri   bstscattertable.h:1024
namespace f4m_140010b70 {
// BSTScatterTableBase_dtor: empties a scatter table keyed by fixed strings that keeps its entries in a fixed block inside the
// table and lets go of the block: each entry in use (its key and value) goes to BSTScatterTableKernel_NoOpFunctor, is marked free and has
// its key destroyed. Every slot is free afterwards. The table is a private stand-in of BSTScatterTable
// (field names after CommonLibF4 BSTHashMap.h); BSFixedString's destructor is bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

class ScatterTable
{
public:
    struct Pair
    {
        BSFixedString key;
        void* value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    typedef void (*EntryCallback)(BSFixedString* key, void** value);

    void Clear(EntryCallback callback, bool release);
    void BSTScatterTableBase_dtor();

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x1808];
    Entry* entries;
};

inline void ScatterTable::Clear(EntryCallback callback, bool release)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                callback(&entry->pair.key, &entry->pair.value);
                entry->next = 0;
                entry->pair.~Pair();
            }
            ++entry;
        }
        if (release)
        {
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}

void BSTScatterTableKernel_NoOpFunctor(BSFixedString* key, void** value);   // releases one entry

void ScatterTable::BSTScatterTableBase_dtor()
{
    Clear(BSTScatterTableKernel_NoOpFunctor, true);
}
}   // namespace f4m_140010b70

// @f4 0x140010d90
// EquippedItem::~EquippedItem
namespace f4m_140010d90 {
// Objects with an atomic reference count keep their dispatch table at offset 0
// and the count itself at offset 8.
struct RefCountVtableA {
    void* reserved;
    void (*release)(void* object);
};

struct RefCountedA {
    RefCountVtableA* vtable;
    volatile long refCount;
};

struct RefCountVtableB {
    void (*release)(void* object, int mode);
};

struct RefCountedB {
    RefCountVtableB* vtable;
    volatile long refCount;
};

// The owning object keeps two independently reference counted members.
class Owner {
public:
    void* field0;
    RefCountedB* field8;
    void* field10;
    void* field18;
    RefCountedA* field20;

    void EquippedItem_dtor();
};

extern "C" long _InterlockedDecrement(volatile long* value);

void Owner::EquippedItem_dtor() {
    RefCountedA* first = field20;
    if (first) {
        long remaining = _InterlockedDecrement(&first->refCount);
        if (!remaining)
            first->vtable->release(first);
    }

    RefCountedB* second = field8;
    if (second) {
        long remaining = _InterlockedDecrement(&second->refCount);
        if (!remaining)
            second->vtable->release(second, 1);
    }
}
}   // namespace f4m_140010d90

// @f4 0x140010e20
// BGSProcedureBase::ParameterArray::~ParameterArray
namespace f4m_140010e20 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BGSProcedureBase_ParameterArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140010e20

// @f4 0x140010eb0
// AutoRegisterCreator<BGSProcedureHeadtrack,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_140010eb0 {
class IProcedure;

template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

IBSTCreator<IProcedure>* AutoRegisterCreator_scalar_deleting_destructor(IBSTCreator<IProcedure>* creator, unsigned int flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_140010eb0

// @f4 0x140010f00
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_140010f00 {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureHeadtrack_IProcedure_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140010f00

// @f4 0x140010f50
// BGSPackageDataTypeCheck<BGSPackageDataBool,BGSPackageDataBool>::`scalar deleting destructor'
namespace f4m_140010f50 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49858;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSPackageDataTypeCheck_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49858;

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
}   // namespace f4m_140010f50

// @f4 0x140010fa0
// BGSPackageDataTypeCheck<BGSPackageDataFloat,BGSPackageDataFloat>::`scalar deleting destructor'
namespace f4m_140010fa0 {
class IPackageDataTypeCheck
{
public:
    virtual ~IPackageDataTypeCheck() {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

IPackageDataTypeCheck* BGSPackageDataTypeCheck_scalar_deleting_destructor_2(IPackageDataTypeCheck* typeCheck, unsigned int flags)
{
    typeCheck->IPackageDataTypeCheck::~IPackageDataTypeCheck();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, typeCheck, false);
    }
    return typeCheck;
}
}   // namespace f4m_140010fa0

// @f4 0x140010ff0
// BGSPackageDataTypeCheck<IAITarget,BGSPackageDataRef>::`scalar deleting destructor'
namespace f4m_140010ff0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49858;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSPackageDataTypeCheck_scalar_deleting_destructor_3(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49858;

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
}   // namespace f4m_140010ff0

// @f4 0x140011040
// BGSProcedureTyped<BGSProcedureBase,&kProcedureHeadtrackParamTypes>::`scalar deleting destructor'
namespace f4m_140011040 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSProcedureBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSProcedureTyped_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSProcedureBase_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140011040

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

// @f4 0x1400110f0
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`scalar deleting destructor'
namespace f4m_1400110f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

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
}   // namespace f4m_1400110f0

// @f4 0x140011140
// BSTDerivedCreator<BGSProcedureHeadtrack,IProcedure>::`scalar deleting destructor'
namespace f4m_140011140 {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureHeadtrack_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140011140

// @f4 0x140011190
// BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140011190 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_140011190

// @f4 0x1400111f0
// BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>::`scalar deleting destructor'
namespace f4m_1400111f0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSResource_Entry_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSResource_EntryBase_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1400111f0

// @f4 0x140011250
// IBSTCreator<IProcedure>::`scalar deleting destructor'
namespace f4m_140011250 {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (IBSTCreator<IProcedure> vtable slot 0, the scalar deleting destructor)
IBSTCreator<IProcedure>* IBSTCreator_IProcedure_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140011250

// @f4 0x1400112a0
// BGSProcedureBase::`scalar deleting destructor'
namespace f4m_1400112a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSProcedureBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSProcedureBase_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSProcedureBase_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1400112a0

// @f4 0x140011300
// BGSProcedureHeadtrack::`scalar deleting destructor'
namespace f4m_140011300 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureHeadtrack, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureHeadtrack
{
public:
	virtual ~BGSProcedureHeadtrack() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureHeadtrack_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureHeadtrack::BGSProcedureHeadtrack_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureHeadtrack::~BGSProcedureHeadtrack();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140011300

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

// @f4 0x1400113b0
// BSTArrayBase::IAllocatorFunctor::`scalar deleting destructor'
namespace f4m_1400113b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayBase_IAllocatorFunctor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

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
}   // namespace f4m_1400113b0

// @f4 0x140011400
// IPackageDataTypeCheck::`scalar deleting destructor'
namespace f4m_140011400 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49858;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IPackageDataTypeCheck_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49858;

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
}   // namespace f4m_140011400

// @f4 0x140011450
// IProcedure::`scalar deleting destructor'
namespace f4m_140011450 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496f8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IProcedure_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496f8;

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
}   // namespace f4m_140011450

// @f4 0x1400114a0
// IProcedureTreeExecState::`scalar deleting destructor'
namespace f4m_1400114a0 {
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
void* IProcedureTreeExecState_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1400114a0

// @f4 0x140011500
// BSTArray<EquippedItem,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140011500 {
class BSTArrayBase final {
public:
    struct __declspec(align(8)) IAllocatorFunctor {
    public:
        virtual ~IAllocatorFunctor() throw() {}
    };
    uint32_t AddUninitialized(IAllocatorFunctor&, uint32_t, uint32_t) throw();
    uint32_t size;
};

class BSScrapArrayAllocator {};

template <class T> struct __declspec(align(8)) BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
public:
    BSTArrayAllocatorFunctor(T* a) : allocator(a) {}
    T* allocator;
};

struct Item {
    void* p0;
    void* p1;
    uint64_t f10;
    uint32_t f18;
    uint32_t pad;
    void* p20;
};

struct Outer {
    void* f0;
    Item* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

void BGSObjectInstance_ctor(Item*, Item*) throw();

uint32_t BSTArray_Add(Outer* self, Item* src)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
    uint32_t idx = self->base.AddUninitialized(functor, self->capacity, 0x28);
    functor.IAllocatorFunctor::IAllocatorFunctor();
    if (idx != 0xffffffff) {
        Item* dst = self->data + idx;
        if (dst) {
            BGSObjectInstance_ctor(dst, src);
            dst->f10 = src->f10;
            dst->f18 = src->f18;
            void* p = src->p20;
            dst->p20 = p;
            p = src->p20;
            if (p)
                _InterlockedIncrement((long*)((char*)p + 8));
            dst->p20 = p;
        }
    }
    return idx;
}
}   // namespace f4m_140011500

// @f4 0x1400115b0
// BSTArray<EquippedWeapon,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1400115b0 {
class BSTArrayBase final {
public:
    struct __declspec(align(8)) IAllocatorFunctor {
    public:
        virtual ~IAllocatorFunctor() throw() {}
    };
    uint32_t AddUninitialized(IAllocatorFunctor&, uint32_t, uint32_t) throw();
    uint32_t size;
};

class BSScrapArrayAllocator {};

template <class T> struct __declspec(align(8)) BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
public:
    BSTArrayAllocatorFunctor(T* a) : allocator(a) {}
    T* allocator;
};

struct Item {
    void* p0;
    void* p1;
    uint64_t f10;
    uint32_t f18;
    uint32_t pad;
    void* p20;
};

struct Outer {
    void* f0;
    Item* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

void BGSObjectInstance_ctor(Item*, Item*) throw();

uint32_t BSTArray_Add_2(Outer* self, Item* src)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
    uint32_t idx = self->base.AddUninitialized(functor, self->capacity, 0x28);
    functor.IAllocatorFunctor::IAllocatorFunctor();
    if (idx != 0xffffffff) {
        Item* dst = self->data + idx;
        if (dst) {
            BGSObjectInstance_ctor(dst, src);
            dst->f10 = src->f10;
            dst->f18 = src->f18;
            void* p = src->p20;
            dst->p20 = p;
            p = src->p20;
            if (p)
                _InterlockedIncrement((long*)((char*)p + 8));
            dst->p20 = p;
        }
    }
    return idx;
}
}   // namespace f4m_1400115b0

// @f4 0x140011660
// BSTArray<EquippedItem,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140011660 {
struct EquippedItem;  // EquippedItem
class ScrapHeap;

// BSTArray<EquippedItem, BSScrapArrayAllocator>
struct EquippedItemArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EquippedItemArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(EquippedItem) */);
}
}   // namespace f4m_140011660

// @f4 0x1400116a0
// BSTArray<EquippedWeapon,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1400116a0 {
struct EquippedWeapon;  // EquippedWeapon
class ScrapHeap;

// BSTArray<EquippedWeapon, BSScrapArrayAllocator>
struct EquippedWeaponArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EquippedWeaponArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(EquippedWeapon) */);
}
}   // namespace f4m_1400116a0

// @f4 0x1400116e0
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::Allocate   bstarray.h:838
namespace f4m_1400116e0 {
class PinnedArrayAllocator;
void BSScrapArrayAllocator_Allocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Allocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Allocate()
{
    BSScrapArrayAllocator_Allocate(allocator);
}
}   // namespace f4m_1400116e0

// @f4 0x1400116f0
// StaticAllocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage>,256>::Allocate   bststatichashmap.h:46
namespace f4m_1400116f0 {
// Hands the object pointer straight back.
void* StaticAllocator_Allocate(void* object)
{
    return object;
}
}   // namespace f4m_1400116f0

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

// @f4 0x140011710
// BSmemcpy   bsmemoryutility_win32.inl:31
namespace f4m_140011710 {
extern void (*imp_memcpy_s)(void);

void BSmemcpy_f(void)
{
    imp_memcpy_s();
    return;
}
}   // namespace f4m_140011710

// @f4 0x140011720
// BGSProcedureBase::CanHaveFlagOverrides   bgsprocedure.h:203
namespace f4m_140011720 {
// BGSProcedureBase vtable slot 33 (RTTI): always answers true.
bool BGSProcedureBase_CanHaveFlagOverrides()
{
    return true;
}
}   // namespace f4m_140011720

// @f4 0x140011730
// BGSProcedureBase::CheckGuardWarnTargets   bgsprocedure.h:158
namespace f4m_140011730 {
// src: RTTI (BGSProcedureBase, virtual slot 15)
struct BGSProcedureBase {
    virtual ~BGSProcedureBase();

    bool BGSProcedureBase_CheckGuardWarnTargets();
};

// Base procedures answer false; procedure types that support this override it.
bool BGSProcedureBase::BGSProcedureBase_CheckGuardWarnTargets()
{
    return false;
}
}   // namespace f4m_140011730

// @f4 0x140011740
// IProcedureTreeExecState::CleanUp   iproceduretreeitem.h:54
namespace f4m_140011740 {
// Does nothing (an empty override or callback).
void IProcedureTreeExecState_CleanUp()
{
}
}   // namespace f4m_140011740

// @f4 0x140011750
// BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140011750 {
struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSProcedureBase_ParameterArray_ParameterArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140011750

// @f4 0x140011780
// IProcedure::Compare   iprocedure.h:50
namespace f4m_140011780 {
// Always true (a trivial override).
bool IProcedure_Compare()
{
    return true;
}
}   // namespace f4m_140011780

// @f4 0x140011790
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedSt   bstscattertable.h:209
namespace f4m_140011790 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

void BSTScatterTableKernel_ConstructEntry(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_2(object, context);
    void* stored = *source;
    object->unknown010 = value;
    object->unknown008 = stored;
}
}   // namespace f4m_140011790

// @f4 0x1400117e0
// IProcedure::Copy   iprocedure.h:49
namespace f4m_1400117e0 {
// Does nothing (an empty override or callback).
void IProcedure_Copy()
{
}
}   // namespace f4m_1400117e0

// @f4 0x1400117f0
// BSTCreateFactoryManager<BSFixedString,IProcedure,256>::Create   bstcreatefactory.h:79
namespace f4m_1400117f0 {
class BSFixedString;
class FactoryManager_1400117f0;

class FactoryCreator_1400117f0
{
public:
    virtual ~FactoryCreator_1400117f0();
    virtual void* Create();
};

FactoryManager_1400117f0* BSTSingletonImplicit_QInstance();
FactoryCreator_1400117f0* BSTFactoryManager_GetFactory(FactoryManager_1400117f0* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_1400117f0(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_1400117f0* creator = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_1400117f0

// @f4 0x140011830
// BSTDerivedCreator<BGSProcedureHeadtrack,IProcedure>::Create   bstcreatefactory.h:110
namespace f4m_140011830 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct HeapArrayStorage
{
    void* entries;
    uint32_t capacity;
};

void BSTArrayHeapAllocator_ctor(HeapArrayStorage* storage) throw();
void BSTArrayBase_ctor(uint32_t* count) throw();

struct ConditionArray
{
    HeapArrayStorage storage;
    uint32_t count;
    uint32_t flags;
    bool active;

    __forceinline ConditionArray() throw()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&count);
        active = false;
    }
};

struct ProcedureVTable;
extern ProcedureVTable DAT_142c49878;
extern ProcedureVTable DAT_142c49ac8;

struct BGSProcedureBase
{
    ProcedureVTable* vtable;
    ConditionArray conditions;

    __forceinline BGSProcedureBase() throw() : vtable(&DAT_142c49878) {}
};

struct BGSProcedureHeadtrack : BGSProcedureBase
{
    struct Target
    {
        uint32_t id;
        void* object;

        __forceinline Target() : id(0), object(0) {}
    };

    Target target;

    __forceinline BGSProcedureHeadtrack() throw() { vtable = &DAT_142c49ac8; }
};

BGSProcedureHeadtrack* BSTDerivedCreator_Create(void*)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(BGSProcedureHeadtrack), 0, false);
    return storage ? new (storage) BGSProcedureHeadtrack : 0;
}
}   // namespace f4m_140011830

// @f4 0x1400118d0
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::Deallocate   bstarray.h:847
namespace f4m_1400118d0 {
class PinnedArrayAllocator;
void BSScrapArrayAllocator_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Deallocate()
{
    BSScrapArrayAllocator_Deallocate(allocator);
}
}   // namespace f4m_1400118d0

// @f4 0x1400118e0
// StaticAllocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage>,256>::Deallocate   bststatichashmap.h:59
namespace f4m_1400118e0 {
// Empty function: does nothing and returns.
void StaticAllocator_Deallocate()
{
}
}   // namespace f4m_1400118e0

// @f4 0x1400118f0
// NiRefObject::DecRefCount   nirefobject.inl:81
namespace f4m_1400118f0 {
struct RefObj {
    void** vtbl;
    long ref;
};

long NiRefObject_DecRefCount(RefObj* self)
{
    long old = _InterlockedExchangeAdd(&self->ref, -1);
    long r = old - 1;
    if (r == 0) {
        typedef void (*Fn)(RefObj*);
        ((Fn)self->vtbl[1])(self);
    }
    return r;
}
}   // namespace f4m_1400118f0

// @f4 0x140011910
// BSTDerivedCreator<BGSProcedureHeadtrack,IProcedure>::Destroy   bstcreatefactory.h:111
namespace f4m_140011910 {
class BGSProcedureHeadtrack;

class IProcedure {
public:
    virtual ~IProcedure();
};

template <class Derived, class Base>
struct BSTDerivedCreator;

template <>
struct BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure> {
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureHeadtrack* Create();
    virtual void Destroy(IProcedure* object);
};

// src: RTTI identifies the creator specialization. Destroy is named for the virtual deletion.
void BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>::Destroy(IProcedure* object)
{
    delete object;
}
}   // namespace f4m_140011910

// @f4 0x140011930
// BSResource::REntryCache<BSResource::EntryCacheTraits<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Des   bsresourceentrycache.h:796
namespace f4m_140011930 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy(void* unused, void* object)
{
    if (object == nullptr)
        return;

    BSResource_EntryBase_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_140011930

// @f4 0x1400119a0
// BGSProcedureBase::GetAllowPreferredSpeed   bgsprocedure.h:170
namespace f4m_1400119a0 {
class BGSProcedureBase {
public:
    virtual bool BGSProcedureBase_GetAllowPreferredSpeed() const;
};

bool BGSProcedureBase::BGSProcedureBase_GetAllowPreferredSpeed() const
{
    return true;
}
}   // namespace f4m_1400119a0

// @f4 0x140011a20
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure> const *,256,BSTScatterTableDefaultHashPolicy>::ScatterTableType   bsthashmap.h:211
namespace f4m_140011a20 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl(void*);

void BSTHashMapBase_GetAt(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl(&apArg1->m8);
}
}   // namespace f4m_140011a20

// @f4 0x140011a30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedSt   bstscattertable.h:301
namespace f4m_140011a30 {
struct HashEntry {
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_0;
    uint32_t bucketCount;
    uint64_t field_8;
    HashEntry* end;
};

// Walks the bucket chain selected by the hash and returns the entry whose key matches.
HashEntry* BSTScatterTableKernel_GetAt_2(HashTable* table, HashEntry* buckets, uint32_t hash, uint64_t* key)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            HashEntry* node = entry;
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end);
        }
    }
    return found;
}
}   // namespace f4m_140011a30

// @f4 0x140011a90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedStri   bstscattertable.h:1133
namespace f4m_140011a90 {
struct EntryValue;
struct Bucket
{
    uint64_t key;
    EntryValue* value;
    Bucket* next;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct InlineHashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Bucket* endOfChain;
    Bucket inlineBuckets[256];
    Bucket* buckets;

    bool BSTScatterTableBase_GetAtImpl(const uint64_t& key, EntryValue*& output) const;
};

bool InlineHashTable::BSTScatterTableBase_GetAtImpl(const uint64_t& key, EntryValue*& output) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    Bucket* storage = buckets;
    Bucket* result = 0;
    if (storage)
    {
        const size_t index = static_cast<size_t>(capacity - 1) & hash;
        Bucket* entry = storage + index;
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != endOfChain);
        }
    }
    const bool found = result != 0;
    if (found)
        output = result->value;
    return found;
}
}   // namespace f4m_140011a90

// @f4 0x140011b30
// BGSProcedureBase::GetCanSucceed   bgsprocedure.h:163
namespace f4m_140011b30 {
// src: RTTI (BGSProcedureBase, virtual slot 21)
struct BGSProcedureBase {
    virtual ~BGSProcedureBase();

    bool BGSProcedureBase_GetCanSucceed();
};

// Base procedures answer true; procedure types that differ override it.
bool BGSProcedureBase::BGSProcedureBase_GetCanSucceed()
{
    return true;
}
}   // namespace f4m_140011b30

// @f4 0x140011b40
// BGSProcedureBase::GetCombatProcedure   bgsprocedure.h:168
namespace f4m_140011b40 {
// Always false (a trivial override).
bool BGSProcedureBase_GetCombatProcedure()
{
    return false;
}
}   // namespace f4m_140011b40

// @f4 0x140011b50
// BGSProcedureBase::GetContinueWhenDone   bgsprocedure.h:166
namespace f4m_140011b50 {
// BGSProcedureBase vtable slot 23 (RTTI): always answers false.
bool BGSProcedureBase_GetContinueWhenDone()
{
    return false;
}
}   // namespace f4m_140011b50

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

// @f4 0x140011b70
// BGSPackageDataTypeCheck<BGSPackageDataBool,BGSPackageDataBool>::GetDefaultTypeName   ipackagedata.h:148
namespace f4m_140011b70 {
// Shared type-check object for bool package data.
extern uint8_t kPackageDataBoolTypeName[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataBool,1>, virtual function slot 2)
struct BGSPackageDataTypeCheckBool {
    virtual void* BGSPackageDataTypeCheck_GetDefaultTypeName();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckBool::BGSPackageDataTypeCheck_GetDefaultTypeName()
{
    return kPackageDataBoolTypeName;
}
}   // namespace f4m_140011b70

// @f4 0x140011b80
// BGSPackageDataTypeCheck<BGSPackageDataFloat,BGSPackageDataFloat>::GetDefaultTypeName   ipackagedata.h:148
namespace f4m_140011b80 {
// Shared type-check object for float package data.
extern uint8_t kPackageDataFloatTypeName_f[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataFloat,1>, virtual function slot 2)
struct BGSPackageDataTypeCheckFloat {
    virtual void* BGSPackageDataTypeCheck_GetDefaultTypeName_2();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckFloat::BGSPackageDataTypeCheck_GetDefaultTypeName_2()
{
    return kPackageDataFloatTypeName_f;
}
}   // namespace f4m_140011b80

// @f4 0x140011b90
// BGSPackageDataTypeCheck<IAITarget,BGSPackageDataRef>::GetDefaultTypeName   ipackagedata.h:148
namespace f4m_140011b90 {
// Shared type-check object for AI target reference package data.
extern uint8_t kPackageDataRef2TypeName_f[];

// src: RTTI (BGSPackageDataTypeCheck<IAITarget,BGSPackageDataRef>, virtual function slot 2)
struct BGSPackageDataTypeCheckTargetRef {
    virtual void* BGSPackageDataTypeCheck_GetDefaultTypeName_3();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckTargetRef::BGSPackageDataTypeCheck_GetDefaultTypeName_3()
{
    return kPackageDataRef2TypeName_f;
}
}   // namespace f4m_140011b90

// @f4 0x140011ba0
// IProcedureTreeExecState::GetDialogueTopicSelection   iproceduretreeitem.h:57
namespace f4m_140011ba0 {
// IProcedureTreeExecState vtable slot 3 (RTTI): returns no object.
void* IProcedureTreeExecState_GetDialogueTopicSelection()
{
    return 0;
}
}   // namespace f4m_140011ba0

// @f4 0x140011bb0
// BGSProcedureBase::GetEscortTargets   bgsprocedure.h:157
namespace f4m_140011bb0 {
// src: RTTI (BGSProcedureBase, virtual slot 14)
struct BGSProcedureBase {
    virtual ~BGSProcedureBase();

    uint32_t BGSProcedureBase_GetEscortTargets();
};

// Base procedures report zero here; procedure types with a value override it.
uint32_t BGSProcedureBase::BGSProcedureBase_GetEscortTargets()
{
    return 0;
}
}   // namespace f4m_140011bb0

// @f4 0x140011bc0
// BSTFactoryManager<BSFixedString,IBSTCreator<IProcedure>,256,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_140011bc0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_140011bc0 { uint64_t key; void* value; Entry_140011bc0* next; };

struct Table_140011bc0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140011bc0* sentinel;
    uint8_t pad18[0x1800];
    Entry_140011bc0* entries;

    __forceinline Entry_140011bc0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_140011bc0* result = 0;
        if (entries) {
            Entry_140011bc0* e = &entries[hash & (capacity - 1)];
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

struct Owner_140011bc0 {
    uint8_t pad0[0x8];
    Table_140011bc0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140011bc0(Owner_140011bc0* table, const uint64_t& key)
{
    void* value = 0;
    Entry_140011bc0* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140011bc0

// @f4 0x140011c50
// BGSProcedureBase::GetFlagOverrides   bgsprocedure.h:201
namespace f4m_140011c50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* BGSProcedureBase_GetFlagOverrides(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_140011c50

// @f4 0x140011c60
// BGSProcedureBase::GetFollowTarget   bgsprocedure.h:156
namespace f4m_140011c60 {
// Returns an invalid reference handle: this procedure has no target.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
extern uint32_t BSUntypedPointerHandle_hNull;           // the invalid handle value

// A reference handle (after CommonLibF4 BSPointerHandle.h); a default handle is the invalid one.
class ObjectRefHandle
{
public:
    ObjectRefHandle() : _handle(BSUntypedPointerHandle_hNull) {}
    ObjectRefHandle(const ObjectRefHandle& other) : _handle(other._handle) {}

    uint32_t _handle;
};

// src: RTTI (BGSProcedureBase)
class BGSProcedureBase
{
public:
    ObjectRefHandle BGSProcedureBase_GetFollowTarget() const;
};

ObjectRefHandle BGSProcedureBase::BGSProcedureBase_GetFollowTarget() const
{
    return ObjectRefHandle();
}
}   // namespace f4m_140011c60

// @f4 0x140011c70
// IProcedureTreeExecState::GetHoldPositionLocation   iproceduretreeitem.h:58
namespace f4m_140011c70 {
// IProcedureTreeExecState vtable slot 4 (RTTI): returns no object.
void* IProcedureTreeExecState_GetHoldPositionLocation()
{
    return 0;
}
}   // namespace f4m_140011c70

// @f4 0x140011c80
// BGSProcedureBase::GetMentalOnly   bgsprocedure.h:165
namespace f4m_140011c80 {
// src: RTTI (BGSProcedureBase, virtual slot 32)
struct BGSProcedureBase {
    virtual ~BGSProcedureBase();

    bool BGSProcedureBase_GetMentalOnly();
};

// Base procedures answer false; procedure types that support this override it.
bool BGSProcedureBase::BGSProcedureBase_GetMentalOnly()
{
    return false;
}
}   // namespace f4m_140011c80

// @f4 0x140011c90
// BGSProcedureHeadtrack::GetMentalOnly   bgsprocedureheadtrack.h:60
namespace f4m_140011c90 {
// Always true (a trivial override).
bool BGSProcedureHeadtrack_GetMentalOnly()
{
    return true;
}
}   // namespace f4m_140011c90

// @f4 0x140011ca0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedSt   bstscattertable.h:236
namespace f4m_140011ca0 {
// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140011ca0

// @f4 0x140011d00
// BGSProcedureTyped<BGSProcedureBase,&kProcedureHeadtrackParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_140011d00 {
struct Record24 {
    uint8_t first;
    char pad[23];
};

extern Record24 DAT_1436cb5e0[];

uint8_t BGSProcedureTyped_GetParamRequired(uint32_t unused, uint32_t index) {
    return DAT_1436cb5e0[index].first;
}
}   // namespace f4m_140011d00

// @f4 0x140011d20
// BGSProcedureBase::GetSandbox   bgsprocedure.h:167
namespace f4m_140011d20 {
// Always false (a trivial override).
bool BGSProcedureBase_GetSandbox()
{
    return false;
}
}   // namespace f4m_140011d20

// @f4 0x140011d30
// BGSProcedureBase::GetSuccessCompletesPackage   bgsprocedure.h:164
namespace f4m_140011d30 {
struct FUN_140011d30_Object {
    uint8_t base[0x28];
    uint32_t flags;
};

// Returns the lowest flag bit of the object.
uint32_t BGSProcedureBase_GetSuccessCompletesPackage(FUN_140011d30_Object* object)
{
    return object->flags & 1;
}
}   // namespace f4m_140011d30

// @f4 0x140011d40
// BGSPackageDataTypeCheck<BGSPackageDataBool,BGSPackageDataBool>::GetTypeName   ipackagedata.h:143
namespace f4m_140011d40 {
// Shared type-check object for bool package data.
extern uint8_t kPackageDataBoolTypeName[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataBool,1>, virtual function slot 1)
struct BGSPackageDataTypeCheckBool {
    virtual void* BGSPackageDataTypeCheck_GetTypeName();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckBool::BGSPackageDataTypeCheck_GetTypeName()
{
    return kPackageDataBoolTypeName;
}
}   // namespace f4m_140011d40

// @f4 0x140011d50
// BGSPackageDataTypeCheck<BGSPackageDataFloat,BGSPackageDataFloat>::GetTypeName   ipackagedata.h:143
namespace f4m_140011d50 {
// Shared type-check object for float package data.
extern uint8_t kPackageDataFloatTypeName_f[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataFloat,1>, virtual function slot 1)
struct BGSPackageDataTypeCheckFloat {
    virtual void* BGSPackageDataTypeCheck_GetTypeName_2();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckFloat::BGSPackageDataTypeCheck_GetTypeName_2()
{
    return kPackageDataFloatTypeName_f;
}
}   // namespace f4m_140011d50

// @f4 0x140011d60
// BGSPackageDataTypeCheck<IAITarget,BGSPackageDataRef>::GetTypeName   ipackagedata.h:143
namespace f4m_140011d60 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern unsigned char DAT_1458cd188[];
extern uint32_t DAT_1458cd190;
extern unsigned char QTypeS_2_destroy_str[];

void BSFixedString_ctor(unsigned char* object, const char* name);
int atexit_f(void* destructor);

unsigned char* BGSPackageDataTypeCheck_GetTypeName_3()
{
    uint32_t state = DAT_1458cd190;
    if ((state & 1) == 0)
    {
        DAT_1458cd190 = state | 1;
        BSFixedString_ctor(DAT_1458cd188, "Target");
        atexit_f(QTypeS_2_destroy_str);
    }
    return DAT_1458cd188;
}
}   // namespace f4m_140011d60

// @f4 0x140011dc0
// BGSProcedureBase::GetWarningToLeave   bgsprocedure.h:159
namespace f4m_140011dc0 {
class BGSProcedureBase;

bool BGSProcedureBase_GetWarningToLeave(const BGSProcedureBase*)
{
    return false;
}
}   // namespace f4m_140011dc0

// @f4 0x140011dd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedSt   bstscattertable.h:217
namespace f4m_140011dd0 {
struct Header {
    char pad[4];
    uint32_t count;
};

struct Entry {
    char data[24];
};

Entry* BSTScatterTableKernel_HashToEntry(Header* header, Entry* base, uint32_t mask) {
    uint32_t index = (header->count - 1) & mask;
    return &base[index];
}
}   // namespace f4m_140011dd0

// @f4 0x140011df0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedSt   bstscattertable.h:215
namespace f4m_140011df0 {
struct Header {
    char pad[4];
    uint32_t count;
};

struct Entry {
    char data[24];
};

Entry* BSTScatterTableKernel_HashToEntry_2(Header* header, Entry* base, uint32_t mask) {
    uint32_t index = (header->count - 1) & mask;
    return &base[index];
}
}   // namespace f4m_140011df0

// @f4 0x140011e10
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedSt   bstscattertable.h:213
namespace f4m_140011e10 {
// Hash table with a power-of-two bucket count.
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;

    uint32_t BSTScatterTableKernel_HashToIndex(uint32_t hash);
};

// Maps a hash value to its bucket index (capacity is a power of two).
uint32_t HashTable::BSTScatterTableKernel_HashToIndex(uint32_t hash)
{
    return (capacity - 1) & hash;
}
}   // namespace f4m_140011e10

// @f4 0x140011e20
// BGSProcedureBase::InitActorAnimPose   bgsprocedure.h:155
namespace f4m_140011e20 {
// Does nothing (an empty override or callback).
void BGSProcedureBase_InitActorAnimPose()
{
}
}   // namespace f4m_140011e20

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

// @f4 0x140011e40
// BGSProcedureBase::InitExecState   bgsprocedure.h:153
namespace f4m_140011e40 {
// src: RTTI (BGSProcedureBase, virtual slot 9)
struct BGSProcedureBase {
    virtual ~BGSProcedureBase();

    void BGSProcedureBase_InitExecState();
};

// Empty override: base procedures have nothing to do here.
void BGSProcedureBase::BGSProcedureBase_InitExecState()
{
}
}   // namespace f4m_140011e40

// @f4 0x140011e50
// IProcedure::InitExecState   iprocedure.h:58
namespace f4m_140011e50 {
// Does nothing (an empty override or callback).
void IProcedure_InitExecState()
{
}
}   // namespace f4m_140011e50

// @f4 0x140011e60
// IProcedureTreeExecState::InitLoadGame   iproceduretreeitem.h:65
namespace f4m_140011e60 {
// Does nothing (an empty override or callback).
void IProcedureTreeExecState_InitLoadGame()
{
}
}   // namespace f4m_140011e60

// @f4 0x140011e70
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedSt   bstscattertable.h:701
namespace f4m_140011e70 {
struct Link
{
    void* ptr;
    uint64_t pad[2];
};

class C
{
public:
    void BSTScatterTableKernel_InitializeTable(void* items);
    uint32_t flags;
    uint32_t count;
};

void C::BSTScatterTableKernel_InitializeTable(void* items)
{
    if (!items)
        return;
    int n = count;
    if (!n)
        return;
    Link* p = (Link*)((uint8_t*)items + 16);
    while (n--)
    {
        p->ptr = nullptr;
        ++p;
    }
}
}   // namespace f4m_140011e70

// @f4 0x140011e90
// BGSProcedureBase::IsForceGreet   bgsprocedure.h:169
namespace f4m_140011e90 {
// Always false (a trivial override).
bool BGSProcedureBase_IsForceGreet()
{
    return false;
}
}   // namespace f4m_140011e90

// @f4 0x140011ea0
// IProcedure::Load   iprocedure.h:52
namespace f4m_140011ea0 {
// Does nothing (an empty override or callback).
void IProcedure_Load()
{
}
}   // namespace f4m_140011ea0

// @f4 0x140011eb0
// IProcedureTreeExecState::LoadGame   iproceduretreeitem.h:64
namespace f4m_140011eb0 {
// Does nothing (an empty override or callback).
void IProcedureTreeExecState_LoadGame()
{
}
}   // namespace f4m_140011eb0

// @f4 0x140011ec0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedSt   bstscattertable.h:148
namespace f4m_140011ec0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140011ec0

// @f4 0x140011ed0
// BSResource::EntryQueue<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> >::Push   bsresourceentryqueue.h:47
namespace f4m_140011ed0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_140011ed0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_140011ed0* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_140011ed0 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_140011ed0* head;         // +0x08
    LinkNode_140011ed0** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push(LinkQueue_140011ed0* queue, LinkNode_140011ed0* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_140011ed0

// @f4 0x140011fe0
// BSTArrayHeapAllocator::QBuffer   bstarray.inl:1540
namespace f4m_140011fe0 {
// Reads the primary link of the block.
void* BSTArrayHeapAllocator_QBuffer(void** block)
{
    return *block;
}
}   // namespace f4m_140011fe0

// @f4 0x140011ff0
// BGSPackageDataBasicTemplate<IPackageData,float,kPackageDataFloatTypeName,&fPackageDataFloatDefault>::QData   bgsnamedpackagedata.h:387
namespace f4m_140011ff0 {
// BGSPackageDataBasicTemplate_QData: float getter at offset 0x10.
// src: reasoned â€” movss getter shape.
struct Self140011ff0 {
    void* f00; void* f08;
    float value;
};
float BGSPackageDataBasicTemplate_QData(Self140011ff0* self) { return self->value; }
}   // namespace f4m_140011ff0

// @f4 0x140012000
// BGSPackageDataBool::QData   bgspackagedata.h:103
namespace f4m_140012000 {
struct Flags
{
	char pad00[0x8];
	unsigned int uiFlags;
};

unsigned int BGSPackageDataBool_QData(const Flags* apThis)
{
	return static_cast<unsigned int>((static_cast<unsigned __int64>(apThis->uiFlags) >> 1) & 0x1);
}
}   // namespace f4m_140012000

// @f4 0x140012010
// BGSProcessContext::QExecState   bgsprocesscontext.h:254
namespace f4m_140012010 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BGSProcessContext_QExecState(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140012010

// @f4 0x140012020
// BGSProcedureTyped<BGSProcedureBase,&kProcedureHeadtrackParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_140012020 {
extern "C" void* kProcedureHeadtrackParamTypes_f[];

class TableAccess
{
public:
    void* BGSProcedureTyped_QExpectedParamName(uint32_t index);
};

void* TableAccess::BGSProcedureTyped_QExpectedParamName(uint32_t index)
{
    return kProcedureHeadtrackParamTypes_f[(uint64_t)index * 3];
}
}   // namespace f4m_140012020

// @f4 0x140012040
// BGSProcedureTyped<BGSProcedureBase,&kProcedureHeadtrackParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_140012040 {
extern "C" void* DAT_1436cb5d8[];

class TableAccess
{
public:
    void* BGSProcedureTyped_QExpectedParamType(uint32_t index);
};

void* TableAccess::BGSProcedureTyped_QExpectedParamType(uint32_t index)
{
    return DAT_1436cb5d8[(uint64_t)index * 3];
}
}   // namespace f4m_140012040

// @f4 0x140012060
// BGSProcedureTyped<BGSProcedureBase,&kProcedureHeadtrackParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_140012060 {
struct VTable
{
    void* reserved;
    void (*call)(void* self, uint32_t index);
};

struct Entry
{
    VTable* vtable;
};

extern "C" Entry* DAT_1436cb5d8[];

class Dispatcher
{
public:
    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t index);
};

void Dispatcher::BGSProcedureTyped_QExpectedParamTypeName(uint32_t index)
{
    Entry* e = DAT_1436cb5d8[(uint64_t)index * 3];
    e->vtable->call(e, index);
}
}   // namespace f4m_140012060

// @f4 0x140012080
// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedure>,256,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_140012080 {
// src: PC_PDB_2019 0x140012080
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IProcedure>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IProcedure;

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1436cb700;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1436cb700), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit> ProcedureFactory;

extern unsigned int DAT_1458cd1d4;
extern uint32_t DAT_1458cea08;
extern ProcedureFactory DAT_1458cd1e0;
void QInstance_10_destroy_instance();

template <>
ProcedureFactory& BSTSingletonImplicit<ProcedureFactory>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_1458cd1d4;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_1458cd1d4, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_1458cd1d4;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_1458cea08 & 1))
    {
        DAT_1458cea08 |= 1;
        new (&DAT_1458cd1e0) ProcedureFactory;
        atexit(QInstance_10_destroy_instance);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_1458cd1d4 = 2;
    }
    return DAT_1458cd1e0;
}
}   // namespace f4m_140012080

// @f4 0x140012160
// BGSPackageDataTypeCheck<BGSPackageDataBool,BGSPackageDataBool>::QInstanceS   ipackagedata.h:153
namespace f4m_140012160 {
extern "C" {
    extern int DAT_1458cd1c0;
    extern void* DAT_1458cd1b8;
    extern char QInstanceS_2_destroy_Instance;
    extern char DAT_142c49cc8;
    void atexit_f(void*);
}

void* BGSPackageDataTypeCheck_QInstanceS()
{
    int g = DAT_1458cd1c0;
    if ((g & 1) == 0) {
        DAT_1458cd1c0 = g | 1;
        void* atexit_arg = &QInstanceS_2_destroy_Instance;
        DAT_1458cd1b8 = &DAT_142c49cc8;
        atexit_f(atexit_arg);
    }
    return &DAT_1458cd1b8;
}
}   // namespace f4m_140012160

// @f4 0x1400121a0
// BGSPackageDataTypeCheck<BGSPackageDataFloat,BGSPackageDataFloat>::QInstanceS   ipackagedata.h:153
namespace f4m_1400121a0 {
extern "C" {
    extern int DAT_1458cd1d0;
    extern void* DAT_1458cd1c8;
    extern char QInstanceS_2_destroy_Instance_2;
    extern char DAT_142c49cf0;
    void atexit_f(void*);
}

void* BGSPackageDataTypeCheck_QInstanceS_2()
{
    int g = DAT_1458cd1d0;
    if ((g & 1) == 0) {
        DAT_1458cd1d0 = g | 1;
        void* atexit_arg = &QInstanceS_2_destroy_Instance_2;
        DAT_1458cd1c8 = &DAT_142c49cf0;
        atexit_f(atexit_arg);
    }
    return &DAT_1458cd1c8;
}
}   // namespace f4m_1400121a0

// @f4 0x1400121e0
// BGSPackageDataTypeCheck<IAITarget,BGSPackageDataRef>::QInstanceS   ipackagedata.h:153
namespace f4m_1400121e0 {
extern "C" {
    extern int DAT_1458cd1b0;
    extern void* DAT_1458cd1a8;
    extern char QInstanceS_2_destroy_Instance_3;
    extern char DAT_142c49c98;
    void atexit_f(void*);
}

void* BGSPackageDataTypeCheck_QInstanceS_3()
{
    int g = DAT_1458cd1b0;
    if ((g & 1) == 0) {
        DAT_1458cd1b0 = g | 1;
        void* atexit_arg = &QInstanceS_2_destroy_Instance_3;
        DAT_1458cd1a8 = &DAT_142c49c98;
        atexit_f(atexit_arg);
    }
    return &DAT_1458cd1a8;
}
}   // namespace f4m_1400121e0

// @f4 0x1400122b0
// AITimer::QTimer   aitimer.h:52
namespace f4m_1400122b0 {
// Same code as 0x14007b910 (matched). Original name unknown.

extern float AITimer_fTimer;

float AITimer_QTimer()
{
    return AITimer_fTimer;
}
}   // namespace f4m_1400122b0

// @f4 0x1400122d0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureHeadtrackParamTypes>::QType   bgsprocedure.h:313
namespace f4m_1400122d0 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureHeadtrackParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1400122d0

// @f4 0x1400122e0
// BGSTypedItem<BGSProcedureHeadtrackExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1400122e0 {
struct StaticTypeIdentity;
extern const StaticTypeIdentity BGSTypedItem_TypeName;

class BGSProcedureHeadtrackExecState;
class IProcedureTreeExecState;

template <class Item, class Base>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureHeadtrackExecState, IProcedureTreeExecState> {
public:
    virtual const void* BGSTypedItem_QType() const;
};

const void* BGSTypedItem<BGSProcedureHeadtrackExecState, IProcedureTreeExecState>::BGSTypedItem_QType() const
{
    return &BGSTypedItem_TypeName;
}
}   // namespace f4m_1400122e0

// @f4 0x1400122f0
// BGSPackageDataBasicTemplate<IPackageData,float,kPackageDataFloatTypeName,&fPackageDataFloatDefault>::QTypeS   bgsnamedpackagedata.h:383
namespace f4m_1400122f0 {
// Global object whose address this accessor hands out.
extern uint8_t kPackageDataFloatTypeName_f[];

// Returns the address of the global object.
void* BGSPackageDataBasicTemplate_QTypeS()
{
    return kPackageDataFloatTypeName_f;
}
}   // namespace f4m_1400122f0

// @f4 0x140012300
// BGSPackageDataPointerTemplate<IAITarget,PackageTarget,kPackageDataRef2TypeName>::QTypeS   bgsnamedpackagedata.h:554
namespace f4m_140012300 {
// Global object whose address this accessor hands out.
extern uint8_t kPackageDataRef2TypeName_f[];

// Returns the address of the global object.
void* BGSPackageDataPointerTemplate_QTypeS()
{
    return kPackageDataRef2TypeName_f;
}
}   // namespace f4m_140012300

// @f4 0x140012310
// BGSProcedureTyped<BGSProcedureBase,&kProcedureHeadtrackParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_140012310 {
// Global object whose address this accessor hands out.
extern uint8_t BGSProcedureTyped_ProcedureTypeName[];

// Returns the address of the global object.
void* BGSProcedureTyped_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_140012310

// @f4 0x140012320
// BGSPackageDataBool::QTypeS   bgspackagedata.h:99
namespace f4m_140012320 {
// Global object whose address this accessor hands out.
extern uint8_t kPackageDataBoolTypeName[];

// Returns the address of the global object.
void* BGSPackageDataBool_QTypeS()
{
    return kPackageDataBoolTypeName;
}
}   // namespace f4m_140012320

// @f4 0x140012330
// IAITarget::QTypeS   iaitarget.h:94
namespace f4m_140012330 {
extern int DAT_1458cd190;
extern unsigned char DAT_1458cd188[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QTypeS_2_destroy_str_2();

void* IAITarget_QTypeS()
{
    if ((DAT_1458cd190 & 1) == 0)
    {
        DAT_1458cd190 = DAT_1458cd190 | 1;
        BSFixedString_ctor(DAT_1458cd188, "Target");
        atexit_f(QTypeS_2_destroy_str_2);
    }
    return DAT_1458cd188;
}
}   // namespace f4m_140012330

// @f4 0x1400123d0
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::Reallocate   bstarray.h:844
namespace f4m_1400123d0 {
class PinnedArrayAllocator;
void BSScrapArrayAllocator_Reallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Reallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Reallocate()
{
    BSScrapArrayAllocator_Reallocate(allocator);
}
}   // namespace f4m_1400123d0

// @f4 0x1400123e0
// BSTFactoryManager<BSFixedString,IBSTCreator<IProcedure>,256,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_1400123e0 {
void BSTScatterTableBase_SetAtImpl_2(uint64_t* next, uint64_t value, uint64_t* count);

bool BSTFactoryManager_RegisterFactory(uint64_t* object, uint64_t source, uint64_t count)
{
    BSTScatterTableBase_SetAtImpl_2(object + 1, source, &count);
    return true;
}
}   // namespace f4m_1400123e0

// @f4 0x140012400
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedStri   bstscattertable.h:916
namespace f4m_140012400 {
// src: PC_PDB_2019 0x140012400

class IProcedure;

template <class T>
struct IBSTCreator
{
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                     // +0x00
    Value value;                 // +0x08
    BSTScatterTableEntry* next;  // +0x10
};

template <class Key, class Value, unsigned int N, template <class> class HashPolicy>
struct BSTStaticHashMapBase
{
    template <class Entry>
    struct Allocator
    {
    };
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel
{
    typedef typename Traits::entry_type entry_type;

    bool SetAt(entry_type* apTable, unsigned int aHashValue, entry_type* apEntry);

    unsigned int m_uiUnk00;       // +0x0000
    unsigned int m_uiCapacity;    // +0x0004
    unsigned int m_uiUnk08;       // +0x0008
    unsigned int m_uiUnk0C;       // +0x000C
    entry_type* m_pSentinel;      // +0x0010
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef typename Traits::entry_type entry_type;

private:
    void Rehash();

public:
    entry_type m_pInlineTable[256];  // +0x0018
    entry_type* m_pTable;            // +0x1818
};

typedef BSTStaticHashMapBase<BSFixedString, const IBSTCreator<IProcedure>*, 256,
                             BSTScatterTableDefaultHashPolicy>
    ProcedureStorage;

typedef ProcedureStorage::Allocator<BSTScatterTableEntry<BSFixedString, const IBSTCreator<IProcedure>*,
                                                         BSTScatterTableDefaultKVStorage> >
    ProcedureAllocator;

typedef BSTScatterTableTraits<BSFixedString, const IBSTCreator<IProcedure>*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>, ProcedureAllocator, 256>
    ProcedureTraits;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aResult, unsigned __int64 aValue, unsigned int aSeed);
}

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    unsigned int oldCapacity = m_uiCapacity;
    entry_type* pOldTable = m_pTable;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 256;
    entry_type* pNewTable = m_pInlineTable;
    m_uiCapacity = newCapacity;
    m_uiUnk08 = newCapacity;
    m_pTable = pNewTable;
    m_uiUnk0C = newCapacity;

    if (pNewTable != nullptr)
    {
        entry_type* pEntry = pNewTable;
        while (newCapacity--)
            (pEntry++)->next = nullptr;
    }

    if (pOldTable != nullptr && oldCapacity != 0)
    {
        do
        {
            --oldCapacity;
            if (pOldTable->next != nullptr)
            {
                unsigned int hash;
                BSCRC32::GenerateCRC(hash, (unsigned __int64)pOldTable->key.pData, 0);
                this->SetAt(m_pTable, hash, pOldTable);
            }
            ++pOldTable;
        } while (oldCapacity != 0);
    }
}

template void BSTScatterTableBase<ProcedureTraits>::Rehash();
}   // namespace f4m_140012400

// @f4 0x1400124f0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> > >::ReleaseEntry   bsresourceentrydb.h:588
namespace f4m_1400124f0 {
extern "C" {
extern char FUN_1436cb704;
extern uint8_t FUN_1438cc980[];
extern uint32_t FUN_1438cce00;
bool __fastcall LipSynchAnimDB_DBTraits_IsReleasable(void* entry, void* data);
void __fastcall LipSynchAnimDB_DBTraits_Destroy(void* data);
void __fastcall BSResource_EntryBase_dtor(void* entry);
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
void __fastcall BSResource_EntryQueue_Push(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_1400124f0 {
    volatile long v;
    explicit VolInt_1400124f0(long x) : v(x) {}
};

struct Entry_1400124f0 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_1400124f0 uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue_1400124f0 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_1400124f0 {
    uint8_t pad00[0x80];
    VolInt_1400124f0 kLock;
    uint32_t pad84;
    Entry_1400124f0** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x2564];
    Queue_1400124f0 aQueues[0x2];

    void ReleaseEntry(Entry_1400124f0* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x1400124f0
void EntryDBBase_1400124f0::ReleaseEntry(Entry_1400124f0* apEntry, uint32_t auiSlot) {
    VolInt_1400124f0 desired((long)0x80000000);
    VolInt_1400124f0 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (LipSynchAnimDB_DBTraits_IsReleasable(apEntry, apEntry->kData)) {
            VolInt_1400124f0 des2((long)0x70000000);
            VolInt_1400124f0 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_1400124f0** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_1400124f0* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_1400124f0*>(&FUN_1436cb704);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt_1400124f0 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        LipSynchAnimDB_DBTraits_Destroy(apEntry->kData);
        if (apEntry) {
            BSResource_EntryBase_dtor(apEntry);
            if (FUN_1438cce00 != 2) {
                MemoryManager_UpdateInitState(FUN_1438cc980, &FUN_1438cce00);
            }
            MemoryManager_Deallocate(FUN_1438cc980, apEntry, false);
        }
    } else {
        BSResource_EntryQueue_Push(&aQueues[(auiSlot - 1) & 0x1], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_1400124f0

// @f4 0x1400126a0
// IProcedure::Save   iprocedure.h:51
namespace f4m_1400126a0 {
// Does nothing (an empty override or callback).
void IProcedure_Save()
{
}
}   // namespace f4m_1400126a0

// @f4 0x1400126b0
// IProcedureTreeExecState::SaveGame   iproceduretreeitem.h:63
namespace f4m_1400126b0 {
// Does nothing (an empty override or callback).
void IProcedureTreeExecState_SaveGame()
{
}
}   // namespace f4m_1400126b0

// @f4 0x1400126c0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure> const *,256,BSTScatterTableDefaultHashPolicy>::ScatterTableType   bsthashmap.h:182
namespace f4m_1400126c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl_2(void*);

void BSTHashMapBase_SetAt(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl_2(&apArg1->m8);
}
}   // namespace f4m_1400126c0

// @f4 0x1400126d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedSt   bstscattertable.h:370
namespace f4m_1400126d0 {
class BSTScatterTable {
public:
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    bool BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, BSTScatterTable::Entry* entries);
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_1400126d0

// @f4 0x140012820
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedStri   bstscattertable.h:1077
namespace f4m_140012820 {
class Table_140012820
{
public:
    void BSTScatterTableBase_SetAtImpl_2(void** const* key, void* value);
    bool BSTScatterTableKernel_SetAt(void* buckets, uint32_t hash, void** const* key, void* value, bool* existed);
    void BSTScatterTableBase_Rehash();

    char pad00[0x1818];
    void* buckets;              // 0x1818
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);

void Table_140012820::BSTScatterTableBase_SetAtImpl_2(void** const* key, void* value)
{
    bool existed;
    uint32_t hashValue;
    BSCRC32_GenerateCRC(&hashValue, *key, 0);
    uint32_t hash = hashValue;
    while (!BSTScatterTableKernel_SetAt(buckets, hash, key, value, &existed))
        BSTScatterTableBase_Rehash();
}
}   // namespace f4m_140012820

// @f4 0x140012920
// BGSProcedureBase::SetSuccessCompletesPackage   bgsprocedure.h:207
namespace f4m_140012920 {
void BGSProcedureBase_SetSuccessCompletesPackage(void* procedure, bool enabled)
{
    char* record = static_cast<char*>(procedure);
    uint32_t& flags = *reinterpret_cast<uint32_t*>(record + 0x28);
    if (enabled)
        flags |= 1;
    else
        flags &= ~1u;
}
}   // namespace f4m_140012920

// @f4 0x140012930
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedSt   bstscattertable.h:221
namespace f4m_140012930 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_140012930

// @f4 0x140012940
// BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<IProcedure> const *>::SetValue   bstscattertable.h:1617
namespace f4m_140012940 {
// Copies the given 64-bit value into the second 8-byte slot of the object.
void BSTScatterTableDefaultKVStorage_SetValue(uint64_t* object, const uint64_t* newValue)
{
    object[1] = *newValue;
}
}   // namespace f4m_140012940

// @f4 0x140012950
// BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure> const *,BSTScatterTableDefaultKVStorage>::SetValue   bstscattertable.h:79
namespace f4m_140012950 {
// Copies the given 64-bit value into the second 8-byte slot of the object.
void BSTScatterTableEntry_SetValue(uint64_t* object, const uint64_t* newValue)
{
    object[1] = *newValue;
}
}   // namespace f4m_140012950

// @f4 0x140012960
// DirectX::XMVectorSubtract   directxmathvector.inl:2822
namespace f4m_140012960 {
__m128 DirectX_XMVectorSubtract(const __m128* left, const __m128* right)
{
    return _mm_sub_ps(*left, *right);
}
}   // namespace f4m_140012960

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

// @f4 0x1429a01e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a01f0 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a01f0

// @f4 0x1429a01f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a0200 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a0200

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

// @f4 0x1429a0220
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_1429a0230 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_1429a0230

// @f4 0x1429a0240
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureHeadtrackParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_1429a0250 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_2();
extern uint64_t BGSProcedureTyped_ProcedureTypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_2() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_1429a0250

// @f4 0x1429a0260
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0270 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName();
extern uint64_t BGSTypedItem_TypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_1429a0270

// @f4 0x1429a0280
// `dynamic initializer for 'BGSTypedItem<BGSProcedureHeadtrackExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0290 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_2();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_2() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_1429a0290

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

// @f4 0x1429a03c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429a03d0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429a03d0

// @f4 0x1429a03e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429a03f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429a03f0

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

// @f4 0x142b518b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b518c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b518c0

// @f4 0x142b518c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b518d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b518d0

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

// @f4 0x142b518f0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142b51900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142b51900

// @f4 0x142b51900
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureHeadtrackParamTypes>::ProcedureTypeName''
namespace f4m_142b51910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_4() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142b51910

// @f4 0x142b51910
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142b51920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142b51920

// @f4 0x142b51920
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureHeadtrackExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142b51930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_13() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142b51930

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

// @f4 0x142b519c0
// `BGSPackageDataTypeCheck<BGSPackageDataBool,BGSPackageDataBool>::QInstanceS'::`2'::`dynamic atexit destructor for 'Instance''
namespace f4m_142b519d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49858;
extern void* DAT_1458cd1b8;

void QInstanceS_2_destroy_Instance_4()
{
    DAT_1458cd1b8 = &DAT_142c49858;
}
}   // namespace f4m_142b519d0

// @f4 0x142b519d0
// `BGSPackageDataTypeCheck<BGSPackageDataFloat,BGSPackageDataFloat>::QInstanceS'::`2'::`dynamic atexit destructor for 'Instance''
namespace f4m_142b519e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49858;
extern void* DAT_1458cd1c8;

void QInstanceS_2_destroy_Instance_5()
{
    DAT_1458cd1c8 = &DAT_142c49858;
}
}   // namespace f4m_142b519e0

// @f4 0x142b519e0
// `BGSPackageDataTypeCheck<IAITarget,BGSPackageDataRef>::QInstanceS'::`2'::`dynamic atexit destructor for 'Instance''
namespace f4m_142b519f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49858;
extern void* DAT_1458cd1a8;

void QInstanceS_2_destroy_Instance_6()
{
    DAT_1458cd1a8 = &DAT_142c49858;
}
}   // namespace f4m_142b519f0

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

// @f4 0x142b51a00
// `BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedure>,256,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142b51a10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd1e8;
void BSTScatterTableBase_dtor(void *object);

void QInstance_10_destroy_instance() { BSTScatterTableBase_dtor(&DAT_1458cd1e8); }
}   // namespace f4m_142b51a10

// @f4 0x142b51a10
// `IAITarget::QTypeS'::`2'::`dynamic atexit destructor for 'str''
namespace f4m_142b51a20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd188;
void BSFixedString_dtor(void *object);

void QTypeS_2_destroy_str_2() { BSFixedString_dtor(&DAT_1458cd188); }
}   // namespace f4m_142b51a20
