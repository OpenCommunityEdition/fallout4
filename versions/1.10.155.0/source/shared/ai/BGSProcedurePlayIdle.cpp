#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>
#include "TESForm.h"
#include <stdint.h>
#include <utility>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x140012980
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140012980 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140012980

// @f4 0x1400129a0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1400129a0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct Node
{
    void* first;
};

struct Holder
{
    Node* m_node;
    void** m_slot;

    bool lambda_3763db3e_op_call(Node* other);
};

bool Holder::lambda_3763db3e_op_call(Node* other)
{
    void* f = reinterpret_cast<void*>(BSTSmartPointerPrivate_IfHelperDummy);
    void* a = m_node->first == nullptr ? nullptr : f;
    void* b = other->first == nullptr ? nullptr : f;
    if (b == a)
        *m_slot = other;
    return *m_slot == nullptr;
}
}   // namespace f4m_1400129a0

// @f4 0x1400129e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1400129e0 {
// Four-byte value wrapper.
struct Value32 {
    uint32_t value;

    Value32& lambda_3917b636_ctor(const Value32& other);
};

// Copies the value from another wrapper and returns this one.
Value32& Value32::lambda_3917b636_ctor(const Value32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1400129e0

// @f4 0x1400129f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400129f0 {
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
}   // namespace f4m_1400129f0

// @f4 0x140012a40
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140012a40 {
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
}   // namespace f4m_140012a40

// @f4 0x140012a90
// BGSProcedurePlayIdle::GetNumParamsExpected   bgsprocedureplayidle.cpp:69
namespace f4m_140012a90 {
// BGSProcedurePlayIdle_GetNumParamsExpected: virtual function slot 17 of BGSProcedurePlayIdle; answers with a constant.

int BGSProcedurePlayIdle_GetNumParamsExpected()
{
    return 1;
}
}   // namespace f4m_140012a90

// @f4 0x140012aa0
// BGSProcedurePlayIdle::InitExecState   bgsprocedureplayidle.cpp:87
namespace f4m_140012aa0 {
// Does nothing (an empty override or callback).
void BGSProcedurePlayIdle_InitExecState()
{
}
}   // namespace f4m_140012aa0

// @f4 0x140012ab0
// BGSProcedurePlayIdle::InitActorLocation   bgsprocedureplayidle.cpp:95
namespace f4m_140012ab0 {
// Does nothing (an empty override or callback).
void BGSProcedurePlayIdle_InitActorLocation()
{
}
}   // namespace f4m_140012ab0

// @f4 0x140012ac0
// BGSProcedurePlayIdle::Process   bgsprocedureplayidle.cpp:106
namespace f4m_140012ac0 {
struct Entry {
    char pad[0x300];
    void* f300;
};

struct Out {
    char pad[0x10];
    uint32_t f10;
};

void* TESObjectREFR_GetHandle(void*, void*);
uint32_t Actor_GetProcessLevel(Entry*);
void BGSProcedurePlayIdle_ProcessHigh(void*, void*);

void BGSProcedurePlayIdle_Process(void* a0, void** a1)
{
    void* p0 = a1[0];
    Out* o = (Out*)a1[1];
    Entry* e = *(Entry**)p0;
    char tmp[8];
    void* r = TESObjectREFR_GetHandle(e, tmp);
    o->f10 = *(uint32_t*)r;
    if (e->f300 && Actor_GetProcessLevel(e) <= 1)
        BGSProcedurePlayIdle_ProcessHigh(a0, a1);
}
}   // namespace f4m_140012ac0

// @f4 0x140012b40
// BGSProcedurePlayIdle::InitSDM   bgsprocedureplayidle.cpp:75
namespace f4m_140012b40 {
class BGSProcedurePlayIdle; // src: RTTI
class IProcedure;           // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>     ProcedurePlayIdleCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedurePlayIdle_f;
extern "C" uint32_t      DAT_1458cea78;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedurePlayIdle();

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

void RegisterProcedurePlayIdleFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "PlayIdle" );

    if ( ( DAT_1458cea78 & 1 ) == 0 )
    {
        DAT_1458cea78 |= 1;
        void* self = new ( &autoRegBGSProcedurePlayIdle_f )
            AutoRegisterFactory<ProcedurePlayIdleCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedurePlayIdle_f ) AutoRegisterCreator<BGSProcedurePlayIdle, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedurePlayIdle );
    }
}
}   // namespace f4m_140012b40

// @f4 0x140013170
// BGSProcedurePlayIdleExecState::BGSProcedurePlayIdleExecState   bgsprocedureplayidle.cpp:281
namespace f4m_140013170 {
// BGSProcedurePlayIdleExecState constructor  // src: PDB 1.10.155

struct BGSProcedurePlayIdleExecState {
    void* _vftable;
    void* _vftable_eventSink;
    int hActorRef_iBits;
    const void* pCurrentIdle;
    unsigned int uiIdlesPlayed;
};

extern const unsigned char DAT_142c4a208[];
extern const unsigned char DAT_142c4a258[];
extern void TESObjectREFR_Events_RegisterForPickNewIdleEvent(void* aSink);

BGSProcedurePlayIdleExecState* __fastcall BGSProcedurePlayIdleExecState_ctor(BGSProcedurePlayIdleExecState* aThis)
{
    void** pEventSink = &aThis->_vftable_eventSink;
    aThis->_vftable = (void*)DAT_142c4a208;
    *pEventSink = (void*)DAT_142c4a258;
    aThis->hActorRef_iBits = 0;
    aThis->pCurrentIdle = nullptr;
    aThis->uiIdlesPlayed = 0;
    TESObjectREFR_Events_RegisterForPickNewIdleEvent(pEventSink);
    return aThis;
}
}   // namespace f4m_140013170

// @f4 0x1400131c0
// BGSProcedurePlayIdleExecState::~BGSProcedurePlayIdleExecState   bgsprocedureplayidle.cpp:306
namespace f4m_1400131c0 {
extern "C" {
extern uint8_t DAT_142c4a208;
extern uint8_t DAT_142c4a258;
extern uint8_t DAT_142c4a1e8;
extern uint8_t DAT_142c49808;
void TESObjectREFR_Events_UnregisterForPickNewIdleEvent(void* sink);
}

void FUN_140438370_placeholder();

void BGSProcedurePlayIdleExecState_dtor(void** self)
{
    self[0] = &DAT_142c4a208;
    self[1] = &DAT_142c4a258;
    TESObjectREFR_Events_UnregisterForPickNewIdleEvent(self + 1);
    self[1] = &DAT_142c4a1e8;
    self[0] = &DAT_142c49808;
}
}   // namespace f4m_1400131c0

// @f4 0x140013220
// BGSProcedurePlayIdleExecState::CleanUp   bgsprocedureplayidle.cpp:289
namespace f4m_140013220 {
extern "C" void AIProcess_StopCurrentIdle(void* p, void* inner, int zero, bool one);

struct Outer
{
    void* data;
};

struct Inner
{
    uint8_t pad[0x300];
    void* obj;
};

class Caller
{
public:
    void BGSProcedurePlayIdleExecState_CleanUp(Outer* arg2);
};

void Caller::BGSProcedurePlayIdleExecState_CleanUp(Outer* arg2)
{
    Inner* inner = reinterpret_cast<Inner*>(arg2->data);
    void* p = inner->obj;
    if (!p)
        return;
    AIProcess_StopCurrentIdle(p, inner, 0, true);
}
}   // namespace f4m_140013220

