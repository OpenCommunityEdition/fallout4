#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416dc4b0
// hkStreamWriter::seekTellSupported   hkstreamwriter.cpp:12
namespace f4m_1416dc4c0 {
// src: PC_PDB_2019 0x1416dc4c0
// hkStreamWriter::isBuffered - reports false by default.

class hkBool
{
public:
	char m_bool; // src: PDB 1.10.155

	hkBool() {}
	hkBool(bool b) : m_bool(static_cast<char>(b)) {}
};

class hkStreamWriter
{
public:
	virtual hkBool isBuffered() const;
};

hkBool hkStreamWriter::isBuffered() const
{
	return hkBool(false);
}
}   // namespace f4m_1416dc4c0

// @f4 0x1416dc4c0
// hkStreamWriter::seek   hkstreamwriter.cpp:17
namespace f4m_1416dc4d0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkStreamWriter_seek(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1416dc4d0

// @f4 0x1416dc4d0
// hkStreamWriter::tell   hkstreamwriter.cpp:23
namespace f4m_1416dc4e0 {
// src: PC_PDB_2019 0x1416dc4e0  hkStreamWriter::tell
struct hkStreamWriter
{
    void** vtbl;              // 0x00
    int tell() const;
};

int hkStreamWriter::tell() const
{
    return -1;
}
}   // namespace f4m_1416dc4e0

// @f4 0x1416dc4e0
// hkStreamWriter::isBuffered   hkstreamwriter.cpp:29
namespace f4m_1416dc4f0 {
// src: PC_PDB_2019 0x1416dc4f0

class hkBool {
public:
    char m_bool;
};

class hkStreamWriter {
public:
    virtual hkBool hkStreamWriter_isBuffered() const;
};

hkBool hkStreamWriter::hkStreamWriter_isBuffered() const {
    hkBool result;
    result.m_bool = 0;
    return result;
}
}   // namespace f4m_1416dc4f0
