#include "f4_common.h"
#include <intrin.h>

// @f4 0x141749960
// hkBufferedStreamReader::hkBufferedStreamReader   hkbufferedstreamreader.cpp:44
namespace f4m_141749970 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(Object2*, int);
};


extern unsigned char DAT_142dc3388[];
void hkBufferedStreamReader_Buffer_ctor(void*, int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

Object* hkBufferedStreamReader_ctor(Object* apArg1, Object2* apArg2, int apArg3)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = apArg2;
    apArg1->m0 = DAT_142dc3388;
    apArg1->m18 = (apArg2->vf8(apArg2, apArg3));
    hkBufferedStreamReader_Buffer_ctor(&apArg1->m20, apArg3);
    HkAddReference(apArg1->m10);
    return apArg1;
}
}   // namespace f4m_141749970

// @f4 0x1417499e0
// hkBufferedStreamReader::~hkBufferedStreamReader   hkbufferedstreamreader.cpp:51
namespace f4m_1417499f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};


extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dc3388[];
void hkBufferedStreamReader_Buffer_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkBufferedStreamReader_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dc3388;
    HkRemoveReference(apArg1->m10);
    hkBufferedStreamReader_Buffer_dtor(&apArg1->m20);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1417499f0

// @f4 0x141749a60
// hkBufferedStreamReader::read   hkbufferedstreamreader.cpp:82
namespace f4m_141749a70 {
struct BufferedStream_141749a70
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    void* reader;                    
    uint64_t unk18;                  
    uint8_t* buffer;                 
    int32_t position;                
    int32_t end;                     
    int32_t capacity;                
};
void hkString_memCpy(void*,const void*,uint32_t);
int32_t refillBuffer_f(void* reader, uint8_t* buffer, int32_t capacity);

int32_t hkBufferedStreamReader_read(BufferedStream_141749a70* stream, uint8_t* dest, int32_t count)
{
    int32_t available = stream->end - stream->position;
    int32_t remaining = count;
    int32_t totalRead = 0;

    if (count > available) {
        do {
            hkString_memCpy((void*)(dest + totalRead), (const void*)(stream->buffer + stream->position), available);
            remaining -= available;
            totalRead += available;
            stream->position = 0;
            stream->end = 0;
            available = refillBuffer_f(stream->reader, stream->buffer, stream->capacity);
            if (available == 0)
                return totalRead;
            stream->end = available;
        } while (remaining > available);
    }

    hkString_memCpy((void*)(dest + totalRead), (const void*)(stream->buffer + stream->position), remaining);
    stream->position += remaining;
    return totalRead + remaining;
}
}   // namespace f4m_141749a70

// @f4 0x141749b10
// hkBufferedStreamReader::skip   hkbufferedstreamreader.cpp:120
namespace f4m_141749b20 {
class hkStreamReader {
public:
    virtual ~hkStreamReader();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int skip(int nbytes);   // 30
};
int refillBuffer_f(hkStreamReader* sr, char* buf, int nbytes);   // refillBuffer (static)
class hkBufferedStreamReader : public hkStreamReader {
public:
    virtual int skip(int nbytes);
    uint64_t unk08;
    hkStreamReader* m_stream;   // 10
    uint64_t unk18;
    struct Buffer {
        char* begin;     // 20
        int current;     // 28
        int size;        // 2c
        int capacity;    // 30
    } m_buf;
};

// src: PC_PDB_2019 0x141749b20
int hkBufferedStreamReader::skip(int nbytes) {
    int buffered = m_buf.size - m_buf.current;
    int skipped = 0;
    if (nbytes > buffered) {
        m_buf.current = 0;
        m_buf.size = 0;
        nbytes -= buffered;
        int toSkip = nbytes / 512;
        int n = m_stream->skip(toSkip);
        if (n < toSkip)
            return n + buffered;
        nbytes -= toSkip;
        skipped = toSkip + buffered;
        buffered = refillBuffer_f(m_stream, m_buf.begin, m_buf.capacity);
        m_buf.size = buffered;
    }
    int n = nbytes < buffered ? nbytes : buffered;
    m_buf.current += n;
    return n + skipped;
}
}   // namespace f4m_141749b20

