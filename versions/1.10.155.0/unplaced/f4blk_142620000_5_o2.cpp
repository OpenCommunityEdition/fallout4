#include "f4_common.h"
#include <new>


// 1.10.163: 0x142625100
namespace f4m_142625100 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142634f90

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_142594c00(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_142625100(const char* const pSrc, size_t length, FixedString128* out)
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
                FUN_142594c00(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_142594c00(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_142594c00(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_142594c00(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_142625100

// 1.10.163: 0x1426252a0
namespace f4m_1426252a0 {
extern "C" void (*DAT_1465a34c0)(void*);

struct Element_1426252a0 {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[0x50];
};

extern "C" void FUN_1426252a0(Element_1426252a0* begin, Element_1426252a0* end)
{
    if (begin == end) {
        return;
    }
    do {
        if (begin != nullptr) {
            void* p = begin->ptr;
            if (p != nullptr) {
                DAT_1465a34c0(p);
                begin->ptr = nullptr;
                begin->unk08 = 0;
                begin->unk10 = 0;
            }
        }
        begin = reinterpret_cast<Element_1426252a0*>(reinterpret_cast<uint8_t*>(begin) + 0x68);
    } while (begin != end);
}
}   // namespace f4m_1426252a0

// 1.10.163: 0x142625300
namespace f4m_142625300 {
extern "C" void (*DAT_1465a34c0)(void*);

struct Element_1426252a0 {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[0x50];
};

extern "C" void FUN_142625300(Element_1426252a0* begin, Element_1426252a0* end)
{
    if (begin == end) {
        return;
    }
    do {
        if (begin != nullptr) {
            void* p = begin->ptr;
            if (p != nullptr) {
                DAT_1465a34c0(p);
                begin->ptr = nullptr;
                begin->unk08 = 0;
                begin->unk10 = 0;
            }
        }
        begin = reinterpret_cast<Element_1426252a0*>(reinterpret_cast<uint8_t*>(begin) + 0x68);
    } while (begin != end);
}
}   // namespace f4m_142625300
