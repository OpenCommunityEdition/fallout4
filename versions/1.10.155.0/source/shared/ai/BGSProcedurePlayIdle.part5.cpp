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
