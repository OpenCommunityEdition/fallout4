#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/system/io/filesystem/hkfilesystem.h"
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
