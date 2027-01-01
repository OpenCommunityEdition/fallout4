#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1406d8750
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1406d8760 {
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
}   // namespace f4m_1406d8760

// @f4 0x1406d8770
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1406d8780 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406d8780

// @f4 0x1406d87b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1406d87c0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406d87c0

// @f4 0x1406d87c0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406d87d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406d87d0

// @f4 0x1406d8810
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406d8820 {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

// Receiver at 0x100 inside the dispatcher.
struct DispatchSink {
    uint32_t unk00;
};

// Global dispatcher; only the sink at 0x100 is used here.
struct Dispatcher {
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool lambda_4b841932_op_call(void* unused, Record** recordSlot)
{
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406d8820

// @f4 0x1406d8860
// BGSProcedureFlightGrab::GetNumParamsExpected   bgsprocedureflightgrab.cpp:65
namespace f4m_1406d8870 {
// src: RTTI .?AVBGSProcedureFlightGrab@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFlightGrab {
public:
    virtual uint32_t BGSProcedureFlightGrab_GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 2 for this class.
uint32_t BGSProcedureFlightGrab::BGSProcedureFlightGrab_GetNumParamsExpected()
{
    return 2;
}
}   // namespace f4m_1406d8870

// @f4 0x1406d8870
// BGSProcedureFlightGrab::InitActorLocation   bgsprocedureflightgrab.cpp:125
namespace f4m_1406d8880 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    uint8_t pad0[0x1f];
    unsigned char m1f; // +0x1f
    unsigned char m20; // +0x20
};

struct Object2
{
    Object5* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    Object8* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0xd0];
    float md0; // +0xd0
    float md4; // +0xd4
    float md8; // +0xd8
};

struct Object5
{
    Object7* m0; // +0x0
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x97];
    void* mb8; // +0xb8
};

struct Object7
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf105();
    virtual void vf104();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf152();
    virtual void vf151();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf185();
    virtual void vf184();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual float vf199();
};

struct Object8
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object9
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct StackObj40
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};


extern void* TaskQueueInterface_pInstance;
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* TESObjectREFR_SetLocationOnReference(void*, void*);
void* TESObjectREFR_MoveRefToNewSpace(void*, void*, void*);
void* TESObjectREFR_GetWorldSpace(void*);
void* BGSProcedureFlightGrab_UpdateExecState(void*, Object2*, Object*);
void* TaskQueueInterface_QueueActorSetPosition(void*, void*, void*, void*, float, unsigned char, unsigned char);
void* Actor_StartFlight(void*, int);

void BGSProcedureFlightGrab_InitActorLocation(void* apArg1, Object2* apArg2, Object* apArg3)
{
    Object4* tmp;
    StackObj40 tmp2;
    if (apArg3->m1f != 0)
    {
        apArg3->m20 = 0;
        return;
    }
    Object3* value = apArg2->m8;
    BGSProcedureFlightGrab_UpdateExecState(apArg1, apArg2, apArg3);
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&value->m8, &tmp);
    unsigned __int64 value23 = (unsigned __int64)apArg2;
    void* value24 = tmp;
    if (tmp != 0)
    {
        Object7* value5 = apArg2->m0->m0;
        Object6* value8 = (Object6*)tmp;
        tmp2.m0 = tmp->md0;
        tmp2.m4 = tmp->md4;
        tmp2.m8 = tmp->md8 + 1e+03f;
        
        TESObjectREFR_SetLocationOnReference(value5, &tmp2);
        void* value10 = value8->mb8;
        void* result4 = TESObjectREFR_GetWorldSpace(value8);
        void* value12 = TaskQueueInterface_pInstance;
        float result5 = value5->vf199();
        TaskQueueInterface_QueueActorSetPosition(value12, value5, value10, &tmp2, result5, 0, 0);
        Actor_StartFlight(value5, 2);
        TESObjectREFR_MoveRefToNewSpace(value5, value10, result4);
        union { Object6* value19; unsigned char pad_1[4]; }; value19 = value8;
        if (value->m10 != 0)
        {
            Object8* value17 = value->m10;
            value->m10 = 0;
            if (_InterlockedDecrement((long*)&value17->m8) == 0)
            {
                value17->vf0(-1 + 2);
            }
            value19 = (Object6*)tmp;
        }
        Object9* sub = (Object9*)&value19->m20;
        long result10 = _InterlockedDecrement((long*)&sub->m8);
        if (((result10) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value23 = result10;
        value24 = value19;
    }
}
}   // namespace f4m_1406d8880

