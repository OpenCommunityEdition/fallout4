#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140f394f0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140f39500 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140f39500

// @f4 0x140f39510
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140f39520 {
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
}   // namespace f4m_140f39520

// @f4 0x140f39550
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140f39560 {
struct Pair140f39560 { int value; };

Pair140f39560* lambda_3917b636_ctor(Pair140f39560* self, Pair140f39560* other)
{
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f39560

// @f4 0x140f39560
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f39570 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f39570

// @f4 0x140f395b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f395c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f395c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f395c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f395c0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140f395c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140f395c0** item)
{
    EntryManager140f395c0* manager = DAT_1458cd0a0;
    Entry140f395c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f395c0

// @f4 0x140f39600
// MovementHandlerAgentSprintActionTrigger::MovementHandlerAgentSprintActionTrigger   movementhandleragentsprintactiontrigger.cpp:45
namespace f4m_140f39610 {
extern "C" void MovementHandlerAgent_ctor(void* self);
extern "C" void* DAT_142d47ff8;
extern "C" void* DAT_142d48070;
extern "C" void* DAT_142d48098;

struct MovementHandlerAgentSprintActionTrigger_140f39610 {
    void* vtable0;
    uint64_t unk08;
    uint64_t unk10;
    void* vtable18;
    void* vtable20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint16_t unk3c;
    uint16_t unk3e;
};

extern "C" MovementHandlerAgentSprintActionTrigger_140f39610* MovementHandlerAgentSprintActionTrigger_ctor(MovementHandlerAgentSprintActionTrigger_140f39610* self)
{
    MovementHandlerAgent_ctor(self);
    self->vtable0 = &DAT_142d47ff8;
    self->vtable18 = &DAT_142d48070;
    self->vtable20 = &DAT_142d48098;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk3c = 0;
    return self;
}
}   // namespace f4m_140f39610

// @f4 0x140f39650
// MovementHandlerAgentSprintActionTrigger::~MovementHandlerAgentSprintActionTrigger   movementhandleragentsprintactiontrigger.cpp:51
namespace f4m_140f39660 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	void** pVtable20;
};
extern void* DAT_142d47ff8[];
extern void* DAT_142d48070[];
extern void* DAT_142d47fc8[];
void IMovementInterface_dtor(void* apThis);
void MovementHandlerAgent_dtor(Object* apThis);

void MovementHandlerAgentSprintActionTrigger_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d47ff8;
	apThis->pVtable18 = DAT_142d48070;
	apThis->pVtable20 = DAT_142d47fc8;
	IMovementInterface_dtor(&apThis->pVtable20);
	MovementHandlerAgent_dtor(apThis);
}
}   // namespace f4m_140f39660

