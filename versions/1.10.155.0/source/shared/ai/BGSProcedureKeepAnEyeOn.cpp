#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x1406e6e60
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1406e6e70 {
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
}   // namespace f4m_1406e6e70

// @f4 0x1406e6e80
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1406e6e90 {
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
}   // namespace f4m_1406e6e90

// @f4 0x1406e6ec0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1406e6ed0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406e6ed0

// @f4 0x1406e6ed0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406e6ee0 {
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
}   // namespace f4m_1406e6ee0

// @f4 0x1406e6f20
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406e6f30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1406e6f30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1406e6f30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1406e6f30* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1406e6f30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1406e6f30** item)
{
    EntryManager1406e6f30* manager = DAT_1458cd0a0;
    Entry1406e6f30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1406e6f30

// @f4 0x1406e6f70
// BGSProcedureKeepAnEyeOn::GetNumParamsExpected   bgsprocedurekeepaneyeon.cpp:68
namespace f4m_1406e6f80 {
// src: RTTI .?AVBGSProcedureKeepAnEyeOn@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureKeepAnEyeOn {
public:
    virtual uint32_t BGSProcedureKeepAnEyeOn_GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureKeepAnEyeOn_GetMentalOnly();  // vtable slot 32
};

// Returns the constant 3 for this class.
uint32_t BGSProcedureKeepAnEyeOn::BGSProcedureKeepAnEyeOn_GetNumParamsExpected()
{
    return 3;
}
}   // namespace f4m_1406e6f80

// @f4 0x1406e6f80
// BGSProcedureKeepAnEyeOn::Process   bgsprocedurekeepaneyeon.cpp:88
namespace f4m_1406e6f90 {
extern "C" void BGSProcedureBase_AllocateLocation(void* self, void* b, uint32_t idx, void* slot);
extern "C" void BGSProcedureKeepAnEyeOn_ProcessHigh(void* self, void* b);
extern "C" void BGSProcessContext_SetNodeFailed(void* b);

struct Cls_1406e6f90 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct Vtbl_1406e6f90 {
    uint8_t unk00[0x98];
    bool (*fn98)(void*);
};

struct Inner_1406e6f90 {
    uint8_t unk00[0x2c];
    uint32_t unk2c;
};

struct Obj_1406e6f90 {
    uint8_t unk00[8];
    Cls_1406e6f90* unk08;
};

extern "C" void BGSProcedureKeepAnEyeOn_Process(void* self, Obj_1406e6f90* b)
{
    Cls_1406e6f90* rbp = b->unk08;
    void* p = rbp->unk08;
    if (p != nullptr) {
        if (reinterpret_cast<Vtbl_1406e6f90*>(*reinterpret_cast<void**>(p))->fn98(p)) {
            goto label_74;
        }
    }
    BGSProcedureBase_AllocateLocation(self, b, 1, &rbp->unk08);
    BGSProcedureBase_AllocateLocation(self, b, 2, &rbp->unk10);
    p = rbp->unk08;
    if (p != nullptr) {
        if (reinterpret_cast<Vtbl_1406e6f90*>(*reinterpret_cast<void**>(p))->fn98(p)) {
            goto label_74;
        }
    }
    BGSProcessContext_SetNodeFailed(b);
    return;

label_74:
    if (reinterpret_cast<Inner_1406e6f90*>(*reinterpret_cast<void**>(b))->unk2c > 1) {
        return;
    }
    BGSProcedureKeepAnEyeOn_ProcessHigh(self, b);
}
}   // namespace f4m_1406e6f90

// @f4 0x1406e7030
// BGSProcedureKeepAnEyeOn::InitSDM   bgsprocedurekeepaneyeon.cpp:75
namespace f4m_1406e7040 {
class BGSProcedureKeepAnEyeOn; // src: RTTI
class IProcedure;              // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>  ProcedureKeepAnEyeOnCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureKeepAnEyeOn_f;
extern "C" uint32_t      DAT_145a055d8;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureKeepAnEyeOn();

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

void RegisterProcedureKeepAnEyeOnFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "KeepAnEyeOn" );

    if ( ( DAT_145a055d8 & 1 ) == 0 )
    {
        DAT_145a055d8 |= 1;
        void* self = new ( &autoRegBGSProcedureKeepAnEyeOn_f )
            AutoRegisterFactory<ProcedureKeepAnEyeOnCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureKeepAnEyeOn_f )
            AutoRegisterCreator<BGSProcedureKeepAnEyeOn, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureKeepAnEyeOn );
    }
}
}   // namespace f4m_1406e7040

// @f4 0x1406e7160
// BGSProcedureKeepAnEyeOn::ProcessHigh   bgsprocedurekeepaneyeon.cpp:140
namespace f4m_1406e7170 {
struct PadTo8 { char pad[8]; };
struct BaseAt8 { char b; };
struct DerivedWithBaseAt8 : PadTo8, BaseAt8 { };
inline __int64 nullcast_down8(__int64 p) { return (__int64)static_cast<DerivedWithBaseAt8*>((BaseAt8*)p); }
inline __int64 nullcast_up8(__int64 p) { return (__int64)static_cast<BaseAt8*>((DerivedWithBaseAt8*)p); }
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
};
typedef __int64 (*Callback)(__int64);
typedef __int64 (*Callback2)(__int64, __int64, __int64);

