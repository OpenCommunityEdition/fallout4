#pragma once
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "scaleform/kernel/sf_file.h"

template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class Stream; struct ID; template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace ScaleformFile { struct DBTraits; struct FileData; }

namespace BSResource {
template <> struct FactoryRequestQueueSize<ScaleformFile::DBTraits> {
    enum { Value = 2 };
};
template <> struct FactoryReleaseSteps<ScaleformFile::DBTraits> {
    enum { Value = 2 };
};
}

namespace ScaleformFile {

struct FileData {
private:
    FileData(const ScaleformFile::FileData &);
    FileData();
public:
    FileData(unsigned int auiFileSize, const BSFixedString & arTextName);
    ~FileData();
    void * QFileData();
    static ScaleformFile::FileData * QEmptyFileData();
    static void * operator new(unsigned __int64 auiObjectSize, unsigned int auiBufferSize);
    static void operator delete(void *, unsigned int);
private:
    const ScaleformFile::FileData & operator=(const ScaleformFile::FileData &);
public:
    unsigned int uiFileSize;  // 0x0
    const BSFixedString TextName;  // 0x8
};

struct DBTraits {
    struct ArgsType {
        ArgsType(const char * apRealPath);
        ArgsType(const ScaleformFile::DBTraits::ArgsType & apRealPath);
        ArgsType();
        BSFixedString RealPath;  // 0x0
    };
    typedef ScaleformFile::FileData * StorageType;
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, const char *, const ScaleformFile::DBTraits::ArgsType &, ScaleformFile::FileData *&);
    static bool IsReleasable(const BSResource::ID &, ScaleformFile::FileData * const &);
    static void Destroy(ScaleformFile::FileData *& arpData);
};

class MemoryFile : public Scaleform::MemoryFile {
public:
    MemoryFile(const BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>, BSResource::EntryDB<ScaleformFile::DBTraits> > & arHandle);
    virtual ~MemoryFile();
private:
    BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>, BSResource::EntryDB<ScaleformFile::DBTraits> > Handle;  // 0x30
};

}  // namespace ScaleformFile