// @f4 0x140013250
// BGSProcedurePlayIdleExecState::RecycleChildren   bgsprocedureplayidle.cpp:332
namespace f4m_140013250 {
// Does nothing (an empty override or callback).
void BGSProcedurePlayIdleExecState_RecycleChildren()
{
}
}   // namespace f4m_140013250

// @f4 0x140013260
// BGSProcedurePlayIdleExecState::ProcessEvent   bgsprocedureplayidle.cpp:316
namespace f4m_140013260 {
// BGSProcedurePlayIdleExecState::ProcessEvent  // src: PDB 1.10.155

struct TESObjectREFR;
struct TESIdleForm;

struct NiPointerTESObjectREFR {
    TESObjectREFR* m_pObject;
};

struct TESPickNewIdleEvent {
    NiPointerTESObjectREFR spSubject;
};

struct NiRefObject {
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct TESObjectREFRRefObject {
    char pad[0x20];
    NiRefObject handleRefObject;
};

struct BGSProcedurePlayIdleExecState {
    void* m_vtable;
    unsigned int hActorRefBits;
    unsigned int m_pad0;
    TESIdleForm* pCurrentIdle;
    unsigned int uiIdlesPlayed;
    unsigned int m_pad1;

    __int64 BGSProcedurePlayIdleExecState_ProcessEvent(const TESPickNewIdleEvent* arEvt, void* formal);
};

void BSPointerHandleManagerInterface_GetSmartPointer(unsigned int* handle, NiPointerTESObjectREFR* out);

__int64 BGSProcedurePlayIdleExecState::BGSProcedurePlayIdleExecState_ProcessEvent(const TESPickNewIdleEvent* arEvt, void* formal)
{
    NiPointerTESObjectREFR spactor;
    spactor.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&hActorRefBits, &spactor);
    TESObjectREFR* actor = spactor.m_pObject;
    if (actor != nullptr)
    {
        if (actor == arEvt->spSubject.m_pObject)
        {
            ++uiIdlesPlayed;
            pCurrentIdle = nullptr;
        }
        NiRefObject* refObject = &((TESObjectREFRRefObject*)actor)->handleRefObject;
        if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3FF) == 0)
            refObject->DeleteThis();
    }
    return 0;
}
}   // namespace f4m_140013260

