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

// @f4 0x1400146f0
// Actor::GetShouldRotateToTrack   actor.h:757
namespace f4m_1400146f0 {
struct Obj {
    char m_pad_0x0[0x2d0];
    unsigned m_value;
};

unsigned Actor_GetShouldRotateToTrack(Obj* self) { return (self->m_value >> 22) & 1; }
}   // namespace f4m_1400146f0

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

// @f4 0x142b51ab0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b51ac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b51ac0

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
