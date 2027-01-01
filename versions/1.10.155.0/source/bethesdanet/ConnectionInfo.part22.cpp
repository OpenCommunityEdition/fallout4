#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <vector>
#include <assert.h>
#include <string.h>
#include <stddef.h>
#include <algorithm>
#include <new>

// @f4 0x1426438c0
// ??$forward@V?$FixedString@D$0IAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@@std@@YA$$QEAV?$FixedString@D$0IAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAV1234@@Z
namespace f4m_1426438d0 {
// Returns its argument unchanged.
void* std_forward(void* object)
{
    return object;
}
}   // namespace f4m_1426438d0

// @f4 0x1426438d0
// ??$forward@V?$FixedString@_W$0IA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@@std@@YA$$QEAV?$FixedString@_W$0IA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@AEAV1234@@Z
namespace f4m_1426438e0 {
void* std_forward_2(void* value)
{
    return value;
}
}   // namespace f4m_1426438e0

// @f4 0x1426438e0
// ??$move@AEAUPlatformInfo@ConnectionInfo@bnet@@@std@@YA$$QEAUPlatformInfo@ConnectionInfo@bnet@@AEAU123@@Z
namespace f4m_1426438f0 {
// Returns its argument unchanged.
void* std_move(void* object)
{
    return object;
}
}   // namespace f4m_1426438f0

// @f4 0x1426438f0
// ??$move@AEAUServer@ConnectionInfo@bnet@@@std@@YA$$QEAUServer@ConnectionInfo@bnet@@AEAU123@@Z
namespace f4m_142643900 {
// Returns its argument unchanged.
void* std_move_2(void* object)
{
    return object;
}
}   // namespace f4m_142643900

// @f4 0x142643900
// ??$move@AEAV?$FixedString@$0IAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@YA$$QEAV?$FixedString@$0IAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@AEAV123@@Z
namespace f4m_142643910 {
// Returns its argument unchanged.
void* std_move_3(void* object)
{
    return object;
}
}   // namespace f4m_142643910

// @f4 0x142643910
// ??$move@AEAV?$FixedWString@$0IA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@@std@@YA$$QEAV?$FixedWString@$0IA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@AEAV123@@Z
namespace f4m_142643920 {
// Returns its argument unchanged.
void* std_move_4(void* object)
{
    return object;
}
}   // namespace f4m_142643920

// @f4 0x142643920
// ??$move@AEAV?$NetString@$0IA@$00$00@bnet@@@std@@YA$$QEAV?$NetString@$0IA@$00$00@bnet@@AEAV12@@Z
namespace f4m_142643930 {
// Returns its argument unchanged.
void* std_move_5(void* object)
{
    return object;
}
}   // namespace f4m_142643930

// @f4 0x142643930
// ??0?$BasicSubString@D@bnet@@QEAA@PEBD@Z
namespace f4m_142643940 {
struct Holder_142643940
{
    void* first;        // 0x00
    void* second;       // 0x08
};

void* impl_StringUtil_CodePointLength(void* p);

Holder_142643940* bnet_BasicSubString_ctor(Holder_142643940* self, void* p)
{
    self->first = p;
    self->second = impl_StringUtil_CodePointLength(p);
    return self;
}
}   // namespace f4m_142643940

// @f4 0x142643960
// ??0?$FixedString@$0IAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_142643970 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class FixedString {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[2048];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void Append(const char*, size_t);
};

class InlineStringValue2048 : public FixedString {
public:
    InlineStringValue2048(const InlineStringValue2048& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue2048::InlineStringValue2048(const InlineStringValue2048& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    Append(other.data(), other.size());
}
}   // namespace f4m_142643970

// @f4 0x1426439e0
// ??0?$FixedString@D$0IAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_1426439f0 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + inline buffer. Neutral stand-in name: this instantiation's
// Append (detail_FixedString_Append) is not in the symbol map, so the buffer size is unknown.
class FixedString_1426439f0
{
public:
    FixedString_1426439f0(const FixedString_1426439f0& that);

private:
    void detail_FixedString_Append(const char* ptr, size_t len);     // Append
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

FixedString_1426439f0::FixedString_1426439f0(const FixedString_1426439f0& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    detail_FixedString_Append(that.c_str(), that.length());
}
}   // namespace f4m_1426439f0

// @f4 0x142643a60
// ??0?$FixedString@_W$0IA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_142643a70 {
void std_vector_op_assign(void* dst, void* src);
void detail_FixedString_Append_2(void* self, const wchar_t* str, size_t len);

namespace bnet {

struct WCharVec {
    wchar_t* first;
    wchar_t* last;
    wchar_t* end;

    WCharVec() : first(0), last(0), end(0) {}
    ~WCharVec();
    void clear() { last = first; }
    size_t capacity() const { return end - first; }
};

struct FixedStringW128 {
    WCharVec vec;
    size_t length;
    wchar_t buffer[128];