// @f4 0x140013370
// BGSProcedurePlayIdleExecState::LoadGame   bgsprocedureplayidle.cpp:263
namespace f4m_140013370 {
// src: RTTI
class TESIdleForm : public TESForm
{
public:
    virtual ~TESIdleForm();
};

struct Reader;

void BGSLoadGameBuffer_LoadFormID(Reader* reader, uint64_t* destination);
void BGSLoadGameBuffer_LoadFormID_2(Reader* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

static inline TESForm* ReadForm_140013370(Reader* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID_2(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

struct IdleLoadData_140013370
{
    uint64_t unk00;            
    uint64_t unk08;            
    uint64_t unk10;            
    TESIdleForm* idle;         
    uint32_t unk20;            
};

void BGSProcedurePlayIdleExecState_LoadGame(IdleLoadData_140013370* data, Reader* reader)
{
    BGSLoadGameBuffer_LoadFormID(reader, &data->unk10);
    data->idle = dynamic_cast<TESIdleForm*>(ReadForm_140013370(reader));
    return BGSLoadGameBuffer_LoadFormID_2(reader, &data->unk20);
}
}   // namespace f4m_140013370

// @f4 0x1400133f0
// BGSProcedurePlayIdleExecState::InitLoadGame   bgsprocedureplayidle.cpp:272
namespace f4m_1400133f0 {
// Does nothing (an empty override or callback).
void BGSProcedurePlayIdleExecState_InitLoadGame()
{
}
}   // namespace f4m_1400133f0

// @f4 0x140013400
// <lambda_45e52a223c55d0bf7388bfcf758bfb85>::<lambda_45e52a223c55d0bf7388bfcf758bfb85>   aiprocess.h:1380
namespace f4m_140013400 {
void* lambda_45e52a22_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140013400

// @f4 0x140013410
// <lambda_45e52a223c55d0bf7388bfcf758bfb85>::operator()   aiprocess.h:1380
namespace f4m_140013410 {
void BSTArray_Add(void*);

int lambda_45e52a22_op_call(void** p)
{
    BSTArray_Add(*p);
    return 1;
}
}   // namespace f4m_140013410

// @f4 0x140013440
// <lambda_89704493e0614bf2418da2f9712aadd9>::operator()   aiprocess.h:1395
namespace f4m_140013440 {
void BSTArray_Add_2(void*);

int lambda_89704493_op_call(void** p)
{
    BSTArray_Add_2(*p);
    return 1;
}
}   // namespace f4m_140013440

// @f4 0x140013490
// UnitTestBGSProcedurePlayIdle   bgsprocedureplayidle.cpp:339
namespace f4m_140013490 {
struct BSFixedString_140013490 {
    const char* data;
};

struct _Obj_140013490 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_140013490 {
    void** vtbl;
    _Obj_140013490* GetObj() {
        typedef _Obj_140013490* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_140013490 {
    const char* key;
    _Val_140013490* val;
    _Entry_140013490* next;
};

extern "C" {
    extern BSFixedString_140013490 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_140013490 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_140013490* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_140013490* entries;

    _Entry_140013490* Find(uint32_t h, const BSFixedString_140013490& key) {
        _Entry_140013490* res = 0;
        if (entries) {
            _Entry_140013490* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_140013490* BSTSingletonImplicit_QInstance();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_140013490() {
    _Table_140013490* tbl = BSTSingletonImplicit_QInstance();
    const BSFixedString_140013490& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_140013490* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_140013490* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_140013490

// @f4 0x140013550
// <lambda_68dd891beb85eedab59720ccf7378c42>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140013550 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_68dd891b_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140013550

// @f4 0x1400135d0
// <lambda_ea5d295053978ed09eb2dcb2383f0580>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400135d0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ea5d2950_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400135d0

// @f4 0x140013680
// <lambda_e169c451f4f5a21c00fedb224ce36b25>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140013680 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e169c451_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140013680

// @f4 0x1400136d0
// <lambda_e169c451f4f5a21c00fedb224ce36b25>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1400136d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e169c451(ManagedObject* const& object)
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
}   // namespace f4m_1400136d0

// @f4 0x140013750
// <lambda_efb08c9ada976dbc71596da9122fa9b2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140013750 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_efb08c9a_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140013750

// @f4 0x140013770
// <lambda_efb08c9ada976dbc71596da9122fa9b2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140013770 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_efb08c9a(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140013770

// @f4 0x1400137c0
// <lambda_f2020ac51cf92945fffa10fa8211b1c9>::operator()   aiprocess.h:1441
namespace f4m_1400137c0 {
class TESForm;
class FormEntryArray;

struct FormEntry1400137c0 {
    TESForm* form;
};

struct FormTypeCollector1400137c0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry1400137c0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1400137c0(FormTypeCollector1400137c0* collector, const FormEntry1400137c0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1400137c0

// @f4 0x140013800
// <lambda_40ae34ec0ce96ad60aba432c81fe0080>::operator()   aiprocess.h:1453
namespace f4m_140013800 {
void BSTArray_Add_2(void* apArg1);

int lambda_40ae34ec_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140013800

// @f4 0x140013840
// <lambda_113615795fd14927165b7ac1d66adf61>::operator()   aiprocess.h:1441
namespace f4m_140013840 {
extern "C" void BSTArray_Add_2(void*, void*, uint8_t, void*);
struct C { void* f0; void* f8; };
int lambda_11361579_op_call(C* self, void** ppB)
{
    uint8_t x = *(uint8_t*)self->f0;
    uint8_t* b = (uint8_t*)*ppB;
    if (b[0x1a] == x) {
        void* p = **(void***)self->f8;
        BSTArray_Add_2(p, ppB, x, b);
    }
    return 1;
}
}   // namespace f4m_140013840

// @f4 0x140013900
// BGSLoadGameBuffer::LoadFormID<TESIdleForm const >   bgsloadgamebuffer.h:123
namespace f4m_140013900 {
extern "C" bool BGSLoadGameBuffer_LoadFormID_2(void*, uint32_t*);
class TESIdleForm : public TESForm { public: virtual ~TESIdleForm() {} };
extern "C" TESForm* TESForm_GetFormByNumericID(uint32_t);
bool BGSLoadGameBuffer_LoadFormID_3(void* self, TESIdleForm** out)
{
    uint32_t v = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID_2(self, &v);
    TESForm* form = TESForm_GetFormByNumericID(v);
    *out = dynamic_cast<TESIdleForm*>(form);
    return ok;
}
}   // namespace f4m_140013900

// @f4 0x140013960
// Shuffle<unsigned int,BSScrapArrayAllocator>   bstarrayalg.inl:471
namespace f4m_140013960 {
namespace BSRandom {
    uint32_t UnsignedInt(uint32_t max);
}

struct Array18 {
    uint64_t pad00;
    uint32_t* data;
    uint64_t pad10;
    uint32_t size;
};

extern "C" void Shuffle_f(Array18* self) {
    if (self->size > 1) {
        for (uint32_t i = self->size - 1; i > 0; --i) {
            uint32_t j = BSRandom::UnsignedInt(i + 1);
            uint32_t* a = &self->data[i];
            uint32_t* b = &self->data[j];
            uint32_t tmp = *a;
            *a = *b;
            *b = tmp;
        }
    }
}
}   // namespace f4m_140013960

// @f4 0x1400139c0
// AutoRegisterCreator<BGSProcedurePlayIdle,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedurePlayIdle,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1400139c0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c4a330;
// vtable of AutoRegisterCreator<BGSProcedurePlayIdle, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c4a350;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedurePlayIdle, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedure
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedurePlayIdle(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c4a330;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    *creator = &DAT_142c4a350;
    return creator;
}
}   // namespace f4m_1400139c0

// @f4 0x140013a10
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdle,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdle,IProcedure>,B   bstfactory.h:205
namespace f4m_140013a10 {
class BSFixedString;
struct ProcedureFactoryTable;

struct PlayIdleFactory
{
    const void* dispatch;
};

struct ProcedureFactoryManager
{
    void* dispatch;

    ProcedureFactoryTable* Table()
    {
        return reinterpret_cast<ProcedureFactoryTable*>(this + 1);
    }
};

extern const uint8_t DAT_142c4a330[];

ProcedureFactoryManager* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(ProcedureFactoryTable* registry, const BSFixedString& name,
    PlayIdleFactory* const* factory);

PlayIdleFactory* AutoRegisterFactory_ctor(PlayIdleFactory* factory, const BSFixedString& name)
{
    factory->dispatch = DAT_142c4a330;
    PlayIdleFactory* entry = factory;
    ProcedureFactoryManager* manager = BSTSingletonImplicit_QInstance();
    BSTScatterTableBase_SetAtImpl(manager->Table(), name, &entry);
    return factory;
}
}   // namespace f4m_140013a10

// @f4 0x140013a70
// BGSProcedureTyped<BGSProcedureBase,&kProcedurePlayIdleParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedurePlayIdleParamTypes>
namespace f4m_140013a70 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedurePlayIdleParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_140013a70 {
    ParamArray_140013a70()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_140013a70();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_140013a70 {
    ParamList_140013a70() { flag = false; }

    ParamArray_140013a70 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_140013a70  params;  // 08
    uint32_t             unk28;   // 28
    uint64_t             unk30;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>::BGSProcedureTyped();
}   // namespace f4m_140013a70

// @f4 0x140013ad0
// BSScrapArray<unsigned int>::BSScrapArray<unsigned int>   bsscraparray.inl:48
namespace f4m_140013ad0 {
void BSTArray_ctor(void* object);

void* BSScrapArray_ctor(void* object)
{
    BSTArray_ctor(object);
    return object;
}
}   // namespace f4m_140013ad0

// @f4 0x140013af0
// BSTArray<unsigned int,BSScrapArrayAllocator>::BSTArray<unsigned int,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_140013af0 {
struct ScrapUInt32Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

extern "C" {
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base,
                   BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t itemSize);
}

ScrapUInt32Array* BSTArray_ctor(ScrapUInt32Array* self,
                               uint32_t capacity, uint32_t size)
{
    self->allocator.heap = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);

    self->base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&self->allocator);
    if (BSTArrayBase_InitialReserve(&self->base, allocator,
                     capacity > size ? capacity : size, sizeof(uint32_t)) && size) {
        self->base.size = size;
    }

    return self;
}
}   // namespace f4m_140013af0

// @f4 0x140013bc0
// ActionOutput::ActionOutput   bgsactiondata.h:121
namespace f4m_140013bc0 {
extern "C" void BSFixedString_ctor_2(void *obj);

// src: reasoned name - constructs the two leading sub-objects and zeroes the trailing count/pointer fields.
struct ObjStub
{
    void *member0;
    void *member8;
    unsigned int field10;
    void *field18;
    void *field20;
    unsigned int field28;

    void *InitializeMembers();
};

void *ObjStub::InitializeMembers()
{
    BSFixedString_ctor_2(this);
    BSFixedString_ctor_2(&this->member8);
    this->field10 = 0;
    this->field18 = 0;
    this->field20 = 0;
    this->field28 = 0;
    return this;
}
}   // namespace f4m_140013bc0

// @f4 0x140013ce0
// BGSProcedurePlayIdle::BGSProcedurePlayIdle   bgsprocedureplayidle.h:55
namespace f4m_140013ce0 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedurePlayIdle)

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
class BGSProcedurePlayIdle : public BGSProcedureBase
{
public:
    BGSProcedurePlayIdle();
};

BGSProcedurePlayIdle::BGSProcedurePlayIdle()
{
}
}   // namespace f4m_140013ce0

// @f4 0x140013d50
// TESActionData::TESActionData   tesactiondata.h:27
namespace f4m_140013d50 {
// addr: 0x140013d50
// src: reasoned constructor sequence with a staged subobject address

struct Sub_140013d50 { uint64_t data; };

struct TESActionData_140013d50 {
    void* vtable;
    uint64_t f08, f10, f18, f20;
    Sub_140013d50 sub28;
    Sub_140013d50 sub30;
    int f38;
    void* f40;
    void* f48;
    int f50;
    int f54;
    int f58;
};

extern void ActionInput_ctor(void*, void*, void*, void*, void*, int);
extern void BSFixedString_ctor_2(void*);
extern void* DAT_142c4a2a8[];

TESActionData_140013d50* TESActionData_ctor(TESActionData_140013d50* self, void* a, void* b, void* c, void* d, int e) {
    void* arr[1];
    arr[0] = (void*)((char*)self + 0x28);
    ActionInput_ctor(self, a, b, c, d, e);
    BSFixedString_ctor_2(arr[0]);
    BSFixedString_ctor_2(&self->sub30);
    self->f38 = 0;
    self->f40 = 0;
    self->f48 = 0;
    self->f50 = 0;
    self->f58 = 0;
    self->vtable = DAT_142c4a2a8;
    return self;
}
}   // namespace f4m_140013d50

// @f4 0x140013e10
// BSScrapArray<unsigned int>::~BSScrapArray<unsigned int>
namespace f4m_140013e10 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<uint, BSScrapArrayAllocator>
struct UintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void UintArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140013e10

// @f4 0x140013e40
// BSTArray<unsigned int,BSScrapArrayAllocator>::~BSTArray<unsigned int,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140013e40 {
struct Holder
{
    uint8_t unknown000[0x8];
    void* resource;
    uint8_t unknown010[0x8];
    uint32_t value;
};

void BSScrapArrayAllocator_Deallocate(Holder* holder);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_dtor(Holder* holder)
{
    if (holder->resource != NULL)
    {
        BSScrapArrayAllocator_Deallocate(holder);
        holder->value = 0;
    }
    BSTArrayBase_dtor(&holder->value);
}
}   // namespace f4m_140013e40

// @f4 0x140013eb0
// ActionOutput::~ActionOutput
namespace f4m_140013eb0 {
void BSFixedString_dtor(void* object);

struct Object
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

void ActionOutput_dtor(Object* object)
{
    BSFixedString_dtor(&object->unknown008);
    BSFixedString_dtor(object);
}
}   // namespace f4m_140013eb0

// @f4 0x140013f30
// TESActionData::~TESActionData
namespace f4m_140013f30 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString() throw();

    unsigned char m_pad_0000[8];
};

class ActionInput
{
public:
    virtual ~ActionInput();

    unsigned char m_pad_0008[0x20];                         // +0x08
};

class ActionOutput
{
public:
    BSFixedString m_first;                                  // +0x00
    BSFixedString m_second;                                 // +0x08
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    virtual ~BGSActionData()
    {
    }

    unsigned char m_pad_0038[0x58 - 0x38];                  // +0x38
    unsigned int uiFlags;                                   // +0x58
};

namespace TESActionData_dtor
{
// src: PC_PDB_2019 0x140013f30
class TESActionData : public BGSActionData
{
public:
    ~TESActionData();
};

TESActionData::~TESActionData()
{
}
}
}   // namespace f4m_140013f30

// @f4 0x140013fd0
// AutoRegisterCreator<BGSProcedurePlayIdle,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_140013fd0 {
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
//   AutoRegisterCreator<BGSProcedurePlayIdle, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedurePlayIdle_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_140013fd0

// @f4 0x140014020
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdle,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_140014020 {
class IProcedure;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedurePlayIdle_IProcedure_ScalarDeletingDestructor(IBSTCreator<IProcedure>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140014020

// @f4 0x140014070
// BGSPackageDataTypeCheck<BGSPackageDataTargetSelector,BGSPackageDataTargetSelector>::`scalar deleting destructor'
namespace f4m_140014070 {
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
}   // namespace f4m_140014070

// @f4 0x1400140c0
// BGSProcedureTyped<BGSProcedureBase,&kProcedurePlayIdleParamTypes>::`scalar deleting destructor'
namespace f4m_1400140c0 {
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
}   // namespace f4m_1400140c0

// @f4 0x140014120
// BGSTypedItem<BGSProcedurePlayIdleExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_140014120 {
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
}   // namespace f4m_140014120

// @f4 0x140014170
// BSTDerivedCreator<BGSProcedurePlayIdle,IProcedure>::`scalar deleting destructor'
namespace f4m_140014170 {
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

// src: RTTI (BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedurePlayIdle_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_140014170

// @f4 0x1400141c0
// BSTEventSink<TESPickNewIdleEvent>::`scalar deleting destructor'
namespace f4m_1400141c0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4a1e8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4a1e8;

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
}   // namespace f4m_1400141c0

// @f4 0x140014290
// BGSProcedurePlayIdle::`scalar deleting destructor'
namespace f4m_140014290 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedurePlayIdle, vtable slot 0 is its scalar deleting destructor)
class BGSProcedurePlayIdle
{
public:
	virtual ~BGSProcedurePlayIdle() { BGSProcedureBase_dtor(this); }

	void* BGSProcedurePlayIdle_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedurePlayIdle::BGSProcedurePlayIdle_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedurePlayIdle::~BGSProcedurePlayIdle();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140014290

// @f4 0x1400142f0
// BGSProcedurePlayIdleExecState::`scalar deleting destructor'
namespace f4m_1400142f0 {
// src: RTTI vtables ??_7BGSProcedurePlayIdleExecState@@6B@, ??_7?$BSTEventSink@UTESPickNewIdleEvent@@@@6B@, ??_7IProcedureTreeExecState@@6B@
class BGSProcedurePlayIdleExecState { public: virtual void f() {} };
struct TESPickNewIdleEvent {};
template<class T> class BSTEventSink { public: virtual void g() {} };
class IProcedureTreeExecState { public: virtual void h() {} };
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
extern char DAT_142c4a258;
void TESObjectREFR_Events_UnregisterForPickNewIdleEvent(void* a);

void* BGSProcedurePlayIdleExecState_scalar_deleting_destructor(void* self, uint32_t flags)
{
    ((BGSProcedurePlayIdleExecState*)self)->BGSProcedurePlayIdleExecState::BGSProcedurePlayIdleExecState();
    *(void**)((char*)self + 8) = &DAT_142c4a258;
    TESObjectREFR_Events_UnregisterForPickNewIdleEvent((char*)self + 8);
    ((BSTEventSink<TESPickNewIdleEvent>*)((char*)self + 8))->BSTEventSink::BSTEventSink();
    ((IProcedureTreeExecState*)self)->IProcedureTreeExecState::IProcedureTreeExecState();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400142f0

// @f4 0x140014410
// BSTArray<unsigned int,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140014410 {
struct Object
{
    uint8_t unknown000[0x8];
    void* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);

void BSTArray_Clear(Object* object, bool release)
{
    if (object->data != NULL)
    {
        if (release)
        {
            BSScrapArrayAllocator_Deallocate(object);
        }
        object->count = 0;
    }
}
}   // namespace f4m_140014410

// @f4 0x140014450
// ActionOutput::CopyTo   bgsactiondata.h:130
namespace f4m_140014450 {
class C {
public:
    void* f0;
    void* f8;
    int f10;
    char pad14[4];
    void* f18;
    char pad20[8];
    int f28;
};
void BSFixedString_op_assign_2(void* a, void* b);

void ActionOutput_CopyTo(C* src, C* dst)
{
    BSFixedString_op_assign_2(dst, src);
    dst->f10 = src->f10;
    int t = src->f28;
    dst->f18 = src->f18;
    dst->f28 = t;
}
}   // namespace f4m_140014450

// @f4 0x140014490
// BGSActionData::CopyTo   bgsactiondata.h:172
namespace f4m_140014490 {
class TESObjectREFR;
class BGSAction;
class TESIdleForm;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer { T* object; };
namespace BSStringPool { struct Entry; }

class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& source);

private:
    BSStringPool::Entry* entry;
};

class ActionInput {
public:
    virtual ~ActionInput();

protected:
    void CopyTo(ActionInput& result) const;

private:
    enum ACTIONPRIORITY : unsigned int;
    struct Data { unsigned int value; };

    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> ref;
    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> targetRef;
    BGSAction* action;
    ACTIONPRIORITY priority;
    Data data;
};

class ActionOutput {
public:
    void CopyTo(ActionOutput& result) const
    {
        result.animEvent = animEvent;
        result.sequenceType = sequenceType;
        const unsigned int index = sequenceIndex;
        result.idleSequence = idleSequence;
        result.sequenceIndex = index;
    }

private:
    enum SequenceType : int;
    BSFixedString animEvent;
    BSFixedString targetAnimEvent;
    SequenceType sequenceType;
    TESIdleForm* idleSequence;
    TESIdleForm* selectedIdle;
    unsigned int sequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput {
public:
    void CopyTo(BGSActionData& result) const;
};

// src: PC_PDB_2019 0x140014490
void BGSActionData::CopyTo(BGSActionData& result) const
{
    ActionInput::CopyTo(result);
    ActionOutput::CopyTo(result);
}
}   // namespace f4m_140014490

// @f4 0x140014630
// BSTDerivedCreator<BGSProcedurePlayIdle,IProcedure>::Destroy   bstcreatefactory.h:111
namespace f4m_140014630 {
class BGSProcedurePlayIdle;

class IProcedure {
public:
    virtual ~IProcedure();
};

template <class Derived, class Base>
struct BSTDerivedCreator;

template <>
struct BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure> {
    virtual ~BSTDerivedCreator();
    virtual BGSProcedurePlayIdle* Create();
    virtual void Destroy(IProcedure* object);
};

// src: RTTI identifies the creator specialization. Destroy is named for the virtual deletion.
void BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>::Destroy(IProcedure* object)
{
    delete object;
}
}   // namespace f4m_140014630

// @f4 0x140014650
// BSTArray<unsigned int,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140014650 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140014650

// @f4 0x140014660
// BGSActionData::DoIt   bgsactiondata.h:163
namespace f4m_140014660 {
// Always false (a trivial override).
bool BGSActionData_DoIt()
{
    return false;
}
}   // namespace f4m_140014660

// @f4 0x140014670
// ActionInput::GetActionQueue   bgsactiondata.h:65
namespace f4m_140014670 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int ActionInput_GetActionQueue();
};

int BGSActionData::ActionInput_GetActionQueue() {
    return 0;
}
}   // namespace f4m_140014670

// @f4 0x140014680
// ActionInput::GetActorState   bgsactiondata.h:64
namespace f4m_140014680 {
// BGSActionData virtual slot 1: stub that returns zero.
int ActionInput_GetActorState()
{
    return 0;
}
}   // namespace f4m_140014680

// @f4 0x140014690
// ActionInput::GetAnimationSequencer   bgsactiondata.h:66
namespace f4m_140014690 {
// BGSActionData virtual slot 3: stub that returns zero.
int ActionInput_GetAnimationSequencer()
{
    return 0;
}
}   // namespace f4m_140014690

// @f4 0x1400146a0
// NiTFlags<unsigned int,Actor>::GetBit   niflags.h:48
namespace f4m_1400146a0 {
// NiTFlags_GetBit: true if any mask bit is set in the flags dword.
// src: reasoned â€” test/setne pair is a bool bit test.
bool NiTFlags_GetBit(int* self, int mask) { return (*self & mask) != 0; }
}   // namespace f4m_1400146a0

// @f4 0x1400146b0
// Actor::GetBit   actor.h:568
namespace f4m_1400146b0 {
struct Record_1400146b0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7c;
    unsigned int unk80;
    unsigned int unk84;
    unsigned int unk88;
    unsigned int unk8c;
    unsigned int unk90;
    unsigned int unk94;
    unsigned int unk98;
    unsigned int unk9c;
    unsigned int unka0;
    unsigned int unka4;
    unsigned int unka8;
    unsigned int unkac;
    unsigned int unkb0;
    unsigned int unkb4;
    unsigned int unkb8;
    unsigned int unkbc;
    unsigned int unkc0;
    unsigned int unkc4;
    unsigned int unkc8;
    unsigned int unkcc;
    unsigned int unkd0;
    unsigned int unkd4;
    unsigned int unkd8;
    unsigned int unkdc;
    unsigned int unke0;
    unsigned int unke4;
    unsigned int unke8;
    unsigned int unkec;
    unsigned int unkf0;
    unsigned int unkf4;
    unsigned int unkf8;
    unsigned int unkfc;
    unsigned int unk100;
    unsigned int unk104;
    unsigned int unk108;
    unsigned int unk10c;
    unsigned int unk110;
    unsigned int unk114;
    unsigned int unk118;
    unsigned int unk11c;
    unsigned int unk120;
    unsigned int unk124;
    unsigned int unk128;
    unsigned int unk12c;
    unsigned int unk130;
    unsigned int unk134;
    unsigned int unk138;
    unsigned int unk13c;
    unsigned int unk140;
    unsigned int unk144;
    unsigned int unk148;
    unsigned int unk14c;
    unsigned int unk150;
    unsigned int unk154;
    unsigned int unk158;
    unsigned int unk15c;
    unsigned int unk160;
    unsigned int unk164;
    unsigned int unk168;
    unsigned int unk16c;
    unsigned int unk170;
    unsigned int unk174;
    unsigned int unk178;
    unsigned int unk17c;
    unsigned int unk180;
    unsigned int unk184;
    unsigned int unk188;
    unsigned int unk18c;
    unsigned int unk190;
    unsigned int unk194;
    unsigned int unk198;
    unsigned int unk19c;
    unsigned int unk1a0;
    unsigned int unk1a4;
    unsigned int unk1a8;
    unsigned int unk1ac;
    unsigned int unk1b0;
    unsigned int unk1b4;
    unsigned int unk1b8;
    unsigned int unk1bc;
    unsigned int unk1c0;
    unsigned int unk1c4;
    unsigned int unk1c8;
    unsigned int unk1cc;
    unsigned int unk1d0;
    unsigned int unk1d4;
    unsigned int unk1d8;
    unsigned int unk1dc;
    unsigned int unk1e0;
    unsigned int unk1e4;
    unsigned int unk1e8;
    unsigned int unk1ec;
    unsigned int unk1f0;
    unsigned int unk1f4;
    unsigned int unk1f8;
    unsigned int unk1fc;
    unsigned int unk200;
    unsigned int unk204;
    unsigned int unk208;
    unsigned int unk20c;
    unsigned int unk210;
    unsigned int unk214;
    unsigned int unk218;
    unsigned int unk21c;
    unsigned int unk220;
    unsigned int unk224;
    unsigned int unk228;
    unsigned int unk22c;
    unsigned int unk230;
    unsigned int unk234;
    unsigned int unk238;
    unsigned int unk23c;
    unsigned int unk240;
    unsigned int unk244;
    unsigned int unk248;
    unsigned int unk24c;
    unsigned int unk250;
    unsigned int unk254;
    unsigned int unk258;
    unsigned int unk25c;
    unsigned int unk260;
    unsigned int unk264;
    unsigned int unk268;
    unsigned int unk26c;
    unsigned int unk270;
    unsigned int unk274;
    unsigned int unk278;
    unsigned int unk27c;
    unsigned int unk280;
    unsigned int unk284;
    unsigned int unk288;
    unsigned int unk28c;
    unsigned int unk290;
    unsigned int unk294;
    unsigned int unk298;
    unsigned int unk29c;
    unsigned int unk2a0;
    unsigned int unk2a4;
    unsigned int unk2a8;
    unsigned int unk2ac;
    unsigned int unk2b0;
    unsigned int unk2b4;
    unsigned int unk2b8;
    unsigned int unk2bc;
    unsigned int unk2c0;
    unsigned int unk2c4;
    unsigned int unk2c8;
    unsigned int unk2cc;
    unsigned int unk2d0;
};
bool Actor_GetBit(const Record_1400146b0* record, unsigned int mask)
{
    return (record->unk2d0 & mask) != 0;
}
}   // namespace f4m_1400146b0

// @f4 0x1400146c0
// BGSPackageDataTypeCheck<BGSPackageDataTargetSelector,BGSPackageDataTargetSelector>::GetDefaultTypeName   ipackagedata.h:148
namespace f4m_1400146c0 {
// Shared type-check object for target-selector package data.
extern uint8_t kPackageDataTargetSelectorTypeName_f[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataTargetSelector,1>, virtual function slot 2)
struct BGSPackageDataTypeCheckTargetSelector {
    virtual void* BGSPackageDataTypeCheck_GetDefaultTypeName();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckTargetSelector::BGSPackageDataTypeCheck_GetDefaultTypeName()
{
    return kPackageDataTargetSelectorTypeName_f;
}
}   // namespace f4m_1400146c0

// @f4 0x1400146d0
// BGSProcedureTyped<BGSProcedureBase,&kProcedurePlayIdleParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1400146d0 {
struct ByteEntry
{
    uint8_t value;
    uint8_t pad[23];
};

extern "C" ByteEntry DAT_1436cbc58[];

class ByteTable
{
public:
    uint8_t BGSProcedureTyped_GetParamRequired(uint32_t index);
};

uint8_t ByteTable::BGSProcedureTyped_GetParamRequired(uint32_t index)
{
    return DAT_1436cbc58[index].value;
}
}   // namespace f4m_1400146d0

// @f4 0x1400146f0
// Actor::GetShouldRotateToTrack   actor.h:757
namespace f4m_1400146f0 {
struct Obj {
    char m_pad_0x0[0x2d0];
    unsigned m_value;
};

unsigned Actor_GetShouldRotateToTrack(Obj* self) { return (self->m_value >> 22) & 1; }
}   // namespace f4m_1400146f0

// @f4 0x140014700
// BGSPackageDataTypeCheck<BGSPackageDataTargetSelector,BGSPackageDataTargetSelector>::GetTypeName   ipackagedata.h:143
namespace f4m_140014700 {
// Shared type-check object for target-selector package data.
extern uint8_t kPackageDataTargetSelectorTypeName_f[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataTargetSelector,1>, virtual function slot 1)
struct BGSPackageDataTypeCheckTargetSelector {
    virtual void* BGSPackageDataTypeCheck_GetTypeName();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckTargetSelector::BGSPackageDataTypeCheck_GetTypeName()
{
    return kPackageDataTargetSelectorTypeName_f;
}
}   // namespace f4m_140014700

// @f4 0x140014710
// NiAVObject::GetWorldRotate   niavobject.inl:327
namespace f4m_140014710 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint8_t unk70;
};

void* NiAVObject_GetWorldRotate(UnkObject* self) {
    return &self->unk70;
}
}   // namespace f4m_140014710

// @f4 0x140014720
// NiAVObject::GetWorldTranslate   niavobject.inl:318
namespace f4m_140014720 {
// Returns the address of the object's field at offset 0xa0.
// src: reasoned name from the returned address offset
unsigned char* NiAVObject_GetWorldTranslate(unsigned char* object)
{
    return object + 0xa0;
}
}   // namespace f4m_140014720

// @f4 0x140014730
// BSTArray<unsigned int,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140014730 {
class BSScrapArrayAllocator {};
void BSTArrayBase_InitialReserve(void* a, void* b, uint32_t c, uint32_t d);

void BSTArray_InitialReserve(void* self, uint32_t n)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f((BSScrapArrayAllocator*)self);
    BSTArrayBase_InitialReserve((char*)self + 0x18, &f, n, 4);
}
}   // namespace f4m_140014730

