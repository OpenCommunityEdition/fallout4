#include "f4_common.h"
#include <stdint.h>
#include <vector>
#include <new>
#include <type_traits>
#include <utility>
#include <memory>


// 1.10.163: 0x14269b340
namespace f4m_14269b340 {
struct ResourceEntry_14269b340
{
    void* handle;      
    uint64_t unk08;    
    uint64_t unk10;    
    uint8_t unk18[0x40]; 
    uint64_t unk58;    
    uint64_t unk60;    
    uint64_t unk68;    
};

struct ResourceTable_14269b340
{
    uint8_t unk00[0x18];                     
    uint64_t count;                          
    uint8_t unk20[0x10];                     
    ResourceEntry_14269b340 entries[1];      
};

extern void (*DAT_1465a34c0)(void*);

void FUN_14269b340(ResourceTable_14269b340* table)
{
    for (uint64_t i = 0; i < table->count; ++i)
    {
        ResourceEntry_14269b340* entry = &table->entries[i];
        if (entry->handle)
        {
            DAT_1465a34c0(entry->handle);
            entry->handle = 0;
            entry->unk08 = 0;
            entry->unk10 = 0;
        }
    }
}
}   // namespace f4m_14269b340

// 1.10.163: 0x14269b3a0
namespace f4m_14269b3a0 {
struct _14269b3a0_Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall FUN_142626b60(_14269b3a0_Holder* self, size_t n);
extern "C" void __fastcall FUN_142626cf0(_14269b3a0_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _14269b3a0_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142626b60(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                FUN_142626cf0(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                FUN_142626cf0(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_14269b3a0

// 1.10.163: 0x14269ba30
namespace f4m_14269ba30 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_14269ba30();
};

void* DataContainer::FUN_14269ba30()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_14269ba30

// 1.10.163: 0x14269ba50
namespace f4m_14269ba50 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_14269ba50(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_14269ba50

// 1.10.163: 0x14269ba70
namespace f4m_14269ba70 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_14269ba70(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14269ba70

// 1.10.163: 0x14269ba80
namespace f4m_14269ba80 {
struct UnkObject {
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
    uint8_t unk70;
};

void* FUN_14269ba80(UnkObject* self) {
    return &self->unk70;
}
}   // namespace f4m_14269ba80

// 1.10.163: 0x14269ba90
namespace f4m_14269ba90 {
namespace bnet
{
    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);
}

// The length of a text.
size_t FUN_14259b740(const char* text);

// The pointers of a string's storage (a vector in the original).
struct TextStorage
{
    TextStorage() : first(0), last(0), limit(0) {}
    ~TextStorage()
    {
        if (first)
        {
            bnet::DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }
    void clear() { last = first; }

    char* first;
    char* last;
    char* limit;
};

// bnet::_impl::FixedString<32, 1, 1, StdAllocator<char>>, read only here.
class FixedString32
{
public:
    const char* c_str() const { return storage.limit - storage.first != 0 ? storage.first : local; }
    size_t length() const { return count; }

private:
    TextStorage storage;
    size_t count;
    char local[32];
};

// bnet::_impl::FixedString<256, 1, 1, StdAllocator<char>>, named after its destructor.
class FUN_142590830
{
public:
    FUN_142590830(const char* text) : count(0)
    {
        local[0] = 0;
        storage.clear();
        FUN_142594590(text, FUN_14259b740(text));
    }
    ~FUN_142590830();

    FUN_142590830& operator+=(const char* text)
    {
        FUN_142594590(text, FUN_14259b740(text));
        return *this;
    }
    FUN_142590830& operator+=(const FixedString32& other)
    {
        FUN_142594590(other.c_str(), other.length());
        return *this;
    }

private:
    // Appends a number of characters.
    void FUN_142594590(const char* text, size_t count);

    TextStorage storage;
    size_t count;
    char local[256];
};
typedef FUN_142590830 FixedString256;

namespace bnet
{
class CdpFileInfoRequest
{
private:
    static FixedString256 GetEndpoint(const FixedString32& project, const FixedString32& branch);
};
}

// src: PDB 1.10.155 0x14269ba90
FixedString256 bnet::CdpFileInfoRequest::GetEndpoint(const FixedString32& project, const FixedString32& branch)
{
    FixedString256 path("/cdp-user/projects/");
    path += project;
    path += "/branches/";
    path += branch;
    path += "/tree/.json";
    return path;
}
}   // namespace f4m_14269ba90

// 1.10.163: 0x14269bb80
namespace f4m_14269bb80 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_14269bb80(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14269bb80

// 1.10.163: 0x14269bb90
namespace f4m_14269bb90 {
// Returns its argument unchanged.
void* FUN_14269bb90(void* object)
{
    return object;
}
}   // namespace f4m_14269bb90

// 1.10.163: 0x14269bba0
namespace f4m_14269bba0 {
// Returns its argument unchanged.
void* FUN_14269bba0(void* object)
{
    return object;
}
}   // namespace f4m_14269bba0

// 1.10.163: 0x14269bbb0
namespace f4m_14269bbb0 {
// Returns its argument unchanged.
void* FUN_14269bbb0(void* object)
{
    return object;
}
}   // namespace f4m_14269bbb0

// 1.10.163: 0x14269bbc0
namespace f4m_14269bbc0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_14269bbc0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14269bbc0

// 1.10.163: 0x14269bbd0
namespace f4m_14269bbd0 {
// Always true (a trivial override).
bool FUN_14269bbd0()
{
    return true;
}
}   // namespace f4m_14269bbd0

// 1.10.163: 0x14269bbe0
namespace f4m_14269bbe0 {
// Always true (a trivial override).
bool FUN_14269bbe0()
{
    return true;
}
}   // namespace f4m_14269bbe0

// 1.10.163: 0x14269bbf0
namespace f4m_14269bbf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_14269bbf0(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_14269bbf0

// 1.10.163: 0x14269bc00
namespace f4m_14269bc00 {
class TESForm {
public:
    bool FUN_14269bc00();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_14269bc00()
{
    return vtable != unk08;
}
}   // namespace f4m_14269bc00

// 1.10.163: 0x14269bc10
namespace f4m_14269bc10 {
void FUN_14260caf0(void* apArg1);

void FUN_14269bc10(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_14269bc10

// 1.10.163: 0x14269bc40
namespace f4m_14269bc40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_14269bc40(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_14269bc40

// 1.10.163: 0x14269bc50
namespace f4m_14269bc50 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_142699bc0(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_14269bc50(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_142699bc0(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_14269bc50

// 1.10.163: 0x14269bc90
namespace f4m_14269bc90 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14269bc90(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14269bc90

// 1.10.163: 0x14269bdf0
namespace f4m_14269bdf0 {
void FUN_14269bdf0(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14269bdf0

// 1.10.163: 0x14269be00
namespace f4m_14269be00 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_14269be00(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_14269be00

// 1.10.163: 0x14269be10
namespace f4m_14269be10 {
uintptr_t FUN_14269be10(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace f4m_14269be10

// 1.10.163: 0x14269be20
namespace f4m_14269be20 {
struct Entry_14269be20 {
    char data[0x70];
};
struct Object_14269be20 {
    char pad00[0x20];
    Entry_14269be20 entries[1];  // 20
};

// Returns entry index of the array at +0x20 (0x70-byte entries).
Entry_14269be20* FUN_14269be20(Object_14269be20* object, size_t index)
{
    return &object->entries[index];
}
}   // namespace f4m_14269be20

// 1.10.163: 0x14269be30
namespace f4m_14269be30 {
// Does nothing (an empty override or callback).
void FUN_14269be30()
{
}
}   // namespace f4m_14269be30

// 1.10.163: 0x14269be40
namespace f4m_14269be40 {
extern void (*DAT_1465a34c0)(void* handle);

struct ArrayRecord_14269be40
{
    uint64_t unk00;
    uint64_t unk08;
    void* handle;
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
};

void FUN_14269be40(ArrayRecord_14269be40* unused, ArrayRecord_14269be40* first, ArrayRecord_14269be40* last)
{
    if (first == last)
        return;

    for (ArrayRecord_14269be40* record = first; record != last; ++record)
    {
        if (record && record->handle)
        {
            DAT_1465a34c0(record->handle);
            record->handle = 0;
            record->unk18 = 0;
            record->unk20 = 0;
        }
    }
}
}   // namespace f4m_14269be40

// 1.10.163: 0x14269beb0
namespace f4m_14269beb0 {
size_t FUN_14269beb0(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 112);
    const size_t maxSize = 0x249249249249249ULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace f4m_14269beb0

// 1.10.163: 0x14269bf10
namespace f4m_14269bf10 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_14269bf10(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_14269bf10

// 1.10.163: 0x14269bf30
namespace f4m_14269bf30 {
// FUN_14269bf30: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_14269bf30 {
    Result_14269bf30(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_14269bf30 {
    uint64_t unk00;  // 00

    Result_14269bf30 FUN_14269bf30(void* a_value);
};

Result_14269bf30 Object_14269bf30::FUN_14269bf30(void* a_value)
{
    return Result_14269bf30(a_value);
}
}   // namespace f4m_14269bf30

// 1.10.163: 0x14269bf40
namespace f4m_14269bf40 {
// Does nothing (an empty override or callback).
void FUN_14269bf40()
{
}
}   // namespace f4m_14269bf40