    FixedStringW128(FixedStringW128&& other);
};

FixedStringW128::FixedStringW128(FixedStringW128&& other)
    : vec(), length(0) {
    buffer[0] = 0;
    vec.clear();
    if (other.vec.capacity() > 0) {
        std_vector_op_assign(this, &other);
        length = other.length;
    } else {
        detail_FixedString_Append_2(this, other.buffer, other.length);
    }
    other.length = 0;
    other.buffer[0] = 0;
    other.vec.clear();
}

}
}   // namespace f4m_142643a70

// @f4 0x142643af0
// ??0?$FixedString@_W$0IA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_142643b00 {
// bnet-style fixed wide string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310,
// instantiated for wchar_t): std::vector<wchar_t> storage + length + inline buffer. Neutral stand-in
// name: this instantiation's Append (detail_FixedString_Append_2) is not in the symbol map, so the buffer size is unknown.
class FixedWString_142643b00
{
public:
    FixedWString_142643b00(const FixedWString_142643b00& that);

private:
    void detail_FixedString_Append_2(const wchar_t* ptr, size_t len);     // Append
    const wchar_t* c_str() const { return m_data.capacity() > 0 ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<wchar_t> m_data;    // 0x00
    size_t m_length;                // 0x18
    wchar_t m_buffer[1];            // 0x20
};

FixedWString_142643b00::FixedWString_142643b00(const FixedWString_142643b00& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    detail_FixedString_Append_2(that.c_str(), that.length());
}
}   // namespace f4m_142643b00

// @f4 0x142643b80
// ??0?$FixedWString@$0IA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_142643b90 {
void detail_FixedString_ctor(void* apThis);

void* impl_FixedWString_ctor(void* apThis)
{
	detail_FixedString_ctor(apThis);
	return apThis;
}
}   // namespace f4m_142643b90

// @f4 0x142643ba0
// ??0?$FixedWString@$0IA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_142643bb0 {
class FixedWString_142643bb0;
void detail_FixedString_Append_2(FixedWString_142643bb0* str, const wchar_t* text, size_t len);   // Append

// src: reasoned name, after FixedWString_142643b00 in the shared symbol map and its Append (detail_FixedString_Append_2, which
// keeps up to 127 characters in the buffer): a wide string with a 128-character buffer that moves to a heap vector
// when it grows past it
class FixedWString_142643bb0
{
public:
    FixedWString_142643bb0(const FixedWString_142643bb0& rhs);
    ~FixedWString_142643bb0();

    const wchar_t* GetString() const { return kHeap.capacity() > 0 ? &kHeap[0] : cBuffer; }

    std::vector<wchar_t> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;             // +18
    wchar_t cBuffer[128];        // +20
};


// src: reasoned (copy constructor)
FixedWString_142643bb0::FixedWString_142643bb0(const FixedWString_142643bb0& rhs) :
    uiLength(0)
{
    cBuffer[0] = 0;
    kHeap.clear();
    size_t len = rhs.uiLength;
    detail_FixedString_Append_2(this, rhs.GetString(), len);
}
}   // namespace f4m_142643bb0

// @f4 0x142643c30
// ??0?$NetString@$0IA@$00$00@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_142643c40 {
void detail_FixedString_ctor(void* apThis);

void* bnet_NetString_ctor(void* apThis)
{
	detail_FixedString_ctor(apThis);
	return apThis;
}
}   // namespace f4m_142643c40

// @f4 0x142643c50
// ??0?$NetString@$0IA@$00$00@bnet@@QEAA@AEBV01@@Z
namespace f4m_142643c60 {
class FixedWString_142643c60;
void detail_FixedString_Append_2(FixedWString_142643c60* str, const wchar_t* text, size_t len);   // Append

// src: reasoned name, after FixedWString_142643b00 in the shared symbol map and its Append (detail_FixedString_Append_2, which
// keeps up to 127 characters in the buffer): a wide string with a 128-character buffer that moves to a heap vector
// when it grows past it
class FixedWString_142643c60
{
public:
    FixedWString_142643c60(const FixedWString_142643c60& rhs);
    ~FixedWString_142643c60();

    const wchar_t* GetString() const { ptrdiff_t n = kHeap.capacity(); return n ? kHeap.data() : cBuffer; }

    std::vector<wchar_t> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;             // +18
    wchar_t cBuffer[128];        // +20
};


// src: reasoned (copy constructor)
FixedWString_142643c60::FixedWString_142643c60(const FixedWString_142643c60& rhs) :
    uiLength(0)
{
    cBuffer[0] = 0;
    kHeap.clear();
    size_t len = rhs.uiLength;
    detail_FixedString_Append_2(this, rhs.GetString(), len);
}
}   // namespace f4m_142643c60

// @f4 0x142643ce0
// ??0ConnectionInfo@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_142643cf0 {
void ConnectionInfo_Server_op_assign(__int64, __int64);

