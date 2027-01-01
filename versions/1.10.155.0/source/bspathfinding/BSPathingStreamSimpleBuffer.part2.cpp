#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1424f92f0
// BSPathingStreamRead::DoReadPathingRequest   bspathingstreamsimplebuffer.cpp:25
namespace f4m_1424f9300 {
class BSPathingStreamRead;

bool BSPathingStreamRead_DoReadPathingRequest(const BSPathingStreamRead*)
{
    return false;
}
}   // namespace f4m_1424f9300

// @f4 0x1424f9300
// BSPathingStreamRead::DoReadPathingSolution   bspathingstreamsimplebuffer.cpp:30
namespace f4m_1424f9310 {
class BSPathingStreamRead;

bool BSPathingStreamRead_DoReadPathingSolution(const BSPathingStreamRead*)
{
    return false;
}
}   // namespace f4m_1424f9310

// @f4 0x1424f9310
// BSPathingStreamRead::DoReadPlayIdleResult   bspathingstreamsimplebuffer.cpp:35
namespace f4m_1424f9320 {
class BSPathingStreamRead;

bool BSPathingStreamRead_DoReadPlayIdleResult(const BSPathingStreamRead*)
{
    return false;
}
}   // namespace f4m_1424f9320

// @f4 0x1424f9320
// BSPathingStreamWrite::DoWritePathingRequest   bspathingstreamsimplebuffer.cpp:40
namespace f4m_1424f9330 {
class BSPathingStreamWrite;

bool BSPathingStreamWrite_DoWritePathingRequest(const BSPathingStreamWrite*)
{
    return false;
}
}   // namespace f4m_1424f9330

// @f4 0x1424f9330
// BSPathingStreamWrite::DoWritePathingSolution   bspathingstreamsimplebuffer.cpp:45
namespace f4m_1424f9340 {
class BSPathingStreamWrite;

bool BSPathingStreamWrite_DoWritePathingSolution(const BSPathingStreamWrite*)
{
    return false;
}
}   // namespace f4m_1424f9340

// @f4 0x1424f9340
// BSPathingStreamWrite::DoWritePlayIdleResult   bspathingstreamsimplebuffer.cpp:50
namespace f4m_1424f9350 {
class BSPathingStreamWrite;

bool BSPathingStreamWrite_DoWritePlayIdleResult(const BSPathingStreamWrite*)
{
    return false;
}
}   // namespace f4m_1424f9350

// @f4 0x1424f9350
// BSPathingStreamSimpleBufferRead::GetType   bspathingstreamsimplebuffer.cpp:58
namespace f4m_1424f9360 {
extern int DAT_1465947b4;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BSPathingStreamSimpleBufferRead_GetType()
{
    if (DAT_1465947b4 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1465947b4, "BSPathingStreamSimpleBufferRead", 0, 0);
    }
    return DAT_1465947b4;
}
}   // namespace f4m_1424f9360

// @f4 0x1424f9390
// BSPathingStreamSimpleBufferRead::DoRead   bspathingstreamsimplebuffer.cpp:107
namespace f4m_1424f93a0 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f93a0 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 10 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a char
// (1 byte) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead(Buffer_1424f93a0* stream, char* value)
{
    bool available = stream->HasData(sizeof(char));
    if (available) {
        *value = *reinterpret_cast<char*>(stream->cursor);
        stream->cursor += sizeof(char);
    }
    return available;
}
}   // namespace f4m_1424f93a0

// @f4 0x1424f93c0
// BSPathingStreamSimpleBufferRead::DoRead   bspathingstreamsimplebuffer.cpp:115
namespace f4m_1424f93d0 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f93d0 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 9 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a unsigned char
// (1 byte) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_2(Buffer_1424f93d0* stream, unsigned char* value)
{
    bool available = stream->HasData(sizeof(unsigned char));
    if (available) {
        *value = *reinterpret_cast<unsigned char*>(stream->cursor);
        stream->cursor += sizeof(unsigned char);
    }
    return available;
}
}   // namespace f4m_1424f93d0

