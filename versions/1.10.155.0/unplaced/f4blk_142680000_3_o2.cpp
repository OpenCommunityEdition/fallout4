#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <vector>
#include <new>


// 1.10.163: 0x142683350
namespace f4m_142683350 {
struct HttpStatusLine
{
    uint32_t statusClass;
    int32_t statusCode;
    const char* reasonText;
    size_t reasonLength;
};

const char* FUN_14259b880(const char* text, char character);
const char* FUN_14259b8b0(const char* text, const char* fragment);
void FUN_142682fa0(HttpStatusLine* status, const char* line);
void FUN_1426835a0(HttpStatusLine* status, char firstDigit);
extern const char DAT_142c6d3b8[];

const char* FUN_142683350(HttpStatusLine* status, const char* line)
{
    const char* codeStart = FUN_14259b880(line, ' ');
    if (!codeStart)
    {
        FUN_142682fa0(status, line);
        return 0;
    }

    ++codeStart;
    const char* reasonStart = FUN_14259b880(codeStart, ' ');
    if (!reasonStart || reasonStart - codeStart != 3)
    {
        FUN_142682fa0(status, line);
        return 0;
    }

    ++reasonStart;
    const char* lineEnd = FUN_14259b8b0(reasonStart, "\r\n");
    if (!lineEnd)
    {
        FUN_142682fa0(status, line);
        return 0;
    }

    char code[4];
    memcpy(code, codeStart, 3);
    code[3] = '\0';
    status->statusCode = atoi(code);
    FUN_1426835a0(status, code[0]);
    status->reasonText = reasonStart;
    status->reasonLength = lineEnd - reasonStart;
    return lineEnd + 2;
}
}   // namespace f4m_142683350

// 1.10.163: 0x142683450
namespace f4m_142683450 {
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern void* DAT_1465a22c8;

void FUN_1425ee650(int32_t, const char*, ...);
extern "C" size_t FUN_14259b740(const char*);
void FUN_1425fc510(void*, const char*, size_t);
extern "C" char* FUN_14259b8b0(const char*, const char*);
extern "C" int FUN_14259b6e0(const char*, const char*, size_t);

const char* FUN_142683350(uint64_t*, const char*);
void FUN_142683020(uint64_t*, const char*);

static inline void assign_str(uint64_t* dst, const char* s)
{
    dst[1] = 0;
    *(uint8_t*)(dst + 2) = 0;
    FUN_1425fc510(dst, s, FUN_14259b740(s));
}

void FUN_142683450(uint64_t* self, const char* apResponse)
{
    if (apResponse == 0)
    {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 5)
        {
            if (DAT_1438b09d8 >= 1)
            {
                FUN_1425ee650(5, "HttpResponse: Status Parse Error: Dump: %s", "(null)");
            }
            else
            {
                FUN_1425ee650(5, "HttpResponse: Status Parse Error");
            }
        }
        *(uint32_t*)(self + 3) = 0xffffff9b;
        assign_str(self + 4, "(null)");
        return;
    }

    char* crlf = FUN_14259b8b0(apResponse, "\r\n");
    if (crlf != 0 && FUN_14259b6e0(crlf, "\r\n\r\nhttp", 8) == 0)
    {
        apResponse = FUN_142683350(self, apResponse);
        if (*(int32_t*)((uint8_t*)self + 4) != 200)
        {
            return;
        }
        *self = 5;
        apResponse += 2;
        self[1] = 0;
        self[2] = 0;
    }

    const char* body = FUN_142683350(self, apResponse);
    FUN_142683020(self, body);
}
}   // namespace f4m_142683450

// 1.10.163: 0x1426835a0
namespace f4m_1426835a0 {
void FUN_1426835a0(int* result, char code)
{
    switch (code)
    {
    case '1': *result = 0; break;
    case '2': *result = 1; break;
    case '3': *result = 2; break;
    case '4': *result = 3; break;
    case '5': *result = 4; break;
    default:  *result = 5; break;
    }
}
}   // namespace f4m_1426835a0

// 1.10.163: 0x1426835f0
namespace f4m_1426835f0 {
struct Entry_1426835f0 {
    char data[0x20];
};

// Returns the entry after entry index.
Entry_1426835f0* FUN_1426835f0(Entry_1426835f0* entries, size_t index)
{
    return &entries[index + 1];
}
}   // namespace f4m_1426835f0

