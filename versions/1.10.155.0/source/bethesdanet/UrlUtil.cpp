#include "f4_common.h"
#include <stdint.h>
#include <stdio.h>
#include <algorithm>
#include <atomic>
#include <intrin.h>
#include <string.h>

// @f4 0x1426b57f0
// ??$ImplFindDomain@D@?A0x69a6344b@UrlUtil@bnet@@YA?AV?$BasicSubString@D@2@V32@@Z
namespace f4m_1426b5800 {
struct StringView {
    const char* data;
    size_t size;
};

const char* FUN_1426b59d0(const StringView& view);

static inline const char* FindChar(const char* first, const char* last, char ch)
{
    for (; first != last; ++first) {
        if (*first == ch) {
            break;
        }
    }
    return first;
}

static inline StringView ExtractPort(const char* begin, size_t remaining, const char* pos, const char* end)
{
    pos = FindChar(pos, end, ':');
    StringView port = { 0, 0 };
    if (pos != end) {
        port.data = pos + 1;
        port.size = remaining - (pos - begin) - 1;
    }
    return port;
}

StringView FUN_1426b57f0(const StringView& input)
{
    StringView view = input;
    const char* begin = FUN_1426b59d0(view);
    size_t remaining = input.size - (begin - input.data);
    view.data = begin;
    view.size = remaining;
    const char* end = begin + remaining;
    StringView port = ExtractPort(begin, remaining, FUN_1426b59d0(view), end);
    StringView out;
    if (port.size != 0) {
        out.size = (port.data - begin) - 1;
    } else {
        const char* p = FindChar(begin, input.data + input.size, '/');
        out.size = p - begin;
    }
    out.data = begin;
    return out;
}
}   // namespace f4m_1426b5800

// @f4 0x1426b58d0
// ??$ImplFindDomain@_W@?A0x69a6344b@UrlUtil@bnet@@YA?AV?$BasicSubString@_W@2@V32@@Z
namespace f4m_1426b58e0 {
namespace bnet {

// A {pointer, length} view of a character range (not an owning string).
template <class T>
class BasicSubString
{
public:
    BasicSubString() : data(0), length(0) {}
    BasicSubString(const T* apFirst, const T* apLast) : data(apFirst), length(apLast - apFirst) {}
    BasicSubString(const T* apData, size_t aLength) : data(apData), length(aLength) {}
    BasicSubString(const BasicSubString& aOther) : data(aOther.data), length(aOther.length) {}

    const T* begin() const { return data; }
    const T* end() const { return data + length; }
    bool empty() const { return length == 0; }
    size_t size() const { return length; }

    const T* data;
    size_t length;
};

// The scheme separator a URL is searched for ("://"), filled in at start-up.
extern BasicSubString<wchar_t> DAT_1438bbd80;

}

// Substring search: the first occurrence of [apSubBegin, apSubEnd) in [apBegin, apEnd), or apEnd.
const wchar_t* std_search(const wchar_t* apBegin, const wchar_t* apEnd, const wchar_t* apSubBegin, const wchar_t* apSubEnd);

// The position just past the scheme separator of aStr when a scheme is present, else the start of aStr.
// Q14: the ellipsis keeps this helper out of line (as the game keeps it) while its body stays visible to the caller.
const wchar_t* FUN_1426b5a40(bnet::BasicSubString<wchar_t> aStr, ...)
{
    const wchar_t* pFind = std_search(aStr.begin(), aStr.end(), bnet::DAT_1438bbd80.begin(), bnet::DAT_1438bbd80.end());
    if (pFind == aStr.end() || pFind == aStr.begin())
        return aStr.begin();
    return pFind + bnet::DAT_1438bbd80.size();
}

namespace bnet {
namespace UrlUtil {
namespace {

// The first occurrence of aChar in [apFirst, apLast), or apLast.
template <class T>
const T* ImplFind(const T* apFirst, const T* apLast, T aChar)
{
    while (apFirst != apLast && *apFirst != aChar)
        ++apFirst;
    return apFirst;
}

// The host part of aUrl: from the start of the domain up to a port separator that is followed by
// a port, else up to the first path separator, else to the end of aUrl.
BasicSubString<wchar_t> FUN_1426b58d0(BasicSubString<wchar_t> aUrl)
{
    const wchar_t* pStart = FUN_1426b5a40(aUrl);
    BasicSubString<wchar_t> domain(pStart, aUrl.end());
    const wchar_t* pColon = ImplFind(FUN_1426b5a40(domain), domain.end(), L':');
    if (pColon != domain.end())
    {
        BasicSubString<wchar_t> port(pColon + 1, domain.end() - (pColon + 1));
        if (!port.empty())
            return BasicSubString<wchar_t>(pStart, (port.begin() - 1) - pStart);
    }
    const wchar_t* pUrlEnd = aUrl.end();
    return BasicSubString<wchar_t>(pStart, ImplFind(pStart, pUrlEnd, L'/'));
}

}
}
}
}   // namespace f4m_1426b58e0