// @f4 0x140f396a0
// MovementHandlerAgentSprintActionTrigger::GetAgentType   movementhandleragentsprintactiontrigger.cpp:58
namespace f4m_140f396b0 {
extern int DAT_145ad3a98;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementHandlerAgentSprintActionTrigger_GetAgentType()
{
    if ((DAT_145ad3a98 & 1) == 0)
    {
        DAT_145ad3a98 = DAT_145ad3a98 | 1;
        BSFixedString_ctor(typeString_f, "Sprint Action Trigger");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_140f396b0

// @f4 0x140f39700
// MovementHandlerAgentSprintActionTrigger::QClassAgentType   movementhandleragentsprintactiontrigger.cpp:66
namespace f4m_140f39710 {
extern int DAT_145ad3a98;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementHandlerAgentSprintActionTrigger_QClassAgentType()
{
    if ((DAT_145ad3a98 & 1) == 0)
    {
        DAT_145ad3a98 = DAT_145ad3a98 | 1;
        BSFixedString_ctor(typeString_f, "Sprint Action Trigger");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_140f39710

// @f4 0x140f39760
// MovementHandlerAgentSprintActionTrigger::GetAgentSaveType   movementhandleragentsprintactiontrigger.cpp:75
namespace f4m_140f39770 {
uint8_t MovementHandlerAgentSprintActionTrigger_GetAgentSaveType()
{
    return 0x86;
}
}   // namespace f4m_140f39770

// @f4 0x140f39770
// MovementHandlerAgentSprintActionTrigger::QClassAgentSaveType   movementhandleragentsprintactiontrigger.cpp:83
namespace f4m_140f39780 {
uint8_t MovementHandlerAgentSprintActionTrigger_QClassAgentSaveType()
{
    return 0x86;
}
}   // namespace f4m_140f39780

// @f4 0x140f39780
// MovementHandlerAgentSprintActionTrigger::RegisterWithController   movementhandleragentsprintactiontrigger.cpp:93
namespace f4m_140f39790 {
class IMovementControllerRegisterInterface;
class BSFixedString;

class IMovementControllerRegisterInterface
{
public:
    virtual void Unknown00();
    virtual void Register(BSFixedString* apName, void* apData);
};

struct MovementSetSprinting
{
    uint8_t unk00[0x20];
    void* pData;       // +0x20
    uint8_t unk28[0x8];
    IMovementControllerRegisterInterface* pRegisterInterface; // +0x30
};

extern char DAT_145ad3030[];
extern uint32_t DAT_145ad3038;
extern char DAT_142d47948[];
extern void QClassType_2_destroy_typeString();

void BSFixedString_ctor(BSFixedString* apString, const char* apText);
void atexit_f(void (*apFunction)());

// src: PC_PDB_2019 0x140f39790
void MovementHandlerAgentSprintActionTrigger_RegisterWithController(MovementSetSprinting* self, IMovementControllerRegisterInterface* pRegisterInterface)
{
    self->pRegisterInterface = pRegisterInterface;
    void* outParam = &self->pData;
    uint32_t flags = DAT_145ad3038;
    if ((flags & 1) == 0)
    {
        DAT_145ad3038 = flags | 1;
        BSFixedString_ctor((BSFixedString*)DAT_145ad3030, DAT_142d47948);
        atexit_f(QClassType_2_destroy_typeString);
    }
    self->pRegisterInterface->Register((BSFixedString*)DAT_145ad3030, outParam);
}
}   // namespace f4m_140f39790

// @f4 0x140f397f0
// MovementHandlerAgentSprintActionTrigger::UnregisterWithController   movementhandleragentsprintactiontrigger.cpp:106
namespace f4m_140f39800 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*);
};

extern int DAT_145ad3038;
extern unsigned char DAT_145ad3030[];
void* BSFixedString_ctor(void*, const char*);
void* atexit_f(void (*)());
void QClassType_2_destroy_typeString_2();

void MovementHandlerAgentSprintActionTrigger_UnregisterWithController(Object* apArg1)
{
    if (apArg1->m30 != 0)
    {
        if ((DAT_145ad3038 & 1) == 0)
        {
            DAT_145ad3038 = DAT_145ad3038 | 1;
            BSFixedString_ctor(DAT_145ad3030, "IMovementSetSprinting");
            atexit_f(QClassType_2_destroy_typeString_2);
        }
        apArg1->m30->vf4(DAT_145ad3030);
        apArg1->m30 = 0;
    }
}
}   // namespace f4m_140f39800

// @f4 0x140f39860
// MovementHandlerAgentSprintActionTrigger::Init   movementhandleragentsprintactiontrigger.cpp:120
namespace f4m_140f39870 {
struct Source {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(uint32_t& result);
};

struct Destination {
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

void MovementHandlerAgentSprintActionTrigger_Init(Destination* object, Source* source)
{
    uint32_t result;
    source->unknown020(result);
    object->unknown038 = result;
}
}   // namespace f4m_140f39870

// @f4 0x140f39890
// MovementHandlerAgentSprintActionTrigger::Activate   movementhandleragentsprintactiontrigger.cpp:127
namespace f4m_140f398a0 {
struct Object;
class Type1_10;
struct Result1;
struct Local8;
struct Result2;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
	char pad18[0x10];
	unsigned int u28;
	unsigned int u2c;
};

class Type1_10
{

public:
	virtual void V0();
	virtual unsigned int V1();
};

struct Result1
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Local8
{
	char pad00[0x8];
};

struct Result2
{
	unsigned int u0;
};

Result1* TESForm_GetFormByNumericID(unsigned int);
Result2* Actor_GetActorHandle(Result1*, void*);

void MovementHandlerAgentSprintActionTrigger_Activate(Object* apThis)
{
	Local8 kLocal8;
	unsigned int r0 = apThis->p10->V1();
	unsigned int v0 = (unsigned int)r0;
	apThis->u28 = (unsigned int)r0;
	Result1* r1 = TESForm_GetFormByNumericID(v0);
	if (r1)
	{
	if (r1->u1a == 0x41)
	{
	Result2* r2 = Actor_GetActorHandle(r1, &kLocal8);
	apThis->u2c = r2->u0;
	}
	}
}
}   // namespace f4m_140f398a0

// @f4 0x140f39d90
// MovementHandlerAgentSprintActionTrigger::UpdateLargeDelta   movementhandleragentsprintactiontrigger.cpp:243
namespace f4m_140f39da0 {
class MovementHandlerAgentSprintActionTrigger;

// src: RTTI (slot 3 of MovementHandlerAgentSprintActionTrigger's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementHandlerAgentSprintActionTrigger_UpdateLargeDelta(MovementHandlerAgentSprintActionTrigger* object)
{
}
}   // namespace f4m_140f39da0

// @f4 0x140f39da0
// MovementHandlerAgentSprintActionTrigger::SetSprinting   movementhandleragentsprintactiontrigger.cpp:276
namespace f4m_140f39db0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    unsigned char unk1c;
};
void MovementHandlerAgentSprintActionTrigger_SetSprinting(UnknownRecord* record, unsigned char value)
{
    record->unk1c = value;
}
}   // namespace f4m_140f39db0

// @f4 0x140f39db0
// MovementHandlerAgentSprintActionTrigger::SetCrippled   movementhandleragentsprintactiontrigger.cpp:298
namespace f4m_140f39dc0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    unsigned char unk1c;
    unsigned char unk1d;
};
void MovementHandlerAgentSprintActionTrigger_SetCrippled(UnknownRecord* record, unsigned char value)
{
    record->unk1d = value;
}
}   // namespace f4m_140f39dc0

