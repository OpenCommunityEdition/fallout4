#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"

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
        TimeStamp() : m_time(0) {}
        TimeStamp(unsigned __int64 time) : m_time(time) {}
        unsigned int operator==(const TimeStamp &) const;
        unsigned int operator<(const TimeStamp &) const;
        unsigned int operator>(const TimeStamp &) const;
        void set(unsigned __int64);
        unsigned __int64 get() const;
        hkBool isValid() const;
    private:
        unsigned __int64 m_time;
    };
    struct Entry {
        enum FlagValues {
            F_ISFILE = 1,
            F_ISDIR,
            F_ISUNKNOWN = 4,
        };
        typedef hkFlags<Entry::FlagValues, unsigned int> Flags;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Entry);
        Entry() : m_fs(0), m_size(-1), m_flags(0) {}
        unsigned int isDir() const;
        unsigned int isFile() const;
        const char *getPath() const;
        const char *getName() const;
        TimeStamp getMtime() const;
        __int64 getSize() const { return m_size; }
        void setPath(hkFileSystem *, const char *);
        void setMtime(TimeStamp);
        void setSize(__int64);
        void setFlags(hkFlags<Entry::FlagValues, unsigned int>);
        void setAll(hkFileSystem *, const char *, hkFlags<Entry::FlagValues, unsigned int>, TimeStamp, __int64);
        hkRefNew<hkStreamReader> openReader(OpenFlags) const;
        hkRefNew<hkStreamWriter> openWriter(OpenFlags) const;
    private:
        hkFileSystem *m_fs;
        hkStringPtr m_path;
        TimeStamp m_mtime;
        __int64 m_size;
        hkFlags<Entry::FlagValues, unsigned int> m_flags;
    };
    class Iterator {
    public:
        struct Impl : public hkReferencedObject {
            virtual bool advance(Entry &) = 0;
            HK_DECLARE_CLASS_ALLOCATOR(Impl);
        };
        HK_DECLARE_PLACEMENT_ALLOCATOR();
        Iterator(hkFileSystem *, const char *, const char *);
        bool advance();
        const Entry &current() const { return m_entry; }
        void recurseInto(const char *);
        static bool nameAcceptable(const char *, const char *);
    private:
        hkRefPtr<hkFileSystem> m_fs;
        const char *m_wildcard;
        hkRefPtr<Iterator::Impl> m_impl;
        Entry m_entry;
        hkArray<hkStringPtr, hkContainerHeapAllocator> m_todo;
    };
    struct DirectoryListing {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DirectoryListing);
        DirectoryListing(hkMemoryAllocator *, const char *);
        void clear();
        void addEntry(const Entry &entry) { m_entries.pushBack(entry); }
        void addDirectory(const char *);
        void addFile(const char *, TimeStamp, __int64);
        const hkArrayBase<Entry> &getEntries() const;
        void setFs(hkFileSystem *fs) { m_fs = fs; }
        hkBool isEmpty() const;
    private:
        hkArray<Entry, hkContainerHeapAllocator> m_entries;
        hkFileSystem *m_fs;
        hkStringPtr m_top;
    };
    virtual hkRefNew<hkStreamReader> openReader(const char *, OpenFlags) = 0;
    virtual hkRefNew<hkStreamWriter> openWriter(const char *, OpenFlags) = 0;
    virtual Result remove(const char *path) { return RESULT_NOT_IMPLEMENTED; }
    virtual Result mkdir(const char *path) { return RESULT_NOT_IMPLEMENTED; }
    virtual Result stat(const char *, Entry &) = 0;
    virtual hkRefNew<Iterator::Impl> createIterator(const char *, const char *) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkFileSystem);
    hkResult listDirectory(const char *, DirectoryListing &);
protected:
    hkStreamWriter *_handleFlags(hkStreamWriter *, OpenFlags);
    hkStreamReader *_handleFlags(hkStreamReader *, OpenFlags);
};
