#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1419347c0
// hkOffsetOnlyStreamWriter::hkOffsetOnlyStreamWriter   hkoffsetonlystreamwriter.cpp:14
namespace f4m_1419347d0 {
// src: PC_PDB_2019 0x1419347d0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkStreamWriter
{
public:
    hkStreamWriter() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkStreamWriter();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

class hkOffsetOnlyStreamWriter : public hkStreamWriter
{
public:
    hkOffsetOnlyStreamWriter();

    int m_offset;   // 10
    int m_eofOffset;   // 14
};

hkOffsetOnlyStreamWriter::hkOffsetOnlyStreamWriter()
    : m_offset(0), m_eofOffset(0)
{
}
}   // namespace f4m_1419347d0

// @f4 0x1419347f0
// hkOffsetOnlyStreamWriter::isOk   hkoffsetonlystreamwriter.cpp:18
namespace f4m_141934800 {
unsigned char* hkOffsetOnlyStreamWriter_isOk(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141934800

// @f4 0x141934800
// hkOffsetOnlyStreamWriter::write   hkoffsetonlystreamwriter.cpp:23
namespace f4m_141934810 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkStreamWriter
{
public:
    virtual void unknown000();
    uint8_t unknown008[8];
};

class hkOffsetOnlyStreamWriter : public hkStreamWriter
{
public:
    int m_offset;
    int m_eofOffset;

    virtual int write(const void* source, int count);
};

int hkOffsetOnlyStreamWriter_write(hkOffsetOnlyStreamWriter* const object, const void* source, int count)
{
    int eofOffset = object->m_eofOffset;
    object->m_offset += count;
    if (object->m_offset > eofOffset)
        eofOffset = object->m_offset;
    object->m_eofOffset = eofOffset;
    return count;
}
}   // namespace f4m_141934810

// @f4 0x141934820
// hkOffsetOnlyStreamWriter::seekTellSupported   hkoffsetonlystreamwriter.cpp:30
namespace f4m_141934830 {
unsigned char* hkOffsetOnlyStreamWriter_seekTellSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141934830

// @f4 0x141934830
// hkOffsetOnlyStreamWriter::seek   hkoffsetonlystreamwriter.cpp:35
namespace f4m_141934840 {
struct Gauge_141934840
{
    uint64_t unk00;
    uint64_t unk08;
    int32_t current;
    int32_t maximum;
};

int32_t* hkOffsetOnlyStreamWriter_seek(Gauge_141934840* gauge, int32_t* out, int32_t value, uint32_t mode)
{
    switch (mode)
    {
    case 0:
        gauge->current = value;
        break;
    case 1:
        gauge->current += value;
        break;
    case 2:
        gauge->current = gauge->maximum - value;
        break;
    }
    int32_t max = gauge->maximum;
    *out = 0;
    if (gauge->current > max)
        max = gauge->current;
    gauge->maximum = max;
    return out;
}
}   // namespace f4m_141934840

// @f4 0x141934880
// hkOffsetOnlyStreamWriter::tell   hkoffsetonlystreamwriter.cpp:56
namespace f4m_141934890 {
// src: PC_PDB_2019 0x141934890  virtual int hkOffsetOnlyStreamWriter::tell() const
struct hkOffsetOnlyStreamWriter_tell
{
    uint8_t pad0[0x10];   // 0x00
    int value;                // 0x10
    int get() const;
};

int hkOffsetOnlyStreamWriter_tell::get() const
{
    return value;
}
}   // namespace f4m_141934890

// @f4 0x141934890
// hkOffsetOnlyStreamWriter::operator delete   hkoffsetonlystreamwriter.h:17
namespace f4m_1419348a0 {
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

void hkOffsetOnlyStreamWriter_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419348a0

// @f4 0x1419348e0
// hkOffsetOnlyStreamWriter::`scalar deleting destructor'
namespace f4m_1419348f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_1419348f0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419348f0