// A server entry of the connection info: 0xa68 bytes whose members are opaque
// here, because the function only constructs and tears the array down.
struct Server_FUN_142644180
{
    unsigned char bytes[0xa68];

    Server_FUN_142644180();
    ~Server_FUN_142644180();
};

// The array element adds no members to the server entry, so the array
// construction runs the entry constructor and the teardown runs the element
// destructor.
struct ServerElem_DAT_1425f24f0 : Server_FUN_142644180
{
    using Server_FUN_142644180::Server_FUN_142644180;
    ~ServerElem_DAT_1425f24f0();
};

// src: reasoned - the owner of a 20-entry server array
struct C_142643cf0
{
    ServerElem_DAT_1425f24f0 m_servers[20];

    C_142643cf0(__int64 source);
};

C_142643cf0::C_142643cf0(__int64 source) : m_servers()
{
    __int64 self = (__int64)this;
    __int64 index = self;
    __int64 count = 20;
    __int64 sourceOffset = source - self;
    do
    {
        ConnectionInfo_Server_op_assign(index, sourceOffset + index);
        index += 2664;
        --count;
    } while (count != 0);
}
}   // namespace f4m_142643cf0

// @f4 0x142643d70
// ??0ConnectionInfo@bnet@@QEAA@AEBV01@@Z
namespace f4m_142643d80 {
void ConnectionInfo_Server_op_assign_2(__int64, __int64);

// A server entry of the connection info: 0xa68 bytes whose members are opaque
// here, because the function only constructs and tears the array down.
struct Server_FUN_142644180
{
    unsigned char bytes[0xa68];

    Server_FUN_142644180();
    ~Server_FUN_142644180();
};

// The array element adds no members to the server entry, so the array
// construction runs the entry constructor and the teardown runs the element
// destructor.
struct ServerElem_DAT_1425f24f0 : Server_FUN_142644180
{
    using Server_FUN_142644180::Server_FUN_142644180;
    ~ServerElem_DAT_1425f24f0();
};

// src: reasoned - the owner of a 20-entry server array
struct C_142643d80
{
    ServerElem_DAT_1425f24f0 m_servers[20];

    C_142643d80(__int64 source);
};

C_142643d80::C_142643d80(__int64 source) : m_servers()
{
    __int64 self = (__int64)this;
    __int64 index = self;
    __int64 count = 20;
    __int64 sourceOffset = source - self;
    do
    {
        ConnectionInfo_Server_op_assign_2(index, sourceOffset + index);
        index += 2664;
        --count;
    } while (count != 0);
}
}   // namespace f4m_142643d80

// @f4 0x1426445c0
// ??4?$NetString@$0IA@$00$00@bnet@@QEAAAEAV01@PEBD@Z
namespace f4m_1426445d0 {
__int64 impl_StringUtil_CodePointLength(const void* apString);
void impl_FixedWString_Set(void* apThis, const void* apString, __int64 aiLength);

void* bnet_NetString_op_assign(void* apThis, const void* apString)
{
	impl_FixedWString_Set(apThis, apString, impl_StringUtil_CodePointLength(apString) + 1);
	return apThis;
}
}   // namespace f4m_1426445d0

// @f4 0x142644920
// ??4ConnectionInfo@bnet@@QEAAAEAV01@AEBV01@@Z
namespace f4m_142644930 {
class FixedString
{
public:
    void Append(const char* a_str, size_t a_len);

    const char* c_str() const { return end != data ? data : inlineBuffer; }

    FixedString& operator=(const FixedString& a_rhs)
    {
        length = 0;
        inlineBuffer[0] = 0;
        cursor = data;
        Append(a_rhs.c_str(), a_rhs.length);
        return *this;
    }

    char* data;                // 00
    char* cursor;              // 08
    char* end;                 // 10
    size_t length;             // 18
    char inlineBuffer[0x800];  // 20
};

struct FixedWString;
void detail_FixedString_Append_2(FixedWString* a_this, const wchar_t* a_str, size_t a_len);

struct FixedWString
{
    size_t capacity() const { return end - data; }
    bool usesHeap() const { return capacity() > 0; }
    const wchar_t* c_str() const { return usesHeap() ? data : inlineBuffer; }

    FixedWString& operator=(const FixedWString& a_rhs)
    {
        length = 0;
        inlineBuffer[0] = 0;
        cursor = data;
        detail_FixedString_Append_2(this, a_rhs.c_str(), a_rhs.length);
        return *this;
    }

    wchar_t* data;              // 00
    wchar_t* cursor;            // 08
    wchar_t* end;               // 10
    size_t length;              // 18
    wchar_t inlineBuffer[0x80]; // 20
};

struct Entry142644930
{
    Entry142644930& operator=(const Entry142644930& a_rhs)
    {
        first = a_rhs.first;
        second = a_rhs.second;
        unk240 = a_rhs.unk240;
        unk242 = a_rhs.unk242;
        unk244 = a_rhs.unk244;
        third = a_rhs.third;
        return *this;
    }

