#include "f4_common.h"
#include <vector>
#include <stdint.h>
#include <string.h>
#include <new>
#include <cstddef>
#include <stdarg.h>
#include <cstdint>
#include <cstdarg>

// @f4 0x142674980
// ??$_Umove@PEAULevelData@JsonBuilder@_impl@bnet@@@?$vector@ULevelData@JsonBuilder@_impl@bnet@@V?$StdAllocator@ULevelData@JsonBuilder@_impl@bnet@@@34@@std@@IEAAPEAULevelData@JsonBuilder@_impl@bnet@@PEAU
namespace f4m_142674990 {
struct Tag
{
};
void std_Uninit_move(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_142674990

// @f4 0x1426749c0
// ??$_Uninit_move@PEAULevelData@JsonBuilder@_impl@bnet@@PEAU1234@V?$StdAllocator@ULevelData@JsonBuilder@_impl@bnet@@@34@U1234@@std@@YAPEAULevelData@JsonBuilder@_impl@bnet@@PEAU1234@00AEAU?$_Wrap_alloc@V
namespace f4m_1426749d0 {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* std_Uninit_move(const uint64_t* begin, const uint64_t* end, uint64_t* output)
{
    try {
        if (begin != end) {
            do {
                if (output != nullptr) {
                    *output = *begin;
                }
                output++;
                begin++;
            } while (begin != end);
        }
    } catch (...) {
        throw;
    }
    return output;
}
}   // namespace f4m_1426749d0

// @f4 0x142674a00
// ??$_Uninitialized_move@PEAULevelData@JsonBuilder@_impl@bnet@@PEAU1234@U?$_Wrap_alloc@V?$StdAllocator@ULevelData@JsonBuilder@_impl@bnet@@@_impl@bnet@@@std@@@std@@YAPEAULevelData@JsonBuilder@_impl@bnet@
namespace f4m_142674a10 {
struct Entry;
struct EntryAllocator;
struct ElementwiseCopy {};

Entry** std_Uninit_move(Entry* const* first, Entry* const* last, Entry** destination,
                      EntryAllocator& allocator, Entry** iteratorTag, ElementwiseCopy category);

Entry** std_Uninitialized_move(Entry* const* first, Entry* const* last, Entry** destination,
                      EntryAllocator& allocator)
{
    ElementwiseCopy category;
    return std_Uninit_move(first, last, destination, allocator, 0, category);
}
}   // namespace f4m_142674a10

// @f4 0x142674a80
// ??0?$FixedString@$0BAAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_142674a90 {
// src: PC_PDB_2019 0x142674a90
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142674a90 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142674a90();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_142674a90::FixedVectorImpl2_142674a90()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_142674a90

// @f4 0x142674b00
// ??0?$FixedString@D$0BAAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_142674b10 {
// src: PC_PDB_2019 0x142674b10
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142674b10 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142674b10();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_142674b10::FixedVectorImpl2_142674b10()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_142674b10

// @f4 0x142674c00
// ??0JsonBuilder@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_142674c10 {
struct FixedString {
    std::vector<char> heapBuf;
    void* extra;
    char buffer[0x1000];

    FixedString(const char* str)
        : heapBuf(), extra(0) {
        buffer[0] = 0;
        heapBuf.clear();
        detail_FixedString_Append(str);
    }

    void detail_FixedString_Append(const char* str);
};

struct impl_JsonBuilder_ctor {
    FixedString text;
    void* stateBegin;
    void* stateEnd;
    void* stateCapacity;
    void* stateAllocator;

    impl_JsonBuilder_ctor(const char* str);
};

impl_JsonBuilder_ctor::impl_JsonBuilder_ctor(const char* str)
    : text(str)
    , stateBegin(0)
    , stateEnd(0)
    , stateCapacity(0)
    , stateAllocator(0) {
}
}   // namespace f4m_142674c10

// @f4 0x142674c70
// ??0JsonBuilder@_impl@bnet@@QEAA@XZ
namespace f4m_142674c80 {
uint64_t * impl_JsonBuilder_ctor_2(uint64_t *argument1)
{
  uint64_t *tail = argument1;
  *argument1 = 0;
  argument1[1] = 0;
  argument1[2] = 0;
  argument1[3] = 0;
  ((uint8_t *)argument1)[0x20] = 0;
  argument1[1] = *argument1;
  tail[0x204] = 0;
  tail[0x205] = 0;
  tail[0x206] = 0;
  tail[0x207] = 0;
  return argument1;
}
}   // namespace f4m_142674c80

// @f4 0x142674cb0
// ??0LevelData@JsonBuilder@_impl@bnet@@QEAA@W4Mode@123@@Z
namespace f4m_142674cc0 {
// A 32-bit value at +0x0 with a flag at +0x4.
struct IntAndFlag_142674cc0
{
	int m_value;  // 00
	bool m_flag;  // 04