// @f4 0x1426b59d0
// ??$ImplFindDomainStart@D@?A0x69a6344b@UrlUtil@bnet@@YAPEBDV?$BasicSubString@D@2@@Z
namespace f4m_1426b59e0 {
// Searches a text span for the global marker (DAT_1438bbd80, DAT_1438bbd88 two-byte units) and returns the position
// just past the marker; when the marker is missing or at the very start, returns the start. Real name unknown.

extern const uint16_t* DAT_1438bbd80;   // marker text
extern size_t DAT_1438bbd88;            // marker length

const char* std_search_2(const char* first, const char* last, const uint16_t* patternFirst, const uint16_t* patternLast);

struct TextSpan
{
    const char* data;
    size_t length;
};

const char* FUN_1426b59d0(const TextSpan& text)
{
    const char* first = text.data;
    const char* last = first + text.length;
    const uint16_t* marker = DAT_1438bbd80;
    size_t markerLength = DAT_1438bbd88;
    const char* found = std_search_2(first, last, marker, marker + markerLength);
    if (found != last) {
        size_t offset = found - first;
        if (offset != 0)
            return first + offset + markerLength;
    }
    return first;
}
}   // namespace f4m_1426b59e0

// @f4 0x1426b5a40
// ??$ImplFindDomainStart@_W@?A0x69a6344b@UrlUtil@bnet@@YAPEB_WV?$BasicSubString@_W@2@@Z
namespace f4m_1426b5a50 {
uint64_t std_search(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1438bbd80;
extern uint64_t DAT_1438bbd88;

uint64_t FUN_1426b5a40(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value3 = DAT_1438bbd80;
    const uint64_t value4 = DAT_1438bbd88;
    const uint64_t callResult1 = std_search(value1, value1 + (value2 * 2), value3, value3 + (value4 * 2));
    if (!(callResult1 == value1 + (value2 * 2))) {
        if (!(static_cast<uint64_t>((static_cast<int64_t>((callResult1 - value1)) >> 1)) == 0)) {
            return value1 + ((static_cast<uint64_t>((static_cast<int64_t>((callResult1 - value1)) >> 1)) + value4) * 2);
        }
        return value1;
    }
    return value1;
}
}   // namespace f4m_1426b5a50

// @f4 0x1426b5ab0
// ??$ImplFindEndpoint@D@?A0x69a6344b@UrlUtil@bnet@@YA?AV?$BasicSubString@D@2@V32@@Z
namespace f4m_1426b5ac0 {
struct SubString {
    char* begin;
    size_t size;
    SubString(const SubString& rhs_) { begin = rhs_.begin; size = rhs_.size; }
    SubString() {}
};

extern "C" char* FUN_1426b59d0(SubString* __restrict s);

SubString FUN_1426b5ab0(SubString url)
{
    SubString local;
    (&local.begin)[0] = url.begin;
    (&local.size)[0] = url.size;

    char* __restrict start = FUN_1426b59d0(&local);

    char* slash = start;
    auto t1 = url.size;
    char* end = (&url.begin)[0] + (t1);
    while (slash != end && *slash != '/') {
        ++slash;
    }

    if (slash == (&url.begin)[0] + (&url.size)[0] || slash == (&url.begin)[0] + (&url.size)[0] - 1) {
        SubString result;
        (&result.size)[0] = 0;
        result.begin = 0;
        return result;
    }

    char* colon = start;
    while (colon != end && *colon != ':') {
        ++colon;
    }

    SubString result;
    if (colon == (&url.begin)[0] + (&url.size)[0]) {
        result.begin = slash;
        result.size = (&url.size)[0] - (size_t)(slash - (&url.begin)[0]);
        return result;
    }

    result.begin = start;
    result.size = (size_t)(colon - slash) - 1;
    return result;
}
}   // namespace f4m_1426b5ac0

// @f4 0x1426b5b80
// ??$ImplFindEndpoint@_W@?A0x69a6344b@UrlUtil@bnet@@YA?AV?$BasicSubString@_W@2@V32@@Z
namespace f4m_1426b5b90 {
// src: older-build PDB symbols (bnet::UrlUtil::ImplFindEndpoint<wchar_t>, bnet::BasicSubString)
namespace bnet
{
    template <class T>
    class BasicSubString
    {
    public:
        BasicSubString() : pData(0), uiLength(0) {}
        BasicSubString(const BasicSubString& arOther) : pData(arOther.pData), uiLength(arOther.uiLength) {}
        BasicSubString(const T* apData, size_t auiLength) : pData(apData), uiLength(auiLength) {}
        const T* begin() const { return pData; }
        const T* end() const { return pData + uiLength; }