// @f4 0x1424f93f0
// BSPathingStreamSimpleBufferRead::DoRead   bspathingstreamsimplebuffer.cpp:123
namespace f4m_1424f9400 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f9400 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 8 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a bool
// (1 byte) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_3(Buffer_1424f9400* stream, bool* value)
{
    bool available = stream->HasData(sizeof(bool));
    if (available) {
        *value = *reinterpret_cast<bool*>(stream->cursor);
        stream->cursor += sizeof(bool);
    }
    return available;
}
}   // namespace f4m_1424f9400

// @f4 0x1424f9420
// BSPathingStreamSimpleBufferRead::DoRead   bspathingstreamsimplebuffer.cpp:132
namespace f4m_1424f9430 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f9430 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 7 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a uint16_t
// (2 bytes) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_4(Buffer_1424f9430* stream, uint16_t* value)
{
    bool available = stream->HasData(sizeof(uint16_t));
    if (available) {
        *value = *reinterpret_cast<uint16_t*>(stream->cursor);
        stream->cursor += sizeof(uint16_t);
    }
    return available;
}
}   // namespace f4m_1424f9430

// @f4 0x1424f9460
// BSPathingStreamSimpleBufferRead::DoRead   bspathingstreamsimplebuffer.cpp:141
namespace f4m_1424f9470 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f9470 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 6 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a int16_t
// (2 bytes) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_5(Buffer_1424f9470* stream, int16_t* value)
{
    bool available = stream->HasData(sizeof(int16_t));
    if (available) {
        *value = *reinterpret_cast<int16_t*>(stream->cursor);
        stream->cursor += sizeof(int16_t);
    }
    return available;
}
}   // namespace f4m_1424f9470

// @f4 0x1424f94a0
// BSPathingStreamSimpleBufferRead::DoRead   bspathingstreamsimplebuffer.cpp:150
namespace f4m_1424f94b0 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f94b0 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 5 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a uint32_t
// (4 bytes) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_6(Buffer_1424f94b0* stream, uint32_t* value)
{
    bool available = stream->HasData(sizeof(uint32_t));
    if (available) {
        *value = *reinterpret_cast<uint32_t*>(stream->cursor);
        stream->cursor += sizeof(uint32_t);
    }
    return available;
}
}   // namespace f4m_1424f94b0

// @f4 0x1424f94d0
// BSPathingStreamSimpleBufferRead::DoRead   bspathingstreamsimplebuffer.cpp:159
namespace f4m_1424f94e0 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f94e0 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 4 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a int32_t
// (4 bytes) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_7(Buffer_1424f94e0* stream, int32_t* value)
{
    bool available = stream->HasData(sizeof(int32_t));
    if (available) {
        *value = *reinterpret_cast<int32_t*>(stream->cursor);
        stream->cursor += sizeof(int32_t);
    }
    return available;
}
}   // namespace f4m_1424f94e0

// @f4 0x1424f9500
// BSPathingStreamSimpleBufferRead::DoRead   bspathingstreamsimplebuffer.cpp:168
namespace f4m_1424f9510 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f9510 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 3 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a uint64_t
// (8 bytes) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_8(Buffer_1424f9510* stream, uint64_t* value)
{
    bool available = stream->HasData(sizeof(uint64_t));
    if (available) {
        *value = *reinterpret_cast<uint64_t*>(stream->cursor);
        stream->cursor += sizeof(uint64_t);
    }
    return available;
}
}   // namespace f4m_1424f9510

// @f4 0x1424f9530
// BSPathingStreamSimpleBufferRead::DoRead   bspathingstreamsimplebuffer.cpp:177
namespace f4m_1424f9540 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f9540 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 2 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a int64_t
// (8 bytes) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_9(Buffer_1424f9540* stream, int64_t* value)
{
    bool available = stream->HasData(sizeof(int64_t));
    if (available) {
        *value = *reinterpret_cast<int64_t*>(stream->cursor);
        stream->cursor += sizeof(int64_t);
    }
    return available;
}
}   // namespace f4m_1424f9540

