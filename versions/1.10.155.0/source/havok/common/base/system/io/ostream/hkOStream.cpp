#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"

void hkOstream::flush() {
    m_writer->flush();
}
