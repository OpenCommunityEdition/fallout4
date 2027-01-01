#pragma once
#include "havok/source/common/base/system/io/filesystem/hkfilesystem.h"

class hkStreamReader;
class hkStreamWriter;
template <class T> class hkRefNew;

class hkWin32FileSystem : public hkFileSystem {
public:
    virtual hkRefNew<hkStreamReader> openReader(const char *, hkFileSystem::OpenFlags);
    virtual hkRefNew<hkStreamWriter> openWriter(const char *, hkFileSystem::OpenFlags);
    virtual hkFileSystem::Result remove(const char *);
    virtual hkFileSystem::Result mkdir(const char *);
    virtual hkFileSystem::Result stat(const char *, hkFileSystem::Entry &);
    virtual hkRefNew<hkFileSystem::Iterator::Impl> createIterator(const char *, const char *);
};