// @f4 0x140014770
// BSTArray<unsigned int,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_140014770 {
class ScrapHeap;        // src: PDB 1.10.155

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable`  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
bool BSTArrayBase_InitialReserve(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);

// BSTArray<unsigned int, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct UIntScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<unsigned int, BSScrapArrayAllocator>::InitialSetup  // src: PDB 1.10.155
bool BSTArray_InitialSetup(UIntScrapArray* this_, unsigned int aiReserveSize, unsigned int aiInitialSize)
{
    BSTArrayBase* base = &this_->base;
    unsigned int initial = aiInitialSize;
    if (aiReserveSize > aiInitialSize)
        aiInitialSize = aiReserveSize;
    base->size = 0;
    ScrapAllocatorFunctor functor;
    functor.pAllocator = &this_->allocator;
    functor.__vftable = (const void*)DAT_142c49db8;
    bool result = BSTArrayBase_InitialReserve(base, &functor, aiInitialSize, 4);
    if (result && initial != 0)
        base->size = initial;
    return result;
}
}   // namespace f4m_140014770

// @f4 0x140014820
// BGSProcedureTyped<BGSProcedureBase,&kProcedurePlayIdleParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_140014820 {
extern void* kProcedurePlayIdleParamTypes_f[];

void* BGSProcedureTyped_QExpectedParamName(unsigned int, unsigned int index)
{
    return kProcedurePlayIdleParamTypes_f[(uint64_t)index * 3];
}
}   // namespace f4m_140014820

// @f4 0x140014840
// BGSProcedureTyped<BGSProcedureBase,&kProcedurePlayIdleParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_140014840 {
extern void* DAT_1436cbc50[];

void* BGSProcedureTyped_QExpectedParamType(unsigned int, unsigned int index)
{
    return DAT_1436cbc50[(uint64_t)index * 3];
}
}   // namespace f4m_140014840

// @f4 0x140014860
// BGSProcedureTyped<BGSProcedureBase,&kProcedurePlayIdleParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_140014860 {
struct TestObject
{
    virtual void first() = 0;
    virtual void second() = 0;
};

extern TestObject* DAT_1436cbc50[];

void BGSProcedureTyped_QExpectedParamTypeName(unsigned int, unsigned int index)
{
    DAT_1436cbc50[(uint64_t)index * 3]->second();
}
}   // namespace f4m_140014860

// @f4 0x140014880
// BGSPackageDataTypeCheck<BGSPackageDataTargetSelector,BGSPackageDataTargetSelector>::QInstanceS   ipackagedata.h:153
namespace f4m_140014880 {
// src: RTTI vtable ??_7?$BGSPackageDataTypeCheck@VBGSPackageDataTargetSelector@@V1@@@6B@
class BGSPackageDataTargetSelector {};
template<class A, class B> class BGSPackageDataTypeCheck { public: virtual void f() {} };
typedef BGSPackageDataTypeCheck<BGSPackageDataTargetSelector, BGSPackageDataTargetSelector> T;
extern int DAT_1458cea88;
extern char QInstanceS_2_destroy_Instance;
extern T DAT_1458cea80;
void atexit_f(void* a);

void* BGSPackageDataTypeCheck_QInstanceS()
{
    if (!(DAT_1458cea88 & 1)) {
        DAT_1458cea88 = DAT_1458cea88 | 1;
        DAT_1458cea80.BGSPackageDataTypeCheck::BGSPackageDataTypeCheck();
        atexit_f(&QInstanceS_2_destroy_Instance);
    }
    return &DAT_1458cea80;
}
}   // namespace f4m_140014880

// @f4 0x140014900
// BGSProcedureTyped<BGSProcedureBase,&kProcedurePlayIdleParamTypes>::QType   bgsprocedure.h:313
namespace f4m_140014900 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedurePlayIdleParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_140014900

// @f4 0x140014910
// BGSTypedItem<BGSProcedurePlayIdleExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_140014910 {
struct StaticTypeIdentity;
extern const StaticTypeIdentity BGSTypedItem_TypeName;

class BGSProcedurePlayIdleExecState;
class IProcedureTreeExecState;

template <class Item, class Base>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedurePlayIdleExecState, IProcedureTreeExecState> {
public:
    virtual const void* BGSTypedItem_QType() const;
};

const void* BGSTypedItem<BGSProcedurePlayIdleExecState, IProcedureTreeExecState>::BGSTypedItem_QType() const
{
    return &BGSTypedItem_TypeName;
}
}   // namespace f4m_140014910

// @f4 0x140014920
// BGSPackageDataPointerTemplate<IPackageData,PackageTarget,kPackageDataTargetSelectorTypeName>::QTypeS   bgsnamedpackagedata.h:554
namespace f4m_140014920 {
extern uint8_t kPackageDataTargetSelectorTypeName_f[];

// Returns the address of a static object.
void* BGSPackageDataPointerTemplate_QTypeS()
{
    return kPackageDataTargetSelectorTypeName_f;
}
}   // namespace f4m_140014920

// @f4 0x140014930
// BGSProcedureTyped<BGSProcedureBase,&kProcedurePlayIdleParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_140014930 {
extern uint8_t BGSProcedureTyped_ProcedureTypeName[];

// Returns the address of a static object.
void* BGSProcedureTyped_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_140014930

// @f4 0x140014940
// RandomUnsignedInt   bsrandom.h:71
namespace f4m_140014940 {
namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int aiMax);
}

// src: PC_PDB_2019 0x140014940
unsigned int RandomUnsignedInt(unsigned int aiMax)
{
    return BSRandom::UnsignedInt(aiMax);
}
}   // namespace f4m_140014940

// @f4 0x140014950
// ActionOutput::SetResult   bgsactiondata.h:111
namespace f4m_140014950 {
struct DwordSlot {                    // Q5 debt
    char pad0000[0x10];
    unsigned int value;               // 0x10
};

// Stores the caller's word into the slot.
void ActionOutput_SetResult(DwordSlot* slot, unsigned int value)
{
    slot->value = value;
}
}   // namespace f4m_140014950

// @f4 0x140014960
// ActionOutput::SetSequence   bgsactiondata.h:126
namespace f4m_140014960 {
// Unknown object type: stores two fields, one 64-bit value at 0x18 and one 32-bit value at 0x28.
void ActionOutput_SetSequence(void *obj, uint64_t value18, uint32_t value28)
{
    *(uint64_t *)((char *)obj + 0x18) = value18;
    *(uint32_t *)((char *)obj + 0x28) = value28;
}
}   // namespace f4m_140014960

// @f4 0x140014970
// BSTArray<unsigned int,BSScrapArrayAllocator>::Swap   bstarray.inl:1300
namespace f4m_140014970 {
struct ElementList
{
    char pad[8];
    uint32_t* elements;
};

void BSTArray_Swap(ElementList* self, uint32_t left, uint32_t right)
{
    uint32_t* elements = self->elements;
    uint32_t* leftSlot = &elements[left];
    uint32_t* rightSlot = &elements[right];
    uint32_t value = *leftSlot;
    *leftSlot = *rightSlot;
    *rightSlot = value;
}
}   // namespace f4m_140014970

// @f4 0x140014990
// BSTArrayInternal::SwapItems<unsigned int,4>::Swap   bstarray.inl:1272
namespace f4m_140014990 {
void BSTArrayInternal_SwapItems_Swap(int* apA, int* apB)
{
	int iTmp = *apA;
	*apA = *apB;
	*apB = iTmp;
}
}   // namespace f4m_140014990

// @f4 0x1400149a0
// BSTArray<unsigned int,BSScrapArrayAllocator>::begin   bstarray.inl:286
namespace f4m_1400149a0 {
struct Descriptor
{
    char pad0[8];
    void* value;
    char pad1[8];
    uint32_t count;
};

void** BSTArray_begin(Descriptor* self, void** out)
{
    if (self->count == 0)
    {
        *out = nullptr;
        return out;
    }
    *out = self->value;
    return out;
}
}   // namespace f4m_1400149a0

// @f4 0x1400149c0
// BSTArray<unsigned int,BSScrapArrayAllocator>::end   bstarray.inl:308
namespace f4m_1400149c0 {
struct Descriptor
{
    char pad0[8];
    void* value;
    char pad1[8];
    uint32_t count;
};

void** BSTArray_end(Descriptor* self, void** out)
{
    uint32_t count = self->count;
    if (count == 0)
    {
        *out = nullptr;
        return out;
    }
    *out = (char*)self->value + (uint64_t)count * 4;
    return out;
}
}   // namespace f4m_1400149c0

// @f4 0x1429a06b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429a06c0 {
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
}   // namespace f4m_1429a06c0

// @f4 0x1429a06e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429a06f0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429a06f0

// @f4 0x1429a06f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a0700 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a0700

// @f4 0x1429a0700
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a0710 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a0710

// @f4 0x1429a0710
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429a0720 {
void destroy_MaxKeyValue_3();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_3()
{
    return atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429a0720

// @f4 0x1429a0720
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429a0730 {
void destroy_MaxKeyValue_4();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_4()
{
    return atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429a0730

// @f4 0x1429a0730
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_1429a0740 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName() {
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_1429a0740

// @f4 0x1429a0750
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedurePlayIdleParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_1429a0760 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_2();
extern uint64_t BGSProcedureTyped_ProcedureTypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_2() {
    BSFixedString_ctor_2(&BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_1429a0760

// @f4 0x1429a0770
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0780 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName();
extern uint64_t BGSTypedItem_TypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_1429a0780

// @f4 0x1429a0790
// `dynamic initializer for 'BGSTypedItem<BGSProcedurePlayIdleExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a07a0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_2();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_2() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_1429a07a0