// @f4 0x1406d8a00
// BGSProcedureFlightGrab::InitActorAnimPose   bgsprocedureflightgrab.cpp:186
namespace f4m_1406d8a10 {
extern "C" {
    bool Actor_DoesFly(void* param1);
}

void BGSProcedureFlightGrab_InitActorAnimPose(void* param1, void** param2) {
    void* arg_rax_ptr = *param2;
    void* arg_rbx_ptr = param2;

    void* arg_rcx_ptr = *(void**)arg_rax_ptr;
    if (Actor_DoesFly(arg_rcx_ptr)) {
        void* arg_rax_offset8 = *(void**)((uint8_t*)arg_rbx_ptr + 8);
        ((uint8_t*)arg_rax_offset8)[0x18] = 1;
    }
}
}   // namespace f4m_1406d8a10

// @f4 0x1406d8a30
// BGSProcedureFlightGrab::Process   bgsprocedureflightgrab.cpp:211
namespace f4m_1406d8a40 {
struct FUN_1406d8a40_Data
{
    uint8_t unk00[0x2c];
    int32_t state; // 0x2c
};

struct FUN_1406d8a40_Object;
void BGSProcedureFlightGrab_ProcessHigh(FUN_1406d8a40_Object* object, FUN_1406d8a40_Data** data);
void BGSProcedureFlightGrab_ProcessLow(FUN_1406d8a40_Object* object, FUN_1406d8a40_Data** data);

// Reasoned: dispatches on the data's state: 0-1 and 2-3.
struct FUN_1406d8a40_Object
{
    void BGSProcedureFlightGrab_Process(FUN_1406d8a40_Data** data);
};

void FUN_1406d8a40_Object::BGSProcedureFlightGrab_Process(FUN_1406d8a40_Data** data)
{
    switch ((*data)->state)
    {
    case 0:
    case 1:
        BGSProcedureFlightGrab_ProcessHigh(this, data);
        break;
    case 2:
    case 3:
        BGSProcedureFlightGrab_ProcessLow(this, data);
        break;
    }
}
}   // namespace f4m_1406d8a40

// @f4 0x1406d8a60
// BGSProcedureFlightGrab::InitSDM   bgsprocedureflightgrab.cpp:70
namespace f4m_1406d8a70 {
class BGSProcedureFlightGrab; // src: RTTI
class IProcedure;             // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>   ProcedureFlightGrabCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureFlightGrab_f;
extern "C" uint32_t      DAT_145a05368;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureFlightGrab();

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

void RegisterProcedureFlightGrabFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "FlightGrab" );

    if ( ( DAT_145a05368 & 1 ) == 0 )
    {
        DAT_145a05368 |= 1;
        void* self = new ( &autoRegBGSProcedureFlightGrab_f )
            AutoRegisterFactory<ProcedureFlightGrabCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureFlightGrab_f )
            AutoRegisterCreator<BGSProcedureFlightGrab, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureFlightGrab );
    }
}
}   // namespace f4m_1406d8a70

// @f4 0x1406d9540
// BGSProcedureFlightGrabExecState::BGSProcedureFlightGrabExecState   bgsprocedureflightgrab.cpp:358
namespace f4m_1406d9550 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned short u18;
};
extern void* DAT_142cf45d8[];

Object* BGSProcedureFlightGrabExecState_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142cf45d8;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_1406d9550

