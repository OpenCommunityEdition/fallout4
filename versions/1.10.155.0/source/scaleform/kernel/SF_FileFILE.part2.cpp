#include "f4_common.h"
#include <stdio.h>

// @f4 0x14241bf60
// Scaleform::FILEFile::FILEFile   sf_filefile.cpp:193
namespace f4m_14241bf70 {
struct _iobuf;

extern const void* DAT_142d274a0[];
extern const void* DAT_142f1a690[];

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc;

        String(const String& src);

        union
        {
            DataDesc* pData;
            uint64_t HeapTypeBits;
        };
    };

    // Reference-counted base: its own vtable, a count that starts at one, then the derived class vtable.
    class RefCountImplCore
    {
    public:
        explicit RefCountImplCore(const void* const* apVtable) : vtable(DAT_142d274a0), RefCount(1) { vtable = apVtable; }

        ~RefCountImplCore();

        const void* const* vtable;   // 0x00
        volatile int RefCount;       // 0x08
    };

    class File : public RefCountImplCore
    {
    public:
        explicit File(const void* const* apVtable) : RefCountImplCore(apVtable) {}
    };

    class FILEFile : public File
    {
    public:
        FILEFile(const String& fileName, int flags, int mode);

    private:
        void init();

        String FileName;   // 0x10
        bool Opened;       // 0x18
        _iobuf* fs;        // 0x20
        int OpenFlags;     // 0x28
        int ErrorCode;     // 0x2C
        int LastOp;        // 0x30
    };

    // Remembers the name and open flags, then opens the file.
    // src: PC_PDB_2019 0x14241bf70
    FILEFile::FILEFile(const String& fileName, int flags, int mode)
        : File(DAT_142f1a690), FileName(fileName)
    {
        OpenFlags = flags;
        init();
    }
}
}   // namespace f4m_14241bf70

// @f4 0x14241c050
// Scaleform::FILEFile::FILEFile   sf_filefile.cpp:201
namespace f4m_14241c060 {
extern "C" const void* const DAT_142d274a0[];
extern "C" const void* const DAT_142f1a690[];

namespace Scaleform {
class String {
    uintptr_t heapAndData;

public:
    explicit String(const char* value);
    ~String();
};

class RefCountImplCore {
protected:
    const void* const* vtable;
    volatile long refCount;

    explicit RefCountImplCore(const void* const* derivedDispatch) : vtable(DAT_142d274a0), refCount(1)
    {
        vtable = derivedDispatch;
    }
    ~RefCountImplCore();
};

class FILEFile : public RefCountImplCore {
    String fileName;
    bool opened;
    FILE* stream;
    int openFlags;
    int errorCode;
    int lastOperation;

    void init();

public:
    FILEFile(const char* path, int flags, int mode);
};

// src: reasoned; initializes the file object, copies the path, then opens the stream.
FILEFile::FILEFile(const char* path, int flags, int)
    : RefCountImplCore(DAT_142f1a690), fileName(path)
{
    openFlags = flags;
    init();
}
}
}   // namespace f4m_14241c060
