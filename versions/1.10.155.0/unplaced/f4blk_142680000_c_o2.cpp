#include "f4_common.h"
#include <vector>
#include <cstdint>


// 1.10.163: 0x14268ca10
namespace f4m_14268ca10 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_14268ca10();
};

void* DataContainer::FUN_14268ca10()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_14268ca10

// 1.10.163: 0x14268ca30
namespace f4m_14268ca30 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_14268ca30(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_14268ca30

// 1.10.163: 0x14268ca50
namespace f4m_14268ca50 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_14268ca50(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14268ca50

// 1.10.163: 0x14268ca60
namespace f4m_14268ca60 {
// Returns its argument unchanged.
void* FUN_14268ca60(void* object)
{
    return object;
}
}   // namespace f4m_14268ca60

// 1.10.163: 0x14268ca70
namespace f4m_14268ca70 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_14268ca70(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14268ca70

// 1.10.163: 0x14268ca80
namespace f4m_14268ca80 {
// Returns its argument unchanged.
void* FUN_14268ca80(void* object)
{
    return object;
}
}   // namespace f4m_14268ca80

// 1.10.163: 0x14268ca90
namespace f4m_14268ca90 {
// Returns its argument unchanged.
void* FUN_14268ca90(void* object)
{
    return object;
}
}   // namespace f4m_14268ca90

// 1.10.163: 0x14268caa0
namespace f4m_14268caa0 {
// Returns its argument unchanged.
void* FUN_14268caa0(void* object)
{
    return object;
}
}   // namespace f4m_14268caa0

// 1.10.163: 0x14268cab0
namespace f4m_14268cab0 {
// Returns its argument unchanged.
void* FUN_14268cab0(void* object)
{
    return object;
}
}   // namespace f4m_14268cab0

// 1.10.163: 0x14268cac0
namespace f4m_14268cac0 {
// Returns its argument unchanged.
void* FUN_14268cac0(void* object)
{
    return object;
}
}   // namespace f4m_14268cac0

// 1.10.163: 0x14268cad0
namespace f4m_14268cad0 {
// Returns its argument unchanged.
void* FUN_14268cad0(void* object)
{
    return object;
}
}   // namespace f4m_14268cad0

// 1.10.163: 0x14268cae0
namespace f4m_14268cae0 {
// Returns its argument unchanged.
void* FUN_14268cae0(void* object)
{
    return object;
}
}   // namespace f4m_14268cae0

// 1.10.163: 0x14268caf0
namespace f4m_14268caf0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_14268caf0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14268caf0

// 1.10.163: 0x14268cb00
namespace f4m_14268cb00 {
struct UnkObject {
    uint8_t unk00;
    uint8_t unk01;
};

unsigned int FUN_14268cb00(UnkObject* self) {
    return self->unk01;
}
}   // namespace f4m_14268cb00

// 1.10.163: 0x14268cb10
namespace f4m_14268cb10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int FUN_14268cb10(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14268cb10

// 1.10.163: 0x14268cb20
namespace f4m_14268cb20 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_14268cb20(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_14268cb20

// 1.10.163: 0x14268cb30
namespace f4m_14268cb30 {
class TESForm {
public:
    bool FUN_14268cb30();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_14268cb30()
{
    return vtable != unk08;
}
}   // namespace f4m_14268cb30

// 1.10.163: 0x14268cb40
namespace f4m_14268cb40 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void FUN_14268cb40(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace f4m_14268cb40

// 1.10.163: 0x14268cb60
namespace f4m_14268cb60 {
void FUN_14260caf0(void* apArg1);

void FUN_14268cb60(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_14268cb60

// 1.10.163: 0x14268cb90
namespace f4m_14268cb90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_14268cb90(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_14268cb90

// 1.10.163: 0x14268cbe0
namespace f4m_14268cbe0 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14268cbe0(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14268cbe0
