#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/system/io/filesystem/hkfilesystem.h"

namespace  {

struct Win32Impl : public hkFileSystem::Iterator::Impl {
    Win32Impl(hkFileSystem *, const char *, const char *);
    virtual bool advance(hkFileSystem::Entry &);
    virtual ~Win32Impl();
    hkFileSystem *m_fs;
    hkStringPtr m_top;
    hkStringPtr m_wildcard;
    void *m_handle;
};

}  // namespace
