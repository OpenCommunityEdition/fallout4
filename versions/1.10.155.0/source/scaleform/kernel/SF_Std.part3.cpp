#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <wchar.h>

// @f4 0x14210fd70
// Scaleform::SFstrcpy   sf_std.h:145
namespace f4m_14210fd80 {
void strcpy_s(void* object);

void* Scaleform_SFstrcpy(void* object)
{
    strcpy_s(object);
    return object;
}
}   // namespace f4m_14210fd80

// @f4 0x14210fe60
// Scaleform::SFtowlower   sf_std.cpp:1042
namespace f4m_14210fe70 {
namespace Scaleform {

typedef unsigned short UInt16;
typedef size_t UPInt;
typedef ptrdiff_t SPInt;

struct GUnicodePairType {
    UInt16 Key;
    UInt16 Value;
};

}

// The two-level bit table of characters that have a lower-case form, and the sorted table of their pairs.
extern const Scaleform::UInt16 UnicodeToLowerBits[];
extern const Scaleform::GUnicodePairType UnicodeToLowerTable[677];

namespace Scaleform {

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0) {
        return false;
    }
    if (offset == 1) {
        return true;
    }
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

inline bool CmpUnicodeKey(const GUnicodePairType& a, UInt16 b)
{
    return a.Key < b;
}

namespace Alg {

template <class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while (len > 0) {
        half = len >> 1;
        middle = first + half;
        if (less(arr[middle], val)) {
            first = middle + 1;
            len = len - half - 1;
        } else {
            len = half;
        }
    }
    return (UPInt)first;
}

}

// src: PC_PDB_2019 0x14210fe70
int SFtowlower(wchar_t charCode)
{
    if (UnicodeCharIs(UnicodeToLowerBits, charCode)) {
        UPInt idx = Alg::LowerBoundSliced(UnicodeToLowerTable, 0, sizeof(UnicodeToLowerTable) / sizeof(UnicodeToLowerTable[0]) - 1, (UInt16)charCode, CmpUnicodeKey);
        return UnicodeToLowerTable[idx].Value;
    }
    return charCode;
}

}
}   // namespace f4m_14210fe70

// @f4 0x14210ff00
// Scaleform::SFtowupper   sf_std.cpp:1024
namespace f4m_14210ff10 {
extern "C" const unsigned short UnicodeToUpperBits[1];
extern "C" const unsigned short UnicodeToUpperTable[1280];

// src: PC_PDB_2019 0x14210ff10
namespace Scaleform
{
static inline int CheckCharBitmap(const unsigned short* table, wchar_t charCode)
{
    unsigned int page = table[charCode >> 8];
    if (page == 0)
        return 0;
    if (page == 1)
        return 1;
    return (table[page + ((charCode >> 4) & 0xf)] & (1 << (charCode & 0xf))) != 0;
}

int SFtowupper(wchar_t charCode)
{
    if (CheckCharBitmap(UnicodeToUpperBits, charCode))
    {
        __int64 first = 0;
        __int64 count = 0x280;
        while (count > 0)
        {
            __int64 step = count >> 1;
            __int64 mid = first + step;
            if (UnicodeToUpperTable[mid * 2] < charCode)
            {
                first = mid + 1;
                count -= step + 1;
            }
            else
            {
                count = step;
            }
        }
        return UnicodeToUpperTable[first * 2 + 1];
    }
    return charCode;
}
}
}   // namespace f4m_14210ff10

// @f4 0x14210ffa0
// Scaleform::SFwcscat   sf_std.cpp:128
namespace f4m_14210ffb0 {
void wcscat_s(void* object);

void* Scaleform_SFwcscat(void* object)
{
    wcscat_s(object);
    return object;
}
}   // namespace f4m_14210ffb0

// @f4 0x14210ffc0
// Scaleform::SFwcscmp   sf_std.cpp:158
namespace f4m_14210ffd0 {
// Scaleform::SFwcscmp - 0x14210ffd0, 30 bytes.
// The engine's own wide-string compare, declared in the Scaleform kernel header
// SF_Std.h ("int SF_CDECL SFwcscmp(const wchar_t* a, const wchar_t* b)") and
// defined in SF_Std.cpp, where the Win32 build forwards to the C runtime.


namespace Scaleform
{

// src: PC_PDB_2019 0x14210ffd0
int SFwcscmp(const wchar_t* a, const wchar_t* b)
{
    return wcscmp(a, b);
}

} // namespace Scaleform
}   // namespace f4m_14210ffd0

// @f4 0x14210ffe0
// Scaleform::SFwcscpy   sf_std.cpp:89
namespace f4m_14210fff0 {
void wcscpy_s(void* object);

void* Scaleform_SFwcscpy(void* object)
{
    wcscpy_s(object);
    return object;
}
}   // namespace f4m_14210fff0

// @f4 0x142110020
// Scaleform::SFwcsncpy   sf_std.cpp:106
namespace f4m_142110030 {
void wcsncpy_s(void* object);

void* Scaleform_SFwcsncpy(void* object)
{
    wcsncpy_s(object);
    return object;
}
}   // namespace f4m_142110030
