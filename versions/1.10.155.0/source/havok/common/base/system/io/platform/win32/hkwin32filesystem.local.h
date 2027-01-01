#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/common/base/system/io/filesystem/hkfilesystem.h"

namespace `anonymous-namespace' {

struct Win32Impl : public hkFileSystem::Iterator::Impl {
    Win32Impl(hkFileSystem *, const char *, const char *);
    virtual bool advance(hkFileSystem::Entry &);
    virtual ~Win32Impl();
    hkFileSystem * m_fs;  // 0x10
    hkStringPtr m_top;  // 0x18
    hkStringPtr m_wildcard;  // 0x20
    void * m_handle;  // 0x28
};

}  // namespace `anonymous-namespace'