// @f4 0x1424f9560
// BSPathingStreamSimpleBufferRead::DoRead   bspathingstreamsimplebuffer.cpp:186
namespace f4m_1424f9570 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f9570 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 1 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a float
// (4 bytes) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_10(Buffer_1424f9570* stream, float* value)
{
    bool available = stream->HasData(sizeof(float));
    if (available) {
        *value = *reinterpret_cast<float*>(stream->cursor);
        stream->cursor += sizeof(float);
    }
    return available;
}
}   // namespace f4m_1424f9570

// @f4 0x1424f9590
// BSPathingStreamSimpleBufferRead::DoReadNumericID   bspathingstreamsimplebuffer.cpp:195
namespace f4m_1424f95a0 {
class BSPathingStreamSimpleBufferRead;

struct Buffer_1424f95a0 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasData(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 12 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a uint32_t
// (4 bytes) into *value when the buffer still holds one; answers whether it did.
bool BSPathingStreamSimpleBufferRead_DoReadNumericID(Buffer_1424f95a0* stream, uint32_t* value)
{
    bool available = stream->HasData(sizeof(uint32_t));
    if (available) {
        *value = *reinterpret_cast<uint32_t*>(stream->cursor);
        stream->cursor += sizeof(uint32_t);
    }
    return available;
}
}   // namespace f4m_1424f95a0

// @f4 0x1424f95c0
// BSPathingStreamSimpleBufferRead::DoReadNumericID   bspathingstreamsimplebuffer.cpp:205
namespace f4m_1424f95d0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
};


void BSPathingStreamSimpleBufferRead_DoReadNumericID_2(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s12();
    return;
}
}   // namespace f4m_1424f95d0

// @f4 0x1424f95d0
// BSPathingStreamSimpleBufferRead::DoRead   bspathingstreamsimplebuffer.cpp:214
namespace f4m_1424f95e0 {
// src: modding community (BSFixedString: one pooled string)
struct PathingStreamString {
    const char* data;
};

PathingStreamString* BSFixedString_ctor(PathingStreamString* string, const char* text);            // BSFixedString::BSFixedString(const char*)
void BSFixedString_op_assign(PathingStreamString* string, const PathingStreamString* other);           // BSFixedString::operator=
void BSFixedString_dtor(PathingStreamString* string);                                             // BSFixedString::~BSFixedString

// src: RTTI (.?AVBSPathingStreamSimpleBufferRead@@); fields from this function
struct PathingStreamSimpleBufferReadView {
    void* vtable;
    char* buffer;       // 08
    char* cursor;       // 10
    uint32_t size;      // 18

    bool HasRoom(uint32_t bytes) const
    {
        return cursor < buffer + size - bytes;
    }
};

// src: RTTI (slot 0 of BSPathingStreamSimpleBufferRead's vtable); the function's name is not known. Reads a
// length-prefixed string into the output when the buffer holds it, and reports whether it did.
bool BSPathingStreamSimpleBufferRead_DoRead_11(PathingStreamSimpleBufferReadView* stream, PathingStreamString* result)
{
    bool ok = stream->HasRoom(4);
    if (ok) {
        uint32_t length = *reinterpret_cast<uint32_t*>(stream->cursor);
        stream->cursor += 4;
        ok = stream->HasRoom(length);
        if (ok) {
            PathingStreamString text;
            BSFixedString_op_assign(result, BSFixedString_ctor(&text, stream->cursor));
            BSFixedString_dtor(&text);
            stream->cursor += length;
        }
    }
    return ok;
}
}   // namespace f4m_1424f95e0

// @f4 0x1424f9660
// BSPathingStreamSimpleBufferRead::GetStaticDataVersionNumber   bspathingstreamsimplebuffer.cpp:238
namespace f4m_1424f9670 {
class BSPathingStreamSimpleBufferRead;

int BSPathingStreamSimpleBufferRead_GetStaticDataVersionNumber(const BSPathingStreamSimpleBufferRead*)
{
    return 0;
}
}   // namespace f4m_1424f9670