    FixedWString first;   // 000
    FixedWString second;  // 120
    uint16_t unk240;      // 240
    uint8_t unk242;       // 242
    uint32_t unk244;      // 244
    FixedString third;    // 248
};

struct EntryTable142644930
{
    EntryTable142644930& operator=(const EntryTable142644930& a_rhs);

    Entry142644930 entries[20];
};

// src: reasoned name (copy assignment: copies each of the 20 entries, returns *this)
EntryTable142644930& EntryTable142644930::operator=(const EntryTable142644930& a_rhs)
{
    for (unsigned short i = 0; i < 20; ++i)
        entries[i] = a_rhs.entries[i];
    return *this;
}
}   // namespace f4m_142644930

// @f4 0x142644a90
// ??4Server@ConnectionInfo@bnet@@QEAAAEAU012@$$QEAU012@@Z
namespace f4m_142644aa0 {
struct FixedString
{
    void* m0;
    void* m8;
    void* volatile m10;
    uint64_t m18;
    char m20;
};

struct Object
{
    uint8_t pad0[0x120];
    unsigned char m120;
    uint8_t pad121[0x11f];
    unsigned short m240;
    unsigned char m242;
    uint8_t pad243[0x1];
    int m244;
    FixedString m248;
};

void std_vector_op_assign_2(FixedString*, FixedString*);
void detail_FixedString_op_assign(void*, void*);
void detail_FixedString_Append(FixedString*, char*, uint64_t);

Object* ConnectionInfo_Server_op_assign(Object* apArg1, Object* apArg2)
{
    detail_FixedString_op_assign(apArg1, apArg2);
    detail_FixedString_op_assign(&apArg1->m120, &apArg2->m120);
    apArg1->m240 = apArg2->m240;
    apArg1->m242 = apArg2->m242;
    apArg1->m244 = apArg2->m244;
    FixedString* sub = &apArg1->m248;
    sub->m18 = 0;
    (&sub->m20)[0] = 0;
    sub->m8 = sub->m0;
    FixedString* sub2 = &apArg2->m248;
    if (sub2->m10 != sub2->m0)
    {
        std_vector_op_assign_2(sub, sub2);
        sub->m18 = sub2->m18;
    }
    else
    {
        detail_FixedString_Append(sub, &sub2->m20, sub2->m18);
    }
    sub2->m18 = 0;
    (&sub2->m20)[0] = 0;
    sub2->m8 = sub2->m0;
    return apArg1;
}
}   // namespace f4m_142644aa0

// @f4 0x142644b60
// ??4Server@ConnectionInfo@bnet@@QEAAAEAU012@AEBU012@@Z
namespace f4m_142644b70 {
// bnet-style fixed wide string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310,
// instantiated for wchar_t): std::vector<wchar_t> storage + length + 128-wchar inline buffer.
// Neutral stand-in name: this instantiation's Append (detail_FixedString_Append_2) is not in the symbol map.
class FixedWString_142644b70
{
public:
    FixedWString_142644b70& operator=(const FixedWString_142644b70& that)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_data.clear();
        detail_FixedString_Append_2(that.c_str(), that.length());
        return *this;
    }

private:
    void detail_FixedString_Append_2(const wchar_t* ptr, size_t len);     // Append
    const wchar_t* c_str() const { return m_data.capacity() > 0 ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<wchar_t> m_data;    // 0x00
    size_t m_length;                // 0x18
    wchar_t m_buffer[128];          // 0x20
};

// Char fixed string: the symbol map binds its Append as ?Append@FixedString@@QEAAXPEBD_K@Z.
class FixedString
{
public:
    FixedString& operator=(const FixedString& that)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_data.clear();
        Append(that.c_str(), that.length());
        return *this;
    }

    void Append(const char* ptr, size_t len);

private:
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

struct Strings_142644b70
{
    Strings_142644b70* ConnectionInfo_Server_op_assign_2(const Strings_142644b70& other);

    FixedWString_142644b70 first;   // 0x000
    FixedWString_142644b70 second;  // 0x120
    uint16_t flags16;               // 0x240
    uint8_t flags8;                 // 0x242
    uint32_t flags32;               // 0x244
    FixedString path;               // 0x248
};

// Implicit-style member-wise copy assignment.
Strings_142644b70* Strings_142644b70::ConnectionInfo_Server_op_assign_2(const Strings_142644b70& other)
{
    first = other.first;
    second = other.second;
    flags16 = other.flags16;
    flags8 = other.flags8;
    flags32 = other.flags32;
    path = other.path;
    return this;
}
}   // namespace f4m_142644b70