	IntAndFlag_142674cc0* JsonBuilder_LevelData_ctor(int a_value);
};

// Stores the value, clears the flag and returns the object.
IntAndFlag_142674cc0* IntAndFlag_142674cc0::JsonBuilder_LevelData_ctor(int a_value)
{
	m_value = a_value;
	m_flag = false;
	return this;
}
}   // namespace f4m_142674cc0

// @f4 0x142674cc0
// ??0ToValue@_detail@_impl@bnet@@QEAA@$$T@Z
namespace f4m_142674cd0 {
size_t impl_StringUtil_CodePointLength(const char* apText);
void detail_FixedString_Append_2(void* apSelf, const char* apText, size_t auiLength);

struct BufferBase
{
    std::vector<char> m_data;
    size_t m_len;
    bool m_flag;

    BufferBase() : m_len(0), m_flag(false)
    {
        m_data.clear();
    }
};

struct detail_ToValue_ctor : BufferBase
{
    detail_ToValue_ctor();
};

detail_ToValue_ctor::detail_ToValue_ctor()
{
    m_len = 0;
    m_flag = false;
    m_data.clear();
    detail_FixedString_Append_2(this, "null", impl_StringUtil_CodePointLength("null"));
}
}   // namespace f4m_142674cd0

// @f4 0x142674d30
// ??0ToValue@_detail@_impl@bnet@@QEAA@H@Z
namespace f4m_142674d40 {

// The text and its write position; it frees itself when the rest of the constructor fails.
struct Storage
{
    __forceinline Storage() { memset(this, 0, offsetof(Storage, owned) + sizeof(owned)); current = begin; }
    ~Storage();

    char* begin;    // +0x0
    char* current;  // +0x8
    char* limit;    // +0x10
    char* end;      // +0x18
    bool owned;     // +0x20
};

struct Obj
{
    __forceinline Obj(uint32_t arg) { detail_FixedString_format(DAT_142c4c18c, arg); }
    void detail_FixedString_format(const char* a, uint32_t b);

    static const char DAT_142c4c18c[];
    Storage storage;
};

void* detail_ToValue_ctor_2(Obj* self, uint32_t arg)
{
    self->Obj::Obj(arg);
    return self;
}

}   // namespace f4m_142674d40

// @f4 0x142674d80
// ??0ToValue@_detail@_impl@bnet@@QEAA@I@Z
namespace f4m_142674d90 {
extern const char DAT_142c4bde0[];
void detail_FixedString_format(void* self, const char* text, int count);

// Owns the text; its constructor leaves an empty string behind.
struct Buffer_142674d90
{
    struct Range
    {
        void* first;
        void* last;
        void* end;
        Range() : first(0), last(0), end(0) {}
        void clear() { last = first; }
    };
    Range range;
    void* extra;
    char flags;