// @f4 0x1424f9670
// BSPathingStreamSimpleBufferRead::GetDynamicDataVersionNumber   bspathingstreamsimplebuffer.cpp:247
namespace f4m_1424f9680 {
class BSPathingStreamSimpleBufferRead;

int BSPathingStreamSimpleBufferRead_GetDynamicDataVersionNumber(const BSPathingStreamSimpleBufferRead*)
{
    return 0;
}
}   // namespace f4m_1424f9680

// @f4 0x1424f9680
// BSPathingStreamSimpleBufferWrite::GetType   bspathingstreamsimplebuffer.cpp:257
namespace f4m_1424f9690 {
extern int DAT_1465947b8;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BSPathingStreamSimpleBufferWrite_GetType()
{
    if (DAT_1465947b8 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1465947b8, "BSPathingStreamSimpleBufferWrite", 0, 0);
    }
    return DAT_1465947b8;
}
}   // namespace f4m_1424f9690

// @f4 0x1424f96c0
// BSPathingStreamSimpleBufferWrite::DoWrite   bspathingstreamsimplebuffer.cpp:266
namespace f4m_1424f96d0 {
class BSPathingStreamSimpleBufferWrite;

struct Buffer_1424f96d0 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasRoom() const
    {
        return cursor <= begin + size - 1;
    }
};

// src: RTTI (slot 10 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends one byte
// when the buffer has room for it; answers whether it did.
bool BSPathingStreamSimpleBufferWrite_DoWrite(Buffer_1424f96d0* stream, char value)
{
    bool room = stream->HasRoom();
    if (room) {
        *stream->cursor = value;
        ++stream->cursor;
    }
    return room;
}
}   // namespace f4m_1424f96d0

// @f4 0x1424f96f0
// BSPathingStreamSimpleBufferWrite::DoWrite   bspathingstreamsimplebuffer.cpp:274
namespace f4m_1424f9700 {
class BSPathingStreamSimpleBufferWrite;

struct Buffer_1424f9700 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasRoom() const
    {
        return cursor <= begin + size - 1;
    }
};

// src: RTTI (slot 9 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends one
// unsigned byte when there is room left in the buffer; answers whether it was written.
bool BSPathingStreamSimpleBufferWrite_DoWrite_2(Buffer_1424f9700* stream, unsigned char value)
{
    bool room = stream->HasRoom();
    if (room) {
        *stream->cursor = value;
        ++stream->cursor;
    }
    return room;
}
}   // namespace f4m_1424f9700

// @f4 0x1424f9720
// BSPathingStreamSimpleBufferWrite::DoWrite   bspathingstreamsimplebuffer.cpp:283
namespace f4m_1424f9730 {
class BSPathingStreamSimpleBufferWrite;

struct Buffer_1424f9730 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasRoom() const
    {
        return cursor <= begin + size - 1;
    }
};

// src: RTTI (slot 8 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a bool
// as one byte while the buffer has room; answers whether it fit.
bool BSPathingStreamSimpleBufferWrite_DoWrite_3(Buffer_1424f9730* stream, bool value)
{
    bool room = stream->HasRoom();
    if (room) {
        *stream->cursor = value;
        ++stream->cursor;
    }
    return room;
}
}   // namespace f4m_1424f9730