void BSPointerHandleManagerInterface_GetSmartPointer(__int64, __int64);
__int64 ObjectListIterInterface_Begin(__int64, __int64);
__int64 ObjectListIterInterface_End(__int64, __int64);
__int64 BGSProcedureBase_ParameterArray_GetParam(__int64, int, __int64);
unsigned char BGSProcedureKeepAnEyeOn_ConsiderPursuingActor(__int64, __int64, __int64);

void BGSProcedureKeepAnEyeOn_ProcessHigh(__int64 value, __int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
    } locals;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 ptr4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 cursor;
    __int64 ptr5;
    int value8;
    __int64 value9;
    __int64 value10;
    __int64 ptr6;
    __int64 value11;
    __int64 ptr7;
    int value12;
    __int64 value13;
    __int64 value14;
    __int64 ptr8;
    __int64 value15;
    __int64 ptr9;
    ptr = *(__int64*)obj;
    ptr2 = *(__int64*)ptr;
    if (((unsigned char)((unsigned int)*(int*)((char*)ptr2 + 0x10) >> 11) & 1) == 0) {
        if (*(int*)((char*)ptr + 0x2c) == 0) {
            ptr3 = nullcast_down8(BGSProcedureBase_ParameterArray_GetParam(value + 8, 0, *(__int64*)((char*)ptr + 0x10)));
            value2 = *(__int64*)((char*)*(__int64*)obj + 8);
            locals.fourth = ptr2;
            locals.fifth = value2;
            if (ptr3 != 0) {
                value3 = ((Callback)*(__int64*)((char*)*(__int64*)ptr3 + 0x58))(ptr3);
                value4 = value3;
                if (value3 != 0) {
                    ptr4 = ObjectListIterInterface_Begin(value3, (__int64)&locals.third);
                    value5 = (__int64)&value6;
                    value7 = value4;
                    cursor = *(__int64*)ptr4;
                    ObjectListIterInterface_End(value7, value5);
                    if (cursor == value6) goto done;
                    do {
                        ptr5 = *(__int64*)((char*)cursor + 0x30);
                        cursor += 48;
                        value9 = ((Callback2)*(__int64*)((char*)ptr5 + 0x20))(cursor, (__int64)&value8, (__int64)&locals.fourth);
                        value10 = (__int64)&locals;
                        locals.first = 0;
                        BSPointerHandleManagerInterface_GetSmartPointer(value9, value10);
                        ptr6 = locals.first;
                        if (ptr6 != 0) {
                            value11 = *(unsigned char*)((char*)ptr6 + 0x1a) == 65 ? ptr6 : 0;
                            if (value11 != 0) {
                                cursor = BGSProcedureKeepAnEyeOn_ConsiderPursuingActor(value, value11, obj) != 0 ? value6 : cursor;
                            }
                            ptr7 = ptr6 + 32;
                            if (((unsigned int)(int)_InterlockedDecrement((long*)((char*)ptr7 + 8)) & 1023) == 0) {
                                *(__int64*)ptr7;
                                ((VObject*)ptr7)->Unk_01();
                            }
                        }
                    } while (cursor != value6);
                    goto done;
                }
                value13 = ((Callback2)*(__int64*)((char*)*(__int64*)ptr3 + 0x20))(ptr3, (__int64)&value12, (__int64)&locals.fourth);
                value14 = (__int64)&locals.second;
                locals.second = 0;
                BSPointerHandleManagerInterface_GetSmartPointer(value13, value14);
                ptr8 = locals.second;
                if (ptr8 != 0) {
                    value15 = *(unsigned char*)((char*)ptr8 + 0x1a) == 65 ? ptr8 : 0;
                    if (value15 != 0) {
                        BGSProcedureKeepAnEyeOn_ConsiderPursuingActor(value, value15, obj);
                    }
                    ptr9 = ptr8 + 32;
                    if (((unsigned int)(int)_InterlockedDecrement((long*)((char*)ptr9 + 8)) & 1023) == 0) {
                        *(__int64*)ptr9;
                        ((VObject2*)ptr9)->Unk_01();
                    }
                }
                done:;
            }
        }
    }
}
}   // namespace f4m_1406e7170

