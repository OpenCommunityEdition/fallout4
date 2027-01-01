#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <vector>
#include <stdexcept>


// 1.10.163: 0x1426674f0
namespace f4m_1426674f0 {
// Owner of an 8-byte pointer at 0x18; the class is not identified yet.
class Unknown1426674f0 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;

    void* FUN_1426674f0();
};

// Returns the pointer stored at 0x18.
void* Unknown1426674f0::FUN_1426674f0()
{
    return unk18;
}
}   // namespace f4m_1426674f0

// 1.10.163: 0x142667500
namespace f4m_142667500 {
// A 168-byte element.
struct Element168 {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
};

// FUN_142667500: std::vector::size for 168-byte elements.  src: reasoned name (placeholder kept)
size_t FUN_142667500(const std::vector<Element168>* items)
{
    return items->size();
}
}   // namespace f4m_142667500

// 1.10.163: 0x142667530
namespace f4m_142667530 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};



void FUN_142667530(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u8;
	apThis->u8 = apArg1->u8;
	unsigned __int64 v1 = apArg1->u0;
	apArg1->u8 = v0;
	unsigned __int64 v2 = apThis->u0;
	apThis->u0 = v1;
	apArg1->u0 = v2;
}
}   // namespace f4m_142667530

// 1.10.163: 0x142667760
namespace f4m_142667760 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142667760

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_1425ffab0(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_142667760(const char* const pSrc, size_t length, FixedString128* out)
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
                FUN_1425ffab0(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_1425ffab0(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_1425ffab0(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_1425ffab0(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_142667760