    Buffer_142674d90() : extra(0), flags(0) { range.clear(); }
    ~Buffer_142674d90();
};

struct Obj_142674d90 : Buffer_142674d90
{
    Obj_142674d90(int count);
};

Obj_142674d90::Obj_142674d90(int count)
{
    detail_FixedString_format(this, DAT_142c4bde0, count);
}
}   // namespace f4m_142674d90

// @f4 0x142674dd0
// ??0ToValue@_detail@_impl@bnet@@QEAA@J@Z
namespace f4m_142674de0 {
extern const char DAT_1430604b0[];
void detail_FixedString_format(void* self, const char* text, int count);

// Owns the text; its constructor leaves an empty string behind.
struct Buffer_142674de0
{
    struct Range
    {
        void* first;
        void* last;
        void* end;
        Range() : first(0), last(0), end(0) {}
        void clear() { last = first; }
    };
    Range range;
    void* extra;
    char flags;

    Buffer_142674de0() : extra(0), flags(0) { range.clear(); }
    ~Buffer_142674de0();
};

struct Obj_142674de0 : Buffer_142674de0
{
    Obj_142674de0(int count);
};

Obj_142674de0::Obj_142674de0(int count)
{
    detail_FixedString_format(this, DAT_1430604b0, count);
}
}   // namespace f4m_142674de0

// @f4 0x142674e20
// ??0ToValue@_detail@_impl@bnet@@QEAA@K@Z
namespace f4m_142674e30 {
extern const char DAT_1430604b4[];
extern void (*DAT_1465a34c0)(void*);

struct Range_142674e30
{
    char* start;        // 0x00
    char* cursor;       // 0x08
    Range_142674e30() throw() : start(0), cursor(0) {}
    void Rewind() { cursor = start; }
};

struct Storage_142674e30
{
    Range_142674e30 range;  // 0x00
    char* end;          // 0x10
    char* limit;        // 0x18
    bool flag;          // 0x20
    Storage_142674e30() throw() : end(0), limit(0), flag(false) { range.Rewind(); }
    ~Storage_142674e30()
    {
        if (range.start)
            DAT_1465a34c0(range.start);
    }
};

class Buffer_FUN_142674e30
{
public:
    Buffer_FUN_142674e30(int n);
    void detail_FixedString_format(const char* text, int n);

    Storage_142674e30 storage;
};

Buffer_FUN_142674e30::Buffer_FUN_142674e30(int n)
{
    detail_FixedString_format(DAT_1430604b4, n);
}
}   // namespace f4m_142674e30

// @f4 0x142674e70
// ??0ToValue@_detail@_impl@bnet@@QEAA@M@Z
namespace f4m_142674e80 {
extern const char DAT_142c4c190[];
void detail_FixedString_format(void* object, const char* format, ...);

struct ZeroPointer_142674e80 {
    ZeroPointer_142674e80() : value(0) {}
    uint64_t value;
};

struct StringBase_142674e80 {
    ZeroPointer_142674e80 buffer;
    ZeroPointer_142674e80 end;
    uint64_t capacity;
    uint64_t allocator;
    uint8_t flags;

    StringBase_142674e80() : capacity(0), allocator(0), flags(0) {
        end.value = buffer.value;
    }
    ~StringBase_142674e80();
};

class FloatString_142674e80 : public StringBase_142674e80 {
public:
    FloatString_142674e80(float value);
};

// src: reasoned name, string constructor formatting a float via variadic detail_FixedString_format
FloatString_142674e80::FloatString_142674e80(float value) {
    detail_FixedString_format(this, DAT_142c4c190, value);
}
}   // namespace f4m_142674e80

// @f4 0x142674ed0
// ??0ToValue@_detail@_impl@bnet@@QEAA@N@Z
namespace f4m_142674ee0 {
void detail_FixedString_format(void* self, const char* format, ...); // formats into the string

// Owns the text; its constructor leaves an empty string behind.
struct Buffer_142674ee0
{
    struct Range
    {
        void* first;
        void* last;
        void* end;
        Range() : first(0), last(0), end(0) {}
        void clear() { last = first; }
    };
    Range range;
    void* extra;
    char flags;