// @f4 0x1406e7350
// BGSProcedureKeepAnEyeOn::ConsiderPursuingActor   bgsprocedurekeepaneyeon.cpp:203
namespace f4m_1406e7360 {
// src: PC_PDB_2019 0x1406e7360

// Private stand-in layouts for the game types; the real name is
// BGSProcedureKeepAnEyeOn::ConsiderPursuingActor, so the placeholder name is kept.

class IPackageDataAIWorldLocationHandle;

class Actor;
enum DETECTION_PRIORITY { DETECTION_PRIORITY_NORMAL = 3 };

struct Targeter {
    virtual void vfn0(); virtual void vfn1(); virtual void vfn2(); virtual void vfn3(); virtual void vfn4();
    virtual bool Accepts(Actor* target);
};

class DetectionState {
public:
    char pad[0x44];
    unsigned int uiLevelBits;
    char pad2[8];
    unsigned int uiFlags;
};

class Actor {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void vfn58();
    virtual void vfn59();
    virtual void vfn60();
    virtual void vfn61();
    virtual void vfn62();
    virtual void vfn63();
    virtual void vfn64();
    virtual void vfn65();
    virtual void vfn66();
    virtual void vfn67();
    virtual void vfn68();
    virtual void vfn69();
    virtual void vfn70();
    virtual void vfn71();
    virtual void vfn72();
    virtual void vfn73();
    virtual void vfn74();
    virtual void vfn75();
    virtual void vfn76();
    virtual void vfn77();
    virtual void vfn78();
    virtual void vfn79();
    virtual void vfn80();
    virtual void vfn81();
    virtual void vfn82();
    virtual void vfn83();
    virtual void vfn84();
    virtual void vfn85();
    virtual void vfn86();
    virtual void vfn87();
    virtual void vfn88();
    virtual void vfn89();
    virtual void vfn90();
    virtual void vfn91();
    virtual void vfn92();
    virtual void vfn93();
    virtual void vfn94();
    virtual void vfn95();
    virtual void vfn96();
    virtual void vfn97();
    virtual void vfn98();
    virtual void vfn99();
    virtual void vfn100();
    virtual void vfn101();
    virtual void vfn102();
    virtual void vfn103();
    virtual void vfn104();
    virtual void vfn105();
    virtual void vfn106();
    virtual void vfn107();
    virtual void vfn108();
    virtual void vfn109();
    virtual void vfn110();
    virtual void vfn111();
    virtual void vfn112();
    virtual void vfn113();
    virtual void vfn114();
    virtual void vfn115();
    virtual void vfn116();
    virtual void vfn117();
    virtual void vfn118();
    virtual void vfn119();
    virtual void vfn120();
    virtual void vfn121();
    virtual void vfn122();
    virtual void vfn123();
    virtual void vfn124();
    virtual void vfn125();
    virtual void vfn126();
    virtual void vfn127();
    virtual void vfn128();
    virtual void vfn129();
    virtual void vfn130();
    virtual void vfn131();
    virtual void vfn132();
    virtual void vfn133();
    virtual void vfn134();
    virtual void vfn135();
    virtual void vfn136();
    virtual void vfn137();
    virtual void vfn138();
    virtual void vfn139();
    virtual void vfn140();
    virtual void vfn141();
    virtual void vfn142();
    virtual void vfn143();
    virtual void vfn144();
    virtual void vfn145();
    virtual void vfn146();
    virtual void vfn147();
    virtual void vfn148();
    virtual void vfn149();
    virtual void vfn150();
    virtual void vfn151();
    virtual void vfn152();
    virtual void vfn153();
    virtual void vfn154();
    virtual void vfn155();
    virtual void vfn156();
    virtual void vfn157();
    virtual void vfn158();
    virtual void vfn159();
    virtual void vfn160();
    virtual void vfn161();
    virtual void vfn162();
    virtual void vfn163();
    virtual void vfn164();
    virtual void vfn165();
    virtual void vfn166();
    virtual void vfn167();
    virtual void vfn168();
    virtual void vfn169();
    virtual void vfn170();
    virtual void vfn171();
    virtual void vfn172();
    virtual void vfn173();
    virtual void vfn174();
    virtual void vfn175();
    virtual void vfn176();
    virtual void vfn177();
    virtual void vfn178();
    virtual void vfn179();
    virtual void vfn180();
    virtual void vfn181();
    virtual void vfn182();
    virtual void vfn183();
    virtual void vfn184();
    virtual void vfn185();
    virtual void vfn186();
    virtual void vfn187();
    virtual void vfn188();
    virtual void vfn189();
    virtual void vfn190();
    virtual void vfn191();
    virtual bool IsDisabledVirtual(int flag);
    char pad[0x130 - 8];
    unsigned int uiFormFlags;
    char pad1[0x2d0 - 0x134];
    unsigned int uiActorFlags;
    bool IsKnockedOut() const;
    DetectionState* RequestDetectionState(Actor* target, DETECTION_PRIORITY priority);
    void InitiateKeepAnEyeOnPackage(Actor* target, const IPackageDataAIWorldLocationHandle* a, const IPackageDataAIWorldLocationHandle* b);
};

struct ProcParams {
    Actor* pActor;
    char pad[8];
    void* pData;
};

struct ExecState {
    char pad[8];
    Targeter* pFirst;
    Targeter* pSecond;
};

struct ProcessContext {
    ProcParams* rParams;
    ExecState* rExecState;
};

void* BGSProcedureBase_ParameterArray_GetParam(void* params, unsigned int index, void* data);
__forceinline static void* AllocFrom(void* pParams, unsigned int index, void* pData)
{
    return BGSProcedureBase_ParameterArray_GetParam(pParams, index, pData);
}

struct KeepAnEyeOn {
    char pad[8];
    char Params[8];
    bool ConsiderPursuingActor(Actor* apTarget, ProcessContext& arContext) const;
};

bool KeepAnEyeOn::ConsiderPursuingActor(Actor* apTarget, ProcessContext& arContext) const
{
    ProcParams* params = arContext.rParams;
    ExecState* state = arContext.rExecState;
    Actor* actor = params->pActor;
    bool result = false;
    if (apTarget && actor != apTarget && !apTarget->IsDisabledVirtual(0)
        && (apTarget->uiFormFlags & 0x1e0000) != 0x20000
        && !apTarget->IsKnockedOut()
        && !((unsigned char)(apTarget->uiActorFlags >> 31) & 1)
        && (apTarget->uiFormFlags & 0x1e0000) != 0x60000
        && state->pFirst->Accepts(apTarget)
        && !(state->pSecond && state->pSecond->Accepts(apTarget))) {
        DetectionState* ds = actor->RequestDetectionState(apTarget, DETECTION_PRIORITY_NORMAL);
        unsigned int levelBits = 0;
        if (ds) levelBits = ds->uiLevelBits;
        float level = *(float*)&levelBits;
        if (ds && level > 0.0f && !((unsigned char)(ds->uiFlags >> 3) & 1)) {
            void* p1 = AllocFrom((void*)&Params, 1, arContext.rParams->pData);
            IPackageDataAIWorldLocationHandle* loc1 = p1 ? (IPackageDataAIWorldLocationHandle*)((char*)p1 - 8) : 0;
            void* p2 = AllocFrom((void*)&Params, 2, arContext.rParams->pData);
            IPackageDataAIWorldLocationHandle* loc2 = p2 ? (IPackageDataAIWorldLocationHandle*)((char*)p2 - 8) : 0;
            actor->InitiateKeepAnEyeOnPackage(apTarget, loc1, loc2);
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_1406e7360

// @f4 0x1406e74d0
// BGSProcedureKeepAnEyeOnExecState::~BGSProcedureKeepAnEyeOnExecState   bgsprocedurekeepaneyeon.cpp:332
namespace f4m_1406e74e0 {
extern void* DAT_142cf03d8[];
extern void* DAT_142c49808[];
void BGSProcedureKeepAnEyeOnExecState_RecycleChildren(void* apThis);

void BGSProcedureKeepAnEyeOnExecState_dtor(void** apThis)
{
	*apThis = DAT_142cf03d8;
	BGSProcedureKeepAnEyeOnExecState_RecycleChildren(apThis);
	*apThis = DAT_142c49808;
}
}   // namespace f4m_1406e74e0

// @f4 0x1406e7500
// BGSProcedureKeepAnEyeOnExecState::RecycleChildren   bgsprocedurekeepaneyeon.cpp:342
namespace f4m_1406e7510 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_QInstance_2();
uint64_t BSTFactoryManager_GetFactory(uint64_t, uint64_t);

void BGSProcedureKeepAnEyeOnExecState_RecycleChildren(int64_t argument1)



{

  int64_t *value1;

  uint64_t value2;

  uint64_t value3;

  int64_t *value4;

  

  value1 = *(int64_t **)(argument1 + 8);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_2();

    value4 = (int64_t *)BSTFactoryManager_GetFactory((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  value1 = *(int64_t **)(argument1 + 0x10);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_2();

    value4 = (int64_t *)BSTFactoryManager_GetFactory((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback4*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  *(uint64_t *)(argument1 + 8) = 0;

  *(uint64_t *)(argument1 + 0x10) = 0;

  return;

}
}   // namespace f4m_1406e7510

// @f4 0x1406e75b0
// BGSProcedureKeepAnEyeOnExecState::SaveGame   bgsprocedurekeepaneyeon.cpp:273
namespace f4m_1406e75c0 {
// src: PC_PDB_2019 0x1406e75c0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here and
// SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other size to
// SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do (SaveData for
// bool 0x140006c00; SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }
    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class BGSLoadFormBuffer;
class CustomActorPackageData;

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 22, QType and SaveGame in slots 23 and 24)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual const BSFixedString& QType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;
};

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 5, SaveGame and LoadGame in slots 6 and 7)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apPackageData);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apPackageData);
};

// src: PDB 1.10.155 (base: BGSTypedItem<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>, members, SaveGame;
// the size, 0x18)
class BGSProcedureKeepAnEyeOnExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);

private:
    const IAIWorldLocation* pObservationLoc;
    const IAIWorldLocation* pEndPursuitLoc;
};

