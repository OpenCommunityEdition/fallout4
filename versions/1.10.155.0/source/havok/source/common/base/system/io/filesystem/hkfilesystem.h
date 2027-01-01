#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkBool;
class hkFileSystem;
class hkMemoryAllocator;
class hkStreamReader;
class hkStreamWriter;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T> class hkArrayBase;
template <class T> class hkRefNew;

class hkFileSystem : public hkReferencedObject, public hkSingleton<hkFileSystem> {
public:
    enum AccessMode {
        ACCESS_READ = 1,
        ACCESS_WRITE,
    };
    enum Result {
        RESULT_OK,
        RESULT_ERROR,
        RESULT_NOT_IMPLEMENTED,
    };
    enum OpenFlags {
        OPEN_BUFFERED = 1,
        OPEN_TRUNCATE,
        OPEN_DEFAULT_READ = 1,
        OPEN_DEFAULT_WRITE = 3,
    };
    struct TimeStamp {
        TimeStamp(unsigned __int64);
        TimeStamp();
        unsigned int operator==(const hkFileSystem::TimeStamp &) const;
        unsigned int operator<(const hkFileSystem::TimeStamp &) const;
        unsigned int operator>(const hkFileSystem::TimeStamp &) const;
        void set(unsigned __int64);
        unsigned __int64 get() const;
        hkBool isValid() const;
    private:
        unsigned __int64 m_time;  // 0x0
    };
    struct Entry {
        enum FlagValues {
            F_ISFILE = 1,
            F_ISDIR,
            F_ISUNKNOWN = 4,
        };
        typedef hkFlags<hkFileSystem::Entry::FlagValues, unsigned int> Flags;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Entry();
        unsigned int isDir() const;
        unsigned int isFile() const;
        const char * getPath() const;
        const char * getName() const;
        hkFileSystem::TimeStamp getMtime() const;
        __int64 getSize() const;
        void setPath(hkFileSystem *, const char *);
        void setMtime(hkFileSystem::TimeStamp);
        void setSize(__int64);
        void setFlags(hkFlags<hkFileSystem::Entry::FlagValues, unsigned int>);
        void setAll(hkFileSystem *, const char *, hkFlags<hkFileSystem::Entry::FlagValues, unsigned int>, hkFileSystem::TimeStamp, __int64);
        hkRefNew<hkStreamReader> openReader(hkFileSystem::OpenFlags) const;
        hkRefNew<hkStreamWriter> openWriter(hkFileSystem::OpenFlags) const;
    private:
        hkFileSystem * m_fs;  // 0x0
        hkStringPtr m_path;  // 0x8
        hkFileSystem::TimeStamp m_mtime;  // 0x10
        __int64 m_size;  // 0x18
        hkFlags<hkFileSystem::Entry::FlagValues, unsigned int> m_flags;  // 0x20
    };
    class Iterator {
    public:
        struct Impl : public hkReferencedObject {
            virtual bool advance(hkFileSystem::Entry &) = 0;
            static void * operator new(unsigned __int64, void *);
            static void * operator new(unsigned __int64);
            static void operator delete(void *, void *);
            static void operator delete(void *, unsigned __int64);
            static void * operator new[](unsigned __int64, void *);
            static void operator delete[](void *, void *);
        };
        static void * operator new(unsigned __int64, void *);
        static void operator delete(void *, unsigned __int64);
        static void operator delete(void *, void *);
        Iterator(hkFileSystem *, const char *, const char *);
        bool advance();
        const hkFileSystem::Entry & current() const;
        void recurseInto(const char *);
        static bool nameAcceptable(const char *, const char *);
    private:
        hkRefPtr<hkFileSystem> m_fs;  // 0x0
        const char * m_wildcard;  // 0x8
        hkRefPtr<hkFileSystem::Iterator::Impl> m_impl;  // 0x10
        hkFileSystem::Entry m_entry;  // 0x18
        hkArray<hkStringPtr, hkContainerHeapAllocator> m_todo;  // 0x40
    };
    struct DirectoryListing {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        DirectoryListing(hkMemoryAllocator *, const char *);
        void clear();
        void addEntry(const hkFileSystem::Entry &);
        void addDirectory(const char *);
        void addFile(const char *, hkFileSystem::TimeStamp, __int64);
        const hkArrayBase<hkFileSystem::Entry> & getEntries() const;
        void setFs(hkFileSystem *);
        hkBool isEmpty() const;
    private:
        hkArray<hkFileSystem::Entry, hkContainerHeapAllocator> m_entries;  // 0x0
        hkFileSystem * m_fs;  // 0x10
        hkStringPtr m_top;  // 0x18
    };
    virtual hkRefNew<hkStreamReader> openReader(const char *, hkFileSystem::OpenFlags) = 0;
    virtual hkRefNew<hkStreamWriter> openWriter(const char *, hkFileSystem::OpenFlags) = 0;
    virtual hkFileSystem::Result remove(const char * path);
    virtual hkFileSystem::Result mkdir(const char * path);
    virtual hkFileSystem::Result stat(const char *, hkFileSystem::Entry &) = 0;
    virtual hkRefNew<hkFileSystem::Iterator::Impl> createIterator(const char *, const char *) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkResult listDirectory(const char *, hkFileSystem::DirectoryListing &);
protected:
    hkStreamWriter * _handleFlags(hkStreamWriter *, hkFileSystem::OpenFlags);
    hkStreamReader * _handleFlags(hkStreamReader *, hkFileSystem::OpenFlags);
};