// @f4 0x140f39dc0
// MovementHandlerAgentSprintActionTrigger::GetIsSprinting   movementhandleragentsprintactiontrigger.cpp:305
namespace f4m_140f39dd0 {
// MovementHandlerAgentSprintActionTrigger_GetIsSprinting: calls virtual function 31 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_140f39dd0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();  // F8
};

struct Object_140f39dd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140f39dd0* inner;  // 10

    void MovementHandlerAgentSprintActionTrigger_GetIsSprinting();
};

void Object_140f39dd0::MovementHandlerAgentSprintActionTrigger_GetIsSprinting()
{
    inner->Unk1F();
}
}   // namespace f4m_140f39dd0

// @f4 0x140f39de0
// MovementHandlerAgentSprintActionTrigger::CanSprint   movementhandleragentsprintactiontrigger.cpp:312
namespace f4m_140f39df0 {
struct Self140f39df0 {
    void* f00;
    void* f08;
    void* f10;
    char f18;
    char f19;
    char f1a;
    char f1b;
    char f1c;
    char value;
};

// src: reasoned — tests a byte field for zero
bool MovementHandlerAgentSprintActionTrigger_CanSprint(Self140f39df0* self)
{
    return !self->value;
}
}   // namespace f4m_140f39df0

// @f4 0x140f39df0
// MovementHandlerAgentSprintActionTrigger::SaveGame   movementhandleragentsprintactiontrigger.cpp:251
namespace f4m_140f39e00 {
struct VTable_140f39e00 {
    uint64_t unk_field_1[4];
    void (*func20)(void* self, uint32_t value);
    uint64_t unk_field_2[5];
    void (*func50)(void* self, uint8_t value);
};

struct Obj_140f39e00 {
    uint64_t unk_field_3[7];
    uint32_t field38;
    uint8_t field3c;
    uint8_t field3d;
};

extern "C" void MovementHandlerAgentSprintActionTrigger_SaveGame(Obj_140f39e00* self, void* target)
{
    VTable_140f39e00* vtbl = *reinterpret_cast<VTable_140f39e00**>(target);
    vtbl->func20(target, self->field38);
    VTable_140f39e00* vtbl2 = *reinterpret_cast<VTable_140f39e00**>(target);
    vtbl2->func50(target, self->field3c);
    VTable_140f39e00* vtbl3 = *reinterpret_cast<VTable_140f39e00**>(target);
    vtbl3->func50(target, self->field3d);
}
}   // namespace f4m_140f39e00

