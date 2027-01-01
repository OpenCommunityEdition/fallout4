#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <memory>
#include <new>
#include <stdint.h>


// 1.10.163: 0x14264fbf0
namespace f4m_14264fbf0 {
// The heap release routine the game reaches through this global slot.
extern unsigned __int64 DAT_1465a34c0;

// A heap block owned by the object: the allocation plus its bookkeeping.
struct OwnedBlock
{
    void* data;
    unsigned __int64 count;
    unsigned __int64 capacity;
};

struct OwnerObject
{
    OwnedBlock primary;                // 0x000
    char pad_18[0x460];                // 0x018
    OwnedBlock secondary;              // 0x478
};

// Frees both owned blocks and then the object itself; a null object is ignored.
void FUN_14264fbf0(OwnerObject* self)
{
    if (self != nullptr)
    {
        if (self->secondary.data != nullptr)
        {
            ((void (*)(void*))DAT_1465a34c0)(self->secondary.data);
            self->secondary.data = nullptr;
            self->secondary.count = 0;
            self->secondary.capacity = 0;
        }
        if (self->primary.data != nullptr)
        {
            ((void (*)(void*))DAT_1465a34c0)(self->primary.data);
            self->primary.data = nullptr;
            self->primary.count = 0;
            self->primary.capacity = 0;
        }
        ((void (*)(void*))DAT_1465a34c0)(self);
    }
}
}   // namespace f4m_14264fbf0

// 1.10.163: 0x14264fc60
namespace f4m_14264fc60 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14264fbf0();

void FUN_14264fc60(void)
{
    FUN_14264fbf0();
    return;
}
}   // namespace f4m_14264fc60

// 1.10.163: 0x14264fda0
namespace f4m_14264fda0 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<1024,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142634f90

struct FixedStringBig;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_1425bfa10(FixedStringBig* str, const char* pSrc, size_t count);

extern "C" size_t FUN_14264fda0(const char* const pSrc, size_t length, FixedStringBig* out)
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
                FUN_1425bfa10(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_1425bfa10(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_1425bfa10(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_1425bfa10(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_14264fda0

// 1.10.163: 0x14264ff20
namespace f4m_14264ff20 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x14264ff20

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_142650980(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_14264ff20(const char* const pSrc, size_t length, FixedString128* out)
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
                FUN_142650980(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_142650980(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_142650980(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_142650980(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_14264ff20