// @f4 0x142644c60
// ??8?$FixedString@D$0IAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEBA_NAEBV0123@@Z
namespace f4m_142644c70 {
// src: PDB 1.10.155 - bnet::_impl::_detail::FixedString<char,2048,1,1,bnet::_impl::StdAllocator<char> >
struct CharBuffer
{
    char* m_begin;        // 0x00
    char* m_end;          // 0x08
    char* m_capacityEnd;  // 0x10

    __int64 capacity() const { return m_capacityEnd - m_begin; }
};

struct FixedString
{
    CharBuffer m_dynamicBuffer;  // 0x00
    unsigned __int64 m_length;   // 0x18
    char m_buffer[2048];         // 0x20

    const char* c_str() const
    {
        return m_dynamicBuffer.capacity() == 0 ? m_buffer : m_dynamicBuffer.m_begin;
    }

    bool operator==(const FixedString& other) const;
};

extern "C"
{
    int impl_StringUtil_Compare(const char* a, const char* b, size_t count);
}

// src: PDB 1.10.155 - FixedString<char,2048,1,1,StdAllocator<char> >::operator==
bool FixedString::operator==(const FixedString& other) const
{
    if (m_length == other.m_length)
    {
        if (impl_StringUtil_Compare(c_str(), other.c_str(), (std::min)(m_length + 1, other.m_length + 1)) == 0)
            return true;
    }
    return false;
}
}   // namespace f4m_142644c70

// @f4 0x142644d50
// ??8Server@ConnectionInfo@bnet@@QEBA_NAEBU012@@Z
namespace f4m_142644d60 {
struct Part{void* field000;void* field008;void* field010;void* field018;void* field020;void* field028;void* field030;void* field038;void* field040;void* field048;void* field050;void* field058;void* field060;void* field068;void* field070;void* field078;void* field080;void* field088;void* field090;void* field098;void* field0a0;void* field0a8;void* field0b0;void* field0b8;void* field0c0;void* field0c8;void* field0d0;void* field0d8;void* field0e0;void* field0e8;void* field0f0;void* field0f8;void* field100;void* field108;void* field110;void* field118;bool detail_FixedString_op_equals(const Part*);};struct Tail{bool detail_FixedString_op_equals_2(const Tail*);};struct Object{Part first,second;unsigned short field240;unsigned char field242,field243;unsigned field244;Tail tail;bool ConnectionInfo_Server_op_equals(const Object*);};bool Object::ConnectionInfo_Server_op_equals(const Object* other){if(first.detail_FixedString_op_equals(&other->first)&&second.detail_FixedString_op_equals(&other->second)&&field240==other->field240&&field242==other->field242&&field244==other->field244&&tail.detail_FixedString_op_equals_2(&other->tail))return true;return false;}
}   // namespace f4m_142644d60

// @f4 0x142644de0
// ?Append@?$FixedString@D$0IAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD@Z
namespace f4m_142644df0 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
size_t impl_StringUtil_CodePointLength(const char* str);
void detail_FixedString_Append(void* self, const char* src, size_t count);
}

void detail_FixedString_Append_3(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = impl_StringUtil_CodePointLength(src);
    detail_FixedString_Append(self, src, len);
}
}   // namespace f4m_142644df0

// @f4 0x142645390
// ?DoSetServer@ConnectionInfo@bnet@@AEAAXW4BNetServer@2@PEBD1G1@Z
namespace f4m_1426453a0 {
// src: string in the exe ("server < BNetServer::Count" assertion in src\network\ConnectionInfo.cpp)
namespace BNetServer
{
    enum Type
    {
        Count = 20
    };
}

struct ServerEndpoint;

size_t impl_StringUtil_CodePointLength(const char* string);                                              // string length
void impl_FixedWString_Set(void* buffer, const char* string, size_t size);                   // copies a string into a buffer
void bnet_ConnectionInfo_SetServer(const char* url, uint16_t port, const char* extra, ServerEndpoint* endpoint);  // parses the URL into the endpoint

extern const wchar_t DAT_143042840[];  // L"static_cast< int >( server ) >= 0 && server < BNetServer::Count"
extern const wchar_t DAT_143057ea0[];  // L"src\\network\\ConnectionInfo.cpp"

// src: string in the exe (src\network\ConnectionInfo.cpp)
class ConnectionInfo
{
public:
    void SetServer(BNetServer::Type server, const char* url, const char* name, uint16_t port, const char* extra);
};

// One 0xA68-byte endpoint record per server.
struct ServerEndpoint
{
    void* GetName() { return (char*)this + 0x120; }
};

// reasoned name: fills in the endpoint record of one Bethesda.net server
void ConnectionInfo::SetServer(BNetServer::Type server, const char* url, const char* name, uint16_t port, const char* extra)
{
    if (!(static_cast< int >( server ) >= 0 && server < BNetServer::Count))
        _wassert(DAT_143042840, DAT_143057ea0, 195);
    ServerEndpoint* endpoint = (ServerEndpoint*)((char*)this + (ptrdiff_t)server * 0xA68);
    impl_FixedWString_Set(endpoint->GetName(), name, impl_StringUtil_CodePointLength(name) + 1);
    bnet_ConnectionInfo_SetServer(url, port, extra, endpoint);
}
}   // namespace f4m_1426453a0