// @f4 0x1429a07b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a07c0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_3();
extern uint64_t BGSTypedItem_TypeName_3;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_3() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_1429a07c0

// @f4 0x1429a07d0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a07e0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_4();
extern uint64_t BGSTypedItem_TypeName_4;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_4() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_1429a07e0

// @f4 0x1429a07f0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0800 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_5();
extern uint64_t BGSTypedItem_TypeName_5;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_5() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_1429a0800

// @f4 0x1429a0810
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0820 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_6();
extern uint64_t BGSTypedItem_TypeName_6;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_6() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_1429a0820

// @f4 0x1429a0830
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0840 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_7();
extern uint64_t BGSTypedItem_TypeName_7;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_7() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_1429a0840

// @f4 0x1429a0850
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0860 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_8();
extern uint64_t BGSTypedItem_TypeName_8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_8() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_1429a0860

// @f4 0x1429a0870
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0880 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_9();
extern uint64_t BGSTypedItem_TypeName_9;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_9() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_1429a0880

// @f4 0x1429a0890
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a08a0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_10();
extern uint64_t BGSTypedItem_TypeName_10;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_10() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_1429a08a0

// @f4 0x1429a08b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a08c0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_11();
extern uint64_t BGSTypedItem_TypeName_11;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_11() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_1429a08c0

