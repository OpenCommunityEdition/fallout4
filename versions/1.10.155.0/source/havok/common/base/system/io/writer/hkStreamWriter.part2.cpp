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
