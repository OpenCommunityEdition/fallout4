#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <algorithm>


// 1.10.163: 0x1426d8080
namespace f4m_1426d8080 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426d8080

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_142691140(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_1426d8080(const char* const pSrc, size_t length, FixedString128* out)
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
                FUN_142691140(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_142691140(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_142691140(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_142691140(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_1426d8080

// 1.10.163: 0x1426d8a20
namespace f4m_1426d8a20 {
extern uint64_t DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern char DAT_1430383c0[];

void FUN_142577820(int32_t level, const char* category, const char* message);

struct String_1426d8a20
{
    uint64_t unk00;         
    uint64_t length;        
    char buffer[0x1000];    
};

static inline const uint64_t& MinValue_1426d8a20(const uint64_t& left, const uint64_t& right)
{
    return (left < right) ? left : right;
}

void FUN_1426d8a20(String_1426d8a20* str, const char* source, uint64_t length)
{
    if (source)
    {
        if (length == 0)
            return;

        uint64_t count = MinValue_1426d8a20(length, 0xfff - str->length);
        memcpy(str->buffer + str->length, source, count);
        str->length += count;
        str->buffer[str->length] = 0;
        return;
    }

    if (length != 0 && DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
        FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
}
}   // namespace f4m_1426d8a20

// 1.10.163: 0x1426d8b50
namespace f4m_1426d8b50 {
class Object_1426d8b50 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Set(uint64_t value);  // slot 4
};

// Calls slot 4 of the object 0x18 bytes before this member with the constant 0x3000000000008.
void FUN_1426d8b50(char* member)
{
    reinterpret_cast<Object_1426d8b50*>(member - 0x18)->Set(0x3000000000008ull);
}
}   // namespace f4m_1426d8b50

// 1.10.163: 0x1426d8d10
namespace f4m_1426d8d10 {
extern "C" __declspec(dllimport) uint64_t __stdcall _Xtime_get_ticks();
extern "C" void* DAT_1466a3978;

struct Cls_1426d8d10 {
    uint8_t unk00[0x48];
    uint8_t* ptr48;
};

struct Cls_1426d8d10_b {
    uint8_t unk00[0x215c9];
    uint8_t flag215c9;
    uint8_t unk215ca[6];
    uint64_t val215d0;
};

extern "C" bool FUN_1426d8d10(Cls_1426d8d10* self)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(&DAT_1466a3978);
    if (base[0x1a7f8] == 0) {
        return true;
    }
    Cls_1426d8d10_b* b = reinterpret_cast<Cls_1426d8d10_b*>(self->ptr48);
    if (b->flag215c9 == 0) {
        return true;
    }
    uint64_t val = b->val215d0;
    uint64_t ticks = _Xtime_get_ticks();
    return static_cast<int64_t>(ticks) >= static_cast<int64_t>(val);
}
}   // namespace f4m_1426d8d10
