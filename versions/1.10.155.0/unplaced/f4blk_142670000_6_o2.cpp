#include "f4_common.h"
#include <new>
#include <vector>
#include <stdarg.h>
#include <cstdint>
#include <cstdarg>


// 1.10.163: 0x142676100
namespace f4m_142676100 {
// One open JSON scope: its kind and whether a value was already written in it
// (FUN_142675480 writes the ", " separator when bHasValue is set, then sets it).
struct JsonScope
{
    enum Type { kObject = 0, kArray = 1 };   // guess: "{ " pushes 0, "[ " pushes 1

    uint32_t eType;
    bool bHasValue;

    JsonScope(uint32_t aeType, bool abHasValue) : eType(aeType), bHasValue(abHasValue) {}
};

struct _142675b10_Holder;

void FUN_142676530(_142675b10_Holder* apStack, uint64_t auiCount);          // grow heap storage
void FUN_142676870(_142675b10_Holder* apStack, const JsonScope& arValue);   // heap push_back

// Small vector of JSON scopes: six inline entries, then heap storage
// (bnet fixed vector layout). Class name from the shared symbol map.
struct _142675b10_Holder
{
    JsonScope* pFirst;
    JsonScope* pLast;
    JsonScope* pEnd;
    uint64_t uiSize;
    JsonScope aStorage[6];

    void ReserveAndCopy(uint64_t auiCount);

    // Same body as the game's out-of-line copy FUN_142676870.
    void HeapPushBack(const JsonScope& arValue)
    {
        if (&arValue < pLast && pFirst <= &arValue)
        {
            uint64_t uiIndex = &arValue - pFirst;
            if (pLast == pEnd)
                FUN_142676530(this, 1);
            ::new ((void*)pLast) JsonScope(pFirst[uiIndex]);
            ++pLast;
        }
        else
        {
            if (pLast == pEnd)
                FUN_142676530(this, 1);
            ::new ((void*)pLast) JsonScope(arValue);
            ++pLast;
        }
    }

    void push_back(const JsonScope& arValue)
    {
        if (pFirst != pLast)
        {
            HeapPushBack(arValue);
            uiSize = pLast - pFirst;
        }
        else
        {
            uint64_t uiNewSize = uiSize + 1;
            if (uiNewSize > 6)
            {
                ReserveAndCopy(uiNewSize);
                FUN_142676870(this, arValue);
                uiSize = pLast - pFirst;
            }
            else
            {
                ::new ((void*)(aStorage + uiNewSize - 1)) JsonScope(arValue);
                ++uiSize;
            }
        }
    }
};

// Output text: bnet fixed string layout with 4096 characters of inline storage.
struct JsonText
{
    char* pFirst;
    char* pLast;
    char* pEnd;
    uint64_t uiSize;
    char aStorage[4096];   // real fixed-size text buffer (the append routine caps at 0xfff characters)
};

struct JsonWriter;

void FUN_142675480(JsonWriter* apWriter);   // writes ", " if the open scope already has a value
uint64_t FUN_14259b740(const char* apString);   // string length
void FUN_1426072c0(JsonWriter* apWriter, const char* apText, uint64_t auiLength);   // append text

struct JsonWriter
{
    JsonText kText;
    _142675b10_Holder kScopes;

    void BeginObject();
    void BeginObjectValue();
    void BeginArray();
};

// src: reasoned from the value separator call, the "[ " literal it appends and the array scope it pushes
void JsonWriter::BeginArray()
{
    FUN_142675480(this);
    kScopes.push_back(JsonScope(JsonScope::kArray, false));
    FUN_1426072c0(this, "[ ", FUN_14259b740("[ "));
}
}   // namespace f4m_142676100

// 1.10.163: 0x142676240
namespace f4m_142676240 {
// One open JSON scope: its kind and whether a value was already written in it
// (FUN_142675480 writes the ", " separator when bHasValue is set, then sets it).
struct JsonScope
{
    enum Type { kObject = 0, kArray = 1 };   // guess: "{ " pushes 0, "[ " pushes 1

    uint32_t eType;
    bool bHasValue;

    JsonScope(uint32_t aeType, bool abHasValue) : eType(aeType), bHasValue(abHasValue) {}
};

struct _142675b10_Holder;

void FUN_142676530(_142675b10_Holder* apStack, uint64_t auiCount);          // grow heap storage
void FUN_142676870(_142675b10_Holder* apStack, const JsonScope& arValue);   // heap push_back

// Small vector of JSON scopes: six inline entries, then heap storage
// (bnet fixed vector layout). Class name from the shared symbol map.
struct _142675b10_Holder
{
    JsonScope* pFirst;
    JsonScope* pLast;
    JsonScope* pEnd;
    uint64_t uiSize;
    JsonScope aStorage[6];

    void ReserveAndCopy(uint64_t auiCount);

    // Same body as the game's out-of-line copy FUN_142676870.
    void HeapPushBack(const JsonScope& arValue)
    {
        if (&arValue < pLast && pFirst <= &arValue)
        {
            uint64_t uiIndex = &arValue - pFirst;
            if (pLast == pEnd)
                FUN_142676530(this, 1);
            ::new ((void*)pLast) JsonScope(pFirst[uiIndex]);
            ++pLast;
        }
        else
        {
            if (pLast == pEnd)
                FUN_142676530(this, 1);
            ::new ((void*)pLast) JsonScope(arValue);
            ++pLast;
        }
    }

    void push_back(const JsonScope& arValue)
    {
        if (pFirst != pLast)
        {
            HeapPushBack(arValue);
            uiSize = pLast - pFirst;
        }
        else
        {
            uint64_t uiNewSize = uiSize + 1;
            if (uiNewSize > 6)
            {
                ReserveAndCopy(uiNewSize);
                FUN_142676870(this, arValue);
                uiSize = pLast - pFirst;
            }
            else
            {
                ::new ((void*)(aStorage + uiNewSize - 1)) JsonScope(arValue);
                ++uiSize;
            }
        }
    }
};

// Output text: bnet fixed string layout with 4096 characters of inline storage.
struct JsonText
{
    char* pFirst;
    char* pLast;
    char* pEnd;
    uint64_t uiSize;
    char aStorage[4096];   // real fixed-size text buffer (the append routine caps at 0xfff characters)
};

struct JsonWriter;

void FUN_142675480(JsonWriter* apWriter);   // writes ", " if the open scope already has a value
uint64_t FUN_14259b740(const char* apString);   // string length
void FUN_1426072c0(JsonWriter* apWriter, const char* apText, uint64_t auiLength);   // append text

struct JsonWriter
{
    JsonText kText;
    _142675b10_Holder kScopes;

    void BeginObject();
    void BeginObjectValue();
    void BeginArray();
};

// src: reasoned from the value separator call, the "{ " literal it appends and the object scope it pushes
void JsonWriter::BeginObjectValue()
{
    FUN_142675480(this);
    kScopes.push_back(JsonScope(JsonScope::kObject, false));
    FUN_1426072c0(this, "{ ", FUN_14259b740("{ "));
}
}   // namespace f4m_142676240

// 1.10.163: 0x142676a10
namespace f4m_142676a10 {
extern int FUN_14259bb30(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_142676a10 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x708];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x707);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void FUN_142676900(DynFixedString_142676a10* self, size_t needed);

int DynFixedString_142676a10::FormatV(const char* fmt, va_list args) {
    int needed = FUN_14259bb30(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            FUN_142676900(this, neededSize + 1);
        }
        int written = FUN_14259bb30(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace f4m_142676a10
