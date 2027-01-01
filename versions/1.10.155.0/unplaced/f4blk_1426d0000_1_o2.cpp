#include "f4_common.h"
#include <new>
#include <memory>
#include <utility>
#include <type_traits>


// 1.10.163: 0x1426d1050
namespace f4m_1426d1050 {
struct Object
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    uint8_t m18;
    uint8_t pad19[0x7];
    void* m20;
    void* m28;
    void* m30;
    void* m38;
    uint8_t m40;
    uint8_t pad41[0xc7];
    void* m108;
    void* m110;
    void* m118;
    void* m120;
    void* m128;
    void* m130;
    uint8_t pad138[0x5d0];
    uint8_t m708;
};

Object* FUN_1426d1050(Object* apArg1)
{
    Object* result = apArg1;
    if (apArg1 != nullptr)
    {
        apArg1->m0 = 0;
        apArg1->m8 = 0;
        apArg1->m10 = 0;
        (&apArg1->m18)[0] = 0;
        apArg1->m20 = 0;
        (&apArg1->m28)[0] = 0;
        apArg1->m30 = 0;
        apArg1->m38 = 0;
        (&apArg1->m40)[0] = 0;
        (&result->m28)[0] = apArg1->m20;
        result->m108 = 0;
        result->m110 = 0;
        result->m118 = 0;
        result->m120 = 0;
        result->m128 = 0;
        result->m130 = 0;
        (&result->m708)[0] = 0;
    }
    else
    {
        result = nullptr;
    }
    return result;
}
}   // namespace f4m_1426d1050

// 1.10.163: 0x1426d10c0
namespace f4m_1426d10c0 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426d10c0

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_142690f50(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_1426d10c0(const char* const pSrc, size_t length, FixedString128* out)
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
                FUN_142690f50(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_142690f50(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_142690f50(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_142690f50(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_1426d10c0
