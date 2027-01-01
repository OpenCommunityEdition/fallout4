#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"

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
