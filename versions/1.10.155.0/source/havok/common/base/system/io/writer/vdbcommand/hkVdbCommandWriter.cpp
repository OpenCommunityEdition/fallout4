#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a9dff0
// hkVdbCommandWriter::flush   hkvdbcommandwriter.cpp:29
namespace f4m_141a9e000 {
struct Object_141a9e000
{
    char pad00[0x28];
    int unk28;
};

void hkVdbCommandWriter_writeCommand(Object_141a9e000* self, uint8_t flag);

void hkVdbCommandWriter_flush(Object_141a9e000* self)
{
    if (self->unk28 != 0)
        hkVdbCommandWriter_writeCommand(self, 1);
}
}   // namespace f4m_141a9e000

// @f4 0x141a9e010
// hkVdbCommandWriter::~hkVdbCommandWriter   hkvdbcommandwriter.cpp:24
namespace f4m_141a9e020 {
struct Object_141a9e000;

class Allocator_141a9e020 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_141a9e020 hkContainerDebugAllocator_s_alloc;
extern const void* const DAT_142e055a8[];
extern const void* const DAT_142c4a7c0[];
void hkVdbCommandWriter_flush(Object_141a9e000*);

struct CommandWriter_141a9e020 {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void hkVdbCommandWriter_dtor(CommandWriter_141a9e020* writer)
{
    writer->vtable = DAT_142e055a8;
    hkVdbCommandWriter_flush(reinterpret_cast<Object_141a9e000*>(writer));

    int32_t count = writer->count;
    writer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_141a9e020* allocator = &hkContainerDebugAllocator_s_alloc;
        allocator->unk20(writer->data, bytes);
    }
    writer->data = 0;
    writer->count = static_cast<int32_t>(0x80000000u);
    writer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141a9e020

// @f4 0x141a9e080
// hkVdbCommandWriter::isOk   hkvdbcommandwriter.cpp:37
namespace f4m_141a9e090 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};


void* hkVdbCommandWriter_isOk(Object* apArg1, void* apArg2)
{
    apArg1->m20->vf4(apArg2);
    return apArg2;
}
}   // namespace f4m_141a9e090

// @f4 0x141a9e0b0
// hkVdbCommandWriter::write   hkvdbcommandwriter.cpp:45
namespace f4m_141a9e0c0 {
// src: PC_PDB_2019 0x141a9e0c0
class hkBool
{
public:
    hkBool(bool b) : m_bool((char)b) {}
    char m_bool;
};

template <class T> static inline T min2_141a9e0c0(T a, T b) { return a < b ? a : b; }

class hkStreamWriter
{
public:
    virtual ~hkStreamWriter();
    virtual int write(const void* buf, int nbytes) = 0;
    void* m_memSizeAndRefCount;
};

class hkVdbCommandWriter : public hkStreamWriter
{
public:
    virtual int write(const void* buf, int nbytes);
    char* m_buffer;        // +0x10
    int m_bufferSize;      // +0x18
    int m_bufferCapacity;  // +0x1c
    void* m_owner;         // +0x20
    int m_writePos;        // +0x28
protected:
    void writeCommand(hkBool endOfCommand);
};

int hkVdbCommandWriter::write(const void* buf, int nbytes)
{
    int written = 0;
    while (written != nbytes)
    {
        int n = min2_141a9e0c0(m_bufferSize - m_writePos, nbytes - written);
        if (n)
        {
            for (int i = 0; i < n; i++)
                m_buffer[m_writePos + i] = ((const char*)buf + written)[i];
            written += n;
            m_writePos += n;
        }
        else
        {
            writeCommand(false);
        }
    }
    return written;
}
}   // namespace f4m_141a9e0c0

// @f4 0x141a9e260
// hkArray<char,hkContainerDebugAllocator>::~hkArray<char,hkContainerDebugAllocator>   hkarray.inl:533
namespace f4m_141a9e270 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 hkContainerDebugAllocator_s_alloc;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArray_dtor(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &hkContainerDebugAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141a9e270

// @f4 0x141a9e2c0
// hkVdbCommandWriter::operator delete   hkvdbcommandwriter.h:22
namespace f4m_141a9e2d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkVdbCommandWriter_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a9e2d0

// @f4 0x141a9e310
// hkVdbCommandWriter::`scalar deleting destructor'
namespace f4m_141a9e320 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkVdbCommandWriter_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141a9e320(hkObj* self, uint32_t flags) {
    hkVdbCommandWriter_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a9e320

// @f4 0x141a9e380
// hkArray<char,hkContainerDebugAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a9e390 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 hkContainerDebugAllocator_s_alloc;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArray_clearAndDeallocate(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &hkContainerDebugAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141a9e390