// @f4 0x1406d9570
// BGSProcedureFlightGrabExecState::~BGSProcedureFlightGrabExecState   bgsprocedureflightgrab.cpp:527
namespace f4m_1406d9580 {
extern "C" void* DAT_142cf45d8;
extern "C" void* DAT_142c49808;

struct RefCounted_1406d9580 {
    virtual void Release(uint32_t flags);
    long refCount;
};

struct Obj_1406d9580 {
    void* vtable;
    uint64_t unk08;
    RefCounted_1406d9580* ref;
};

extern "C" void BGSProcedureFlightGrabExecState_dtor(Obj_1406d9580* self)
{
    self->vtable = &DAT_142cf45d8;
    RefCounted_1406d9580* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->Release(1);
        }
    }
    self->vtable = &DAT_142c49808;
}
}   // namespace f4m_1406d9580

// @f4 0x1406d95c0
// BGSProcedureFlightGrabExecState::RecycleChildren   bgsprocedureflightgrab.cpp:533
namespace f4m_1406d95d0 {
// src: RTTI .?AVBGSProcedureFlightGrabExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFlightGrabExecState {
public:
    virtual void BGSProcedureFlightGrabExecState_RecycleChildren();  // vtable slot 2
    virtual void BGSProcedureFlightGrabExecState_InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureFlightGrabExecState::BGSProcedureFlightGrabExecState_RecycleChildren()
{
}
}   // namespace f4m_1406d95d0

// @f4 0x1406d95d0
// BGSProcedureFlightGrabExecState::CleanUp   bgsprocedureflightgrab.cpp:366
namespace f4m_1406d95e0 {
extern "C" void Actor_StartFlight(void* self, int mode);

struct Cls_1406d95e0 {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18;
    uint8_t unk19;
};

struct RefCounted_1406d95e0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void BGSProcedureFlightGrabExecState_CleanUp(Cls_1406d95e0* self, void** arg)
{
    if (self->unk18 != 0 || self->unk19 != 0) {
        void* obj = *arg;
        void** vtbl = *reinterpret_cast<void***>(obj);
        void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(obj);
        if (rax != nullptr) {
            self->unk18 = 0;
            self->unk19 = 0;
            Actor_StartFlight(*arg, 2);
        }
    }
    void* ptr = self->unk10;
    if (ptr != nullptr) {
        self->unk10 = nullptr;
        RefCounted_1406d95e0* rc = reinterpret_cast<RefCounted_1406d95e0*>(ptr);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(ptr);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(ptr, 1);
        }
    }
}
}   // namespace f4m_1406d95e0

// @f4 0x1406d9650
// BGSProcedureFlightGrabExecState::SaveGame   bgsprocedureflightgrab.cpp:491
namespace f4m_1406d9660 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct ObjectRefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline ObjectRefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    ObjectRefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, ref.m_pointer);
    return ref;
}

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = value;
                const uint32_t size = m_size + sizeof(T);
                if (size > m_capacity)
                    ExpandBuffer(size);
                *(T*)(m_buffer + m_size) = copy;
                m_size = size;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

class CustomActorPackageData;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void PathingStreamSaveGame_ctor(BGSSaveGameBuffer* buffer);                // constructor
    void PathingStreamSaveGame_dtor();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

// src: PC_PDB_2019 (BGSProcedureFlightGrabExecState)
class BGSProcedureFlightGrabExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    ObjectRefHandle hTarget;                                // 08
    BSTSmartPointer<BSPathingRequest> spPathRequest;        // 10
    bool bInitInFlight;                                     // 18
    bool bGrabStarted;                                      // 19
};

// src: PC_PDB_2019 0x1406d9660
void BGSProcedureFlightGrabExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    ObjectRefPointer target = LookupRef(hTarget);
    apSaveGameBuffer->SaveFormID(target.m_pointer, 0);
    if (target.m_pointer)
        target.m_pointer->DecRefHandle();
    PathingStreamSaveGame stream;
    stream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spPathRequest);
    stream.Stream().WriteRequest(sprequest);
    apSaveGameBuffer->Write(bInitInFlight);
    apSaveGameBuffer->Write(bGrabStarted);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace f4m_1406d9660