// @f4 0x1424f9750
// BSPathingStreamSimpleBufferWrite::DoWrite   bspathingstreamsimplebuffer.cpp:292
namespace f4m_1424f9760 {
class BSPathingStreamSimpleBufferWrite;

struct Buffer_1424f9760 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasRoom(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 7 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a uint16_t
// (two bytes) when the buffer has room for it; answers whether it was written.
bool BSPathingStreamSimpleBufferWrite_DoWrite_4(Buffer_1424f9760* stream, uint16_t value)
{
    bool room = stream->HasRoom(sizeof(uint16_t));
    if (room) {
        *reinterpret_cast<uint16_t*>(stream->cursor) = value;
        stream->cursor += sizeof(uint16_t);
    }
    return room;
}
}   // namespace f4m_1424f9760

// @f4 0x1424f9780
// BSPathingStreamSimpleBufferWrite::DoWrite   bspathingstreamsimplebuffer.cpp:301
namespace f4m_1424f9790 {
class BSPathingStreamSimpleBufferWrite;

struct Buffer_1424f9790 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasRoom(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 6 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a int16_t
// (two bytes) when the buffer has room for it; answers whether it was written.
bool BSPathingStreamSimpleBufferWrite_DoWrite_5(Buffer_1424f9790* stream, int16_t value)
{
    bool room = stream->HasRoom(sizeof(int16_t));
    if (room) {
        *reinterpret_cast<int16_t*>(stream->cursor) = value;
        stream->cursor += sizeof(int16_t);
    }
    return room;
}
}   // namespace f4m_1424f9790

// @f4 0x1424f97b0
// BSPathingStreamSimpleBufferWrite::DoWrite   bspathingstreamsimplebuffer.cpp:310
namespace f4m_1424f97c0 {
class BSPathingStreamSimpleBufferWrite;

struct Buffer_1424f97c0 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasRoom(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 5 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a uint32_t
// (four bytes) when the buffer has room for it; answers whether it was written.
bool BSPathingStreamSimpleBufferWrite_DoWrite_6(Buffer_1424f97c0* stream, uint32_t value)
{
    bool room = stream->HasRoom(sizeof(uint32_t));
    if (room) {
        *reinterpret_cast<uint32_t*>(stream->cursor) = value;
        stream->cursor += sizeof(uint32_t);
    }
    return room;
}
}   // namespace f4m_1424f97c0

// @f4 0x1424f97e0
// BSPathingStreamSimpleBufferWrite::DoWrite   bspathingstreamsimplebuffer.cpp:319
namespace f4m_1424f97f0 {
class BSPathingStreamSimpleBufferWrite;

struct Buffer_1424f97f0 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasRoom(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 4 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a int32_t
// (four bytes) when the buffer has room for it; answers whether it was written.
bool BSPathingStreamSimpleBufferWrite_DoWrite_7(Buffer_1424f97f0* stream, int32_t value)
{
    bool room = stream->HasRoom(sizeof(int32_t));
    if (room) {
        *reinterpret_cast<int32_t*>(stream->cursor) = value;
        stream->cursor += sizeof(int32_t);
    }
    return room;
}
}   // namespace f4m_1424f97f0

// @f4 0x1424f9810
// BSPathingStreamSimpleBufferWrite::DoWrite   bspathingstreamsimplebuffer.cpp:328
namespace f4m_1424f9820 {
class BSPathingStreamSimpleBufferWrite;

struct Buffer_1424f9820 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasRoom(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 3 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a uint64_t
// (eight bytes) when the buffer has room for it; answers whether it was written.
bool BSPathingStreamSimpleBufferWrite_DoWrite_8(Buffer_1424f9820* stream, uint64_t value)
{
    bool room = stream->HasRoom(sizeof(uint64_t));
    if (room) {
        *reinterpret_cast<uint64_t*>(stream->cursor) = value;
        stream->cursor += sizeof(uint64_t);
    }
    return room;
}
}   // namespace f4m_1424f9820

// @f4 0x1424f9840
// BSPathingStreamSimpleBufferWrite::DoWrite   bspathingstreamsimplebuffer.cpp:336
namespace f4m_1424f9850 {
struct ByteWriter
{
    void* vtable;
    uint8_t* buffer;
    uint8_t* cursor;
    uint32_t capacity;

