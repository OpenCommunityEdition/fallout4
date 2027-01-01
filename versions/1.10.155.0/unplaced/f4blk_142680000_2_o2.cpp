#include "f4_common.h"
#include <algorithm>
#include <cstring>
#include <new>
#include <type_traits>


// 1.10.163: 0x142682c10
namespace f4m_142682c10 {
// src: reasoned layout for a header name and its value.
struct HttpHeader
{
    const char* name;
    size_t nameLength;
    struct Value
    {
        const char* text;
        size_t length;
    } value;
};

// src: reasoned layout for a header table with inline storage.
struct HttpHeaderTable
{
    HttpHeader* allocated;
    HttpHeader* emptyBuffer;
    size_t capacity;
    size_t count;
    HttpHeader inlineHeaders[1];
};

// src: PDB 1.10.155, HttpResponse.
struct HttpResponse
{
    std::aligned_storage<0x230, 8>::type responseState;
    HttpHeaderTable headers;
};

size_t FUN_14259b740(const char* text);
int FUN_14259b790(const char* left, const char* right, size_t length);
bool FUN_142682130(const HttpHeader* header, const char* name);

// src: PDB 1.10.155, bnet::HttpResponse::GetHeaderValue.
const HttpHeader::Value* FUN_142682c10(const HttpResponse* response, const char* name)
{
    const HttpHeaderTable& headers = response->headers;
    const HttpHeader* first = headers.allocated;
    const HttpHeader* last = first != headers.emptyBuffer
        ? first + headers.count
        : headers.inlineHeaders + headers.count;
    if (first == headers.emptyBuffer)
        first = headers.inlineHeaders;

    ptrdiff_t remaining = last - first;
    while (remaining > 0)
    {
        const ptrdiff_t half = remaining / 2;
        const HttpHeader* middle = first + half;
        const size_t nameLength = FUN_14259b740(name);
        const size_t middleLength = middle->nameLength;
        const size_t& commonLength = nameLength < middleLength ? nameLength : middleLength;
        int order = FUN_14259b790(middle->name, name, commonLength);
        if (order == 0 && middle->nameLength != nameLength)
            order = middle->nameLength > nameLength ? 1 : -1;

        if ((static_cast<unsigned int>(order) >> 31) != 0)
        {
            first = middle + 1;
            remaining -= half + 1;
        }
        else
        {
            remaining = half;
        }
    }

    last = headers.allocated != headers.emptyBuffer
        ? headers.allocated + headers.count
        : headers.inlineHeaders + headers.count;
    if (first != last && FUN_142682130(first, name))
        return &first->value;
    return nullptr;
}
}   // namespace f4m_142682c10

// 1.10.163: 0x142682dd0
namespace f4m_142682dd0 {
struct Object_142682dd0 {
    char pad00[0x1790];
    char member[1];  // 1790
};
void FUN_1426cdc20(Object_142682dd0* object);

// Runs FUN_1426cdc20 and returns the member at +0x1790.
void* FUN_142682dd0(Object_142682dd0* object)
{
    FUN_1426cdc20(object);
    return object->member;
}
}   // namespace f4m_142682dd0

// 1.10.163: 0x142682e30
namespace f4m_142682e30 {
struct Object_142682e30 {
    int32_t kind;      // 00
    char pad04[0x14];
    int32_t value;     // 18
};

// False only for kind 1 with a value above -101.
bool FUN_142682e30(Object_142682e30* object)
{
    if (object->kind == 1 && object->value > -101) {
        return false;
    }
    return true;
}
}   // namespace f4m_142682e30

// 1.10.163: 0x142682e50
namespace f4m_142682e50 {
// Always true (a trivial override).
bool FUN_142682e50()
{
    return true;
}
}   // namespace f4m_142682e50

// 1.10.163: 0x142682e60
namespace f4m_142682e60 {
bool __cdecl FUN_142682210(const void* value, const wchar_t* text);

// src: reasoned tail-call wrapper for the wide-string match at 0x142682210
bool __cdecl CompareWithWideStringThunk(const void* value, const wchar_t* text)
{
    return FUN_142682210(value, text);
}
}   // namespace f4m_142682e60

// 1.10.163: 0x142682e70
namespace f4m_142682e70 {
// Always false (a trivial override).
bool FUN_142682e70()
{
    return false;
}
}   // namespace f4m_142682e70