// 1.10.163: 0x142683600
namespace f4m_142683600 {
struct Entry_142683600 {
    char data[0x20];
};

// Returns the entry after entry index.
Entry_142683600* FUN_142683600(Entry_142683600* entries, size_t index)
{
    return &entries[index + 1];
}
}   // namespace f4m_142683600

// 1.10.163: 0x142683610
namespace f4m_142683610 {
struct View_142683610 {
    const char* text;  // 00
    size_t length;     // 08
};

// Trims the spaces from both ends of the text view.
View_142683610* FUN_142683610(View_142683610* view)
{
    while (view->length > 0 && *view->text == ' ') {
        ++view->text;
        --view->length;
    }
    int64_t last = view->length - 1;
    while (last >= 0 && view->text[last] == ' ') {
        --last;
    }
    view->length = last + 1;
    return view;
}
}   // namespace f4m_142683610

// 1.10.163: 0x142683650
namespace f4m_142683650 {
// Does nothing (an empty override or callback).
void FUN_142683650()
{
}
}   // namespace f4m_142683650

// 1.10.163: 0x142683660
namespace f4m_142683660 {
// Returns its second argument unchanged.
void* FUN_142683660(void* object, void* value)
{
    return value;
}
}   // namespace f4m_142683660

// 1.10.163: 0x142683670
namespace f4m_142683670 {
struct Element_142683670 {
    char data[0x20];
};
struct Vector_142683670 {
    Element_142683670* first;
    Element_142683670* last;
    Element_142683670* end;
};

// The capacity to grow to for count 32-byte elements (half again, at least count).
size_t FUN_142683670(const Vector_142683670* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x7FFFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}
}   // namespace f4m_142683670

// 1.10.163: 0x1426836b0
namespace f4m_1426836b0 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426836b0(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426836b0

// 1.10.163: 0x1426836d0
namespace f4m_1426836d0 {
// Does nothing (an empty override or callback).
void FUN_1426836d0()
{
}
}   // namespace f4m_1426836d0

// 1.10.163: 0x142683910
namespace f4m_142683910 {
struct ArrayAllocator {
    virtual void* Alloc(uint64_t size);
    virtual void Free(void* p);
};

struct ArrayNode;

struct ArrayHolder {
    ArrayAllocator* allocator;
    uint64_t count;
    ArrayNode* data;
    void FUN_142683910(uint64_t newCount);
};

struct ArrayNode {
    char head[0x28];
    ArrayHolder children;
    char tail[8];
};

ArrayNode* FUN_142682eb0(ArrayHolder* h, uint64_t n);

void ArrayHolder::FUN_142683910(uint64_t newCount)
{
    ArrayNode* old = data;
    if (old) {
        uint64_t n = count;
        if (n) {
            ArrayNode* it = old;
            do {
                if (it) it->children.FUN_142683910(0);
                ++it;
                --n;
            } while (n);
        }
        allocator->Free(old);
    }
    ArrayNode* d = 0;
    if (newCount) d = FUN_142682eb0(this, newCount);
    count = newCount;
    data = d;
}
}   // namespace f4m_142683910

// 1.10.163: 0x142683ec0
namespace f4m_142683ec0 {
struct DynFixedString_142684670
{
    void Append(const char* text, size_t length);
};

bool IsUrlUnreservedCharacter(char c);

extern const char DAT_142c4e0f8[];      // "%"
extern const char* DAT_1438b0980;       // hex digit table

void FUN_142683ec0(const char* str, DynFixedString_142684670* out)
{
    if (!str)
        return;
    const char* p = str;
    if (*p == 0)
        return;
    do
    {
        if (IsUrlUnreservedCharacter(*p))
        {
            out->Append(p, 1);
        }
        else
        {
            out->Append(DAT_142c4e0f8, 1);
            char c = *p;
            out->Append(DAT_1438b0980 + ((unsigned char)c >> 4), 1);
            out->Append(DAT_1438b0980 + (c & 0xf), 1);
        }
        ++p;
    } while (*p);
}
}   // namespace f4m_142683ec0
