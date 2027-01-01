#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/system/io/writer/vdbcommand/hkvdbcommandwriter.h"
#include "havok/common/base/types/hkbasetypes.h"

hkVdbCommandWriter::hkVdbCommandWriter(hkStreamWriter *writer, unsigned char command, unsigned int size) : m_buffer(size),
    m_writer(writer), m_writePos(0), m_command(command) {
}

hkBool hkVdbCommandWriter::isOk() const {
    return m_writer->isOk();
}