// @f4 0x1406d9780
// BGSProcedureFlightGrabExecState::LoadGame   bgsprocedureflightgrab.cpp:505
namespace f4m_1406d9790 {
struct RefObject_1406d9790
{
    virtual void* Delete(uint32_t flags);
    volatile long refCount;         // 0x08
};

struct Stream_1406d9790;

struct Reader_1406d9790
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c();
    virtual void ReadObject(RefObject_1406d9790** out);     // slot 13 (+0x68)
};

void BGSLoadGameBuffer_LoadFormID(Stream_1406d9790* stream, void* dest) throw();
void PathingStreamLoadGame_ctor(void* reader, Stream_1406d9790* stream) throw();
void PathingStreamLoadGame_dtor(void* reader) throw();
void BGSLoadGameBuffer_LoadDataEndian(Stream_1406d9790* stream, void* dest, uint32_t a, uint32_t b) throw();

class BGSProcedureFlightGrabExecState
{
public:
    void BGSProcedureFlightGrabExecState_LoadGame(Stream_1406d9790* stream) throw();

    uint8_t pad00[8];
    uint8_t base[8];                // 0x08
    RefObject_1406d9790* object;    // 0x10
    bool flagA;                     // 0x18
    bool flagB;                     // 0x19
};

void BGSProcedureFlightGrabExecState::BGSProcedureFlightGrabExecState_LoadGame(Stream_1406d9790* stream) throw()
{
    BGSLoadGameBuffer_LoadFormID(stream, base);
    uint64_t storage[2];
    Reader_1406d9790* reader = (Reader_1406d9790*)storage;
    PathingStreamLoadGame_ctor(storage, stream);
    RefObject_1406d9790* loaded = 0;
    reader->ReadObject(&loaded);
    RefObject_1406d9790* p = loaded;
    RefObject_1406d9790* old = object;
    if (p != old)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
        object = p;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->Delete(1);
    }
    BGSLoadGameBuffer_LoadDataEndian(stream, &flagA, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(stream, &flagB, 1, 1);
    RefObject_1406d9790* last = loaded;
    if (last && _InterlockedDecrement(&last->refCount) == 0)
        last->Delete(1);
    PathingStreamLoadGame_dtor(storage);
}
}   // namespace f4m_1406d9790

// @f4 0x1406d9860
// BGSProcedureFlightGrabExecState::InitLoadGame   bgsprocedureflightgrab.cpp:520
namespace f4m_1406d9870 {
// src: RTTI .?AVBGSProcedureFlightGrabExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFlightGrabExecState {
public:
    virtual void BGSProcedureFlightGrabExecState_RecycleChildren();  // vtable slot 2
    virtual void BGSProcedureFlightGrabExecState_InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureFlightGrabExecState::BGSProcedureFlightGrabExecState_InitLoadGame()
{
}
}   // namespace f4m_1406d9870

// @f4 0x1406d9870
// <lambda_8e906526f45c1f7d29bea3f462ff9cf3>::<lambda_8e906526f45c1f7d29bea3f462ff9cf3>   aiprocess.h:1380
namespace f4m_1406d9880 {
void* lambda_8e906526_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1406d9880

// @f4 0x1406d9880
// <lambda_8e906526f45c1f7d29bea3f462ff9cf3>::operator()   aiprocess.h:1380
namespace f4m_1406d9890 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_8e906526_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406d9890

// @f4 0x1406d98b0
// <lambda_2460296ef1fbbf15bd8c33991d23e4a6>::operator()   aiprocess.h:1395
namespace f4m_1406d98c0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_2460296e_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406d98c0

// @f4 0x1406d98e0
// <lambda_769b800b1d5185f3b2b73bf0f7a67bc8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406d98f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_769b800b_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406d98f0

// @f4 0x1406d9960
// <lambda_71224f94d89637ea74fe8d522bc6d234>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406d9970 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_71224f94_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406d9970

// @f4 0x1406d9a10
// <lambda_dc1428d438b25cf111c9d8f3d88a3b97>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406d9a20 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_dc1428d4_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406d9a20

// @f4 0x1406d9a30
// <lambda_dc1428d438b25cf111c9d8f3d88a3b97>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406d9a40 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_dc1428d4(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406d9a40

// @f4 0x1406d9a80
// <lambda_bc558ebe4f17b0e1b9583461d80dfea4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406d9a90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bc558ebe_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1406d9a90

// @f4 0x1406d9ad0
// <lambda_bc558ebe4f17b0e1b9583461d80dfea4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406d9ae0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bc558ebe(ManagedObject* const& object)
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
}   // namespace f4m_1406d9ae0

