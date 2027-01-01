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
