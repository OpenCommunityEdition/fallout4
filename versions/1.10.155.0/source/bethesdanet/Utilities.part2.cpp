#include "f4_common.h"
#include <atomic>
#include <chrono>
#include <memory>
#include <new>
#include <utility>
#include <vector>
#include <algorithm>
#include <assert.h>
#include <string.h>

// @f4 0x14264ad40
// ?GenerateUUID@Utilities@bnet@@YA?AV?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@XZ
namespace f4m_14264ad50 {
// No symbol or RTTI names this function or its callees: the types below are reasoned from the code, and their names
// and field names are guesses.

extern "C" void (*DAT_1465a34c0)(void* apMemory);   // frees memory

// A string with inline storage (impl_UUID_ToString returns pInline while the string is empty); returned by value from
// impl_UUID_ctor and freed when its data is set.
struct String_1426b96e0
{
    ~String_1426b96e0() throw()
    {
        if (pData)
            DAT_1465a34c0(pData);
    }

    void* pData;          // +00
    void* pLast;          // +08
    void* pEnd;           // +10
    uint64_t uiField18;   // +18 meaning unknown
    char pInline[0x30];   // +20 inline storage
};

String_1426b96e0 impl_UUID_ctor();
void* impl_UUID_ToString(const String_1426b96e0& arString);

// Three pointers of a growable array: first, last and end of storage.
struct Array_14264ad50
{
    Array_14264ad50() : pFirst(0), pLast(0), pEnd(0) {}
    ~Array_14264ad50();   // frees the storage; runs if detail_FixedString_Append throws

    void* pFirst;   // +00
    void* pLast;    // +08
    void* pEnd;     // +10
};

struct Result_14264ad50;
void detail_FixedString_Append(Result_14264ad50* apResult, void* apData);

struct Result_14264ad50
{
    Result_14264ad50(void* apData) : uiField18(0), bField20(false)
    {
        kArray.pLast = kArray.pFirst;
        detail_FixedString_Append(this, apData);
    }

    Array_14264ad50 kArray;   // +00
    uint64_t uiField18;       // +18 meaning unknown
    bool bField20;            // +20 meaning unknown
};

Result_14264ad50 bnet_Utilities_GenerateUUID()
{
    return Result_14264ad50(impl_UUID_ToString(impl_UUID_ctor()));
}
}   // namespace f4m_14264ad50