// @f4 0x1406d9b50
// <lambda_316647586c392653bc8302662a72c5c7>::operator()   aiprocess.h:1441
namespace f4m_1406d9b60 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_31664758_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406d9b60

// @f4 0x1406d9b90
// <lambda_c883d7166ff91229b40cbf24aac222a9>::operator()   aiprocess.h:1453
namespace f4m_1406d9ba0 {
void BSTArray_Add_2(void* apArg1);

int lambda_c883d716_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1406d9ba0

// @f4 0x1406d9bd0
// <lambda_1a938e01db9a94f7b0b84ca2194edced>::operator()   aiprocess.h:1441
namespace f4m_1406d9be0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_1a938e01_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406d9be0

// @f4 0x1406d9c20
// BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFly>   bstsmartpointer.h:224
namespace f4m_1406d9c30 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_op_assign(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace f4m_1406d9c30

// @f4 0x1406d9c60
// BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlyAction>   bstsmartpointer.h:224
namespace f4m_1406d9c70 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_op_assign_2(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace f4m_1406d9c70

// @f4 0x1406d9ca0
// AutoRegisterCreator<BGSProcedureFlightGrab,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureFlightGrab,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1406d9cb0 {
// vtables of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>, ...> and
// AutoRegisterCreator<BGSProcedureFlightGrab, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142cf4660;
extern const void* const DAT_142cf4680;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureFlightGrab, BSTCreateFactoryManager<...>> (constructor): registers the
// creator under its name with the procedure factory manager.
const void** AutoRegisterCreator_BGSProcedureFlightGrab(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142cf4660;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    *creator = &DAT_142cf4680;
    return creator;
}
}   // namespace f4m_1406d9cb0

// @f4 0x1406d9cf0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrab,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrab,IProcedur   bstfactory.h:205
namespace f4m_1406d9d00 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf4660;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf4660;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406d9d00

// @f4 0x1406d9d40
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFlightGrabParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureFlightGrabParamTypes>
namespace f4m_1406d9d50 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureFlightGrabParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406d9d50 {
    ParamArray_1406d9d50()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_1406d9d50();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406d9d50 {
    ParamList_1406d9d50() { flag = false; }

    ParamArray_1406d9d50 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406d9d50  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406d9d50

// @f4 0x1406d9df0
// BGSProcedureFlightGrab::BGSProcedureFlightGrab   bgsprocedureflightgrab.h:50
namespace f4m_1406d9e00 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureFlightGrab)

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
class BGSProcedureFlightGrab : public BGSProcedureBase
{
public:
    BGSProcedureFlightGrab();
};

BGSProcedureFlightGrab::BGSProcedureFlightGrab()
{
}
}   // namespace f4m_1406d9e00

// @f4 0x1406d9f00
// AutoRegisterCreator<BGSProcedureFlightGrab,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406d9f10 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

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
}   // namespace f4m_1406d9f10

// @f4 0x1406d9f50
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrab,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406d9f60 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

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
}   // namespace f4m_1406d9f60

// @f4 0x1406d9fa0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFlightGrabParamTypes>::`scalar deleting destructor'
namespace f4m_1406d9fb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSProcedureBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1406d9fb0

// @f4 0x1406da000
// BGSTypedItem<BGSProcedureFlightGrabExecState,IProcedureTreeExecState>::`scalar deleting destructor'
namespace f4m_1406da010 {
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
}   // namespace f4m_1406da010