    Buffer_142674ee0() : extra(0), flags(0) { range.clear(); }
    ~Buffer_142674ee0();
};

struct Obj_142674ee0 : Buffer_142674ee0
{
    Obj_142674ee0(double value);
};

Obj_142674ee0::Obj_142674ee0(double value)
{
    detail_FixedString_format(this, "%f", value);
}
}   // namespace f4m_142674ee0

// @f4 0x142675090
// ??0ToValue@_detail@_impl@bnet@@QEAA@_J@Z
namespace f4m_1426750a0 {
void detail_FixedString_format(void* self, const char* format, __int64 value);

// Owns the text; its constructor leaves an empty string behind.
struct Buffer_1426750a0
{
    struct Range
    {
        void* first;
        void* last;
        void* end;
        Range() : first(0), last(0), end(0) {}
        void clear() { last = first; }
    };
    Range range;
    void* extra;
    char flags;

    Buffer_1426750a0() : extra(0), flags(0) { range.clear(); }
    ~Buffer_1426750a0();
};

struct Obj_1426750a0 : Buffer_1426750a0
{
    Obj_1426750a0(__int64 value);
};

Obj_1426750a0::Obj_1426750a0(__int64 value)
{
    detail_FixedString_format(this, "%I64i", value);
}
}   // namespace f4m_1426750a0

// @f4 0x1426750e0
// ??0ToValue@_detail@_impl@bnet@@QEAA@_K@Z
namespace f4m_1426750f0 {
extern void (*DAT_1465a34c0)(void*);

struct Storage_1426750f0
{
    Storage_1426750f0() { memset(this, 0, offsetof(Storage_1426750f0, owned) + sizeof(owned)); current = begin; }
    ~Storage_1426750f0()
    {
        if (begin)
            DAT_1465a34c0(begin);
    }

    char* begin;        // 0x00
    char* current;      // 0x08
    char* limit;        // 0x10
    char* end;          // 0x18
    bool owned;         // 0x20
};

class Buffer_FUN_1426750f0
{
public:
    Buffer_FUN_1426750f0(unsigned long long value);
    void detail_FixedString_format(const char* format, unsigned long long value);

    Storage_1426750f0 storage;
};

Buffer_FUN_1426750f0::Buffer_FUN_1426750f0(unsigned long long value)
{
    detail_FixedString_format("%I64u", value);
}
}   // namespace f4m_1426750f0

// @f4 0x142675130
// ??0ToValue@_detail@_impl@bnet@@QEAA@_N@Z
namespace f4m_142675140 {

size_t impl_StringUtil_CodePointLength(const char*);

// The text and its write position; it frees itself when the rest of the constructor fails.
struct Storage
{
    __forceinline Storage() { memset(this, 0, offsetof(Storage, owned) + sizeof(owned)); current = begin; }
    ~Storage();

    char* begin;    // +0x0
    char* current;  // +0x8
    char* limit;    // +0x10
    char* end;      // +0x18
    bool owned;     // +0x20
};

struct Object
{
    __forceinline Object(bool b)
    {
        if (b)
            detail_FixedString_Append_2("true", impl_StringUtil_CodePointLength("true"));
        else
            detail_FixedString_Append_2("false", impl_StringUtil_CodePointLength("false"));
    }
    void detail_FixedString_Append_2(const char* text, size_t length);

    Storage storage;
};

void* detail_ToValue_ctor_3(Object* apArg1, bool b)
{
    apArg1->Object::Object(b);
    return apArg1;
}

}   // namespace f4m_142675140

// @f4 0x1426751b0
// ??1?$FixedString@$0PKA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1426751c0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426751c0

// @f4 0x1426751e0
// ??1?$FixedString@D$0PKA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_1426751f0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426751f0

// @f4 0x142675210
// ??4?$FixedString@$0BAAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@PEBD@Z
namespace f4m_142675220 {
struct BnetBuffer_142675220;
void detail_FixedString_Append(BnetBuffer_142675220* self);
struct BnetBuffer_142675220 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_142675220& Reset();
};
BnetBuffer_142675220& BnetBuffer_142675220::Reset() { Clear(); detail_FixedString_Append(this); return *this; }
}   // namespace f4m_142675220