// @f4 0x1429a08d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429a08e0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429a08e0

// @f4 0x1429a08f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429a0900 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429a0900

// @f4 0x1429a0910
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a0920 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a0920

// @f4 0x1429a0920
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429a0930 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429a0930

// @f4 0x1429a0940
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429a0950 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429a0950

// @f4 0x1429a0960
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429a0970 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429a0970

// @f4 0x1429a0980
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429a0990 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429a0990

// @f4 0x1429a09a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429a09b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429a09b0

// @f4 0x1429a09c0
// `dynamic initializer for 'kProcedurePlayIdleParamTypes''   bgsprocedureplayidle.cpp:64
namespace f4m_1429a09d0 {
extern int DAT_1458cea88;
extern unsigned char DAT_142c4a2e0[];
extern unsigned char DAT_1436cbc58;
extern void* DAT_1436cbc50;
extern void* DAT_1458cea80;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance_2();

void* init_kProcedurePlayIdleParamTypes()
{
    if ((DAT_1458cea88 & 1) == 0)
    {
        DAT_1458cea88 = DAT_1458cea88 | 1;
        DAT_1458cea80 = DAT_142c4a2e0;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_1436cbc58 = 0;
    DAT_1436cbc50 = &DAT_1458cea80;
    return &DAT_1458cea80;
}
}   // namespace f4m_1429a09d0

// @f4 0x1429a0a10
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429a0a20 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458cea54;
extern "C" float DAT_1458cea58;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458cea54 = v;
    DAT_1458cea58 = v;
}
}   // namespace f4m_1429a0a20

