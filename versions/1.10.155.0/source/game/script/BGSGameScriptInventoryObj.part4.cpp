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