// @f4 0x141749bc0
// hkBufferedStreamReader::peek   hkbufferedstreamreader.cpp:165
namespace f4m_141749bd0 {
class hkStreamReader;
int refillBuffer_f(hkStreamReader* stream, void* buf, int n);   // refillBuffer

namespace hkMemUtil
{
    void memCpy(void* dst, const void* src, int nbytes);
    void memMove(void* dst, const void* src, int nbytes);
}

class hkStreamReader
{
public:
    virtual ~hkStreamReader();
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual int peek(void* buf, int nbytes);
    char pad08[8];
};

class hkSeekableStreamReader : public hkStreamReader
{
};

class hkBufferedStreamReader : public hkSeekableStreamReader
{
public:
    virtual int peek(void* buf, int nbytes);

    enum { BUFFER_ALIGN = 512 };

    struct Buffer
    {
        char* m_data;
        int m_current;
        int m_valid;
        int m_capacity;
    };

    hkStreamReader* m_stream;
    hkSeekableStreamReader* m_seekStream;
    Buffer m_buf;
};

// src: PC_PDB_2019 0x141749bd0
int hkBufferedStreamReader::peek(void* buf, int nbytes)
{
    if (nbytes > m_buf.m_capacity - BUFFER_ALIGN)
        return -1;

    if (m_buf.m_current + nbytes > m_buf.m_valid)
    {
        int nleft = m_buf.m_valid - m_buf.m_current;
        int newStart = BUFFER_ALIGN - (nleft % BUFFER_ALIGN);
        if (newStart != m_buf.m_current && nleft != 0)
            hkMemUtil::memMove(m_buf.m_data + newStart, m_buf.m_data + m_buf.m_current, nleft);
        m_buf.m_current = newStart;
        m_buf.m_valid = newStart + nleft;
        m_buf.m_valid += refillBuffer_f(m_stream, m_buf.m_data + m_buf.m_valid, m_buf.m_capacity - m_buf.m_valid);
    }

    int n = m_buf.m_valid - m_buf.m_current;
    if (nbytes < n)
        n = nbytes;
    hkMemUtil::memCpy(buf, m_buf.m_data + m_buf.m_current, n);
    return n;
}
}   // namespace f4m_141749bd0

// @f4 0x141749cb0
// hkBufferedStreamReader::isOk   hkbufferedstreamreader.cpp:159
namespace f4m_141749cc0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    uint8_t pad18[0x10];
    int m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual Object3* vf4(void*);
};

struct Object3
{
    unsigned char m0; // +0x0
};

struct Object4
{
    unsigned char m0; // +0x0
};


void* hkBufferedStreamReader_isOk(Object* apArg1, Object4* apArg2)
{
    __int64 tmp;
    if (apArg1->m28 == apArg1->m2c)
    {
        if (apArg1->m10->vf4(&tmp)->m0 == 0)
        {
            apArg2->m0 = 0;
            return apArg2;
        }
    }
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_141749cc0

// @f4 0x141749d00
// hkBufferedStreamReader::isSeekTellSupported   hkbufferedstreamreader.cpp:200
namespace f4m_141749d10 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};


Object* hkBufferedStreamReader_isSeekTellSupported(Object* apArg1)
{
    return (apArg1->m18 != 0 ? apArg1 : 0);
}
}   // namespace f4m_141749d10

// @f4 0x141749d20
// hkBufferedStreamReader::seek   hkbufferedstreamreader.cpp:205
namespace f4m_141749d30 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

enum hkSeekableStreamReader_SeekWhence
{
    SeekWhence_begin,
    SeekWhence_current,
    SeekWhence_end
};

struct hkResult
{
    uint64_t result;
};

struct hkStreamReader;

struct hkSeekableStreamReader
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048(int offset, hkSeekableStreamReader_SeekWhence whence);
};

struct hkBufferedStreamReaderBuffer
{
    uint8_t unknown000[0x8];
};

struct hkBufferedStreamReader
{
    hkSeekableStreamReader unknown000;
    uint8_t unknown008[0x8];
    hkStreamReader* m_stream;
    hkSeekableStreamReader* m_seekStream;
    uint8_t unknown020[0x8];
    hkBufferedStreamReaderBuffer unknown028;
};

hkResult hkBufferedStreamReader_seek(hkBufferedStreamReader* object, uint64_t offset, hkSeekableStreamReader_SeekWhence whence)
{
    object->unknown028 = hkBufferedStreamReaderBuffer();
    object->m_seekStream->unknown048((int)offset, whence);
    hkResult result;
    result.result = offset;
    return result;
}
}   // namespace f4m_141749d30

// @f4 0x141749d50
// hkBufferedStreamReader::tell   hkbufferedstreamreader.cpp:213
namespace f4m_141749d60 {
class hkBool {
public:
    char m_bool;
};

struct hkResult {
    int m_enum;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
    virtual void __first_virtual_table_function__();
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void unk02();
    virtual void deleteThisReferencedObject() const;