// @f4 0x1429a0a40
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429a0a50 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458cea44;
extern "C" float DAT_1458cea48;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458cea44 = v;
    DAT_1458cea48 = v;
}
}   // namespace f4m_1429a0a50

// @f4 0x142b51a20
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b51a30 {
// Reference-counted object: virtual slots, then a 32-bit count.
struct CountedObject {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    long refCount;
};

// One table entry: an object pointer and an unused 64-bit field.
struct CountedEntry {
    CountedObject* object;
    uint64_t field_8;
};

extern CountedEntry DAT_1458cd038;

// Walks the table backwards from its end, releasing each object reference.
void destroy_HandleEntries() {
    int index = 0x1fffff;
    CountedEntry* cursor = &DAT_1458cd038;
    for (; index >= 0; --index) {
        --cursor;
        CountedObject* object = cursor->object;
        if (object != 0) {
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0) {
                object->VirtualSlot1();
            }
        }
    }
}
}   // namespace f4m_142b51a30

// @f4 0x142b51a80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b51a90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b51a90

// @f4 0x142b51a90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b51aa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b51aa0

// @f4 0x142b51aa0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b51ab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b51ab0

// @f4 0x142b51ab0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b51ac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b51ac0

// @f4 0x142b51ac0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142b51ad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142b51ad0

