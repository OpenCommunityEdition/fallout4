#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"

extern hkClass hkOstreamClass;

hkOstream::~hkOstream() {}

void hkOstream::flush() {
    m_writer->flush();
}

int hkOstream::write(const char *apString, int aiValue) {
    return m_writer->write(apString, aiValue);
}

void hkOstream::setStreamWriter(hkStreamWriter *apStreamWriter) {
    m_writer = apStreamWriter;
}

const hkClass *hkOstream::getClassType() const {
    return &hkOstreamClass;
}
