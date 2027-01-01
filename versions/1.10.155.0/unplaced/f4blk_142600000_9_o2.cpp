#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <algorithm>
#include <cstring>
#include <cstdint>
#include <string.h>
#include <memory>


// 1.10.163: 0x142609100
namespace f4m_142609100 {
extern void (*DAT_1465a34c0)(void* memory);

// A begin/end/capacity buffer.
struct Buffer
{
    void* begin;
    void* end;
    void* capacityEnd;

    void Release()
    {
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }
};

// Two buffers, at 0x00 and 0x80.
struct BufferPair
{
    Buffer first;
    uint8_t unk18[0x68];
    Buffer second;  // 0x80
};

// Frees both buffers.
void FUN_142609100(BufferPair* pair)
{
    if (pair) {
        pair->second.Release();
        pair->first.Release();
    }
}
}   // namespace f4m_142609100

// 1.10.163: 0x142609350
namespace f4m_142609350 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142609350
struct FixedString_142609350 {
    char reserved[8];
    size_t length;
    char data[0x200];

    void append(const char* pSrc, size_t count)
    {
        size_t available = 0x1FF - length;
        const size_t n = std::min(available, count);
        memcpy(data + length, pSrc, n);
        length += n;
        data[length] = 0;
    }
};

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code
// src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);

// src: PDB 1.10.155 0x142609350
size_t FUN_142609350(const char* const pSrc, size_t length, FixedString_142609350* out)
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
                out->append(buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                out->append(buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                out->append(buffer, 3);
            }
            p = pHex + 3;
        } else {
            out->append(p, 1);
        }
    }
    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_142609350

// 1.10.163: 0x1426095b0
namespace f4m_1426095b0 {
struct _Vec_1426095b0 {
    void* first;
    void* last;
    void* end;
};

struct _Elem_1426095b0 {
    _Vec_1426095b0 a;
    uint8_t pad18[0x68];
    _Vec_1426095b0 b;
    uint8_t pad_tail[0x1fa8];
};

extern "C" {
extern void (* const DAT_1465a34c0)(void*);
}

static __forceinline void ClearVec_1426095b0(_Vec_1426095b0* v) {
    if (v->first) {
        DAT_1465a34c0(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem_1426095b0(_Elem_1426095b0* e) {
    if (e) {
        ClearVec_1426095b0(&e->b);
        ClearVec_1426095b0(&e->a);
    }
}

// Destroys vector pairs across [0x80] stride 0x2040.
// src: reasoned name
void DestroyRange_1426095b0(_Elem_1426095b0* first, _Elem_1426095b0* last) {
    for (; first != last; ++first) {
        DestroyElem_1426095b0(first);
    }
}
}   // namespace f4m_1426095b0

// 1.10.163: 0x142609700
namespace f4m_142609700 {
extern void (*DAT_1465a34c0)(void* memory);

struct Buffer
{
    void* begin;
    void* end;
    void* capacityEnd;

    void Clear()
    {
        if (begin)
        {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }
};

struct Buffers
{
    Buffer primary;

    Buffer& Secondary()
    {
        const size_t secondaryOffset = 0x80;
        return *reinterpret_cast<Buffer*>(reinterpret_cast<char*>(this) + secondaryOffset);
    }
};

void FUN_142609700(void* context, void* event, Buffers* buffers)
{
    if (buffers)
    {
        buffers->Secondary().Clear();
        buffers->primary.Clear();
    }
}
}   // namespace f4m_142609700
