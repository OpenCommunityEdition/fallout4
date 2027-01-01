#include "f4_common.h"
#include <new>

// @f4 0x141a9e160
// hkVdbCommandWriter::writeCommand   hkvdbcommandwriter.cpp:70
namespace f4m_141a9e170 {
// src: PC_PDB_2019 0x141a9e170
// Minimal stand-ins for the Havok types used by hkVdbCommandWriter::writeCommand.
class hkBool {
public:
    hkBool() : m_bool(0) {}
    operator unsigned char() const { return m_bool != 0; }
    char m_bool;
};

class hkStreamWriter {
public:
    virtual ~hkStreamWriter() {}
    virtual void hkUnused0() {}
    virtual void hkUnused1() {}
    virtual void hkUnused2() {}
    virtual void hkUnused4() {}
    virtual int write(const void* buffer, int length) { (void)buffer; return length; }
    virtual void hkUnused3() {}
    int m_refCount;
};

class hkOArchive {
public:
    hkOArchive(hkStreamWriter* writer, hkBool byteSwap);
    virtual ~hkOArchive();
    char m_reserved[0x18];
};

// src: PC_PDB_2019 0x141a9e170
void hkOArchive_write8u(hkOArchive* archive, unsigned char value);
// src: PC_PDB_2019 0x141a9e170
void hkOArchive_write32u(hkOArchive* archive, unsigned int value);

class hkArrayChar {
public:
    char* m_data;
    int m_size;
    int m_capacity;
};

class hkVdbCommandWriter : public hkStreamWriter {
public:
    hkArrayChar m_buffer;
    hkStreamWriter* m_writer;
    int m_writePos;
    unsigned char m_command;
protected:
    // src: PC_PDB_2019 0x141a9e170
    void writeCommand(hkBool final);
};

void hkVdbCommandWriter::writeCommand(hkBool final)
{
    {
        hkOArchive os(m_writer, hkBool());
        hkOArchive_write32u(&os, static_cast<unsigned int>(m_writePos + 2));
        hkOArchive_write8u(&os, m_command);
        hkOArchive_write8u(&os, final);
    }
    m_writer->write(m_buffer.m_data, m_writePos);
    m_writePos = 0;
}
}   // namespace f4m_141a9e170