// @f4 0x142645420
// ?DoSetServer@ConnectionInfo@bnet@@AEAAXW4BNetServer@2@PEBD1GW4Protocol@ServerInfo@2@1@Z
namespace f4m_142645430 {
size_t impl_StringUtil_CodePointLength(const char* text);

// A text buffer filled by impl_FixedWString_Set.
struct TextBuffer {
    void impl_FixedWString_Set(const char* text, size_t size);
};

// What is known about one of the servers.
struct ServerInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    TextBuffer address;
    uint8_t unk121;
    uint16_t unk122;
    uint32_t unk124;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
};

struct Connector;
void* bnet_ConnectionInfo_SetServer_2(Connector* connector, uint16_t port, uint32_t options, void* context, ServerInfo* server);

// The servers of the online service, by number.
struct ConnectionInfo {
    enum { ServerCount = 20 };

    void* bnet_ConnectionInfo_DoSetServer(int32_t server, Connector* connector, const char* address, uint16_t port, uint32_t options,
                        void* context);

    ServerInfo servers[ServerCount];
};

// Records the address of one of the servers and starts connecting to it.
void* ConnectionInfo::bnet_ConnectionInfo_DoSetServer(int32_t server, Connector* connector, const char* address, uint16_t port,
                                    uint32_t options, void* context)
{
    (void)((static_cast<int>(server) >= 0 && server < ServerCount)
           || (_wassert(L"static_cast< int >( server ) >= 0 && server < BNetServer::Count",
                        L"src\\network\\ConnectionInfo.cpp", 200),
               0));
    ServerInfo* info = &servers[server];
    info->address.impl_FixedWString_Set(address, impl_StringUtil_CodePointLength(address) + 1);
    return bnet_ConnectionInfo_SetServer_2(connector, port, options, context, info);
}
}   // namespace f4m_142645430

// @f4 0x1426454d0
// ?GetServer@ConnectionInfo@bnet@@QEBAAEBUServer@12@W4BNetServer@2@@Z
namespace f4m_1426454e0 {
enum class BNetServer : int32_t
{
    Count = 20
};

struct ConnectionInfo
{
    uint8_t connectionState[0xa68];
};

ConnectionInfo* bnet_ConnectionInfo_GetServer(ConnectionInfo* entries, BNetServer server)
{
    if (!(static_cast<int32_t>(server) >= 0 && server < BNetServer::Count))
    {
        _wassert(L"static_cast< int >( server ) >= 0 && server < BNetServer::Count", L"src\\network\\ConnectionInfo.cpp", 136);
    }
    return entries + static_cast<int32_t>(server);
}
}   // namespace f4m_1426454e0

// @f4 0x142645550
// ?MoveServer@ConnectionInfo@bnet@@QEAA$$QEAUServer@12@W4BNetServer@2@@Z
namespace f4m_142645560 {
extern "C" void* imp_wassert;
extern "C" const char DAT_143057ea0[];
extern "C" const char DAT_143042840[];

extern "C" uint8_t* bnet_ConnectionInfo_MoveServer(uint8_t* self, int32_t index)
{
    int32_t idx = index;
    if ((uint32_t)idx > 0x13) {
        typedef void (__cdecl *WassertFn)(const char*, const char*, uint32_t);
        reinterpret_cast<WassertFn>(imp_wassert)(DAT_143042840, DAT_143057ea0, 0x83);
    }
    return self + (int64_t)idx * 0xA68;
}
}   // namespace f4m_142645560

// @f4 0x1426455e0
// ?Set@?$FixedWString@$0IA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAXPEBD@Z
namespace f4m_1426455f0 {
uint64_t impl_StringUtil_CodePointLength(void* source);
uint64_t impl_FixedWString_Set(void* object, void* source, uint64_t count);

uint64_t impl_FixedWString_Set_2(void* object, void* source)
{
    uint64_t count = impl_StringUtil_CodePointLength(source);
    return impl_FixedWString_Set(object, source, count + 1);
}
}   // namespace f4m_1426455f0

// @f4 0x1426457c0
// ?SetServer@ConnectionInfo@bnet@@SAXPEBD0G0AEAUServer@12@@Z
namespace f4m_1426457d0 {
extern "C" uint64_t impl_StringUtil_CodePointLength(void* self);
extern "C" void impl_FixedWString_Set(void* self, void* a, uint64_t b);
extern "C" void bnet_ConnectionInfo_SetServer(void* self, uint16_t a, void* b, void* c);

extern "C" void bnet_ConnectionInfo_SetServer_3(void* self, void* a, uint16_t b, void* c, void* d)
{
    uint64_t len = impl_StringUtil_CodePointLength(a);
    impl_FixedWString_Set(static_cast<uint8_t*>(d) + 0x120, a, len + 1);
    bnet_ConnectionInfo_SetServer(self, b, c, d);
}
}   // namespace f4m_1426457d0