// @f4 0x142675240
// ??4?$FixedString@$0HAI@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@PEBD@Z
namespace f4m_142675250 {
struct BnetBuffer_142675250;
void detail_FixedString_Append_3(BnetBuffer_142675250* self);
struct BnetBuffer_142675250 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_142675250& Reset();
};
BnetBuffer_142675250& BnetBuffer_142675250::Reset() { Clear(); detail_FixedString_Append_3(this); return *this; }
}   // namespace f4m_142675250

// @f4 0x142675270
// ??4?$FixedString@D$0BAAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@PEBD@Z
namespace f4m_142675280 {
struct BnetBuffer_142675280;
void detail_FixedString_Append(BnetBuffer_142675280* self);
struct BnetBuffer_142675280 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_142675280& Reset();
};
BnetBuffer_142675280& BnetBuffer_142675280::Reset() { Clear(); detail_FixedString_Append(this); return *this; }
}   // namespace f4m_142675280

// @f4 0x1426752a0
// ??4?$FixedString@D$0HAI@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@PEBD@Z
namespace f4m_1426752b0 {
struct BnetBuffer_1426752b0;
void detail_FixedString_Append_3(BnetBuffer_1426752b0* self);
struct BnetBuffer_1426752b0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_1426752b0& Reset();
};
BnetBuffer_1426752b0& BnetBuffer_1426752b0::Reset() { Clear(); detail_FixedString_Append_3(this); return *this; }
}   // namespace f4m_1426752b0

// @f4 0x1426752d0
// ??Y?$FixedString@D$0HAI@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@PEBD@Z
namespace f4m_1426752e0 {
void detail_FixedString_Append_3(void* apThis);

void* detail_FixedString_op_add(void* apThis)
{
	detail_FixedString_Append_3(apThis);
	return apThis;
}
}   // namespace f4m_1426752e0

// @f4 0x1426752f0
// ?AddKey@JsonBuilder@_impl@bnet@@AEAAXPEBD@Z
namespace f4m_142675300 {
extern const char DAT_142db94f8[];
extern const char DAT_1430604c8[];

void* impl_StringUtil_CodePointLength(const char*);
void detail_FixedString_Append(void*, void*);
void detail_FixedString_Append_4(void*, const char*, void*);

void impl_JsonBuilder_AddKey(void* object, void* object2)
{
    detail_FixedString_Append_4(object, DAT_142db94f8, impl_StringUtil_CodePointLength(DAT_142db94f8));
    detail_FixedString_Append(object, object2);
    detail_FixedString_Append_4(object, DAT_1430604c8, impl_StringUtil_CodePointLength(DAT_1430604c8));
}
}   // namespace f4m_142675300

// @f4 0x142675360
// ?AddKeyObject@JsonBuilder@_impl@bnet@@QEAAXPEBD0@Z
namespace f4m_142675370 {
extern const char DAT_142db94f8[];
extern const char DAT_1430604c8[];

void* impl_StringUtil_CodePointLength(const char*);
void detail_FixedString_Append(void*, void*);
void detail_FixedString_Append_4(void*, const char*, void*);
void impl_JsonBuilder_AddSeparator(void*);

void impl_JsonBuilder_AddKeyObject(void* object, void* object2, void* object3)
{
    impl_JsonBuilder_AddSeparator(object);
    detail_FixedString_Append_4(object, DAT_142db94f8, impl_StringUtil_CodePointLength(DAT_142db94f8));
    detail_FixedString_Append(object, object2);
    detail_FixedString_Append_4(object, DAT_1430604c8, impl_StringUtil_CodePointLength(DAT_1430604c8));
    detail_FixedString_Append(object, object3);
}
}   // namespace f4m_142675370