// @f4 0x140f39e40
// MovementHandlerAgentSprintActionTrigger::LoadGame   movementhandleragentsprintactiontrigger.cpp:261
namespace f4m_140f39e50 {
// src: reasoned layout from this function: the load stream's virtual readers
class SprintLoadStream {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void ReadUInt32(uint32_t* value);
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void ReadBool(bool* value);
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual uint32_t GetVersion();
};

// src: RTTI (.?AVMovementHandlerAgentSprintActionTrigger@@); fields from this function
struct SprintActionTriggerLoadView {
    uint8_t unk00[0x38];
    uint32_t unk38;   // 38
    bool unk3C;       // 3C
    bool unk3D;       // 3D
};

// src: RTTI (slot 12 of MovementHandlerAgentSprintActionTrigger's vtable); the function's name is not known. Reads
// the value at +0x38 and the flags at +0x3C and +0x3D; saves older than version 0x24 hold one more flag, skipped.
void MovementHandlerAgentSprintActionTrigger_LoadGame(SprintActionTriggerLoadView* agent, SprintLoadStream* stream)
{
    {
        uint32_t value;
        stream->ReadUInt32(&value);
        agent->unk38 = value;
        stream->ReadBool(&agent->unk3C);
        if (stream->GetVersion() < 0x24) {
            stream->ReadBool(reinterpret_cast<bool*>(&value));   // the old flag, read into the spent value and dropped
        }
    }
    stream->ReadBool(&agent->unk3D);
}
}   // namespace f4m_140f39e50

// @f4 0x140f39eb0
// MovementHandlerAgentSprintActionTrigger::DoSprintAction   movementhandleragentsprintactiontrigger.cpp:319
namespace f4m_140f39ec0 {
class MovementHandlerAgentSprintActionTrigger
{
public:
    void DoSprintAction(bool abSprint);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t hActor;
};

struct Provider_140f39ec0
{
    uint64_t unk00[0x3b];
    void* entries[2];
};

struct ResultShared_140f39ec0
{
    virtual void unk00() {}
    virtual void release() {}
    long refCount;
};

struct ResultObject_140f39ec0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ResultShared_140f39ec0 shared;
};

struct FixedString_140f39ec0
{
    void* data;
};

struct ActionData_140f39ec0
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    FixedString_140f39ec0 name1;
    FixedString_140f39ec0 name2;
    uint32_t unk38;
    uint32_t unk3c;
    __m128i unk40;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
};

extern void* DAT_142c4a2a8;
extern void* DAT_142c4a270;

Provider_140f39ec0* BSTSingletonImplicit_QInstance();
void BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* inner, void** result);
bool Actor_GetMobilityCrippled(ResultObject_140f39ec0* object);
void BSFixedString_ctor_2(FixedString_140f39ec0* str);
void BSFixedString_dtor(FixedString_140f39ec0* str);
struct ActionInputData { float value; };
void ActionInput_ctor(ActionData_140f39ec0* action, int kind, ResultObject_140f39ec0* object, void* selected, void* unused, ActionInputData input);
void TESActionData_DoIt(ActionData_140f39ec0* action);
void ActionInput_dtor(ActionData_140f39ec0* action);

// src: PC_PDB_2019 0x140f39ec0
void MovementHandlerAgentSprintActionTrigger::DoSprintAction(bool abSprint)
{
    Provider_140f39ec0* provider = BSTSingletonImplicit_QInstance();
    uint8_t flag = (uint8_t)abSprint;
    void* selected = provider->entries[flag ? -1 : 0];

    void* rawResult = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&hActor, &rawResult);
    ResultObject_140f39ec0* result = (ResultObject_140f39ec0*)rawResult;

    if (result != 0)
    {
        if (!abSprint || !Actor_GetMobilityCrippled(result))
        {
            ActionInputData input = {0.0f};
            ActionData_140f39ec0 action;

            ActionInput_ctor(&action, 2, result, selected, 0, input);
            BSFixedString_ctor_2(&action.name1);
            BSFixedString_ctor_2(&action.name2);

            action.unk38 = 0;
            action.unk40 = _mm_setzero_si128();
            action.unk50 = 0;
            action.unk58 = 0;
            action.vtable = &DAT_142c4a2a8;

            TESActionData_DoIt(&action);

            action.vtable = &DAT_142c4a270;
            BSFixedString_dtor(&action.name2);
            BSFixedString_dtor(&action.name1);
            ActionInput_dtor(&action);
        }

        ResultShared_140f39ec0* shared = &result->shared;
        if ((_InterlockedExchangeAdd(&shared->refCount, -1) - 1 & 0x3ff) == 0)
            shared->release();
    }
}
}   // namespace f4m_140f39ec0

