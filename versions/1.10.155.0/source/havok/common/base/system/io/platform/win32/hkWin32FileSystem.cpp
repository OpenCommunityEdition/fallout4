#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/system/io/platform/win32/hkwin32filesystem.local.h"
#include "havok/source/common/base/system/io/filesystem/hkfilesystem.h"

namespace {

Win32Impl::Win32Impl(hkFileSystem *apFileSystem, const char *apString, const char *apString2) : m_fs(apFileSystem), m_top(apString),
                     m_wildcard(apString2), m_handle(0) {}

}  // namespace
