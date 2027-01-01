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