// @f4 0x142645840
// ?SetServer@ConnectionInfo@bnet@@SAXPEBD0GW4Protocol@ServerInfo@2@0AEAUServer@12@@Z
namespace f4m_142645850 {
struct FormatArguments;
struct FormatBuffer
{
    char* begin;
    char* end;
    char* limit;
    size_t length;
    char inlineStorage[256];
};

struct FormatState
{
    FormatBuffer output;
    FormatBuffer source;
};

size_t impl_StringUtil_CodePointLength(const char* text);
void impl_FixedWString_Set(FormatBuffer* buffer, const char* text, size_t count);
void bnet_ConnectionInfo_SetServer_2(const char* format, uint16_t flags, uint32_t mode,
                  const FormatArguments* arguments, FormatState* state);

void bnet_ConnectionInfo_SetServer_4(const char* format, const char* source, uint16_t flags,
                  uint32_t mode, const FormatArguments* arguments, FormatState* state)
{
    const size_t length = impl_StringUtil_CodePointLength(source);
    impl_FixedWString_Set(&state->source, source, length + 1);
    return bnet_ConnectionInfo_SetServer_2(format, flags, mode, arguments, state);
}
}   // namespace f4m_142645850

// @f4 0x1426458c0
// ?SetServer@ConnectionInfo@bnet@@SAXPEBDG0AEAUServer@12@@Z
namespace f4m_1426458d0 {

extern void* bnet_ConnectionInfo_HTTP_PREFIX;
extern void* bnet_ConnectionInfo_HTTPS_PREFIX;
extern void* bnet_ConnectionInfo_WS_PREFIX;
extern void* bnet_ConnectionInfo_WSS_PREFIX;

extern "C" uint64_t impl_StringUtil_CodePointLength(uint64_t obj);
extern "C" uint32_t impl_StringUtil_Compare(uint64_t obj, const void* key, uint32_t size);
extern "C" void bnet_UrlUtil_FindDomain(void* dst, void* src);
extern "C" void bnet_UrlUtil_FindProtocol(void* dst, void* src);
extern "C" void detail_FixedString_Append_3(void* obj, uint64_t value);
extern "C" void impl_FixedWString_Set(uint64_t obj, uint64_t a2, uint64_t a3);

// The sub-object at +0x248 that detail_FixedString_Append_3 fills; fields are named by their offsets.
struct FUN_1426458d0_Block
{
    uint64_t field00;
    uint64_t field08;
    uint8_t pad10[8];
    uint64_t field18;
    uint8_t field20;
};

struct FUN_1426458d0_Target
{
    uint8_t pad00[0x240];
    uint16_t field240;
    uint8_t field242;
    uint8_t pad243;
    uint32_t field244;
    FUN_1426458d0_Block block248;
};

// src: PC_PDB_2019 0x1426458d0
void bnet_ConnectionInfo_SetServer(uint64_t obj, uint16_t value, uint64_t arg3, FUN_1426458d0_Target* target)
{
    uint64_t result[2];
    uint64_t count;
    uint32_t status;

    {
        uint64_t pair[2];
        pair[0] = obj;
        pair[1] = impl_StringUtil_CodePointLength(obj);
        bnet_UrlUtil_FindProtocol(result, pair);
    }
    count = result[1];

    if (count == 0)
    {
        FUN_1426458d0_Block* block = &target->block248;
        target->field240 = value;
        target->field244 = (uint32_t)count;
        target->field242 = (uint8_t)count;
        block->field18 = count;
        block->field20 = (uint8_t)count;
        block->field08 = block->field00;
        detail_FixedString_Append_3(block, arg3);

        status = impl_StringUtil_Compare(obj, bnet_ConnectionInfo_HTTPS_PREFIX, 8);
        if (status == 0)
            target->field242 = 1;

        uint64_t pair[2];
        pair[0] = obj;
        pair[1] = impl_StringUtil_CodePointLength(obj);
        uint64_t out[2];
        bnet_UrlUtil_FindDomain(out, pair);
        impl_FixedWString_Set((uint64_t)target, out[0], out[1]);
        return;
    }

    if (count >= 4)
    {
        status = impl_StringUtil_Compare(result[0], bnet_ConnectionInfo_HTTP_PREFIX, 4);
        if (status != 0)
            count = result[1];
        else
        {
            FUN_1426458d0_Block* block = &target->block248;
            target->field240 = value;
            target->field244 = 0;
            target->field242 = 0;
            block->field18 = 0;
            block->field20 = 0;
            block->field08 = block->field00;
            detail_FixedString_Append_3(block, arg3);
            status = impl_StringUtil_Compare(obj, bnet_ConnectionInfo_HTTPS_PREFIX, 8);
            if (status == 0)
                target->field242 = 1;

            uint64_t pair[2];
            uint64_t src[2];
            src[0] = obj;
            src[1] = impl_StringUtil_CodePointLength(obj);
            bnet_UrlUtil_FindDomain(pair, src);
            impl_FixedWString_Set((uint64_t)target, pair[0], pair[1]);
            return;
        }
    }

    if (count >= 2)
    {
        status = impl_StringUtil_Compare(result[0], bnet_ConnectionInfo_WS_PREFIX, 2);
        if (status == 0)
        {
            FUN_1426458d0_Block* block = &target->block248;
            target->field242 = (uint8_t)status;
            target->field240 = value;
            target->field244 = 1;
            block->field18 = 0;
            block->field20 = 0;
            block->field08 = block->field00;
            detail_FixedString_Append_3(block, arg3);
            status = impl_StringUtil_Compare(obj, bnet_ConnectionInfo_WSS_PREFIX, 6);
            if (status == 0)
                target->field242 = 1;

            uint64_t pair[2];
            uint64_t src[2];
            src[0] = obj;
            src[1] = impl_StringUtil_CodePointLength(obj);
            bnet_UrlUtil_FindDomain(pair, src);
            impl_FixedWString_Set((uint64_t)target, pair[0], pair[1]);
        }
    }
}
}   // namespace f4m_1426458d0

