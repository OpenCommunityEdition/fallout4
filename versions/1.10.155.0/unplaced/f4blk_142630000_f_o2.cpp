#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>


// 1.10.163: 0x14263f240
namespace f4m_14263f240 {
struct Inner_1426916c0 {
    char pad00[0x578];
    char member[1];  // 578
};
struct Object_1426916c0 {
    char pad00[0x22648];
    Inner_1426916c0* inner;  // 22648
};
void* FUN_14267f480(Object_1426916c0* object);

// The member at +0x578 of the inner object, or FUN_14267f480's answer when there is none.
void* FUN_14263f240(Object_1426916c0* object)
{
    Inner_1426916c0* inner = object->inner;
    if (inner) {
        return inner->member;
    }
    return FUN_14267f480(object);
}
}   // namespace f4m_14263f240

// 1.10.163: 0x14263f260
namespace f4m_14263f260 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_14263f260(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_14263f260

// 1.10.163: 0x14263f280
namespace f4m_14263f280 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_14263f280(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14263f280

// 1.10.163: 0x14263f290
namespace f4m_14263f290 {
// Answers the block's secondary link.
void* FUN_14263f290(void** block)
{
    return block[1];
}
}   // namespace f4m_14263f290

// 1.10.163: 0x14263f2a0
namespace f4m_14263f2a0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_14263f2a0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14263f2a0

// 1.10.163: 0x14263f2b0
namespace f4m_14263f2b0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_14263f2b0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14263f2b0

// 1.10.163: 0x14263f2c0
namespace f4m_14263f2c0 {
struct Obj { char m_pad[1]; };
Obj* FUN_14263f2c0(Obj* self) { return (Obj*)((char*)self + 0x350); }
}   // namespace f4m_14263f2c0

// 1.10.163: 0x14263f2d0
namespace f4m_14263f2d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_14263f2d0(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_14263f2d0

// 1.10.163: 0x14263f2e0
namespace f4m_14263f2e0 {
void FUN_14260caf0(void* request);

// Resets the request slot embedded in the inner object and forwards it when no request is active.
void FUN_14263f2e0(void* self)
{
    char* inner = *(char**)((char*)self + 0x22648);
    if (*(void**)(inner + 0x570) == nullptr) {
        char* slot = inner + 0x568;
        *(void**)(slot + 8) = nullptr;
        *(bool*)(slot + 0x10) = false;
        return FUN_14260caf0(slot);
    }
}
}   // namespace f4m_14263f2e0

// 1.10.163: 0x14263f310
namespace f4m_14263f310 {
struct Obj {
    char m_pad_0x0[0x348];
    void* m_value;
};

void FUN_14263f310(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_14263f310

// 1.10.163: 0x14263f370
namespace f4m_14263f370 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14263f370(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14263f370
