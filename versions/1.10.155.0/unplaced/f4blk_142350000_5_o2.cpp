#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"


// 1.10.163: 0x142355a50
namespace f4m_142355a50 {
extern "C" __int64 __cdecl _time64(__int64* timeValue);

// src: reasoned tail-call wrapper for _time64
__int64 __cdecl Time64Thunk(__int64* timeValue)
{
    return _time64(timeValue);
}
}   // namespace f4m_142355a50

// 1.10.163: 0x142355a60
namespace f4m_142355a60 {
extern "C" int64_t _time64(int64_t* timer);
extern "C" void srand(uint32_t seed);
extern "C" int rand();

int FUN_142355a60()
{
    int64_t now = _time64(nullptr);
    uint32_t divisor = 0xffffffffu;
    uint32_t seed = (uint32_t)(now % (int64_t)divisor);
    srand(seed);
    return rand();
}
}   // namespace f4m_142355a60

// 1.10.163: 0x142355ad0
namespace f4m_142355ad0 {
// Frees each element of an XML parser node list through the owner's callbacks.
// Nodes are 0x28 bytes: next pointer at +0x08, payload pointer at +0x20.
// The owner holds the release callback at +0x28.
// src: PDB 1.10.155 (sub_142355AD0), name reasoned from caller XML_ParserFree

void FreeXmlNodeList(__int64* a1, __int64* a2)  // src: reasoned
{
    __int64* owner = a2;
    __int64* link = a1;
    __int64* node = a1;
    if (a1 == nullptr)
        return;

    do
    {
        link = (__int64*)link[1];                                  // next node
        ((__int64(__fastcall*)(__int64))owner[5])(node[4]);        // release payload
        ((__int64(__fastcall*)(__int64))owner[5])((__int64)node);  // release node
        node = link;
    } while (link != nullptr);
}
}   // namespace f4m_142355ad0

// 1.10.163: 0x142355b70
namespace f4m_142355b70 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
};

extern "C" void FUN_142355b70(TargetStruct* self, void* val)
{
    void* old_val = self->unk00;
    self->unk00 = val;

    if (self->unk08 == old_val)
    {
        self->unk08 = val;
    }
}
}   // namespace f4m_142355b70

// 1.10.163: 0x142355b90
namespace f4m_142355b90 {
struct Obj {
    char m_pad_0x0[0x2b0];
    void* m_value;
};

void* FUN_142355b90(Obj* self) { return self->m_value; }
}   // namespace f4m_142355b90

// 1.10.163: 0x142355ba0
namespace f4m_142355ba0 {
struct Obj {
    char m_pad[0x2dc];
    int m_value;
};

int FUN_142355ba0(Obj* self) { return self->m_value; }
}   // namespace f4m_142355ba0

// 1.10.163: 0x142355bb0
namespace f4m_142355bb0 {
struct Obj {
    char m_pad[0x2e0];
    int m_value;
};

int FUN_142355bb0(Obj* self) { return self->m_value; }
}   // namespace f4m_142355bb0

// 1.10.163: 0x142355bc0
namespace f4m_142355bc0 {
struct Record_142355bc0
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60;
    void* first;
    void* second;
};

// src: reasoned - assigns the record's pair of object pointers.
void SetRecordObjectPair(Record_142355bc0* record, void* first, void* second)
{
    record->first = first;
    record->second = second;
}
}   // namespace f4m_142355bc0

// 1.10.163: 0x142355bd0
namespace f4m_142355bd0 {
// Object holding a pointer-sized handle at 0x68.
struct HandleHolder {
    uint64_t unk00;  // 0x00
    uint64_t unk08;  // 0x08
    uint64_t unk10;  // 0x10
    uint64_t unk18;  // 0x18
    uint64_t unk20;  // 0x20
    uint64_t unk28;  // 0x28
    uint64_t unk30;  // 0x30
    uint64_t unk38;  // 0x38
    uint64_t unk40;  // 0x40
    uint64_t unk48;  // 0x48
    uint64_t unk50;  // 0x50
    uint64_t unk58;  // 0x58
    uint64_t unk60;  // 0x60
    void*    handle; // 0x68
};

void FUN_142355bd0(HandleHolder* object, void* handle)
{
    object->handle = handle;
}
}   // namespace f4m_142355bd0

