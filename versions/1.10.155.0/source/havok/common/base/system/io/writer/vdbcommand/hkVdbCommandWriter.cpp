#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/system/io/writer/vdbcommand/hkvdbcommandwriter.h"
#include "havok/common/base/types/hkbasetypes.h"

hkBool hkVdbCommandWriter::isOk() const {
    return m_writer->isOk();
}
