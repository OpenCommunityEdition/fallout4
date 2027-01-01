#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <cstdint>
#include "MemoryManager.h"

// @f4 0x141b62a50
// BSSystemFileStorage::BSSystemFileStorage   bssystemfilestorage.cpp:31
namespace f4m_141b62a60 {
// src: RTTI (BSSystemFileStorage vtable; BSStorage base). Opens the system file and records what the storage can
// do: read for access modes 0/1, write for modes 1/2, and whether the open succeeded (no error bits set).

class BSSystemFile;
BSSystemFile* BSSystemFile_ctor(BSSystemFile* file, const char* path, uint32_t accessMode, uint32_t openMode,
                            bool truncate, size_t bufferSize, bool unknown) throw();

class BSSystemFile
{
public:
    BSSystemFile(const char* path, uint32_t accessMode, uint32_t openMode, bool truncate, size_t bufferSize,
                 bool unknown)
    {
        BSSystemFile_ctor(this, path, accessMode, openMode, truncate, bufferSize, unknown);
    }

    uint32_t flags;   // 00: error code in the low 30 bits
    char unk04[0x10 - 0x04];
};

// src: RTTI (BSIntrusiveRefCounted)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

class BSStreamBuffer;

template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer() : ptr(0) {}
    T* ptr;
};

// src: RTTI (BSStorage)
class __declspec(novtable) BSStorage : public BSIntrusiveRefCounted
{
public:
    BSStorage() : prefersStreamBuffer(false) {}
    virtual ~BSStorage();

    BSTSmartPointer<BSStreamBuffer> streamBuffer;   // 10
    bool prefersStreamBuffer;                       // 18
};

// src: RTTI (BSSystemFileStorage)
class BSSystemFileStorage : public BSStorage
{
public:
    BSSystemFileStorage(const char* path, uint32_t accessMode, uint32_t openMode);
    virtual ~BSSystemFileStorage();

    BSSystemFile file;        // 20
    bool canRead;             // 30
    bool canWrite;            // 31
    bool opened;              // 32
};

BSSystemFileStorage::BSSystemFileStorage(const char* path, uint32_t accessMode, uint32_t openMode)
    : file(path, accessMode, openMode, false, 0, false)
{
    canRead = accessMode <= 1;
    canWrite = accessMode - 1 <= 1;
    opened = (file.flags & 0x3fffffff) == 0;
}
}   // namespace f4m_141b62a60

// @f4 0x141b62ad0
// BSSystemFileStorage::~BSSystemFileStorage   bssystemfilestorage.cpp:39
namespace f4m_141b62ae0 {
struct Member20
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
};
extern void* DAT_142e10490[];
void BSSystemFile_dtor(void* apThis);
void BSStorage_dtor(Object* apThis);

void BSSystemFileStorage_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142e10490;
	BSSystemFile_dtor(&apThis->k20);
	BSStorage_dtor(apThis);
}
}   // namespace f4m_141b62ae0

// @f4 0x141b62b00
// BSSystemFileStorage::IsGood   bssystemfilestorage.cpp:46
namespace f4m_141b62b10 {
// src: reasoned layout from this function
struct Object_141b62b10 {
    char unk00[0x20];
    unsigned int count;  // 20
    char unk24[0xe];
    bool active;         // 32
};

// src: reasoned; true when active and the 30-bit count is zero. Name unknown.
bool BSSystemFileStorage_IsGood(const Object_141b62b10* object)
{
    return object->active && (object->count & 0x3fffffff) == 0;
}
}   // namespace f4m_141b62b10

// @f4 0x141b62b20
// BSSystemFileStorage::GetSize   bssystemfilestorage.cpp:53
namespace f4m_141b62b30 {
struct Object
{
    uint8_t unknown000[0x20];
    uint32_t unknown020;
    uint8_t unknown024[0xe];
    uint8_t unknown032;
};

extern "C" uint32_t BSSystemFile_DoGetSize(uint32_t* flags, uint64_t* result);

uint64_t BSSystemFileStorage_GetSize(Object* object)
{
    uint64_t result = 0;
    if (object->unknown032 != 0)
    {
        uint32_t value = BSSystemFile_DoGetSize(&object->unknown020, &result);
        object->unknown020 &= 0x80000000;
        object->unknown020 |= value;
        if (value == 0)
        {
            object->unknown032 = 1;
            return result;
        }
    }
    object->unknown032 = 0;
    return result;
}
}   // namespace f4m_141b62b30

// @f4 0x141b62b80
// BSSystemFileStorage::GetPosition   bssystemfilestorage.cpp:62
namespace f4m_141b62b90 {
enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

struct ArrayHdr_141b62b90 {
    int capacityAndFlags;
};

struct Storage_141b62b90 {
    char pad0[0x20];
    ArrayHdr_141b62b90 hdr;
    char pad[0xe];
    bool active;