// @f4 0x142645ac0
// ?SetServer@ConnectionInfo@bnet@@SAXPEBDGW4Protocol@ServerInfo@2@0AEAUServer@12@@Z
namespace f4m_142645ad0 {
struct Target_142645ad0 {
    uint8_t unk000[0x240];
    uint16_t field240;          
    uint8_t field242;           
    uint8_t unk243;
    uint32_t field244;          
    uint8_t unk248[0x18];
    uint64_t field260;          
    uint8_t field268;           
};

struct Object_142645ad0 {
    uint64_t first;
    uint64_t second;
};

extern void* bnet_ConnectionInfo_WSS_PREFIX;
extern void* bnet_ConnectionInfo_HTTPS_PREFIX;

void detail_FixedString_Append_3(void* part, void* arg);
int impl_StringUtil_Compare(void* obj, void* str, int len);
void* impl_StringUtil_CodePointLength(void* obj);
void bnet_UrlUtil_FindDomain(Object_142645ad0* out, Object_142645ad0* in);
void impl_FixedWString_Set(Target_142645ad0* target, uint64_t a, uint64_t b);

void bnet_ConnectionInfo_SetServer_2(void* obj, uint16_t a, int mode, void* arg, Target_142645ad0* target)
{
    void* part = &target->unk248[0];

    target->field240 = a;
    target->field244 = mode;
    target->field242 = 0;

    uint64_t* header = (uint64_t*)part;
    header[3] = 0;
    ((uint8_t*)part)[0x20] = 0;
    header[1] = header[0];

    detail_FixedString_Append_3(part, arg);

    switch (mode) {
    case 0:
        if (!impl_StringUtil_Compare(obj, bnet_ConnectionInfo_HTTPS_PREFIX, 8))
            target->field242 = 1;
        break;
    case 1:
        if (!impl_StringUtil_Compare(obj, bnet_ConnectionInfo_WSS_PREFIX, 6))
            target->field242 = 1;
        break;
    }

    Object_142645ad0 in;
    in.first = (uint64_t)obj;
    in.second = (uint64_t)impl_StringUtil_CodePointLength(obj);

    Object_142645ad0 out;
    bnet_UrlUtil_FindDomain(&out, &in);
    impl_FixedWString_Set(target, out.first, out.second);
}
}   // namespace f4m_142645ad0

// @f4 0x142645c80
// ?resize@?$FixedString@_W$0IA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_142645c90 {
struct WideBuffer;
void std_vector_resize(WideBuffer* buffer, size_t capacity);

struct WideBuffer
{
    wchar_t* heapBegin;
    wchar_t* heapEnd;
    wchar_t* heapCapacity;
    size_t length;
    wchar_t inlineText[128];

    void detail_FixedString_resize(size_t newLength);
};

void WideBuffer::detail_FixedString_resize(size_t newLength)
{
    if (static_cast<size_t>(heapCapacity - heapBegin) > 0)
    {
        std_vector_resize(this, newLength + 1);
        length = newLength;
    }
    else if (newLength > 127)
    {
        std_vector_resize(this, newLength + 1);
        memcpy(heapBegin, inlineText, length + 1);
        length = newLength;
    }
    else if (newLength > length)
    {
        memset(inlineText + length, 0, newLength - length + 1);
        length = newLength;
    }
    else
    {
        inlineText[newLength] = L'\0';
        length = newLength;
    }
}
}   // namespace f4m_142645c90