// @f4 0x140f3a010
// <lambda_8b0a9800f09fd30ded8cf9e652f8957c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f3a020 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8b0a9800_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f3a020

// @f4 0x140f3a090
// <lambda_e34e16677697b3ca16a46345918ef6ce>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f3a0a0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e34e1667_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f3a0a0

// @f4 0x140f3a120
// <lambda_2b8995e12c8e4033203f218f0dcb792f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f3a130 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2b8995e1_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f3a130

// @f4 0x140f3a140
// <lambda_2b8995e12c8e4033203f218f0dcb792f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f3a150 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_2b8995e1(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f3a150

// @f4 0x140f3a190
// <lambda_dd64c516fa110f838da56a41a2fcb1f7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f3a1a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_dd64c516_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f3a1a0

// @f4 0x140f3a1e0
// <lambda_dd64c516fa110f838da56a41a2fcb1f7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f3a1f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_dd64c516(ManagedObject* const& object)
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
}   // namespace f4m_140f3a1f0

// @f4 0x140f3a250
// BSPathingStreamRead::ReadEnum<enum MovementHandlerAgentSprintActionTrigger::SPRINT_AGENT_STATE>   bspathingstream.h:142
namespace f4m_140f3a260 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source140f3a260 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum(Source140f3a260* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_140f3a260

// @f4 0x140f3a270
// AutoRegisterCreator<MovementHandlerAgentSprintActionTrigger,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementHandlerAgentSprintActionTrigger,BSTCreateFactoryManag   bstcreatefactory.h:124
namespace f4m_140f3a280 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d48170[];
extern const void* const DAT_142d48190[];

struct FixedString140f3a280 {
    const char* data;
};

struct FactoryManager140f3a280 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140f3a280* BSTSingletonImplicit_QInstance_2();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl(void* factories, const FixedString140f3a280& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140f3a280 {
    const void* const* vftable;

    AutoRegisterCreator140f3a280* AutoRegisterCreator_ctor(const FixedString140f3a280& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140f3a280* AutoRegisterCreator140f3a280::AutoRegisterCreator_ctor(const FixedString140f3a280& name)
{
    vftable = DAT_142d48170;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance_2()->factories, name, self);
    vftable = DAT_142d48190;
    return this;
}
}   // namespace f4m_140f3a280

// @f4 0x140f3a2c0
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementHa   bstfactory.h:205
namespace f4m_140f3a2d0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentSprintActionTrigger;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140f3a2d0

// @f4 0x140f3a310
// AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger>::AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger>   movementagent.h:166
namespace f4m_140f3a320 {
// Vtables stored into the object during construction.
extern void* DAT_142d48170;
extern void* DAT_142d481b0;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_2(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_142d48170;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_2(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_142d481b0;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_140f3a320

// @f4 0x140f3a410
// AutoRegisterCreator<MovementHandlerAgentSprintActionTrigger,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_140f3a420 {
struct MovementAgentCreator
{
    const void* vtable;
};
struct MemoryManager;

extern const void* const DAT_142c69048[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

MovementAgentCreator* AutoRegisterCreator_scalar_deleting_destructor(MovementAgentCreator* creator, uint32_t deleteFlags)
{
    creator->vtable = DAT_142c69048;
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_140f3a420

// @f4 0x140f3a460
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_140f3a470 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentSprintActionTrigger;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentSprintActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentSprintActionTrigger@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3a470

// @f4 0x140f3a4b0
// AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger>::`scalar deleting destructor'
namespace f4m_140f3a4c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentSprintActionTrigger;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T> struct AutoRegisterMovementAgentCreator;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentSprintActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentSprintActionTrigger@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentSprintActionTrigger@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentSprintActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterMovementAgentCreator@VMovementHandlerAgentSprintActionTrigger@@@@)
template <>
struct AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger> : public AutoRegisterCreator<MovementHandlerAgentSprintActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger>* object, unsigned int flags)
{
    object->AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger>::~AutoRegisterMovementAgentCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3a4c0

// @f4 0x140f3a500
// BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger,MovementAgent>::`scalar deleting destructor'
namespace f4m_140f3a510 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementHandlerAgentSprintActionTrigger;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentSprintActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3a510

// @f4 0x140f3a550
// IMovementSetSprinting::`scalar deleting destructor'
namespace f4m_140f3a560 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementSetSprinting, vtable slot 0 is its scalar deleting destructor)
class IMovementSetSprinting
{
public:
	virtual ~IMovementSetSprinting() { IMovementInterface_dtor(this); }

	void* IMovementSetSprinting_scalar_deleting_destructor(unsigned int flags);
};

void* IMovementSetSprinting::IMovementSetSprinting_scalar_deleting_destructor(unsigned int flags)
{
	this->IMovementSetSprinting::~IMovementSetSprinting();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f3a560

// @f4 0x140f3a5b0
// MovementHandlerAgentSprintActionTrigger::`scalar deleting destructor'
namespace f4m_140f3a5c0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// MovementHandlerAgentSprintActionTrigger (src: RTTI)
struct MovementHandlerAgentSprintActionTrigger {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
    const void* const* vtable20;
};

// src: RTTI vtable ??_7MovementHandlerAgentSprintActionTrigger@@6B@
extern const void* const DAT_142d47ff8[];
// src: RTTI vtable ??_7MovementHandlerAgentSprintActionTrigger@@6BIMovementHandlerAgent@@@
extern const void* const DAT_142d48070[];
// src: RTTI vtable ??_7IMovementSetSprinting@@6B@
extern const void* const DAT_142d47fc8[];
void IMovementInterface_dtor(void* object);
void MovementHandlerAgent_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementHandlerAgentSprintActionTrigger vtable)
MovementHandlerAgentSprintActionTrigger* MovementHandlerAgentSprintActionTrigger_ScalarDeletingDestructor(MovementHandlerAgentSprintActionTrigger* object, uint32_t flags)
{
    object->vtable = DAT_142d47ff8;
    object->vtableIMovementHandlerAgent = DAT_142d48070;
    object->vtable20 = DAT_142d47fc8;
    IMovementInterface_dtor(&object->vtable20);
    MovementHandlerAgent_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140f3a5c0

// @f4 0x140f3a640
// BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_140f3a650 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentSprintActionTrigger@@6B@
extern const void* const DAT_142d47ff8[];
// src: RTTI vtable ??_7MovementHandlerAgentSprintActionTrigger@@6BIMovementHandlerAgent@@@
extern const void* const DAT_142d48070[];
// src: RTTI vtable ??_7MovementHandlerAgentSprintActionTrigger@@6BIMovementSetSprinting@@@
extern const void* const DAT_142d48098[];

// MovementHandlerAgentSprintActionTrigger (src: RTTI), 0x40 bytes
struct MovementHandlerAgentSprintActionTrigger {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
    const void* const* vtableIMovementSetSprinting;
    uint64_t field28;
    uint64_t field30;
    uint32_t field38;
    uint16_t field3c;
    char unknown3e[0x02];
};

// base class constructor
void MovementHandlerAgent_ctor(MovementHandlerAgentSprintActionTrigger* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentSprintActionTrigger)
MovementHandlerAgentSprintActionTrigger* CreateMovementHandlerAgentSprintActionTrigger()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MovementHandlerAgentSprintActionTrigger* object = static_cast<MovementHandlerAgentSprintActionTrigger*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(MovementHandlerAgentSprintActionTrigger), 0, false));
    if (object) {
        MovementHandlerAgent_ctor(object);
        object->vtable = DAT_142d47ff8;
        object->vtableIMovementHandlerAgent = DAT_142d48070;
        object->vtableIMovementSetSprinting = DAT_142d48098;
        object->field28 = 0;
        object->field30 = 0;
        object->field38 = 0;
        object->field3c = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_140f3a650

// @f4 0x140f3a6d0
// BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger,MovementAgent>::Destroy   bstcreatefactory.h:111
namespace f4m_140f3a6e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementHandlerAgentSprintActionTrigger;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVMovementAgent@@)
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>* creator, MovementAgent* object)
{
    delete object;
}
}   // namespace f4m_140f3a6e0

// @f4 0x140f3a6f0
// IMovementQueryPathFollowing::FindClosestPointOnPath   imovementquerypathfollowing.h:111
namespace f4m_140f3a700 {
// Target at 0x140f3a700: thin wrapper around a virtual call at vtable slot 0x80.
struct TargetVtbl {
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void slot06() {}
    virtual void slot07() {}
    virtual void slot08() {}
    virtual void slot09() {}
    virtual void slot0a() {}
    virtual void slot0b() {}
    virtual void slot0c() {}
    virtual void slot0d() {}
    virtual void slot0e() {}
    virtual void slot0f() {}
    virtual void invoke(void* a, float* b, void* c, void* d) {}
};

void IMovementQueryPathFollowing_FindClosestPointOnPath(TargetVtbl* self, void* a, void* b, void* c)
{
    float zero = 0.0f;
    self->invoke(a, &zero, b, c);
}
}   // namespace f4m_140f3a700

// @f4 0x140f3a730
// MovementHandlerAgentSprintActionTrigger::GetWantSprinting   movementhandleragentsprintactiontrigger.cpp:284
namespace f4m_140f3a740 {
struct TargetStruct
{
    uint8_t unk00[0x1c];
    uint8_t unk1c;
    uint8_t unk1d;
};

extern "C" bool MovementHandlerAgentSprintActionTrigger_GetWantSprinting(TargetStruct* self)
{
    if (self->unk1c != 0)
    {
        if (self->unk1d == 0)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140f3a740

// @f4 0x140f3a750
// MovementHandlerAgentSprintActionTrigger::GetWantSprintingInternal   movementhandleragentsprintactiontrigger.cpp:291
namespace f4m_140f3a760 {
struct TargetStruct
{
    uint8_t unk00[0x3c];
    uint8_t unk3c;
    uint8_t unk3d;
};

extern "C" bool MovementHandlerAgentSprintActionTrigger_GetWantSprintingInternal(TargetStruct* self)
{
    if (self->unk3c != 0)
    {
        if (self->unk3d == 0)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140f3a760

// @f4 0x142aaef10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aaef20 {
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
}   // namespace f4m_142aaef20

// @f4 0x142aaef40
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aaef50 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aaef50

// @f4 0x142aaef50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aaef60 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aaef60

// @f4 0x142aaef60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aaef70 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aaef70

// @f4 0x142aaef70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aaef80 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aaef80

// @f4 0x142aaef80
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aaef90 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aaef90

// @f4 0x142aaefa0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aaefb0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aaefb0

// @f4 0x142aaefc0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aaefd0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aaefd0

// @f4 0x142aaf0f0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aaf100 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aaf100

// @f4 0x142aaf110
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aaf120 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aaf120

// @f4 0x142aaf130
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aaf140 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aaf140

// @f4 0x142aaf150
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aaf160 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aaf160

// @f4 0x142aaf2c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aaf2d0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad3a84;
extern float DAT_145ad3a88;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad3a84 = fBS2HkScaleSC_f;
	DAT_145ad3a88 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aaf2d0

// @f4 0x142aaf2f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aaf300 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad3a74;
extern float DAT_145ad3a78;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad3a74 = fHk2BSScaleSC;
	DAT_145ad3a78 = fHk2BSScaleSC;
}
}   // namespace f4m_142aaf300

// @f4 0x142be5240
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be5250 {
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
void DestroyNiPtrArray_142be5250() {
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
}   // namespace f4m_142be5250

// @f4 0x142be52a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be52b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be52b0

// @f4 0x142be52b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be52c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be52c0

// @f4 0x142be52c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be52d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be52d0

// @f4 0x142be52d0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentSprintActionTrigger''
namespace f4m_142be52e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_145ad3a60;

void destroy_autoRegisterMovementHandlerAgentSprintActionTrigger()
{
    DAT_145ad3a60 = &DAT_142c69048;
}
}   // namespace f4m_142be52e0

// @f4 0x142be53a0
// `MovementHandlerAgentSprintActionTrigger::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142be53b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142be53b0