// Saves, for the observation location and then the end-of-pursuit location, whether it is set and, when it is, its
// type's name and the location itself. The package data parameter is unnamed in the PDB and unused. The metadata
// argument is unused by these writes and the game's code shows no value for it: written 0.
void BGSProcedureKeepAnEyeOnExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    bool bobservationLoc = pObservationLoc != 0;
    apSaveGameBuffer->SaveData(&bobservationLoc, sizeof(bobservationLoc), 0);
    if (bobservationLoc)
    {
        apSaveGameBuffer->SaveString(pObservationLoc->QType().QString(), 0);
        pObservationLoc->SaveGame(apSaveGameBuffer);
    }
    bool bendPursuitLoc = pEndPursuitLoc != 0;
    apSaveGameBuffer->SaveData(&bendPursuitLoc, sizeof(bendPursuitLoc), 0);
    if (bendPursuitLoc)
    {
        apSaveGameBuffer->SaveString(pEndPursuitLoc->QType().QString(), 0);
        pEndPursuitLoc->SaveGame(apSaveGameBuffer);
    }
}
}   // namespace f4m_1406e75c0

// @f4 0x1406e76b0
// BGSProcedureKeepAnEyeOnExecState::LoadGame   bgsprocedurekeepaneyeon.cpp:294
namespace f4m_1406e76c0 {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void BSFixedString_ctor_2();       // constructor (empty string)
    void BSFixedString_dtor();       // destructor

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void BGSLoadGameBuffer_LoadStringA(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

class CustomActorPackageData;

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
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;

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
    void reset()
    {
        T* pointer = m_pointer;
        if (pointer) {
            m_pointer = 0;
            if (_InterlockedDecrement(&pointer->m_refCount) == 0)
                delete pointer;
        }
    }

    T* m_pointer;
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
    virtual void vf06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

// src: PC_PDB_2019 (BGSProcedureKeepAnEyeOnExecState)
class BGSProcedureKeepAnEyeOnExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pObservationLoc;    // 08
    const IAIWorldLocation* pEndPursuitLoc;     // 10
};

// src: PC_PDB_2019 0x1406e76c0
void BGSProcedureKeepAnEyeOnExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bobservationLoc;
    apLoadGameBuffer->LoadDataEndian(&bobservationLoc, sizeof(bobservationLoc), sizeof(bobservationLoc));
    if (bobservationLoc) {
        BSFixedString string;
        string.BSFixedString_ctor_2();
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pObservationLoc = location;
        string.BSFixedString_dtor();
    }
    bool bendPursuitLoc;
    apLoadGameBuffer->LoadDataEndian(&bendPursuitLoc, sizeof(bendPursuitLoc), sizeof(bendPursuitLoc));
    if (bendPursuitLoc) {
        BSFixedString string;
        string.BSFixedString_ctor_2();
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pEndPursuitLoc = location;
        string.BSFixedString_dtor();
    }
}
}   // namespace f4m_1406e76c0

