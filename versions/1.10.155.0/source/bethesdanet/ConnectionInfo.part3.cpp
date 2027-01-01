#include "f4_common.h"
#include <stddef.h>
#include <vector>
#include <algorithm>

// @f4 0x142644600
// ??4ConnectionInfo@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_142644610 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
    __declspec(dllimport) void _Swap_all(_Container_base0 &);
};
} // namespace std

extern void (*DAT_1465a34c0)(void *);
struct WideBuffer {
    wchar_t *begin, *end, *limit;
    size_t capacity() const { return limit - begin; }
    void clear() { end = begin; }
    void take(WideBuffer &other) {
        if (this != &other) {
            if (begin) {
                DAT_1465a34c0(begin);
                begin = 0;
                end = 0;
                limit = 0;
            }
            begin = other.begin;
            end = other.end;
            limit = other.limit;
            other.begin = 0;
            other.end = 0;
            other.limit = 0;
        }
    }
};

struct ByteBuffer : std::_Container_base0 {
    char *begin, *end, *limit;
    size_t capacity() const { return limit - begin; }
    void clear() {
        _Orphan_all();
        end = begin;
    }
    void take(ByteBuffer &other) {
        if (this != &other) {
            if (begin) {
                _Orphan_all();
                DAT_1465a34c0(begin);
                begin = 0;
                end = 0;
                limit = 0;
            }
            _Swap_all(other);
            begin = other.begin;
            end = other.end;
            limit = other.limit;
            other.begin = 0;
            other.end = 0;
            other.limit = 0;
        }
    }
};
template <class T, class Buffer, unsigned N> struct InlineString {
    Buffer buffer;
    size_t length;
    T local[N];
    void clear() {
        length = 0;
        local[0] = 0;
        buffer.clear();
    }
    void assign(const T *data, size_t size);
    void take(InlineString &other) {
        clear();
        if (other.buffer.capacity() > 0) {
            buffer.take(other.buffer);
            length = other.length;
        } else {
            assign(other.local, other.length);
        }
        other.clear();
    }
};
typedef InlineString<wchar_t, WideBuffer, 128> WideString;
typedef InlineString<char, ByteBuffer, 2048> ByteString;
extern void detail_FixedString_Append(WideString *, const wchar_t *, size_t);
extern void detail_FixedString_Append_2(ByteString *, const char *, size_t);
template <> inline void WideString::assign(const wchar_t *data, size_t size) {
    detail_FixedString_Append(this, data, size);
}
template <> inline void ByteString::assign(const char *data, size_t size) {
    detail_FixedString_Append_2(this, data, size);
}
struct Record {
    WideString first, second;
    unsigned short category;
    unsigned char flags;
    unsigned id;
    ByteString text;
    Record &operator=(Record &&other) {
        first.take(other.first);
        second.take(other.second);
        category = other.category;
        flags = other.flags;
        id = other.id;
        text.take(other.text);
        return *this;
    }
};
struct RecordTable {
    Record records[20];
};
RecordTable *bnet_ConnectionInfo_op_assign(RecordTable *dest, RecordTable *source) {
    for (size_t i = 21; i > 1; --i) {
        dest->records[21 - i] = static_cast<Record &&>(source->records[21 - i]);
    }
    return dest;
}
}   // namespace f4m_142644610