    bool BSPathingStreamSimpleBufferWrite_DoWrite_9(uint64_t value);
};

bool ByteWriter::BSPathingStreamSimpleBufferWrite_DoWrite_9(uint64_t value)
{
    bool fits = cursor <= buffer + (static_cast<size_t>(capacity) - sizeof(value));
    if (fits)
    {
        *reinterpret_cast<uint64_t*>(cursor) = value;
        cursor += sizeof(value);
    }
    return fits;
}
}   // namespace f4m_1424f9850

// @f4 0x1424f9870
// BSPathingStreamSimpleBufferWrite::DoWrite   bspathingstreamsimplebuffer.cpp:346
namespace f4m_1424f9880 {
class BSPathingStreamSimpleBufferWrite;

struct Buffer_1424f9880 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasRoom(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 1 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a float
// (four bytes) when the buffer has room for it; answers whether it was written.
bool BSPathingStreamSimpleBufferWrite_DoWrite_10(Buffer_1424f9880* stream, float value)
{
    bool room = stream->HasRoom(sizeof(float));
    if (room) {
        *reinterpret_cast<float*>(stream->cursor) = value;
        stream->cursor += sizeof(float);
    }
    return room;
}
}   // namespace f4m_1424f9880

// @f4 0x1424f98a0
// BSPathingStreamSimpleBufferWrite::DoWriteNumericID   bspathingstreamsimplebuffer.cpp:355
namespace f4m_1424f98b0 {
class BSPathingStreamSimpleBufferWrite;

struct Buffer_1424f98b0 {
    void* vtable;
    char* begin;
    char* cursor;
    uint32_t size;
    bool HasRoom(uint32_t count) const
    {
        return cursor <= begin + size - count;
    }
};

// src: RTTI (slot 11 of BSPathingStreamSimpleBufferWrite's vtable); the function's name is not known. Appends a uint32_t
// (four bytes) when the buffer has room for it; answers whether it was written.
bool BSPathingStreamSimpleBufferWrite_DoWriteNumericID(Buffer_1424f98b0* stream, uint32_t value)
{
    bool room = stream->HasRoom(sizeof(uint32_t));
    if (room) {
        *reinterpret_cast<uint32_t*>(stream->cursor) = value;
        stream->cursor += sizeof(uint32_t);
    }
    return room;
}
}   // namespace f4m_1424f98b0

// @f4 0x1424f98d0
// BSPathingStreamSimpleBufferWrite::DoWrite   bspathingstreamsimplebuffer.cpp:364
namespace f4m_1424f98e0 {
extern "C" int BSFixedString_QLength(const char* str);
extern "C" const char* BSFixedString_QString(const char* str);
extern "C" void* imp_strcpy_s;

struct Cls_1424f98e0 {
    uint8_t unk00[8];
    uint64_t unk08;
    char* __restrict unk10;
    uint32_t unk18;
};

extern "C" bool BSPathingStreamSimpleBufferWrite_DoWrite_11(Cls_1424f98e0* self, const char* str)
{
    int len = BSFixedString_QLength(str);
    uint32_t size = static_cast<uint32_t>(len + 1);
    uint64_t cap = self->unk18;
    uint64_t r8 = cap + self->unk08;
    char* cur = self->unk10;
    r8 -= size;
    r8 -= 4;
    bool ok = cur < reinterpret_cast<char*>(r8);
    if (ok) {
        *reinterpret_cast<uint32_t*>(cur) = size;
        self->unk10 += 4;
        const char* src = BSFixedString_QString(str);
        reinterpret_cast<int(__cdecl*)(char*, size_t, const char*)>(imp_strcpy_s)(self->unk10, size, src);
        self->unk10 += size;
    }
    return ok;
}
}   // namespace f4m_1424f98e0

// @f4 0x1424f9ca0
// BSPathingStreamSimpleBufferRead::GetClassType   bspathingstreamsimplebuffer.h:61
namespace f4m_1424f9cb0 {
extern int DAT_1465947b4;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BSPathingStreamSimpleBufferRead_GetClassType()
{
    if (DAT_1465947b4 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1465947b4, "BSPathingStreamSimpleBufferRead", 0, 0);
    }
    return DAT_1465947b4;
}
}   // namespace f4m_1424f9cb0

// @f4 0x1424f9ce0
// BSPathingStreamSimpleBufferWrite::GetClassType   bspathingstreamsimplebuffer.h:134
namespace f4m_1424f9cf0 {
extern int DAT_1465947b8;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BSPathingStreamSimpleBufferWrite_GetClassType()
{
    if (DAT_1465947b8 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1465947b8, "BSPathingStreamSimpleBufferWrite", 0, 0);
    }
    return DAT_1465947b8;
}
}   // namespace f4m_1424f9cf0