// @f4 0x1406e7890
// BGSProcedureKeepAnEyeOnExecState::InitLoadGame   bgsprocedurekeepaneyeon.cpp:321
namespace f4m_1406e78a0 {
struct FUN_1406ca410_Sub {
    void* vtable;
};

struct FUN_1406ca410_Obj {
    uint64_t unk00;
    FUN_1406ca410_Sub* unk08;
    FUN_1406ca410_Sub* unk10;
};

extern "C" void BGSProcedureKeepAnEyeOnExecState_InitLoadGame(FUN_1406ca410_Obj* self, void* arg)
{
    FUN_1406ca410_Sub* a = self->unk08;
    if (a != nullptr) {
        void** vt = *reinterpret_cast<void***>(a);
        reinterpret_cast<void(*)(FUN_1406ca410_Sub*)>(vt[0x1A])(a);
    }
    FUN_1406ca410_Sub* b = self->unk10;
    if (b != nullptr) {
        void** vt = *reinterpret_cast<void***>(b);
        reinterpret_cast<void(*)(FUN_1406ca410_Sub*, void*)>(vt[0x1A])(b, arg);
    }
}
}   // namespace f4m_1406e78a0

// @f4 0x1406e78f0
// <lambda_9f3e95f3b66e72b318ec41be8cb6e6c9>::operator()   aiprocess.h:1380
namespace f4m_1406e7900 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_9f3e95f3_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1406e7900

// @f4 0x1406e7920
// <lambda_417dc93f307a5924d0804cdbd894110a>::operator()   aiprocess.h:1395
namespace f4m_1406e7930 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_417dc93f_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406e7930