// 1.10.163: 0x142355be0
namespace f4m_142355be0 {
struct Setter142355be0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    void* f68;
    void* value70;
};

void FUN_142355be0(Setter142355be0* self, void* value) {
    self->value70 = value;
}
}   // namespace f4m_142355be0

// 1.10.163: 0x142355bf0
namespace f4m_142355bf0 {
struct Setter142355bf0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    void* f68;
    void* f70;
    void* value78;
};

void FUN_142355bf0(Setter142355bf0* self, void* value) {
    self->value78 = value;
}
}   // namespace f4m_142355bf0

// 1.10.163: 0x142355c00
namespace f4m_142355c00 {
struct Obj {
    char m_pad_0x0[0x80];
    void* m_value;
};

void FUN_142355c00(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355c00

// 1.10.163: 0x142355c10
namespace f4m_142355c10 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void FUN_142355c10(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355c10

// 1.10.163: 0x142355c20
namespace f4m_142355c20 {
struct Object;

struct Object
{
	char pad00[0x90];
	unsigned __int64 u90;
	unsigned __int64 u98;
};



void FUN_142355c20(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->u90 = auiArg1;
	apThis->u98 = auiArg2;
}
}   // namespace f4m_142355c20

// 1.10.163: 0x142355c30
namespace f4m_142355c30 {
// mov qword ptr [rcx + 0x90], rdx. // src: reasoned name

void FUN_142355c30(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x90) = a2;
}
}   // namespace f4m_142355c30

// 1.10.163: 0x142355c40
namespace f4m_142355c40 {
struct Obj {
    char m_pad_0x0[0x98];
    void* m_value;
};

void FUN_142355c40(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355c40

// 1.10.163: 0x142355c50
namespace f4m_142355c50 {
struct Object
{
	char pad00[0xa0];
	void* pValue;
	char pada8[0x1a8];
	unsigned char uiValue;
};

void FUN_142355c50(Object* apThis, void* apValue)
{
	apThis->pValue = apValue;
	apThis->uiValue = 0;
}
}   // namespace f4m_142355c50

// 1.10.163: 0x142355c60
namespace f4m_142355c60 {
struct Object
{
	char pad00[0xa0];
	void* pValue;
	char pada8[0x1a8];
	unsigned char uiValue;
};

void FUN_142355c60(Object* apThis, void* apValue)
{
	apThis->pValue = apValue;
	apThis->uiValue = 1;
}
}   // namespace f4m_142355c60

// 1.10.163: 0x142355c70
namespace f4m_142355c70 {
struct Object;

struct Object
{
	char pad00[0xa8];
	unsigned __int64 ua8;
	unsigned __int64 ub0;
};



void FUN_142355c70(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->ua8 = auiArg1;
	apThis->ub0 = auiArg2;
}
}   // namespace f4m_142355c70

// 1.10.163: 0x142355c80
namespace f4m_142355c80 {
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void FUN_142355c80(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355c80

// 1.10.163: 0x142355c90
namespace f4m_142355c90 {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void FUN_142355c90(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355c90

// 1.10.163: 0x142355ca0
namespace f4m_142355ca0 {
struct Obj {
    char m_pad_0x0[0xb8];
    void* m_value;
};

void FUN_142355ca0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355ca0

// 1.10.163: 0x142355cb0
namespace f4m_142355cb0 {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void FUN_142355cb0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355cb0

// 1.10.163: 0x142355cc0
namespace f4m_142355cc0 {
struct Object;

struct Object
{
	char pad00[0xc8];
	unsigned __int64 uc8;
	unsigned __int64 ud0;
};



void FUN_142355cc0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->uc8 = auiArg1;
	apThis->ud0 = auiArg2;
}
}   // namespace f4m_142355cc0

// 1.10.163: 0x142355cd0
namespace f4m_142355cd0 {
struct Obj {
    char m_pad_0x0[0xc8];
    void* m_value;
};

void FUN_142355cd0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355cd0

// 1.10.163: 0x142355ce0
namespace f4m_142355ce0 {
struct Obj {
    char m_pad_0x0[0xd0];
    void* m_value;
};

void FUN_142355ce0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355ce0

// 1.10.163: 0x142355cf0
namespace f4m_142355cf0 {
struct Obj {
    char m_pad_0x0[0xd8];
    void* m_value;
};

void FUN_142355cf0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355cf0

// 1.10.163: 0x142355d00
namespace f4m_142355d00 {
struct Obj {
    char m_pad_0x0[0xe0];
    void* m_value;
};

void FUN_142355d00(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355d00

// 1.10.163: 0x142355d10
namespace f4m_142355d10 {
// Reasoned: sets the owner at 0xe8 (itself when none is given).
struct FUN_142355d10_Object
{
    void FUN_142355d10(FUN_142355d10_Object* owner);

    uint8_t               unk00[0xe8];
    FUN_142355d10_Object* owner; // 0xe8
};

void FUN_142355d10_Object::FUN_142355d10(FUN_142355d10_Object* o)
{
    owner = o ? o : this;
}
}   // namespace f4m_142355d10

// 1.10.163: 0x142355d30
namespace f4m_142355d30 {
struct Obj {
    char m_pad_0x0[0xf0];
    void* m_value;
};

void FUN_142355d30(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355d30

// 1.10.163: 0x142355d40
namespace f4m_142355d40 {
struct Object;

struct Object
{
	char pad00[0xf8];
	unsigned __int64 uf8;
	char pad100[0xe8];
	unsigned __int64 u1e8;
};



void FUN_142355d40(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->uf8 = auiArg1;
	apThis->u1e8 = auiArg2;
}
}   // namespace f4m_142355d40

// 1.10.163: 0x142355d50
namespace f4m_142355d50 {
struct Obj {
    char m_pad_0x0[0x100];
    void* m_value;
};

void FUN_142355d50(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355d50

// 1.10.163: 0x142355d60
namespace f4m_142355d60 {
struct Owner {
    void FUN_142355d60(void* value);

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
    uint64_t unk100;
    void* unk108;
};

// Stores the pointer at 0x108.
void Owner::FUN_142355d60(void* value)
{
    unk108 = value;
}
}   // namespace f4m_142355d60

// 1.10.163: 0x142355d70
namespace f4m_142355d70 {
struct Owner
{
    uint8_t unk000[0x110];
    void* target;  // 0x110

    void FUN_142355d70(void* newTarget);
};

// Sets the target pointer.
void Owner::FUN_142355d70(void* newTarget)
{
    target = newTarget;
}
}   // namespace f4m_142355d70

// 1.10.163: 0x142355d80
namespace f4m_142355d80 {
struct Obj {
    char m_pad_0x0[0x118];
    void* m_value;
};

void FUN_142355d80(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355d80

// 1.10.163: 0x142355d90
namespace f4m_142355d90 {
uint32_t FUN_142355d90(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x380);
    if (!(value1 == 1)) {
        if (!(value1 == 3)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x38c) = static_cast<uint32_t>(arg2);
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_142355d90

// 1.10.163: 0x142355db0
namespace f4m_142355db0 {
uint32_t FUN_142355db0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x380);
    if (!(value1 == 1)) {
        if (!(value1 == 3)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x390) = static_cast<uint32_t>(arg2);
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_142355db0

// 1.10.163: 0x142355f70
namespace f4m_142355f70 {
struct Actor
{
    uint8_t unknown000[0x220];
    uint32_t state220;
    uint8_t unknown224[0x15c];
    uint32_t state380;
    uint8_t unknown384[4];
    uint8_t flag388;
};

int FUN_142355f70(Actor* actor, bool enable)
{
    switch (actor->state380)
    {
    case 2:
        actor->state220 = 0x24;
        return 0;
    case 3:
        if (enable)
        {
            actor->state220 = 0x21;
            return 0;
        }
        actor->state380 = 2;
        return 1;
    default:
        if (enable)
        {
            if (actor->flag388 != 0)
            {
                actor->state220 = 0x25;
                return 0;
            }
            actor->state380 = 3;
            return 1;
        }
        actor->state380 = 2;
        return 1;
    }
}
}   // namespace f4m_142355f70

// 1.10.163: 0x142355fe0
namespace f4m_142355fe0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x380];
	unsigned __int64 u380;
};

struct Arg1
{
	unsigned __int64 u0;
};



void FUN_142355fe0(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u380;
	apArg1->u0 = v0;
}
}   // namespace f4m_142355fe0

// 1.10.163: 0x142355ff0
namespace f4m_142355ff0 {
struct Obj {
    char m_pad[0x220];
    int m_value;
};

int FUN_142355ff0(Obj* self) { return self->m_value; }
}   // namespace f4m_142355ff0
