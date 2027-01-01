#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/system/io/platform/win32/hkwin32streamwriter.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"

hkWin32StreamWriter::hkWin32StreamWriter(void *apBuffer) : m_handle(apBuffer) {}

hkWin32StreamWriter::~hkWin32StreamWriter() {
    close();
}