// @f4 0x1406e7940
// UnitTestBGSProcedureKeepAnEyeOn   bgsprocedurekeepaneyeon.cpp:353
namespace f4m_1406e7950 {
struct BSFixedString_1406e7950 {
    const char* data;
};

struct _Obj_1406e7950 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406e7950 {
    void** vtbl;
    _Obj_1406e7950* GetObj() {
        typedef _Obj_1406e7950* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406e7950 {
    const char* key;
    _Val_1406e7950* val;
    _Entry_1406e7950* next;
};

extern "C" {
    extern BSFixedString_1406e7950 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406e7950 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406e7950* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406e7950* entries;

    _Entry_1406e7950* Find(uint32_t h, const BSFixedString_1406e7950& key) {
        _Entry_1406e7950* res = 0;
        if (entries) {
            _Entry_1406e7950* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_1406e7950* BSTSingletonImplicit_QInstance();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406e7950() {
    _Table_1406e7950* tbl = BSTSingletonImplicit_QInstance();
    const BSFixedString_1406e7950& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_1406e7950* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406e7950* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406e7950

// @f4 0x1406e7a00
// <lambda_79b31705896b2e1007493740aa0f0e33>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406e7a10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_79b31705_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e7a10

// @f4 0x1406e7a80
// <lambda_2228a8932e500b95639eea061e4fa0d7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406e7a90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2228a893_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e7a90

// @f4 0x1406e7b30
// <lambda_9462286255ede7fe67e5727dd048139b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406e7b40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_94622862_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406e7b40

// @f4 0x1406e7b50
// <lambda_9462286255ede7fe67e5727dd048139b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406e7b60 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_94622862(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406e7b60

// @f4 0x1406e7ba0
// <lambda_d714a6b4b9a7a0a0eb1895001aace66b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406e7bb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d714a6b4_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1406e7bb0

// @f4 0x1406e7bf0
// <lambda_d714a6b4b9a7a0a0eb1895001aace66b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406e7c00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d714a6b4(ManagedObject* const& object)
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
}   // namespace f4m_1406e7c00

// @f4 0x1406e7c70
// <lambda_8ae0a2d9baeac3fd4b6f80e85ab632a2>::operator()   aiprocess.h:1441
namespace f4m_1406e7c80 {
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
int lambda_8ae0a2d9_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e7c80

// @f4 0x1406e7cb0
// <lambda_66f713dbadcefc69d52333a40ee3bd7f>::operator()   aiprocess.h:1453
namespace f4m_1406e7cc0 {
void BSTArray_Add_2(void* apArg1);

int lambda_66f713db_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1406e7cc0

// @f4 0x1406e7cf0
// <lambda_008a91abd0d3f19c525d6fe37cfef026>::operator()   aiprocess.h:1441
namespace f4m_1406e7d00 {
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
int lambda_008a91ab_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e7d00

// @f4 0x1406e7d20
// BGSProcedureBase::GetParam<IPackageDataAIWorldLocationHandle>   bgsprocedure.h:180
namespace f4m_1406e7d30 {
// Looks the element up in the owner.  src: reasoned name
extern "C" void* BGSProcedureBase_ParameterArray_GetParam(void* aOwner, int aIndex, void* aKey);

// Looks the element up and returns its container.
// src: reasoned name
void* BGSProcedureBase_GetParam(void* a1, void** a2, int a3)
{
    void* key = *(void**)((char*)*a2 + 0x10);
    void* result = BGSProcedureBase_ParameterArray_GetParam((char*)a1 + 8, a3, key);
    if (result != NULL)
        return (char*)result - 8;
    return NULL;
}
}   // namespace f4m_1406e7d30

// @f4 0x1406e7d50
// AutoRegisterCreator<BGSProcedureKeepAnEyeOn,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureKeepAnEyeOn,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_1406e7d60 {
class BSFixedString;
class IProcedure;
class BGSProcedureKeepAnEyeOn;

template <class Product, class Base>
struct BSTDerivedCreator {};

template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance();

    void* vtable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        Manager::BSTSingletonImplicit_QInstance()->factories.BSTScatterTableBase_SetAtImpl(key, factory);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, Manager>
{
public:
    AutoRegisterCreator(const BSFixedString& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor(const BSFixedString& key);
};

typedef AutoRegisterCreator<BGSProcedureKeepAnEyeOn,
    BSTCreateFactoryManager<BSFixedString, IProcedure, 256> > KeepAnEyeOnCreator;

template <>
KeepAnEyeOnCreator* KeepAnEyeOnCreator::AutoRegisterCreator_ctor(const BSFixedString& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace f4m_1406e7d60

// @f4 0x1406e7da0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOn,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOn,IProced   bstfactory.h:205
namespace f4m_1406e7db0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf6940;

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
    object->vtable = &DAT_142cf6940;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406e7db0

// @f4 0x1406e7df0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureKeepAnEyeOnParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureKeepAnEyeOnParamTypes>
namespace f4m_1406e7e00 {
struct ProcedureCondition;
struct ConditionArrayStorage
{
    ProcedureCondition* entries;
    uint32_t capacity;
    uint32_t count;
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureKeepAnEyeOnParamTypes[];

ConditionArrayStorage* BSTArrayHeapAllocator_ctor(ConditionArrayStorage* storage);
uint32_t* BSTArrayBase_ctor(uint32_t* count);

struct ConditionArray
{
    ConditionArrayStorage storage;
    uint32_t count;
};

struct ProcedureConditions
{
    ConditionArray array;
    bool active;

    ProcedureConditions()
    {
        BSTArrayHeapAllocator_ctor(&array.storage);
        BSTArrayBase_ctor(&array.count);
        active = false;
    }
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : procedureFlags(0), parent(0) {}

    virtual void Execute();

    ProcedureConditions conditions;
    uint32_t procedureFlags;
    BGSProcedureBase* parent;
};

template<class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped : public Base
{
public:
    BGSProcedureTyped() {}
    BGSProcedureTyped* BGSProcedureTyped_ctor();
};

template<>
BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>*
BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::BGSProcedureTyped_ctor()
{
    this->BGSProcedureTyped::BGSProcedureTyped();
    return this;
}
}   // namespace f4m_1406e7e00

// @f4 0x1406e7e50
// BGSProcedureKeepAnEyeOn::BGSProcedureKeepAnEyeOn   bgsprocedurekeepaneyeon.h:50
namespace f4m_1406e7e60 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureKeepAnEyeOn)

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
class BGSProcedureKeepAnEyeOn : public BGSProcedureBase
{
public:
    BGSProcedureKeepAnEyeOn();
};

BGSProcedureKeepAnEyeOn::BGSProcedureKeepAnEyeOn()
{
}
}   // namespace f4m_1406e7e60

// @f4 0x1406e7f10
// AutoRegisterCreator<BGSProcedureKeepAnEyeOn,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406e7f20 {
// MemoryManager::Instance's inline storage for its allocation bookkeeping.
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
// IBSTCreator<IProcedure>::`vftable'.
extern const unsigned char DAT_142c49d38[];

void MemoryManager_Deallocate(unsigned char* buffer, void* ptr, bool freeBlock); // MemoryManager::Deallocate
void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* initFence);      // MemoryManager::UpdateInitState

struct AutoRegisterCreator
{
    const unsigned char* vftable;
};

// AutoRegisterCreator<BGSProcedureKeepAnEyeOn,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor' // src: PDB 1.10.155
AutoRegisterCreator* AutoRegisterCreator_scalar_deleting_destructor(AutoRegisterCreator* creator, unsigned char flags)
{
    creator->vftable = DAT_142c49d38;
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_1406e7f20

// @f4 0x1406e7f60
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureKeepAnEyeOn,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
namespace f4m_1406e7f70 {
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
}   // namespace f4m_1406e7f70

// @f4 0x1406e7fb0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureKeepAnEyeOnParamTypes>::`scalar deleting destructor'
namespace f4m_1406e7fc0 {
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
}   // namespace f4m_1406e7fc0

// @f4 0x1406e8010
// BSTDerivedCreator<BGSProcedureKeepAnEyeOn,IProcedure>::`scalar deleting destructor'
namespace f4m_1406e8020 {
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
//   BSTDerivedCreator<BGSProcedureKeepAnEyeOn, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureKeepAnEyeOn_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e8020

// @f4 0x1406e8060
// BGSProcedureKeepAnEyeOn::`scalar deleting destructor'
namespace f4m_1406e8070 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureKeepAnEyeOn, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureKeepAnEyeOn
{
public:
	virtual ~BGSProcedureKeepAnEyeOn() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureKeepAnEyeOn_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureKeepAnEyeOn::BGSProcedureKeepAnEyeOn_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureKeepAnEyeOn::~BGSProcedureKeepAnEyeOn();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406e8070

// @f4 0x1406e8160
// BSTDerivedCreator<BGSProcedureKeepAnEyeOn,IProcedure>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406e8170 {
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
}   // namespace f4m_1406e8170
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e8180
// BGSProcedureKeepAnEyeOn::GetMentalOnly   bgsprocedurekeepaneyeon.h:57
namespace f4m_1406e8190 {
class BGSProcedureKeepAnEyeOn;

bool BGSProcedureKeepAnEyeOn_GetMentalOnly(const BGSProcedureKeepAnEyeOn*)
{
    return true;
}
}   // namespace f4m_1406e8190

// @f4 0x1406e8190
// BGSProcedureTyped<BGSProcedureBase,&kProcedureKeepAnEyeOnParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1406e81a0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureKeepAnEyeOnParamTypes_f[];

uint8_t BGSProcedureTyped_GetParamRequired(const void*, uint32_t index)
{
    return kProcedureKeepAnEyeOnParamTypes_f[index].type;
}
}   // namespace f4m_1406e81a0

// @f4 0x1406e81b0
// DetectionState::Q360LOS   detectionstate.h:40
namespace f4m_1406e81c0 {
struct Object_1406e81c0
{
    uint32_t DetectionState_Q360LOS() const;

    uint8_t unk00[0x50];
    uint32_t unkBits : 3; // 0x50
    uint32_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t Object_1406e81c0::DetectionState_Q360LOS() const
{
    return flag;
}
}   // namespace f4m_1406e81c0

// @f4 0x1406e81c0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureKeepAnEyeOnParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_1406e81d0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureKeepAnEyeOnParamTypes_f[];

const char* BGSProcedureTyped_QExpectedParamName(const void*, uint32_t index)
{
    return kProcedureKeepAnEyeOnParamTypes_f[index].name;
}
}   // namespace f4m_1406e81d0

// @f4 0x1406e81e0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureKeepAnEyeOnParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_1406e81f0 {
extern "C" {
    extern void* DAT_14373f278[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373f278[index];
}
}   // namespace f4m_1406e81f0

// @f4 0x1406e8200
// BGSProcedureTyped<BGSProcedureBase,&kProcedureKeepAnEyeOnParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_1406e8210 {
// BGSProcedureTyped_QExpectedParamTypeName: calls virtual function 1 of the object in entry a_index of the table DAT_14373f278.
// src: reasoned (name unknown)
class Inner_1406e8210 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406e8210 {
    Inner_1406e8210* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406e8210 DAT_14373f278[];

struct Object_1406e8210 {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index);
};

void Object_1406e8210::BGSProcedureTyped_QExpectedParamTypeName(uint32_t a_index)
{
    DAT_14373f278[a_index].object->Unk01();
}
}   // namespace f4m_1406e8210

// @f4 0x1406e8220
// BGSProcedureTyped<BGSProcedureBase,&kProcedureKeepAnEyeOnParamTypes>::QType   bgsprocedure.h:313
namespace f4m_1406e8230 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureKeepAnEyeOnParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406e8230

// @f4 0x1406e8230
// BGSProcedureTyped<BGSProcedureBase,&kProcedureKeepAnEyeOnParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_1406e8240 {
// Returns the address of the static data object bound at this address.
extern "C" const char BGSProcedureTyped_ProcedureTypeName;

const char* BGSProcedureTyped_QTypeS()
{
    return &BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_1406e8240

// @f4 0x142a5cf90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a5cfa0 {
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
}   // namespace f4m_142a5cfa0

// @f4 0x142a5cfc0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a5cfd0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a5cfd0

// @f4 0x142a5cfd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a5cfe0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a5cfe0

// @f4 0x142a5cfe0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a5cff0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a5cff0

// @f4 0x142a5cff0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a5d000 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a5d000

// @f4 0x142a5d000
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a5d010 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a5d010

// @f4 0x142a5d010
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5d020 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142a5d020

// @f4 0x142a5d030
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureKeepAnEyeOnParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142a5d040 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142a5d040

// @f4 0x142a5d050
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d060 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a5d060

// @f4 0x142a5d070
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d080 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName_2()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a5d080

// @f4 0x142a5d090
// `dynamic initializer for 'BGSTypedItem<BGSProcedureKeepAnEyeOnExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d0a0 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_3();

void init_TypeName_3()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a5d0a0

// @f4 0x142a5d0b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d0c0 {
extern unsigned char BGSTypedItem_TypeName_4[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_4();

void init_TypeName_4()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a5d0c0

// @f4 0x142a5d0d0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d0e0 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_5()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a5d0e0

// @f4 0x142a5d0f0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d100 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_6()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a5d100

// @f4 0x142a5d110
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d120 {
extern char BGSTypedItem_TypeName_7;

void BSFixedString_ctor_2(void* string);   // default constructor of the global's type
void destroy_TypeName_7();
int atexit_f(void (*function)());

// Constructs BGSTypedItem_TypeName_7 and schedules its destructor destroy_TypeName_7 for exit.
void init_TypeName_7()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a5d120

// @f4 0x142a5d130
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d140 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_8()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a5d140

// @f4 0x142a5d150
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d160 {
extern unsigned char BGSTypedItem_TypeName_9[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_9();

void init_TypeName_9()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a5d160

// @f4 0x142a5d170
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d180 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_10()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a5d180

// @f4 0x142a5d190
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d1a0 {
extern unsigned char BGSTypedItem_TypeName_11[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_11();

void init_TypeName_11()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_142a5d1a0

// @f4 0x142a5d1b0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a5d1c0 {
extern unsigned char BGSTypedItem_TypeName_12[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_12();

void init_TypeName_12()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_12);
    atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_142a5d1c0

// @f4 0x142a5d1d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a5d1e0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a5d1e0

// @f4 0x142a5d1f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a5d200 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a5d200

// @f4 0x142a5d210
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a5d220 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a5d220

// @f4 0x142a5d220
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a5d230 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a5d230

// @f4 0x142a5d240
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a5d250 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a5d250

// @f4 0x142a5d260
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a5d270 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a5d270

// @f4 0x142a5d280
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a5d290 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a5d290

// @f4 0x142a5d2a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a5d2b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a5d2b0

// @f4 0x142a5d2c0
// `dynamic initializer for 'kProcedureKeepAnEyeOnParamTypes''   bgsprocedurekeepaneyeon.cpp:60
namespace f4m_142a5d2d0 {
extern const char* DAT_14373f288;
extern const char* DAT_14373f2a0;
extern int DAT_1458cd1b0;
extern int DAT_145a05138;
extern unsigned char DAT_142c49c98[];
extern unsigned char DAT_142cf2de8[];
extern unsigned char DAT_14373f280;
extern unsigned char DAT_14373f298;
extern unsigned char DAT_14373f2b0;
extern void* DAT_14373f278;
extern void* DAT_14373f290;
extern void* DAT_14373f2a8;
extern void* DAT_1458cd1a8;
extern void* DAT_145a05130;
void* atexit_f(void (*)());
void QInstanceS_2_destroy_Instance();
void QInstanceS_2_destroy_Instance_2();

void init_kProcedureKeepAnEyeOnParamTypes()
{
    if ((DAT_1458cd1b0 & 1) == 0)
    {
        DAT_1458cd1b0 = DAT_1458cd1b0 | 1;
        DAT_1458cd1a8 = DAT_142c49c98;
        atexit_f(QInstanceS_2_destroy_Instance);
    }
    DAT_14373f280 = 0;
    DAT_14373f278 = &DAT_1458cd1a8;
    DAT_14373f288 = "ObservationArea";
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05130 = DAT_142cf2de8;
        DAT_145a05138 = DAT_145a05138 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373f298 = 1;
    DAT_14373f290 = &DAT_145a05130;
    DAT_14373f2a0 = "EndPursuitArea";
    if ((DAT_145a05138 & 1) == 0)
    {
        DAT_145a05130 = DAT_142cf2de8;
        DAT_145a05138 = DAT_145a05138 | 1;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    DAT_14373f2a8 = &DAT_145a05130;
    DAT_14373f2b0 = 0;
}
}   // namespace f4m_142a5d2d0

// @f4 0x142a5d3b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a5d3c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a055c4;
extern float DAT_145a055c8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a055c4 = fBS2HkScaleSC_f;
	DAT_145a055c8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a5d3c0

// @f4 0x142a5d3e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a5d3f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a055b4;
extern float DAT_145a055b8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a055b4 = fHk2BSScaleSC;
	DAT_145a055b8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a5d3f0

// @f4 0x142bbaca0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbacb0 {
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
}   // namespace f4m_142bbacb0

// @f4 0x142bbad00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbad10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbad10

// @f4 0x142bbad10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbad20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbad20

// @f4 0x142bbad20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbad30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bbad30

// @f4 0x142bbad30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbad40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bbad40

// @f4 0x142bbad40
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bbad50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bbad50

// @f4 0x142bbad50
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureKeepAnEyeOnParamTypes>::ProcedureTypeName''
namespace f4m_142bbad60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bbad60

// @f4 0x142bbad60
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bbad70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bbad70

// @f4 0x142bbad70
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbad80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bbad80

// @f4 0x142bbad80
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureKeepAnEyeOnExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbad90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bbad90

// @f4 0x142bbad90
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bbada0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bbada0

// @f4 0x142bbada0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbadb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bbadb0

// @f4 0x142bbadb0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbadc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bbadc0

// @f4 0x142bbadc0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbadd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bbadd0

// @f4 0x142bbadd0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbade0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bbade0

// @f4 0x142bbade0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbadf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bbadf0

// @f4 0x142bbadf0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bbae00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bbae00

// @f4 0x142bbae00
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bbae10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_11() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bbae10

// @f4 0x142bbae10
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bbae20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142bbae20

// @f4 0x142bbae20
// `BGSProcedureKeepAnEyeOn::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureKeepAnEyeOn''
namespace f4m_142bbae30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureKeepAnEyeOn_f;

void InitSDM_2_destroy_autoRegBGSProcedureKeepAnEyeOn_2()
{
    autoRegBGSProcedureKeepAnEyeOn_f = &DAT_142c49d38;
}
}   // namespace f4m_142bbae30
