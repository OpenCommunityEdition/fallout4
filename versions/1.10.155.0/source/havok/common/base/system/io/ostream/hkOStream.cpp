#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/system/io/writer/buffered/hkbufferedstreamwriter.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/system/io/filesystem/hkfilesystem.h"
#include "havok/source/common/base/types/hkrefptr.h"

extern hkClass hkOstreamClass;

hkOstream::hkOstream(const char *filename) {
    m_writer = hkSingleton<hkFileSystem>::s_instance->openWriter(filename, hkFileSystem::OPEN_DEFAULT_WRITE);
}

hkOstream::hkOstream(void *mem, int memSize, hkBool isString) {
    m_writer.setAndDontIncrementRefCount(new hkBufferedStreamWriter(mem, memSize, isString));
}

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
