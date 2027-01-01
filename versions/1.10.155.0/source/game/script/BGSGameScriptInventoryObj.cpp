#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x1412c6490
// GameScript::FormOrInventoryObj::FormOrInventoryObj   bgsgamescriptinventoryobj.cpp:20
namespace f4m_1412c64a0 {
struct Object
{
	unsigned __int64 u0;
	unsigned short u8;
};


Object* GameScript_FormOrInventoryObj_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_1412c64a0

// @f4 0x1412c64b0
// GameScript::FormOrInventoryObj::FormOrInventoryObj   bgsgamescriptinventoryobj.cpp:29
namespace f4m_1412c64c0 {
uint64_t GameScript_HandlePolicy_GetInventoryObjOrFormFromHandle(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1458d3308;

uint64_t GameScript_FormOrInventoryObj_ctor_2(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>(arg1 + 0x8) = static_cast<uint16_t>(0);
    const uint64_t value3 = DAT_1458d3308;
    outputValue1 = static_cast<uint64_t>(0);
    GameScript_HandlePolicy_GetInventoryObjOrFormFromHandle((value3 + 0x1e0), arg2, reinterpret_cast<uintptr_t>(&outputValue1), arg1 + 0x8, arg1);
    const uint64_t value6 = outputValue1;
    if (value6 == 0) {
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = value6;
    return arg1;
}
}   // namespace f4m_1412c64c0

// @f4 0x1412c6510
// GameScript::FormOrInventoryObj::GetForm   bgsgamescriptinventoryobj.cpp:40
namespace f4m_1412c6520 {
struct Obj {
    void* m_value;
    unsigned short m_type;
};

void* GameScript_FormOrInventoryObj_GetForm(Obj* self) { return self->m_type == 0 ? self->m_value : 0; }
}   // namespace f4m_1412c6520

// @f4 0x1412c6530
// GameScript::FormOrInventoryObj::GetContainer   bgsgamescriptinventoryobj.cpp:48
namespace f4m_1412c6540 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_FormOrInventoryObj_GetContainer(char* arg0)
{
    uint16_t value1 = *reinterpret_cast<uint16_t*>((arg0 + 0x8));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        char* value3 = *reinterpret_cast<char**>(value2);
        return (*reinterpret_cast<uint32_t (***)(char*)>(value2))[51](value2);
    }
    return 0;
}
}   // namespace f4m_1412c6540

// @f4 0x1412c6550
// GameScript::FormOrInventoryObj::GetUniqueID   bgsgamescriptinventoryobj.cpp:56
namespace f4m_1412c6560 {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
};

unsigned int GameScript_FormOrInventoryObj_GetUniqueID(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1412c6560

// @f4 0x1412c6560
// GameScript::RefrOrInventoryObj::RefrOrInventoryObj   bgsgamescriptinventoryobj.cpp:65
namespace f4m_1412c6570 {
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned short u10;
};


Object* GameScript_RefrOrInventoryObj_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_1412c6570

// @f4 0x1412c6580
// GameScript::RefrOrInventoryObj::RefrOrInventoryObj   bgsgamescriptinventoryobj.cpp:75
namespace f4m_1412c6590 {
class TESObjectREFR;
// The script machine's handle policy (a polymorphic object).  src: modding community (F4SE IObjectHandlePolicy)
class HandlePolicy {
public:
    void* vtable;
};

// What a script object handle refers to: the reference (may be null), its owner and a unique id.  src: modding community (F4SE VMRefHandle)
struct VMRefHandle {
    TESObjectREFR* refr;
    TESObjectREFR* owner;
    uint16_t uniqueId;
};

// The game's script machine: its handle policy object at 0x1e0.  src: modding community (F4SE GameVM)
class GameVM {
public:
    char unk000[0x1e0];
    HandlePolicy handlePolicy;
};

extern GameVM* DAT_1458d3308;

void GameScript_HandlePolicy_GetInventoryObjFromHandle(HandlePolicy* policy, uint64_t handle, TESObjectREFR** owner, uint16_t* uniqueId, TESObjectREFR** refr);

// Resolves a script object handle into the reference it stands for (all empty when it resolves to nothing).  src: modding community (F4SE 0.6.23)
VMRefHandle* GetRefFromHandle(VMRefHandle* ref, uint64_t handle)
{
    ref->refr = 0;
    ref->owner = 0;
    ref->uniqueId = 0;
    GameScript_HandlePolicy_GetInventoryObjFromHandle(&DAT_1458d3308->handlePolicy, handle, &ref->owner, &ref->uniqueId, &ref->refr);
    return ref;
}
}   // namespace f4m_1412c6590

// @f4 0x1412c6d10
// GameScript::IsInContainer   bgsgamescriptinventoryobj.cpp:212
namespace f4m_1412c6d20 {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
	unsigned short u8;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual unsigned __int64 V51();
};



unsigned char GameScript_IsInContainer(Object* apThis)
{
	if (apThis->u8)
	{
	unsigned __int64 r0 = apThis->p0->V51();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	if (apThis->u8)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1412c6d20

// @f4 0x1412c6d50
// GameScript::IsInContainer   bgsgamescriptinventoryobj.cpp:220
namespace f4m_1412c6d60 {
// Reasoned: whether there is an object (0x08) and a nonzero count (0x10).
struct FUN_1412c6d60_Object
{
    bool GameScript_IsInContainer_2() const;

    uint64_t unk00;
    void*    object; // 0x08
    uint16_t count;  // 0x10
};

bool FUN_1412c6d60_Object::GameScript_IsInContainer_2() const
{
    if (object && count)
        return true;
    return false;
}
}   // namespace f4m_1412c6d60

// @f4 0x1412c6d70
// <lambda_bd0e41678d93cfc674b4d05f38b6b524>::<lambda_bd0e41678d93cfc674b4d05f38b6b524>   bsqueuedresourcecollection.h:216
namespace f4m_1412c6d80 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_bd0e4167_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1412c6d80

// @f4 0x1412c6d80
// <lambda_bd0e41678d93cfc674b4d05f38b6b524>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412c6d90 {
// The registry the visitor hands items to: a table at 0x200.

struct ItemRegistry
{
    uint8_t unk000[0x200];
    uint8_t table[0x10];  // 0x200
};

extern ItemRegistry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* table, void* item, uint32_t key);

// Visitor: registers a present item under its key; always returns false.
bool lambda_bd0e4167_op_call(const uint32_t* key, void* const* item)
{
    if (*item)
        BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0->table, *item, *key);
    return false;
}
}   // namespace f4m_1412c6d90

// @f4 0x1412c6e00
// <lambda_5e4f498ec57d1a34cdbe1898cd067395>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412c6e10 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5e4f498e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412c6e10

// @f4 0x1412c70a0
// BSScript::Internal::BindCObject<TESForm>   bsscripttypetraitsobject.inl:21
namespace f4m_1412c70b0 {
struct BSFixedString {
    const char* data;
};

struct NiRefObject {
    virtual ~NiRefObject();
    volatile long refCount;  // 08
};

struct NiObjectNET : NiRefObject {
    BSFixedString name;  // 10
};

struct OwnerData {
    void* unk00;          // 00
    NiObjectNET* object;  // 08
};

struct Owner {
    OwnerData* data;  // 00
};

struct Container {
    virtual void Unk00();
    virtual bool IsValidIndex(uint32_t index, void* item);  // 08
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* GetEnd();                       // 30
    virtual void* Find(void* key, void* value);   // 38
};

struct Registry {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual bool Lookup(BSFixedString* name, uint32_t* index);  // 60
};

struct RegistryEx : Registry {
    virtual void Unk68(); virtual void Unk70(); virtual void Unk78(); virtual void Unk80();
    virtual void Unk88(); virtual void Unk90(); virtual void Unk98(); virtual void UnkA0();
    virtual void UnkA8(); virtual void UnkB0(); virtual void UnkB8(); virtual void UnkC0();
    virtual void UnkC8(); virtual void UnkD0(); virtual void UnkD8(); virtual void UnkE0();
    virtual void UnkE8(); virtual void UnkF0(); virtual void UnkF8(); virtual void Unk100();
    virtual void Unk108(); virtual void Unk110(); virtual void Unk118(); virtual void Unk120();
    virtual void Unk128(); virtual void Unk130(); virtual void Unk138(); virtual void Unk140();
    virtual void Unk148(); virtual void Unk150(); virtual void Unk158(); virtual void Unk160();
    virtual void Unk168(); virtual void Unk170(); virtual void Unk178(); virtual void Unk180();
    virtual void Unk188(); virtual void Unk190(); virtual void Unk198(); virtual void Unk1A0();
    virtual void* GetManager();  // 1A8
};

void BSScript_ObjectBindPolicy_BindObject(void* manager, Owner* owner, void* item);

void BSScript_Internal_BindCObject(Owner* owner, void* key, Container* container, RegistryEx* registry)
{
    uint32_t index = 0;
    NiObjectNET* object = 0;
    if (owner->data->object) {
        object = owner->data->object;
        _InterlockedIncrement(&object->refCount);
    }
    if (registry->Lookup(&object->name, &index)) {
        void* item = container->Find(0, key);
        if (container->IsValidIndex(index, item) || item == container->GetEnd()) {
            BSScript_ObjectBindPolicy_BindObject(registry->GetManager(), owner, item);
        }
    }
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
}
}   // namespace f4m_1412c70b0

// @f4 0x1412c73a0
// BSScript::Internal::BindCObject<TESObjectREFR>   bsscripttypetraitsobject.inl:21
namespace f4m_1412c73b0 {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject_2(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            BSScript_ObjectBindPolicy_BindObject(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace f4m_1412c73b0

// @f4 0x1412c7490
// <lambda_a1d9fca8aa51ce66ad9c02feff052560>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412c74a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412c74a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412c74a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412c74a0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1412c74a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_a1d9fca8_op_call(void* context, Entry1412c74a0** item)
{
    EntryManager1412c74a0* manager = DAT_1438ccfd0;
    Entry1412c74a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412c74a0

// @f4 0x1412c74e0
// <lambda_a1d9fca8aa51ce66ad9c02feff052560>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412c74f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a1d9fca8(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412c74f0

// @f4 0x1412c7560
// <lambda_e1a4e420b2047a5db17786eece2534ae>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412c7570 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e1a4e420_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412c7570

// @f4 0x1412c7580
// <lambda_e1a4e420b2047a5db17786eece2534ae>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412c7590 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_e1a4e420(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1412c7590

// @f4 0x1412c75e0
// BSScript::TypeTraits<TESForm const *>::CreateVarFromValue   bsscripttypetraitsobject.inl:433
namespace f4m_1412c75f0 {
void BSScript_Internal_CreateVarFromValue(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue(apThis);
	return apThis;
}
}   // namespace f4m_1412c75f0

// @f4 0x1412c7600
// BSScript::TypeTraits<TESObjectREFR const *>::CreateVarFromValue   bsscripttypetraitsobject.inl:433
namespace f4m_1412c7610 {
void BSScript_Internal_CreateVarFromValue_2(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue_2(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_2(apThis);
	return apThis;
}
}   // namespace f4m_1412c7610

// @f4 0x1412c7640
// BSScript::TypeTraits<TESForm *>::QTypeInfo   bsscripttypetraitsobject.inl:287
namespace f4m_1412c7650 {
struct RefObj_1412c7650 {
    virtual void* Delete(uint32_t flags);
    long refCount;
};
struct Src_1412c7650 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual bool Get(uint32_t i, RefObj_1412c7650** out);
};
extern uint64_t* BSScript_TypeInfo_ctor(uint64_t* out, RefObj_1412c7650** in, uint32_t flag);

uint64_t* BSScript_TypeTraits_QTypeInfo(uint64_t* result, Src_1412c7650* src) {
    RefObj_1412c7650* ref = 0;
    uint64_t out;
    uint64_t tmp;
    uint64_t* pk;
    if (src->Get(0, &ref)) {
        pk = BSScript_TypeInfo_ctor(&out, &ref, 0);
    } else {
        tmp = 0;
        *(uint32_t*)&tmp = 1;
        pk = &tmp;
    }
    *result = *pk;
    RefObj_1412c7650* r = ref;
    if (r && _InterlockedDecrement(&r->refCount) == 0)
        r->Delete(1);
    return result;
}
}   // namespace f4m_1412c7650

// @f4 0x1412c7740
// BSScript::TypeTraits<TESForm const *>::QTypeInfo   bsscripttypetraitsobject.inl:371
namespace f4m_1412c7750 {
// Script type information: a raw type code, or a complex type pointer with bit 0 marking an array.
class TypeInfo {
public:
    TypeInfo(uint32_t kind) : raw(0) { rawType = kind; }

    union {
        uint64_t raw;
        uint32_t rawType;
    };
};

class IComplexType {
public:
    virtual ~IComplexType();

    long refCount;  // 08
};

struct ComplexTypePointer {
    IComplexType* object;
};

TypeInfo BSScript_TypeInfo_ctor(const ComplexTypePointer& type, bool isArray);

class TypeSource {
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
    virtual bool GetComplexType(uint32_t index, ComplexTypePointer& type);
};

// Builds the type information for the source's complex type, or the plain object type when it has none.
TypeInfo BSScript_TypeTraits_QTypeInfo_2(TypeSource* source)
{
    ComplexTypePointer type = {0};
    TypeInfo result = source->GetComplexType(0, type) ? BSScript_TypeInfo_ctor(type, false) : TypeInfo(1);
    IComplexType* object = type.object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
    return result;
}
}   // namespace f4m_1412c7750

// @f4 0x1412c77c0
// BSScript::TypeTraits<GameScript::FormOrInventoryObj>::QTypeInfo   bgsgamescriptinventoryobj.h:126
namespace f4m_1412c77d0 {
void BSScript_TypeTraits_QTypeInfo(void* apThis);

void* BSScript_TypeTraits_QTypeInfo_3(void* apThis)
{
	BSScript_TypeTraits_QTypeInfo(apThis);
	return apThis;
}
}   // namespace f4m_1412c77d0

// @f4 0x1412c77e0
// BSScript::TypeTraits<GameScript::RefrOrInventoryObj>::QTypeInfo   bgsgamescriptinventoryobj.h:194
namespace f4m_1412c77f0 {
struct Object_1412c77f0;
void BSScript_TypeTraits_QTypeInfo_4(Object_1412c77f0* object);

// Runs the object's set-up function and returns the object.
Object_1412c77f0* BSScript_TypeTraits_QTypeInfo_5(Object_1412c77f0* object)
{
    BSScript_TypeTraits_QTypeInfo_4(object);
    return object;
}
}   // namespace f4m_1412c77f0

// @f4 0x142ad1cd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ad1ce0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ad1ce0

// @f4 0x142ad1ce0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ad1cf0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ad1cf0

// @f4 0x142ad1cf0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad1d00 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad1d00

// @f4 0x142ad1d00
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad1d10 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad1d10

// @f4 0x142ad1d20
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad1d30 {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    return atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad1d30

// @f4 0x142ad1d50
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad1d60 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad1d60

// @f4 0x142ad1d80
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad1d90 {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    return atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad1d90

// @f4 0x142ad1db0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad1dc0 {
struct BSFixedString;
extern BSFixedString sStateVarNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    return atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad1dc0

// @f4 0x142ad1de0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad1df0 {
struct FixedString
{
    const char* text;
};

extern FixedString sUngroupedPropertyGroupNameC_f;
extern void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*cleanup)());

int BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(&sUngroupedPropertyGroupNameC_f, "");
    return atexit_f(&BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad1df0

// @f4 0x142ad1e10
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad1e20 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adc7d4;
extern float DAT_145adc7d8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adc7d4 = fBS2HkScaleSC_f;
	DAT_145adc7d8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad1e20

// @f4 0x142ad1e40
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad1e50 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adc7c4;
extern float DAT_145adc7c8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adc7c4 = fHk2BSScaleSC;
	DAT_145adc7c8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad1e50

// @f4 0x142bf6be0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf6bf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf6bf0

// @f4 0x142bf6bf0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf6c00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf6c00

// @f4 0x142bf6c00
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf6c10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf6c10

// @f4 0x142bf6c10
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf6c20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf6c20

// @f4 0x142bf6c20
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf6c30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf6c30

// @f4 0x142bf6c30
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf6c40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf6c40

// @f4 0x142bf6c40
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf6c50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC_2() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf6c50