// @f4 0x1426753e0
// ?AddKeyValue@JsonBuilder@_impl@bnet@@QEAAXPEBDAEBV123@@Z
namespace f4m_1426753f0 {
extern const char DAT_142db94f8[];
extern const char DAT_1430604c8[];

void impl_JsonBuilder_AddSeparator(void* jsonBuilder);
size_t impl_StringUtil_CodePointLength(const char* str);
void detail_FixedString_Append_4(void* jsonBuilder, const char* str, size_t len);
void detail_FixedString_Append(void* jsonBuilder, const char* str);

struct StringView
{
    const char* m_data;
    char pad[8];
    const char* m_end;
    char pad2[8];
    char m_smallString[0x20];
};

void impl_JsonBuilder_AddKeyValue(void* jsonBuilder, const char* value, StringView* strView)
{
    impl_JsonBuilder_AddSeparator(jsonBuilder);
    size_t len1 = impl_StringUtil_CodePointLength(DAT_142db94f8);
    detail_FixedString_Append_4(jsonBuilder, DAT_142db94f8, len1);
    detail_FixedString_Append(jsonBuilder, value);
    size_t len2 = impl_StringUtil_CodePointLength(DAT_1430604c8);
    detail_FixedString_Append_4(jsonBuilder, DAT_1430604c8, len2);
    const char* data = strView->m_data;
    if (strView->m_end == strView->m_data)
    {
        data = strView->m_smallString;
    }
    detail_FixedString_Append(jsonBuilder, data);
}
}   // namespace f4m_1426753f0

// @f4 0x142675470
// ?AddSeparator@JsonBuilder@_impl@bnet@@AEAAXXZ
namespace f4m_142675480 {
extern const char DAT_142ca0300[];
size_t impl_StringUtil_CodePointLength(const char*);
void detail_FixedString_Append_4(void*,const char*,size_t);
namespace bnet { namespace _impl {
struct JsonContainerState {
    unsigned int kind;
    bool hasValue;
};
struct JsonContainerStack {
    JsonContainerState* data;
    JsonContainerState* inlineMarker;
    size_t capacity;
    size_t count;
    JsonContainerState inlineBuffer[16];
    JsonContainerState& Back() {
        if(data!=inlineMarker) return data[count-1];
        return inlineBuffer[count-1];
    }
};
class JsonBuilder {
public:
    unsigned char textStorage[4128];
    JsonContainerStack containers;
    void AddSeparator();
};
// src: PDB 1.10.155, Library linked identity 0x142675480
void JsonBuilder::AddSeparator() {
    if(containers.Back().hasValue) {
        size_t length=impl_StringUtil_CodePointLength(DAT_142ca0300);
        detail_FixedString_Append_4(this,DAT_142ca0300,length);
    }
    containers.Back().hasValue=true;
}
} }
}   // namespace f4m_142675480

// @f4 0x142675500
// ?Append@?$FixedString@D$0HAI@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD@Z
namespace f4m_142675510 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
size_t impl_StringUtil_CodePointLength(const char* str);
void detail_FixedString_Append_2(void* self, const char* src, size_t count);
}

void detail_FixedString_Append_3(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = impl_StringUtil_CodePointLength(src);
    detail_FixedString_Append_2(self, src, len);
}
}   // namespace f4m_142675510

// @f4 0x142676050
// ?ObjectEnd@JsonBuilder@_impl@bnet@@QEAAXXZ
namespace f4m_142676060 {
extern "C" void* DAT_1430604c0;
extern "C" void* impl_StringUtil_CodePointLength(void* str);
extern "C" void detail_FixedString_Append_4(void* self, void* str, void* arg);

struct Cls_142675a40 {
    uint8_t unk00[0x1020];
    void* p1020;
    void* p1028;
    uint8_t unk1030[0x8];
    uint64_t count1038;
};

extern "C" void impl_JsonBuilder_ObjectEnd(Cls_142675a40* self)
{
    void* s = impl_StringUtil_CodePointLength(&DAT_1430604c0);
    detail_FixedString_Append_4(self, &DAT_1430604c0, s);
    if (self->count1038 != 0) {
        void* p = self->p1028;
        if (self->p1020 != p) {
            p = reinterpret_cast<uint8_t*>(p) - 8;
            self->p1028 = p;
        }
        self->count1038 = self->count1038 - 1;
    }
}
}   // namespace f4m_142676060