// @f4 0x1406da050
// BSTDerivedCreator<BGSProcedureFlightGrab,IProcedure>::`scalar deleting destructor'
namespace f4m_1406da060 {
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
//   BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureFlightGrab_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406da060

// @f4 0x1406da0a0
// BGSProcedureFlightGrab::`scalar deleting destructor'
namespace f4m_1406da0b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureFlightGrab, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureFlightGrab
{
public:
	virtual ~BGSProcedureFlightGrab() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureFlightGrab_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureFlightGrab::BGSProcedureFlightGrab_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureFlightGrab::~BGSProcedureFlightGrab();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406da0b0

// @f4 0x1406da100
// BGSProcedureFlightGrabExecState::`scalar deleting destructor'
namespace f4m_1406da110 {
extern "C" {
    extern uint64_t DAT_142cf45d8;
    extern uint64_t DAT_142c49808;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
}

struct RefCounted_1406da110 {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct BGSProcedureFlightGrabExecState_1406da110 {
    void** vtable;
    uint64_t unk08;
    RefCounted_1406da110* unk10;
};

extern "C" BGSProcedureFlightGrabExecState_1406da110* BGSProcedureFlightGrabExecState_scalar_deleting_destructor(BGSProcedureFlightGrabExecState_1406da110* self, uint32_t flags)
{
    self->vtable = (void**)&DAT_142cf45d8;
    RefCounted_1406da110* obj = self->unk10;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*Dtor)(RefCounted_1406da110*, int);
            Dtor dtor = reinterpret_cast<Dtor>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    self->vtable = (void**)&DAT_142c49808;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1406da110

// @f4 0x1406da240
// BSTDerivedCreator<BGSProcedureFlightGrab,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406da250 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void BSTDerivedCreator_Destroy(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406da250
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406da260
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFlightGrabParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1406da270 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureFlightGrabParamTypes_f[];

uint8_t BGSProcedureTyped_GetParamRequired(const void*, uint32_t index)
{
    return kProcedureFlightGrabParamTypes_f[index].type;
}
}   // namespace f4m_1406da270

// @f4 0x1406da280
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFlightGrabParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_1406da290 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureFlightGrabParamTypes_f[];

const char* BGSProcedureTyped_QExpectedParamName(const void*, uint32_t index)
{
    return kProcedureFlightGrabParamTypes_f[index].name;
}
}   // namespace f4m_1406da290

// @f4 0x1406da2a0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFlightGrabParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_1406da2b0 {
extern "C" {
    extern void* DAT_14373d780[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373d780[index];
}
}   // namespace f4m_1406da2b0

// @f4 0x1406da2c0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFlightGrabParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_1406da2d0 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_14373d780.
// src: reasoned (name unknown)
class Inner_1406da2d0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406da2d0 {
    Inner_1406da2d0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406da2d0 DAT_14373d780[];

struct Object_1406da2d0 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_1406da2d0::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_14373d780[a_index].object->Unk01();
}
}   // namespace f4m_1406da2d0

// @f4 0x1406da2e0
// BGSVisitProceduresInitActorLocation::QLookingForSafePos   bgsprocesscontext.h:99
namespace f4m_1406da2f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint16_t unk1C;
    uint8_t unk1E;
    uint8_t unk1F;
};

unsigned int BGSVisitProceduresInitActorLocation_QLookingForSafePos(UnkObject* self) {
    return self->unk1F;
}
}   // namespace f4m_1406da2f0

// @f4 0x1406da2f0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFlightGrabParamTypes>::QType   bgsprocedure.h:313
namespace f4m_1406da300 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFlightGrabParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406da300

// @f4 0x1406da300
// BGSTypedItem<BGSProcedureFlightGrabExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_1406da310 {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName;

class BGSProcedureFlightGrabExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureFlightGrabExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& BGSTypedItem_QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>::BGSTypedItem_QType() const
{
    return BGSTypedItem_TypeName;
}
}   // namespace f4m_1406da310

// @f4 0x1406da310
// BGSProcedureTyped<BGSProcedureBase,&kProcedureFlightGrabParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406da320 {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName[];

void* BGSProcedureTyped_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406da320