        const T* pData;
        size_t uiLength;
    };
}

const wchar_t* FUN_1426b5a40(bnet::BasicSubString<wchar_t> aUrl);

namespace bnet
{
    namespace UrlUtil
    {
        BasicSubString<wchar_t> ImplFindEndpoint(BasicSubString<wchar_t> aUrl)
        {
            const wchar_t* pStart = FUN_1426b5a40(aUrl);
            const wchar_t* pSlash = std::find(pStart, aUrl.end(), L'/');
            if (pSlash == aUrl.end() || pSlash == aUrl.end() - 1)
                return BasicSubString<wchar_t>();

            const wchar_t* pColon = std::find(pStart, aUrl.end(), L':');
            if (pColon == aUrl.end())
                return BasicSubString<wchar_t>(pSlash, aUrl.end() - pSlash);

            return BasicSubString<wchar_t>(pStart, pColon - (pSlash + 1)); // Q14: grouping of the length subtraction
        }
    }
}
}   // namespace f4m_1426b5b90

// @f4 0x1426b5c60
// ??$ImplFindPort@D@?A0x69a6344b@UrlUtil@bnet@@YA?AV?$BasicSubString@D@2@V32@@Z
namespace f4m_1426b5c70 {
// A run of characters: where it starts and how long it is.
struct StringSpan
{
    const char* data;
    size_t length;
};

// src: PC_PDB_2019 0x1426b59e0
extern "C" const char* FUN_1426b59d0(StringSpan* a_span);

// Splits a span at the colon that follows the prefix the first call skips over: what follows the colon is
// returned, or an empty span when there is no such colon.
// src: PC_PDB_2019 0x1426b5c70
StringSpan FUN_1426b5c60(const StringSpan* a_input)
{
    StringSpan result;
    StringSpan span = { a_input->data, a_input->length };
    const char* p = FUN_1426b59d0(&span);
    while (p != a_input->data + a_input->length && *p != ':')
        ++p;

    if (p == a_input->data + a_input->length)
    {
        result.data = 0;
        result.length = 0;
    }
    else
    {
        result.data = p + 1;
        result.length = (size_t)(a_input->data + a_input->length - p - 1);
    }

    return result;
}
}   // namespace f4m_1426b5c70

// @f4 0x1426b5cf0
// ??$ImplFindPort@_W@?A0x69a6344b@UrlUtil@bnet@@YA?AV?$BasicSubString@_W@2@V32@@Z
namespace f4m_1426b5d00 {
struct WStringView_1426b5d00
{
    WStringView_1426b5d00() : data(0), size(0) {}
    WStringView_1426b5d00(const wchar_t* d, size_t n) : data(d), size(n) {}
    const wchar_t* begin() const { return data; }
    const wchar_t* end() const { return data + size; }