    uint32_t m_memSizeAndRefCount;
};

class hkStreamReader : public hkReferencedObject {
public:
    virtual hkBool isOk() const = 0;
    virtual int read(void* buf, int nbytes) = 0;
    virtual int skip(int nbytes);
    virtual int peek(void* buf, int nbytes);
};

class hkSeekableStreamReader : public hkStreamReader {
public:
    enum SeekWhence {
    };

    virtual hkSeekableStreamReader* isSeekTellSupported();
    virtual hkResult seek(int offset, SeekWhence whence) = 0;
    virtual int tell() const = 0;
};

class hkBufferedStreamReader : public hkSeekableStreamReader {
public:
    // The read-ahead buffer: bytes, read position, bytes held, capacity.
    struct Buffer {
        char* m_data;
        int m_position;
        int m_count;
        int m_capacity;
    };

    virtual int tell() const;

    hkStreamReader* m_stream;
    hkSeekableStreamReader* m_seekStream;
    Buffer m_buf;
};

// src: PC_PDB_2019 0x141749d60
int hkBufferedStreamReader::tell() const
{
    int childPos = m_seekStream->tell();
    if (childPos >= 0)
        return childPos - m_buf.m_count + m_buf.m_position;
    return -1;
}
}   // namespace f4m_141749d60

// @f4 0x141749d90
// hkBufferedStreamReader::Buffer::Buffer   hkbufferedstreamreader.cpp:30
namespace f4m_141749da0 {
// addr: 0x141749da0
// src: reasoned from aligned heap allocation and buffer initialization

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkMemoryRouter_alignedAlloc(void* allocator, int size, int alignment);

struct MemoryRouter_141749da0
{
    uint8_t pad00[0x58];
    void* heap;
};

struct Buffer_141749da0
{
    char* begin;
    int current;
    int size;
    int capacity;
};

Buffer_141749da0* hkBufferedStreamReader_Buffer_ctor(Buffer_141749da0* self, int cap)
{
    MemoryRouter_141749da0* router = (MemoryRouter_141749da0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    self->begin = (char*)hkMemoryRouter_alignedAlloc(router->heap, cap, 0x40);
    self->current = 0;
    self->size = 0;
    self->capacity = cap;
    return self;
}
}   // namespace f4m_141749da0

// @f4 0x141749de0
// hkBufferedStreamReader::Buffer::~Buffer   hkbufferedstreamreader.cpp:35
namespace f4m_141749df0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);

void hkBufferedStreamReader_Buffer_dtor(uint64_t *argument1)
{
  uint64_t value1;
  int64_t value2;

  value1 = *argument1;
  value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141749df0

// @f4 0x141749e10
// refillBuffer   hkbufferedstreamreader.cpp:56
namespace f4m_141749e20 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual Object2* vf4(void*, int);
    virtual int vf5(void*, int);
};

struct Object2
{
    unsigned char m0; // +0x0
};


int refillBuffer_f(Object* apArg1, void* apArg2, int apArg3)
{
    __int64 tmp;
    Object2* result = (Object2*)(apArg1->vf4(&tmp, apArg3));
    if (result->m0 == 0)
    {
        return 0;
    }
    int value5 = apArg3;
    int value6 = 0;
    if (apArg3 != 0)
    {
        int cur = apArg3;
        int cur2 = 0;
        int result2;
        do
        {
            result2 = apArg1->vf5((uint8_t*)apArg2 + (__int64)cur2, cur);
            if ((int)result2 <= 0)
            {
                return cur2;
            }
            cur = cur - result2;
            cur2 = cur2 + result2;
        } while ((cur) != 0);
        value5 = cur;
        value6 = cur2;
    }
    return value6;
}
}   // namespace f4m_141749e20

// @f4 0x14174a0c0
// hkSeekableStreamReader::isSeekTellSupported   hkstreamreader.h:55
namespace f4m_14174a0d0 {
// src: PC_PDB_2019 0x14174a0d0  virtual hkSeekableStreamReader* hkSeekableStreamReader::isSeekTellSupported()
struct hkSeekableStreamReader_isSeekTellSupported
{
    hkSeekableStreamReader_isSeekTellSupported();
};

hkSeekableStreamReader_isSeekTellSupported::hkSeekableStreamReader_isSeekTellSupported()
{
}
}   // namespace f4m_14174a0d0