// @f4 0x1426760b0
// ?Push@JsonBuilder@_impl@bnet@@QEAAXAEBV123@@Z
namespace f4m_1426760c0 {
extern "C" void impl_JsonBuilder_AddSeparator(void* self);
extern "C" void detail_FixedString_Append(void* self, void* ptr);

struct FUN_1426760c0_Struct {
    void* unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint8_t unk20[0x20];
};

extern "C" void impl_JsonBuilder_Push(void* self, FUN_1426760c0_Struct* param)
{
    void* obj = self;
    impl_JsonBuilder_AddSeparator(obj);
    void* ptr = param->unk00;
    if (param->unk10 == ptr) {
        ptr = param->unk20;
    }
    detail_FixedString_Append(obj, ptr);
}
}   // namespace f4m_1426760c0

// @f4 0x142676480
// ?_Reallocate@?$vector@ULevelData@JsonBuilder@_impl@bnet@@V?$StdAllocator@ULevelData@JsonBuilder@_impl@bnet@@@34@@std@@IEAAX_K@Z
namespace f4m_142676490 {
// std::vector<8-byte bnet element, bnet allocator>::_Reallocate
struct Elem_142676490 { void* p; };
typedef Elem_142676490 StatusEntry;

extern void* (*impl_Memory_s_allocator)(unsigned __int64 auiSize); // bnet allocate
extern void (*DAT_1465a34c0)(void* apMem);              // bnet free

struct Alloc_142676490
{
    StatusEntry* allocate(unsigned __int64 _Count) { return (StatusEntry*)impl_Memory_s_allocator(_Count * sizeof(StatusEntry)); }
    void deallocate(StatusEntry* _Ptr, unsigned __int64) { DAT_1465a34c0(_Ptr); }
};
struct NonscalarTag_142676490 {};
inline NonscalarTag_142676490 _Ptr_cat_142676490(StatusEntry*, StatusEntry*)
{
    NonscalarTag_142676490 _Cat;
    return _Cat;
}

class StatusEntryVector;
StatusEntry* std_Uninit_move(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc_142676490& _Al, StatusEntry* _Pval, NonscalarTag_142676490 _Tag); // _Uninitialized_move
inline StatusEntry* _Uninitialized_move_142676490(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc_142676490& _Al)
{
    return std_Uninit_move(_First, _Last, _Dest, _Al, (StatusEntry*)0, _Ptr_cat_142676490(_First, _Dest));
}

class StatusEntryVector
{
public:
    Alloc_142676490 _Getal() const { return Alloc_142676490(); }
    unsigned __int64 size() const { return _Mylast - _Myfirst; }
    StatusEntry* _Umove(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Ptr)
    {
        return _Uninitialized_move_142676490(_First, _Last, _Ptr, _Getal());
    }
    void std_vector_Reallocate(unsigned __int64 _Count); // _Reallocate

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

void StatusEntryVector::std_vector_Reallocate(unsigned __int64 _Count)
{
    Alloc_142676490 _Al = _Getal();
    StatusEntry* _Ptr = _Al.allocate(_Count);
    try
    {
        _Umove(_Myfirst, _Mylast, _Ptr);
    }
    catch (...)
    {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }
    unsigned __int64 _Size = size();
    if (_Myfirst != 0)
    {
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_142676490

// @f4 0x142676520
// ?_Reserve@?$vector@ULevelData@JsonBuilder@_impl@bnet@@V?$StdAllocator@ULevelData@JsonBuilder@_impl@bnet@@@34@@std@@IEAAX_K@Z
namespace f4m_142676530 {
// Pointer vector: make room for count more elements (std::vector::_Reserve pattern), growing by half.

void std_vector_Reallocate(std::vector<void*>* vec, unsigned __int64 newCapacity);

void std_vector_Reserve(std::vector<void*>* vec, unsigned __int64 count)
{
    if ((unsigned __int64)(vec->_Myend - vec->_Mylast) < count)
    {
        if (vec->max_size() - vec->size() < count)
            std::_Xlength_error("vector<T> too long");
        unsigned __int64 needed = vec->size() + count;
        unsigned __int64 cap = vec->capacity();
        cap = vec->max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < needed)
            cap = needed;
        std_vector_Reallocate(vec, cap);
    }
}
}   // namespace f4m_142676530

// @f4 0x1426765c0
// ?_Xlen@?$vector@ULevelData@JsonBuilder@_impl@bnet@@V?$StdAllocator@ULevelData@JsonBuilder@_impl@bnet@@@34@@std@@IEBAXXZ
namespace f4m_1426765d0 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1426765d0

// @f4 0x142676600
// ?append@?$FixedString@D$0HAI@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_142676610 {
void detail_FixedString_Append_2(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append_2(apThis);
	return apThis;
}
}   // namespace f4m_142676610

// @f4 0x142676620
// ?append@?$FixedString@D$0PKA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_142676630 {
void detail_FixedString_Append_5(void* apThis);

void* detail_FixedString_append_2(void* apThis)
{
	detail_FixedString_Append_5(apThis);
	return apThis;
}
}   // namespace f4m_142676630

// @f4 0x142676710
// ?format@?$FixedString@D$0HAI@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBDZZ
namespace f4m_142676720 {
void detail_FixedString_vFormat(void* apThis, const char* apFormat, va_list aArgs);

void* detail_FixedString_format(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	detail_FixedString_vFormat(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_142676720

// @f4 0x1426767e0
// ?push_back@?$FixedVector@ULevelData@JsonBuilder@_impl@bnet@@$05$00V?$StdAllocator@ULevelData@JsonBuilder@_impl@bnet@@@34@@_impl@bnet@@QEAAX$$QEAULevelData@JsonBuilder@23@@Z
namespace f4m_1426767f0 {
extern void impl_FixedVector_CopyStaticToDynamic(void* self, uint64_t newCap);
extern void std_vector_push_back(void* self, const uint64_t* val);

void impl_FixedVector_push_back(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x6) {
            impl_FixedVector_CopyStaticToDynamic(self, nextCount);
            std_vector_push_back(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace f4m_1426767f0

// @f4 0x142676860
// ?push_back@?$vector@ULevelData@JsonBuilder@_impl@bnet@@V?$StdAllocator@ULevelData@JsonBuilder@_impl@bnet@@@34@@std@@QEAAX$$QEAULevelData@JsonBuilder@_impl@bnet@@@Z
namespace f4m_142676870 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void std_vector_Reserve(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void std_vector_push_back(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            std_vector_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            std_vector_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace f4m_142676870

// @f4 0x1426768f0
// ?reserve@?$FixedString@D$0HAI@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_142676900 {
extern "C" {
extern uint64_t bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void bnet_Logger_Log(int level, const char* fmt, const char* tag);
void std_vector_Reallocate_2(void* buf, uint64_t cap);
}

struct _142676900_Buf {
    uint8_t* first;
    uint8_t* last;
    uint8_t* end;
};

// Ensures buffer capacity with threshold logging above 0x708 bytes.
// src: PC_PDB_2019 0x142676900
void ReserveWithLog_142676900(_142676900_Buf* s, uint64_t count) {
    if (count <= 0x708) return;
    if ((s->end - s->first) != 0 && bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log(4, DAT_1430383c0, DAT_14303b180);
    }
    if ((uint64_t)(s->end - s->first) < count) {
        if (count > 0xffffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_2(s, count);
    }
}
}   // namespace f4m_142676900

// @f4 0x142676990
// ?reserve@?$vector@ULevelData@JsonBuilder@_impl@bnet@@V?$StdAllocator@ULevelData@JsonBuilder@_impl@bnet@@@34@@std@@QEAAX_K@Z
namespace f4m_1426769a0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector_14268a5c0 {
    void** first;
    void** last;
    void** end;
};
void std_vector_Reallocate(Vector_14268a5c0* vector, size_t count);

// Reserves room for count pointers.
void std_vector_reserve(Vector_14268a5c0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, count);
    }
}
}   // namespace f4m_1426769a0
