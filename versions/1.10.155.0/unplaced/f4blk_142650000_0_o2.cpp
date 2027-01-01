#include "f4_common.h"
#include <new>


// 1.10.163: 0x142650e40
namespace f4m_142650e40 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_142650e40();
};

void* DataContainer::FUN_142650e40()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_142650e40

// 1.10.163: 0x142650e60
namespace f4m_142650e60 {
const char* FUN_14267f480(void* a, int b, int c);

extern const char DAT_143059ea8[];
extern const char DAT_143059ef0[];
extern const char DAT_143059f60[];
extern const char DAT_143059fb0[];

struct SubData_142650e60
{
    uint8_t body[0x258];
};

struct DataOwner_142650e60
{
    uint8_t pad0[0x22648];
    SubData_142650e60* sub;
};

const char* FUN_142650e60(DataOwner_142650e60* self, int a, int b, int c)
{
    bool is19c = false;
    switch (a)
    {
    case 0x190:
        return DAT_143059ea8;
    case 0x191:
        return DAT_143059ef0;
    case 0x199:
        return DAT_143059f60;
    case 0x19c:
        is19c = true;
        break;
    }
    if (is19c)
        return DAT_143059fb0;
    if (self->sub != 0)
        return (const char*)(self->sub->body + 0x258);
    return (const char*)FUN_14267f480(self, a, b);
}
}   // namespace f4m_142650e60

// 1.10.163: 0x142650ec0
namespace f4m_142650ec0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_142650ec0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_142650ec0

// 1.10.163: 0x142650ee0
namespace f4m_142650ee0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_142650ee0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_142650ee0

// 1.10.163: 0x142650ef0
namespace f4m_142650ef0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142650ef0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142650ef0

// 1.10.163: 0x142650f00
namespace f4m_142650f00 {
struct Object_142650f00
{
    char pad[0x10];
    char* current;      // 0x10
    char pad2[8];
    char* limit;        // 0x20
    char pad3[8];
    char fallback[1];   // 0x30
};

char* FUN_142650f00(Object_142650f00* self)
{
    char* result = self->current;
    if (self->limit == result) {
        result = self->fallback;
    }
    return result;
}
}   // namespace f4m_142650f00

// 1.10.163: 0x142650f10
namespace f4m_142650f10 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142650f10(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142650f10

// 1.10.163: 0x142650f20
namespace f4m_142650f20 {
int32_t FUN_142650f20(uint32_t messageCode)
{
    switch (messageCode)
    {
    case 0x4f4c: return 5;
    case 0x4f4d: return 4;
    case 0x4f4e: return 3;
    default: return 0;
    }
}
}   // namespace f4m_142650f20

// 1.10.163: 0x142650f50
namespace f4m_142650f50 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142650f50(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142650f50

// 1.10.163: 0x142650f60
namespace f4m_142650f60 {
void FUN_14260caf0(void* apArg1);

void FUN_142650f60(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_142650f60