// @f4 0x1406da320
// BSTSmartPointerIntrusiveRefCount<PathingRequestFly>::Release   bstsmartpointer.h:428
namespace f4m_1406da330 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_Release(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_1406da330

// @f4 0x1406da340
// BSTSmartPointerIntrusiveRefCount<PathingRequestFlyAction>::Release   bstsmartpointer.h:428
namespace f4m_1406da350 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_Release_2(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_1406da350

// @f4 0x1406da360
// PathingRequestFlyAction::SetActionType   pathingrequestflyaction.h:109
namespace f4m_1406da370 {
struct Obj {
    char m_pad[0x160];
    int m_value;
};

void PathingRequestFlyAction_SetActionType(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1406da370

// @f4 0x1406da370
// BGSVisitProceduresInitActorLocation::SetAllowMovingToSafePos   bgsprocesscontext.h:108
namespace f4m_1406da380 {
struct Object_1406da380
{
    uint8_t unk00[0x20];
    uint8_t value; // 0x20
};

// Sets the 8-bit field at offset 0x20.
void BGSVisitProceduresInitActorLocation_SetAllowMovingToSafePos(Object_1406da380* object, uint8_t value)
{
    object->value = value;
}
}   // namespace f4m_1406da380

// @f4 0x1406da380
// PathingRequestFlyAction::SetDisableCollisionChecks   pathingrequestflyaction.h:193
namespace f4m_1406da390 {
struct Obj {
    char m_pad[0x190];
    unsigned char m_value;
};

void PathingRequestFlyAction_SetDisableCollisionChecks(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1406da390

// @f4 0x1406da390
// PathingRequestFly::SetRef   pathingrequestfly.h:100
namespace f4m_1406da3a0 {
struct Object_1406da3a0
{
    void PathingRequestFly_SetRef(const uint32_t& value);

    uint8_t unk00[0x140];
    uint32_t value; // 0x140
};

// Sets the value.
void Object_1406da3a0::PathingRequestFly_SetRef(const uint32_t& value)
{
    this->value = value;
}
}   // namespace f4m_1406da3a0

// @f4 0x1406da3a0
// PathingRequestFlyAction::SetTarget   pathingrequestflyaction.h:123
namespace f4m_1406da3b0 {
struct Object_1406da3b0
{
    void PathingRequestFlyAction_SetTarget(const uint32_t& value);

    uint8_t unk00[0x164];
    uint32_t value; // 0x164
};

// Sets the value.
void Object_1406da3b0::PathingRequestFlyAction_SetTarget(const uint32_t& value)
{
    this->value = value;
}
}   // namespace f4m_1406da3b0

// @f4 0x142a5aa60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a5aa70 {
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
}   // namespace f4m_142a5aa70

// @f4 0x142a5aa90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a5aaa0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a5aaa0

// @f4 0x142a5aaa0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a5aab0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a5aab0

// @f4 0x142a5aab0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a5aac0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a5aac0

// @f4 0x142a5aac0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a5aad0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a5aad0

// @f4 0x142a5aad0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a5aae0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a5aae0

// @f4 0x142a5aae0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5aaf0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a5aaf0

// @f4 0x142a5ab00
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFlightGrabParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5ab10 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a5ab10

// @f4 0x142a5ab20
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ab30 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a5ab30

// @f4 0x142a5ab40
// `dynamic initializer for 'BGSTypedItem<BGSProcedureFlightGrabExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ab50 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName_2()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a5ab50

// @f4 0x142a5ab60
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ab70 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_3();

void init_TypeName_3()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a5ab70

// @f4 0x142a5ab80
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ab90 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_4()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a5ab90

// @f4 0x142a5aba0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5abb0 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_5()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a5abb0

// @f4 0x142a5abc0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5abd0 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_6()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a5abd0

// @f4 0x142a5abe0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5abf0 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_7()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a5abf0

// @f4 0x142a5ac00
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ac10 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_8()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a5ac10

// @f4 0x142a5ac20
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ac30 {
extern unsigned char BGSTypedItem_TypeName_9[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_9();

void init_TypeName_9()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a5ac30

// @f4 0x142a5ac40
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ac50 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_10()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a5ac50

// @f4 0x142a5ac60
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5ac70 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_11()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a5ac70

// @f4 0x142a5ac80
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a5ac90 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a5ac90

// @f4 0x142a5aca0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a5acb0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a5acb0

// @f4 0x142a5acc0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a5acd0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a5acd0

// @f4 0x142a5acd0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a5ace0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a5ace0

// @f4 0x142a5acf0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a5ad00 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a5ad00

// @f4 0x142a5ad10
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a5ad20 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a5ad20

// @f4 0x142a5ad30
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a5ad40 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a5ad40

// @f4 0x142a5ad50
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a5ad60 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a5ad60

// @f4 0x142a5ad70
// `dynamic initializer for 'kProcedureFlightGrabParamTypes''   bgsprocedureflightgrab.cpp:59
namespace f4m_142a5ad80 {
int atexit_f(void (*func)());

struct PackageDataTypeCheck
{
    const void* const* vtable;
};

extern uint32_t DAT_1458cd1b0;
extern PackageDataTypeCheck DAT_1458cd1a8;
extern const void* DAT_142c49c98[];
void QInstanceS_2_destroy_Instance();

extern uint32_t DAT_1458cd1c0;
extern PackageDataTypeCheck DAT_1458cd1b8;
extern const void* DAT_142c49cc8[];
void QInstanceS_2_destroy_Instance_2();

extern PackageDataTypeCheck* DAT_14373d780;
extern bool DAT_14373d788;
extern const char* DAT_14373d790;
extern PackageDataTypeCheck* DAT_14373d798;
extern bool DAT_14373d7a0;

void init_kProcedureFlightGrabParamTypes()
{
    if (!(DAT_1458cd1b0 & 1))
    {
        DAT_1458cd1b0 |= 1;
        DAT_1458cd1a8.vtable = DAT_142c49c98;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_14373d788 = true;
    DAT_14373d780 = &DAT_1458cd1a8;
    DAT_14373d790 = "DisableCollisionChecks";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = DAT_142c49cc8;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373d7a0 = true;
    DAT_14373d798 = &DAT_1458cd1b8;
}
}   // namespace f4m_142a5ad80

// @f4 0x142a5ae10
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a5ae20 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05354;
extern float DAT_145a05358;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a05354 = fBS2HkScaleSC_f;
	DAT_145a05358 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a5ae20

// @f4 0x142a5ae40
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a5ae50 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05344;
extern float DAT_145a05348;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a05344 = fHk2BSScaleSC;
	DAT_145a05348 = fHk2BSScaleSC;
}
}   // namespace f4m_142a5ae50

// @f4 0x142bb9f90
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bb9fa0 {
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
}   // namespace f4m_142bb9fa0

// @f4 0x142bb9ff0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bba000 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bba000

// @f4 0x142bba000
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bba010 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bba010

// @f4 0x142bba010
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bba020 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bba020

// @f4 0x142bba020
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bba030 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bba030

// @f4 0x142bba030
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bba040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bba040

// @f4 0x142bba040
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureFlightGrabParamTypes>::ProcedureTypeName''
namespace f4m_142bba050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bba050

// @f4 0x142bba050
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bba060 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bba060

// @f4 0x142bba060
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureFlightGrabExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bba070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bba070

// @f4 0x142bba070
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bba080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bba080

// @f4 0x142bba080
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bba090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bba090

// @f4 0x142bba090
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bba0a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bba0a0

// @f4 0x142bba0a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bba0b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bba0b0

// @f4 0x142bba0b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bba0c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bba0c0

// @f4 0x142bba0c0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bba0d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bba0d0

// @f4 0x142bba0d0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bba0e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bba0e0

// @f4 0x142bba0e0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bba0f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bba0f0

// @f4 0x142bba0f0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bba100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bba100

// @f4 0x142bba100
// `BGSProcedureFlightGrab::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureFlightGrab''
namespace f4m_142bba110 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureFlightGrab_f;

void InitSDM_2_destroy_autoRegBGSProcedureFlightGrab_2()
{
    autoRegBGSProcedureFlightGrab_f = &DAT_142c49d38;
}
}   // namespace f4m_142bba110