    void* BSSystemFileStorage_GetPosition();
};

uint32_t BSSystemFile_DoSeek(ArrayHdr_141b62b90* array, int a, int b, void** out);

void* Storage_141b62b90::BSSystemFileStorage_GetPosition()
{
    void* out = 0;
    if (active) {
        uint32_t n = BSSystemFile_DoSeek(&hdr, 0, 1, &out);
        hdr.capacityAndFlags &= DONT_DEALLOCATE_FLAG;
        hdr.capacityAndFlags |= n;
        if (n == 0) {
            active = true;
            return out;
        }
    }
    active = false;
    return out;
}
}   // namespace f4m_141b62b90

// @f4 0x141b62be0
// BSSystemFileStorage::Seek   bssystemfilestorage.cpp:73
namespace f4m_141b62bf0 {
namespace BSStorageDefs
{
    enum ErrorCode { ERROR_NONE = 0, ERROR_FAILED = 1 };
    enum SeekMode { SEEK_BEGIN = 0, SEEK_CURRENT = 1, SEEK_END = 2 };
}

class BSStorage
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual BSStorageDefs::ErrorCode Seek(__int64 aOffset, BSStorageDefs::SeekMode aSeekMode) const;   // slot 3

    char pad08[0x18];
};

class BSSystemFile
{
public:
    enum ErrorCode { ERR_NONE = 0 };
    enum SeekMode { FROM_BEGIN = 0, FROM_CURRENT = 1, FROM_END = 2 };

    ErrorCode Seek(__int64 aOffset, SeekMode aMode, unsigned __int64& arNewPosition) const throw()
    {
        ErrorCode err = DoSeek(aOffset, aMode, arNewPosition);
        uiFlags = (uiFlags & 0x80000000) | err;
        return err;
    }

    mutable uint32_t uiFlags;
    void* hFile;

private:
    ErrorCode DoSeek(__int64 aOffset, SeekMode aMode, unsigned __int64& arNewPosition) const throw();
};

class BSSystemFileStorage : public BSStorage
{
public:
    virtual BSStorageDefs::ErrorCode Seek(__int64 aOffset, BSStorageDefs::SeekMode aSeekMode) const;

    BSSystemFile TheFile;               // 0x20
    const bool ReadSupported;           // 0x30
    const bool WriteSupported;          // 0x31
    mutable bool FileIsGood;            // 0x32
};

// src: PC_PDB_2019 0x141b62bf0
BSStorageDefs::ErrorCode BSSystemFileStorage::Seek(__int64 aOffset, BSStorageDefs::SeekMode aSeekMode) const
{
    BSSystemFile::SeekMode mode = BSSystemFile::FROM_BEGIN;
    switch (aSeekMode)
    {
    case BSStorageDefs::SEEK_BEGIN:
        mode = BSSystemFile::FROM_BEGIN;
        break;
    case BSStorageDefs::SEEK_CURRENT:
        mode = BSSystemFile::FROM_CURRENT;
        break;
    case BSStorageDefs::SEEK_END:
        mode = BSSystemFile::FROM_END;
        break;
    }
    unsigned __int64 newPosition = 0;
    BSSystemFile::ErrorCode err = TheFile.Seek(aOffset, mode, newPosition);
    FileIsGood = FileIsGood && err == BSSystemFile::ERR_NONE;
    return FileIsGood ? BSStorageDefs::ERROR_NONE : BSStorageDefs::ERROR_FAILED;
}
}   // namespace f4m_141b62bf0

// @f4 0x141b62c70
// BSSystemFileStorage::Read   bssystemfilestorage.cpp:101
namespace f4m_141b62c80 {
struct FileStorage_141b62c80 {
    char pad0[0x18];
    uint32_t flags;
    char pad24[0xc];
    uint8_t enabled;
    uint8_t pad31;
    uint8_t ok;

    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual uint32_t Write(uint64_t size, const void* buf);
};

uint32_t BSSystemFile_DoRead(uint32_t* flags, const void* buf, uint64_t size, uint64_t* done);

uint32_t FileStorage_141b62c80::Write(uint64_t size, const void* buf)
{
    if (enabled) {
        uint8_t stop = 0;
        uint64_t done = 0;
        while (size != 0) {
            if (!ok || stop)
                break;
            uint32_t r = BSSystemFile_DoRead(&flags, (const char*)buf + done, size, &done);
            flags = (flags & 0x80000000) | r;
            ok = r == 0;
            if (done == 0)
                stop = 1;
            size -= done;
        }
        if (!ok || stop)
            return 1;
        return 0;
    }
    return 2;
}
}   // namespace f4m_141b62c80

// @f4 0x141b62de0
// BSSystemFileStorage::`scalar deleting destructor'
namespace f4m_141b62df0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e10490[];
void BSSystemFile_dtor(void* ptr);
void BSStorage_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSSystemFileStorage_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142e10490;
    BSSystemFile_dtor(reinterpret_cast<uint8_t*>(self) + 32);
    BSStorage_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b62df0