// 1.10.163: 0x142682e80
namespace f4m_142682e80 {
class TESForm {
public:
    bool FUN_142682e80();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142682e80()
{
    return vtable != unk08;
}
}   // namespace f4m_142682e80

// 1.10.163: 0x142682e90
namespace f4m_142682e90 {
struct SourceStruct
{
    char* ptr;
    uint64_t size;
};

extern "C" SourceStruct* FUN_142682e90(SourceStruct* self)
{
    SourceStruct* pSelf = self;

    while (pSelf->size > 0)
    {
        if (pSelf->ptr[0] == 0x20)
        {
            pSelf->ptr++;
            pSelf->size--;
        }
        else
        {
            break;
        }
    }

    return pSelf;
}
}   // namespace f4m_142682e90

// 1.10.163: 0x142682eb0
namespace f4m_142682eb0 {
// Allocator interface whose first virtual allocates raw bytes.
struct Allocator_142682eb0
{
    virtual void* Allocate(size_t uiSize) = 0;
};

// 16-byte pair of zero-initialized fields inside each entry.
struct Pair_142682eb0
{
    uint64_t uiFirst;
    uint64_t uiSecond;

    Pair_142682eb0() : uiFirst(0), uiSecond(0) {}
};

// 0x48-byte element: a state word (starts at 1) followed by four pairs.
struct Entry_142682eb0
{
    uint32_t uiState;
    Pair_142682eb0 kPair08;
    Pair_142682eb0 kPair18;
    Pair_142682eb0 kPair28;
    Pair_142682eb0 kPair38;

    Entry_142682eb0() : uiState(1) {}
};

struct Owner_142682eb0
{
    Allocator_142682eb0* pAllocator;
};

// Allocates uiCount entries from the owner's allocator and constructs each one in place.
Entry_142682eb0* FUN_142682eb0(Owner_142682eb0* pOwner, size_t uiCount)
{
    Entry_142682eb0* pEntries = (Entry_142682eb0*)pOwner->pAllocator->Allocate(uiCount * sizeof(Entry_142682eb0));
    Entry_142682eb0* pEntry = pEntries;
    for (size_t n = uiCount; n; --n, ++pEntry)
    {
        new (pEntry) Entry_142682eb0;
    }
    return pEntries;
}
}   // namespace f4m_142682eb0

// 1.10.163: 0x142682f20
namespace f4m_142682f20 {
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;

void FUN_1425ee650(int severity, const char* format, ...);
void FUN_14260caf0(void* destination, const char* text);

struct HttpResponseHolder {
    int64_t unk00;
    int64_t unk08;
    int8_t unk10;
};

struct HttpResponseError {
    int64_t unk00;
    int64_t unk08;
    int64_t unk10;
    int32_t status;
    int32_t unk1c;
    HttpResponseHolder holder;
};

void FUN_142682f20(HttpResponseError* response, const char* text)
{
    if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 5)
    {
        if (DAT_1438b09d8 >= 1)
            FUN_1425ee650(5, "HttpResponse: Header Parse Error: Dump: %s", text);
        else
            FUN_1425ee650(5, "HttpResponse: Header Parse Error");
    }

    HttpResponseHolder* holder = &response->holder;
    response->status = -102;
    holder->unk08 = 0;
    holder->unk10 = 0;
    FUN_14260caf0(holder, text);
}
}   // namespace f4m_142682f20

// 1.10.163: 0x142682fa0
namespace f4m_142682fa0 {
extern "C" {
    extern void* DAT_1465a22c8;
    extern int DAT_1438b09d4;
    extern int DAT_1438b09d8;
    void FUN_1425ee650(int level, const char* message, ...);
    void FUN_14260caf0(void* header, void* data);
}

struct HttpResponseHeader
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010;
};

struct HttpResponse
{
    uint8_t unknown000[0x18];
    int32_t unknown018;
    uint8_t unknown01c[0x4];
    HttpResponseHeader unknown020;
};

void FUN_142682fa0(HttpResponse* object, void* data)
{
    if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 5)
    {
        if (DAT_1438b09d8 >= 1)
            FUN_1425ee650(5, "HttpResponse: Status Parse Error: Dump: %s", data);
        else
            FUN_1425ee650(5, "HttpResponse: Status Parse Error");
    }
    HttpResponseHeader* header = &object->unknown020;
    object->unknown018 = -101;
    header->unknown008 = 0;
    header->unknown010 = 0;
    FUN_14260caf0(header, data);
}
}   // namespace f4m_142682fa0