// @f4 0x142b51ad0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedurePlayIdleParamTypes>::ProcedureTypeName''
namespace f4m_142b51ae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_4() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142b51ae0

// @f4 0x142b51ae0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142b51af0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142b51af0

// @f4 0x142b51af0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedurePlayIdleExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142b51b00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_13() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142b51b00

// @f4 0x142b51b00
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142b51b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_14() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142b51b10

// @f4 0x142b51b10
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b51b20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_15() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142b51b20

// @f4 0x142b51b20
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142b51b30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_16() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142b51b30

// @f4 0x142b51b30
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b51b40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_17() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142b51b40

// @f4 0x142b51b40
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142b51b50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_18() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142b51b50

// @f4 0x142b51b50
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b51b60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_19() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142b51b60

// @f4 0x142b51b60
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142b51b70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_20() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142b51b70

// @f4 0x142b51b70
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b51b80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_21() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142b51b80

// @f4 0x142b51b80
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142b51b90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_22() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142b51b90

// @f4 0x142b51b90
// `BGSPackageDataTypeCheck<BGSPackageDataTargetSelector,BGSPackageDataTargetSelector>::QInstanceS'::`2'::`dynamic atexit destructor for 'Instance''
namespace f4m_142b51ba0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49858;
extern void* DAT_1458cea80;

void QInstanceS_2_destroy_Instance_2()
{
    DAT_1458cea80 = &DAT_142c49858;
}
}   // namespace f4m_142b51ba0

// @f4 0x142b51ba0
// `BGSProcedurePlayIdle::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedurePlayIdle''
namespace f4m_142b51bb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedurePlayIdle_f;

void InitSDM_2_destroy_autoRegBGSProcedurePlayIdle_2()
{
    autoRegBGSProcedurePlayIdle_f = &DAT_142c49d38;
}
}   // namespace f4m_142b51bb0
