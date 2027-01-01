#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/system/io/filesystem/hkfilesystem.h"
#include "havok/source/common/base/system/io/reader/buffered/hkbufferedstreamreader.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"
#include "havok/source/common/base/types/hkbasetypes.h"

void hkFileSystem::TimeStamp::set(unsigned __int64 aiValue) {
    m_time = aiValue;
}

unsigned __int64 hkFileSystem::TimeStamp::get() const {
    return m_time;
}

hkBool hkFileSystem::TimeStamp::isValid() const {
    return hkBool(m_time != 0);
}

void hkFileSystem::Entry::setPath(hkFileSystem *apFileSystem, const char *apString) {
    m_fs = apFileSystem;
    m_path = apString;
}

void hkFileSystem::Entry::setAll(hkFileSystem *apFileSystem, const char *apString,
                                 hkFlags<hkFileSystem::Entry::FlagValues, unsigned int> aFlags, hkFileSystem::TimeStamp aTimeStamp,
                                 __int64 aiValue) {
    m_fs = apFileSystem;
    m_path = apString;
    m_flags = aFlags;
    m_mtime = aTimeStamp;
    m_size = aiValue;
}

bool hkFileSystem::Iterator::nameAcceptable(const char *name, const char *wildcard) {
    char first = *name;
    if (!first)
        return false;
    if (first == '.') {
        char second = name[1];
        if (!second || (second == '.' && !name[2]))
            return false;
    }
    if (!wildcard)
        return true;
    return hkString::endsWith(name, &wildcard[1]);
}

hkStreamReader *hkFileSystem::_handleFlags(hkStreamReader *sr, hkFileSystem::OpenFlags flags) {
    if (sr && flags & 1) {
        hkBufferedStreamReader *buffered = new hkBufferedStreamReader(sr, 16384);
        sr->removeReference();
        sr = buffered;
    }
    return sr;
}
