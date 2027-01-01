#include "f4_common.h"
#include <new>
#include <xutility>
#include <vector>
#include <memory>
#include <stdint.h>


// 1.10.163: 0x142634260
namespace f4m_142634260 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_142634260 { uint64_t v[2]; };

struct DynArray_142634260;
extern void FUN_142630670(DynArray_142634260* self, size_t count);
extern void FUN_142630710(DynArray_142634260* self, size_t count);

static inline void Construct_142634260(Elem_142634260* dst, const Elem_142634260& src) { new (dst) Elem_142634260(src); }

struct DynArray_142634260 {
    Elem_142634260* m_first;
    Elem_142634260* m_last;
    Elem_142634260* m_end;
    size_t m_inlineSize;
    Elem_142634260 m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_142634260::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xfffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142630670(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem_142634260& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                FUN_142630710(this, 1);
            }
            Construct_142634260(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                FUN_142630710(this, 1);
            }
            Construct_142634260(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace f4m_142634260

// 1.10.163: 0x142634360
namespace f4m_142634360 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_142634360();
};

void* DataContainer::FUN_142634360()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_142634360

// 1.10.163: 0x142634380
namespace f4m_142634380 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_142634380(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_142634380

// 1.10.163: 0x1426343a0
namespace f4m_1426343a0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_1426343a0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426343a0

// 1.10.163: 0x1426343b0
namespace f4m_1426343b0 {
// Answers the block's secondary link.
void* FUN_1426343b0(void** block)
{
    return block[1];
}
}   // namespace f4m_1426343b0

// 1.10.163: 0x1426343c0
namespace f4m_1426343c0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_1426343c0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426343c0

// 1.10.163: 0x1426343d0
namespace f4m_1426343d0 {
void* FUN_1426343d0(void* value)
{
    return value;
}
}   // namespace f4m_1426343d0

// 1.10.163: 0x1426343e0
namespace f4m_1426343e0 {
void* FUN_1426343e0(void* value)
{
    return value;
}
}   // namespace f4m_1426343e0

// 1.10.163: 0x1426343f0
namespace f4m_1426343f0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_1426343f0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426343f0

// 1.10.163: 0x142634400
namespace f4m_142634400 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_142634400(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_142634400

// 1.10.163: 0x142634410
namespace f4m_142634410 {
// Always true (a trivial override).
bool FUN_142634410()
{
    return true;
}
}   // namespace f4m_142634410

// 1.10.163: 0x142634420
namespace f4m_142634420 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142634420(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142634420

// 1.10.163: 0x142634430
namespace f4m_142634430 {
class TESForm {
public:
    bool FUN_142634430();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142634430()
{
    return vtable != unk08;
}
}   // namespace f4m_142634430

// 1.10.163: 0x142634440
namespace f4m_142634440 {
extern int __fastcall FUN_14259b6d0(const char* s1, const char* s2);
extern const char DAT_14303b0d0[];
extern const char DAT_14303b0d8[];
extern const char DAT_14303b0e0[];
extern const char DAT_14303b0e8[];
extern const char DAT_14303b0f8[];
extern const char DAT_14303b100[];
extern const char DAT_14303b104[];
extern const char DAT_143055600[];
extern const char DAT_143055610[];
extern const char DAT_143055620[];
extern const char DAT_143055638[];
extern const char DAT_143055648[];

int64_t __fastcall FUN_142634440(char* platformString)  // src: PDB 1.10.155 (bnet::PlatformStringToEnum)
{
    
    if (FUN_14259b6d0(platformString, DAT_143055600) == 0)  // "GOOGLEPLAY"
        return 0;
    if (FUN_14259b6d0(platformString, DAT_143055610) == 0)  // "XBOXLIVE"
        return 1;
    if (FUN_14259b6d0(platformString, DAT_143055620) == 0)  // "PLAYSTATIONNETWORK"
        return 2;
    if (FUN_14259b6d0(platformString, DAT_14303b0d0) == 0)  // "WINDOWS"
        return 3;
    if (FUN_14259b6d0(platformString, DAT_143055638) == 0)  // "APPLEGAMECENTER"
        return 4;
    if (FUN_14259b6d0(platformString, DAT_14303b0d8) == 0)  // "LINUX"
        return 5;
    if (FUN_14259b6d0(platformString, DAT_14303b0e0) == 0)  // "BNET"
        return 6;
    if (FUN_14259b6d0(platformString, DAT_14303b0e8) == 0)  // "NINTENDONETWORK"
        return 7;
    if (FUN_14259b6d0(platformString, DAT_14303b0f8) == 0)  // "ANDROID"
        return 0;
    if (FUN_14259b6d0(platformString, DAT_14303b100) == 0)  // "XB1"
        return 1;
    if (FUN_14259b6d0(platformString, DAT_14303b104) == 0)  // "PS4"
        return 2;
    if (FUN_14259b6d0(platformString, DAT_14303b0d0) == 0)  // "WINDOWS"
        return 3;
    int result = FUN_14259b6d0(platformString, DAT_143055648) == 0 ? 4 : 8;  // "IOS"
    return result;
}
}   // namespace f4m_142634440

// 1.10.163: 0x1426345c0
namespace f4m_1426345c0 {
void FUN_14260caf0(void* apArg1);

void FUN_1426345c0(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_1426345c0

// 1.10.163: 0x1426345f0
namespace f4m_1426345f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_1426345f0(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_1426345f0

// 1.10.163: 0x142634600
namespace f4m_142634600 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_1426336e0(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_142634600(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_1426336e0(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_142634600

// 1.10.163: 0x142634640
namespace f4m_142634640 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142634640(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142634640

// 1.10.163: 0x1426347a0
namespace f4m_1426347a0 {
void FUN_1426347a0(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426347a0

// 1.10.163: 0x1426347b0
namespace f4m_1426347b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_1426347b0(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_1426347b0

// 1.10.163: 0x1426347c0
namespace f4m_1426347c0 {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* FUN_1426347c0(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace f4m_1426347c0

// 1.10.163: 0x1426347d0
namespace f4m_1426347d0 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_1426347d0(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_1426347d0

// 1.10.163: 0x1426347e0
namespace f4m_1426347e0 {
struct FUN_1426347e0_Target
{
    void* ptr00;
    void* ptr08;
    uintptr_t unk10;
};

extern "C" int64_t FUN_1426347e0(FUN_1426347e0_Target* self)
{
    void* ptr00 = self->ptr00;
    void* ptr08 = self->ptr08;

    if (ptr00 != ptr08)
    {
        int64_t res = static_cast<int64_t>(self->unk10 - reinterpret_cast<uintptr_t>(ptr00));
        return res >> 4;
    }

    return 8;
}
}   // namespace f4m_1426347e0

// 1.10.163: 0x142634800
namespace f4m_142634800 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_142634800(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace f4m_142634800

// 1.10.163: 0x142634820
namespace f4m_142634820 {
// Reasoned: an allocator's construct for 32-bit values (zero; the storage may be NULL).
struct FUN_142634820_Allocator
{
    void FUN_142634820(uint32_t* storage);
};

void FUN_142634820_Allocator::FUN_142634820(uint32_t* storage)
{
    if (storage)
        *storage = 0;
}
}   // namespace f4m_142634820

// 1.10.163: 0x142634830
namespace f4m_142634830 {
__int64 FUN_142634830(const __int64* value)
{
    return *value;
}
}   // namespace f4m_142634830

// 1.10.163: 0x142634840
namespace f4m_142634840 {
struct Entry_1426b2b00 {
    char data[0x10];
};
struct Object_1426b2b00 {
    Entry_1426b2b00* begin;      // 00
    Entry_1426b2b00* end;        // 08
    char pad10[8];
    size_t count;                // 18
    Entry_1426b2b00 inlineData[1];  // 20
};

// The element past count: in the heap array when there is one, else in the inline storage at +0x20.
Entry_1426b2b00* FUN_142634840(Object_1426b2b00* object)
{
    Entry_1426b2b00* begin = object->begin;
    size_t count = object->count;
    if (begin != object->end) {
        return &begin[count];
    }
    return &object->inlineData[count];
}
}   // namespace f4m_142634840

// 1.10.163: 0x142634870
namespace f4m_142634870 {
struct Object_142634870
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_142634870(const Object_142634870* object)
{
    return object->value;
}
}   // namespace f4m_142634870

// 1.10.163: 0x142634c50
namespace f4m_142634c50 {
struct Payload_142634c50 {
    uint64_t first;     
    uint64_t second;    
};

struct Local_142634c50 {
    uint32_t flags;             
    Payload_142634c50 data;     
};

void FUN_142635c60(uint32_t mode, void* destination, Payload_142634c50* data);

void* FUN_142634c50(void* destination, Payload_142634c50* source)
{
    Local_142634c50 local;
    local.data.first = source->first;
    local.flags = 0;
    local.data.second = source->second;
    FUN_142635c60(0, destination, &local.data);
    return destination;
}
}   // namespace f4m_142634c50

// 1.10.163: 0x142634f90
namespace f4m_142634f90 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142634f90

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_142594e60(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_142634f90(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = FUN_14259b7f0(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                FUN_142594e60(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_142594e60(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_142594e60(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_142594e60(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_142634f90