    const wchar_t* data;
    size_t size;
};

const wchar_t* FUN_1426b5a40(const WStringView_1426b5d00& text);

WStringView_1426b5d00 FUN_1426b5cf0(const WStringView_1426b5d00& text)
{
    const wchar_t* p = FUN_1426b5a40(WStringView_1426b5d00(text.data, text.size));
    for (; p != text.end(); ++p)
    {
        if (*p == L':')
            break;
    }
    if (p == text.end())
        return WStringView_1426b5d00();
    return WStringView_1426b5d00(p + 1, text.end() - (p + 1));
}
}   // namespace f4m_1426b5d00

// @f4 0x1426b5d90
// ??$ImplFindProtocol@D@?A0x69a6344b@UrlUtil@bnet@@YA?AV?$BasicSubString@D@2@V32@@Z
namespace f4m_1426b5da0 {
extern "C" void* DAT_1438bbd80;
extern "C" void* DAT_1438bbd88;
extern "C" void* std_search_2(void* begin, void* end, void* a, void* b);

struct Range_1426b5da0 {
    void* begin;
    void* end;
};

struct Result_1426b5da0 {
    void* ptr;
    void* size;
};

extern "C" Result_1426b5da0* FUN_1426b5d90(Result_1426b5da0* result, Range_1426b5da0* range)
{
    uint8_t* begin = static_cast<uint8_t*>(range->begin);
    uint8_t* end = begin + reinterpret_cast<uintptr_t>(range->end);
    uint8_t* r8 = static_cast<uint8_t*>(DAT_1438bbd80);
    uint8_t* rax = static_cast<uint8_t*>(DAT_1438bbd88);
    uint8_t* r9 = r8 + reinterpret_cast<uintptr_t>(rax) * 2;
    uint8_t* found = static_cast<uint8_t*>(std_search_2(begin, end, r8, r9));
    if (found == end) {
        result->ptr = nullptr;
        result->size = nullptr;
    } else {
        result->ptr = begin;
        result->size = reinterpret_cast<void*>(found - begin);
    }
    return result;
}
}   // namespace f4m_1426b5da0

// @f4 0x1426b5e00
// ??$ImplFindProtocol@_W@?A0x69a6344b@UrlUtil@bnet@@YA?AV?$BasicSubString@_W@2@V32@@Z
namespace f4m_1426b5e10 {
struct Range
{
    uint16_t* begin;
    uint64_t count;
};

extern uint16_t* DAT_1438bbd80;
extern uint64_t DAT_1438bbd88;

uint16_t* std_search(uint16_t* firstBegin, uint16_t* firstEnd, uint16_t* secondBegin, uint16_t* secondEnd);

Range* FUN_1426b5e00(Range* result, const Range* source)
{
    uint16_t* begin = source->begin;
    uint64_t count = source->count;
    uint16_t* otherBegin = DAT_1438bbd80;
    uint16_t* end = begin + count;
    uint64_t otherCount = DAT_1438bbd88;
    uint16_t* otherEnd = otherBegin + otherCount;
    uint16_t* mismatch = std_search(begin, end, otherBegin, otherEnd);
    if (mismatch == end)
    {
        result->begin = NULL;
        result->count = 0;
    }
    else
    {
        result->begin = begin;
        result->count = mismatch - begin;
    }
    return result;
}
}   // namespace f4m_1426b5e10

// @f4 0x1426b5f60
// ??$_Search@PEBDPEB_W_J_J@std@@YAPEBDPEBD0PEB_W1PEA_J2@Z
namespace f4m_1426b5f70 {
// std::_Search<char*,wchar_t*,__int64,__int64>  // src: modding community (Buffout 4 PDB)
template char* std::_Search<char*, wchar_t*, __int64, __int64>(char*, char*, wchar_t*, wchar_t*, __int64*, __int64*);
}   // namespace f4m_1426b5f70

// @f4 0x1426b5fe0
// ??$_Search@PEB_WPEB_W_J_J@std@@YAPEB_WPEB_W000PEA_J1@Z
namespace f4m_1426b5ff0 {
// Finds the first occurrence of [first2, last2) in [first1, last1).
const uint16_t* std_Search(const uint16_t* first1, const uint16_t* last1, const uint16_t* first2, const uint16_t* last2) {
    ptrdiff_t count1 = last1 - first1;
    ptrdiff_t count2 = last2 - first2;
    for (; count2 <= count1; ++first1, --count1) {
        const uint16_t* mid1 = first1;
        for (const uint16_t* mid2 = first2;; ++mid1, ++mid2) {
            if (mid2 == last2) {
                return first1;
            }
            if (!(*mid1 == *mid2)) {
                break;
            }
        }
    }
    return last1;
}
}   // namespace f4m_1426b5ff0

// @f4 0x1426b60f0
// ??$search@PEBDPEB_W@std@@YAPEBDPEBD0PEB_W1@Z
namespace f4m_1426b6100 {
// Finds the first occurrence of the wide sequence [first2, last2) in the narrow sequence [first1, last1).
const char* std_search_2(const char* first1, const char* last1, const wchar_t* first2, const wchar_t* last2)
{
    ptrdiff_t count1 = last1 - first1;
    for (; (last2 - first2) <= count1; ++first1, --count1)
    {
        const char* mid1 = first1;
        const wchar_t* mid2 = first2;
        for (;; ++mid1, ++mid2)
        {
            if (mid2 == last2)
                return first1;
            if (!(*mid1 == *mid2))
                break;
        }
    }
    return last1;
}
}   // namespace f4m_1426b6100

// @f4 0x1426b6170
// ??$search@PEB_WPEB_W@std@@YAPEB_WPEB_W000@Z
namespace f4m_1426b6180 {
// Finds the first occurrence of the wide sequence [sfirst, slast) inside [first, last).
// Returns a pointer to the match, or last when the sequence does not occur.
wchar_t* std_search(wchar_t* first, wchar_t* last, const wchar_t* sfirst, const wchar_t* slast)
{
    ptrdiff_t count1 = last - first;
    ptrdiff_t count2 = slast - sfirst;
    while (count2 <= count1) {
        wchar_t* mid1 = first;
        const wchar_t* mid2 = sfirst;
        for (;;) {
            if (mid2 == slast) {
                return first;
            }
            if (*mid1 != *mid2) {
                break;
            }
            ++mid1;
            ++mid2;
        }
        --count1;
        ++first;
    }
    return last;
}
}   // namespace f4m_1426b6180

// @f4 0x1426b6210
// ??0?$BasicSubString@_W@bnet@@QEAA@PEB_W@Z
namespace f4m_1426b6220 {
extern "C" {
    void* impl_StringUtil_CodePointLength(void* param);
}

struct TargetObject {
    void* member_0;
    void* member_8;
};

TargetObject* bnet_BasicSubString_ctor(TargetObject* self, void* value) {
    self->member_0 = value;
    self->member_8 = impl_StringUtil_CodePointLength(value);
    return self;
}
}   // namespace f4m_1426b6220

// @f4 0x1426b6260
// ?FindDomain@UrlUtil@bnet@@YA?AV?$BasicSubString@D@2@V32@@Z
namespace f4m_1426b6270 {
struct Pair_1426b6270 {
    uint64_t first; 
    uint64_t second; 
};

void FUN_1426b57f0(Pair_1426b6270* self, Pair_1426b6270* src);

Pair_1426b6270* bnet_UrlUtil_FindDomain(Pair_1426b6270* self, const Pair_1426b6270* rhs)
{
    Pair_1426b6270 tmp;
    tmp.first = rhs->first;
    tmp.second = rhs->second;
    FUN_1426b57f0(self, &tmp);
    return self;
}
}   // namespace f4m_1426b6270

// @f4 0x1426b6290
// ?FindDomain@UrlUtil@bnet@@YA?AV?$BasicSubString@_W@2@V32@@Z
namespace f4m_1426b62a0 {
struct Pair_1426b62a0 {
    uint64_t first; 
    uint64_t second; 
};

void FUN_1426b58d0(Pair_1426b62a0* self, Pair_1426b62a0* src);

Pair_1426b62a0* bnet_UrlUtil_FindDomain_2(Pair_1426b62a0* self, const Pair_1426b62a0* rhs)
{
    Pair_1426b62a0 tmp;
    tmp.first = rhs->first;
    tmp.second = rhs->second;
    FUN_1426b58d0(self, &tmp);
    return self;
}
}   // namespace f4m_1426b62a0

// @f4 0x1426b62c0
// ?FindEndpoint@UrlUtil@bnet@@YA?AV?$BasicSubString@D@2@V32@@Z
namespace f4m_1426b62d0 {
struct Pair_1426b62d0 {
    uint64_t first; 
    uint64_t second; 
};

void FUN_1426b5ab0(Pair_1426b62d0* self, Pair_1426b62d0* src);

Pair_1426b62d0* bnet_UrlUtil_FindEndpoint(Pair_1426b62d0* self, const Pair_1426b62d0* rhs)
{
    Pair_1426b62d0 tmp;
    tmp.first = rhs->first;
    tmp.second = rhs->second;
    FUN_1426b5ab0(self, &tmp);
    return self;
}
}   // namespace f4m_1426b62d0

// @f4 0x1426b62f0
// ?FindEndpoint@UrlUtil@bnet@@YA?AV?$BasicSubString@_W@2@V32@@Z
namespace f4m_1426b6300 {
struct Pair_1426b6300 {
    uint64_t first; 
    uint64_t second; 
};

void FUN_1426b5b80(Pair_1426b6300* self, Pair_1426b6300* src);

Pair_1426b6300* bnet_UrlUtil_FindEndpoint_2(Pair_1426b6300* self, const Pair_1426b6300* rhs)
{
    Pair_1426b6300 tmp;
    tmp.first = rhs->first;
    tmp.second = rhs->second;
    FUN_1426b5b80(self, &tmp);
    return self;
}
}   // namespace f4m_1426b6300

// @f4 0x1426b6320
// ?FindPort@UrlUtil@bnet@@YA?AV?$BasicSubString@D@2@V32@@Z
namespace f4m_1426b6330 {
struct Pair_1426b6330 {
    uint64_t first; 
    uint64_t second; 
};

void FUN_1426b5c60(Pair_1426b6330* self, Pair_1426b6330* src);

Pair_1426b6330* bnet_UrlUtil_FindPort(Pair_1426b6330* self, const Pair_1426b6330* rhs)
{
    Pair_1426b6330 tmp;
    tmp.first = rhs->first;
    tmp.second = rhs->second;
    FUN_1426b5c60(self, &tmp);
    return self;
}
}   // namespace f4m_1426b6330

// @f4 0x1426b6350
// ?FindPort@UrlUtil@bnet@@YA?AV?$BasicSubString@_W@2@V32@@Z
namespace f4m_1426b6360 {
struct Pair_1426b6360 {
    uint64_t first; 
    uint64_t second; 
};

void FUN_1426b5cf0(Pair_1426b6360* self, Pair_1426b6360* src);

Pair_1426b6360* bnet_UrlUtil_FindPort_2(Pair_1426b6360* self, const Pair_1426b6360* rhs)
{
    Pair_1426b6360 tmp;
    tmp.first = rhs->first;
    tmp.second = rhs->second;
    FUN_1426b5cf0(self, &tmp);
    return self;
}
}   // namespace f4m_1426b6360

// @f4 0x1426b6380
// ?FindProtocol@UrlUtil@bnet@@YA?AV?$BasicSubString@D@2@V32@@Z
namespace f4m_1426b6390 {
extern "C" void* DAT_1438bbd80;
extern "C" void* DAT_1438bbd88;
extern "C" void* std_search_2(void* begin, void* end, void* a, void* b);

struct Range_1426b5da0 {
    void* begin;
    void* end;
};

struct Result_1426b5da0 {
    void* ptr;
    void* size;
};

extern "C" Result_1426b5da0* bnet_UrlUtil_FindProtocol(Result_1426b5da0* result, Range_1426b5da0* range)
{
    uint8_t* begin = static_cast<uint8_t*>(range->begin);
    uint8_t* end = begin + reinterpret_cast<uintptr_t>(range->end);
    uint8_t* r8 = static_cast<uint8_t*>(DAT_1438bbd80);
    uint8_t* rax = static_cast<uint8_t*>(DAT_1438bbd88);
    uint8_t* r9 = r8 + reinterpret_cast<uintptr_t>(rax) * 2;
    uint8_t* found = static_cast<uint8_t*>(std_search_2(begin, end, r8, r9));
    if (found == end) {
        result->ptr = nullptr;
        result->size = nullptr;
    } else {
        result->ptr = begin;
        result->size = reinterpret_cast<void*>(found - begin);
    }
    return result;
}
}   // namespace f4m_1426b6390

// @f4 0x1426b63f0
// ?FindProtocol@UrlUtil@bnet@@YA?AV?$BasicSubString@_W@2@V32@@Z
namespace f4m_1426b6400 {
struct Range
{
    uint16_t* begin;
    uint64_t count;
};

extern uint16_t* DAT_1438bbd80;
extern uint64_t DAT_1438bbd88;

uint16_t* std_search(uint16_t* firstBegin, uint16_t* firstEnd, uint16_t* secondBegin, uint16_t* secondEnd);

Range* bnet_UrlUtil_FindProtocol_2(Range* result, const Range* source)
{
    uint16_t* begin = source->begin;
    uint64_t count = source->count;
    uint16_t* otherBegin = DAT_1438bbd80;
    uint16_t* end = begin + count;
    uint64_t otherCount = DAT_1438bbd88;
    uint16_t* otherEnd = otherBegin + otherCount;
    uint16_t* mismatch = std_search(begin, end, otherBegin, otherEnd);
    if (mismatch == end)
    {
        result->begin = NULL;
        result->count = 0;
    }
    else
    {
        result->begin = begin;
        result->count = mismatch - begin;
    }
    return result;
}
}   // namespace f4m_1426b6400
