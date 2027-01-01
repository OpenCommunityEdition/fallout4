#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include <memory>
#include "BSScrapArray.h"
#include <cstdint>

// @f4 0x141b616c0
// BTar::SourceFile::SourceFile   bsbtar.cpp:225
namespace f4m_141b616d0 {
void BSFixedString_ctor(void* object, void* source);

struct Pair_141b616d0 {
    char first[8];   // 00
    char second[8];  // 08
};

// src: reasoned; copies the source into both halves (BSFixedString_ctor) and returns the pair. Name unknown.
Pair_141b616d0* BTar_SourceFile_ctor(Pair_141b616d0* pair, void* source)
{
    BSFixedString_ctor(pair, source);
    BSFixedString_ctor(pair->second, source);
    return pair;
}
}   // namespace f4m_141b616d0

// @f4 0x141b61700
// BTar::SourceFile::SourceFile   bsbtar.cpp:235
namespace f4m_141b61710 {
void BSFixedString_ctor(NiObject* object1, NiObject* object2);

NiObject* BTar_SourceFile_ctor_2(NiObject* object1, NiObject* object2, NiObject* object3)
{
    BSFixedString_ctor(object1, object2);
    BSFixedString_ctor(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8), object3);
    return object1;
}
}   // namespace f4m_141b61710

// @f4 0x141b61740
// BTar::CalculateSize   bsbtar.cpp:243
namespace f4m_141b61750 {
// src: PC_PDB_2019 0x141b61750
namespace BTar {
struct SourceFile {
    uint64_t first;
    uint64_t second;
};
struct FileArray : BSTArrayHeapAllocator, BSTArrayBase {
};
}  // namespace BTar

uint64_t CalculateFileSize_f(const BTar::SourceFile* file);

namespace BTar {

unsigned __int64 CalculateSize(const FileArray& aFiles) {
    unsigned __int64 total = 8;
    const SourceFile* end = nullptr;
    const SourceFile* begin = nullptr;
    if (aFiles.size != 0) {
        begin = static_cast<const SourceFile*>(aFiles.data);
        end = begin + aFiles.size;
    }
    for (const SourceFile* p = begin; p != end; ++p) {
        total += CalculateFileSize_f(p);
    }
    return total;
}

}  // namespace BTar
}   // namespace f4m_141b61750

// @f4 0x141b617a0
// BTar::Create   bsbtar.cpp:258
namespace f4m_141b617b0 {
namespace BSStorageDefs {
    enum ErrorCode { NONE, FAILED, NOTSUPPORTED };
    enum SeekMode { BEGIN, CUR, END };

    class StreamBuffer {
    public:
        uint64_t Capacity;
        MemoryManager::AutoScrapBuffer Buffer;
        unsigned char* pHead;
    };
}

struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
};

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0;
    virtual uint64_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode mode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, unsigned char* data) const = 0;
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const unsigned char* data) = 0;

    template <class T>
    BSStorageDefs::ErrorCode Write(T value)
    {
        if (UseStreamBuffer && upStreamBuffer) {
            BSStorageDefs::ErrorCode error = PrepareStreamBuffer(sizeof(T));
            if (error != BSStorageDefs::NONE)
                return error;
            BSStorageDefs::StreamBuffer* buffer = upStreamBuffer.get();
            memcpy(buffer->pHead, &value, sizeof(T));
            buffer->pHead += sizeof(T);
            return BSStorageDefs::NONE;
        }
        return Write(sizeof(T), reinterpret_cast<const unsigned char*>(&value));
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const { return !size ? nullptr : static_cast<const T*>(this->data); }
    const T* end() const { return !size ? nullptr : static_cast<const T*>(this->data) + size; }
};

namespace BTar {
    enum Result { SUCCESS, BAD_HEADER, NO_FILES, CANT_READ, CANT_CREATE_DEST_DIR, CANT_CREATE_FILE, FILE_WRITE_FAIL };
    class SourceFile {
    public:
        BSFixedString FileOnDisk;
        BSFixedString TarName;
    };
}

BTar::Result WriteFile_f(BSStorage& destination, const BTar::SourceFile& file);

namespace BTar {
    // src: PC_PDB_2019 0x141b617b0
    Result Create(BSStorage& arDestination, const BSTArray<SourceFile, BSTArrayHeapAllocator>& aFiles)
    {
        Result result = aFiles.size > UINT16_MAX ? BAD_HEADER : SUCCESS;
        if (result == SUCCESS && arDestination.Write<uint32_t>(0x52415442))
            result = FILE_WRITE_FAIL;
        if (result == SUCCESS && arDestination.Write<uint16_t>(1))
            result = FILE_WRITE_FAIL;
        if (result == SUCCESS && arDestination.Write<uint16_t>(static_cast<uint16_t>(aFiles.size)))
            result = FILE_WRITE_FAIL;
        if (result == SUCCESS) {
            for (const SourceFile& file : aFiles) {
                result = WriteFile_f(arDestination, file);
                if (result != SUCCESS)
                    break;
            }
        }
        return result;
    }
}
}   // namespace f4m_141b617b0

// @f4 0x141b61dc0
// `anonymous namespace'::CalculateFileSize   bsbtar.cpp:49
namespace f4m_141b61dd0 {
int64_t CalculateFileSize_f(uint8_t *a1);

uint8_t BSSystemFile_ctor(uint8_t *, char *, uint32_t, uint32_t, bool, uint64_t, bool);
void BSSystemFile_dtor(uint8_t *);
uint32_t BSSystemFile_DoGetSize(uint8_t *, uint64_t *);

int64_t CalculateFileSize_f(uint8_t *a1)
{
    uint32_t v1;
    char *v2;
    uint32_t EVar3;
    int64_t v4;
    uint64_t home_8;
    uint32_t s18 [4];

    v1 = ((::BSFixedString *)(a1 + 8))->QLength();
    v4 = (uint64_t)v1 + 10;
    home_8 = 0;
    v2 = ((char *)(((::BSFixedString *)(a1))->QString()));
    BSSystemFile_ctor((uint8_t *)s18,v2,0,0,false,0,false);
    EVar3 = s18[0] & 0x3fffffff;
    if (EVar3 == 0) {
        EVar3 = BSSystemFile_DoGetSize((uint8_t *)s18,&home_8);
        s18[0] = s18[0] & 0x80000000 | EVar3;
    }
    else {
        home_8 = 0;
    }
    BSSystemFile_dtor((uint8_t *)s18);
    if (EVar3 == 0) {
        v4 = v4 + home_8;
    }
    return v4;
}
}   // namespace f4m_141b61dd0

// @f4 0x141b61e80
// `anonymous namespace'::WriteFile   bsbtar.cpp:68
namespace f4m_141b61e90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

struct BSFixedString_141b61e90
{
    uint64_t data;
};

struct BTar_SourceFile_141b61e90
{
    BSFixedString_141b61e90 FileOnDisk;
    BSFixedString_141b61e90 TarName;
};

struct BSSystemFileStorage_141b61e90
{
    uint64_t pad00[8];
};

struct BSStorageDefs_StreamBuffer_141b61e90
{
    uint64_t pad00[2];
    uint64_t* writePos;
};

typedef uint32_t (*BSStorageWriteFn_141b61e90)(void*, uint64_t, const void*);

struct BSStorage_141b61e90
{
    BSStorageWriteFn_141b61e90* vtable;
    uint64_t pad08;
    BSStorageDefs_StreamBuffer_141b61e90* upStreamBuffer;
    bool UseStreamBuffer;
    uint8_t pad19[7];
};

const char* BSFixedString_QString(const BSFixedString_141b61e90* str);
uint32_t BSStorage_WriteString(BSStorage_141b61e90* storage, const char* text, bool flush);
uint32_t BSStorage_PrepareStreamBuffer(BSStorage_141b61e90* storage, uint64_t size);
void BSSystemFileStorage_ctor(BSSystemFileStorage_141b61e90* file, const char* path, uint32_t flags, uint32_t mode);
bool BSSystemFileStorage_IsGood(const BSSystemFileStorage_141b61e90* file);
uint64_t BSSystemFileStorage_GetSize(const BSSystemFileStorage_141b61e90* file);
uint32_t BSSystemFileStorage_Read(BSSystemFileStorage_141b61e90* file, uint64_t size, const void* buffer);
void BSSystemFileStorage_dtor(BSSystemFileStorage_141b61e90* file);
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* buffer, bool aligned);

namespace
{
// src: PC_PDB_2019 0x141b61e90
uint32_t WriteFile(BSStorage_141b61e90& aBTarFile, const BTar_SourceFile_141b61e90& aFile)
{
    BSSystemFileStorage_141b61e90 fileToTar;
    uint64_t fileSize;
    uint32_t error;
    struct { uint8_t* p; } buffer;
    uint64_t chunk;

    BSSystemFileStorage_ctor(&fileToTar, BSFixedString_QString(&aFile.FileOnDisk), 0, 0);
    fileSize = BSSystemFileStorage_IsGood(&fileToTar) ? BSSystemFileStorage_GetSize(&fileToTar) : 0;
    error = BSStorage_WriteString(&aBTarFile, BSFixedString_QString(&aFile.TarName), true) != 0 ? 6 : 0;

    if (error == 0)
    {
        uint64_t value = fileSize;
        uint32_t status;
        if (aBTarFile.UseStreamBuffer != false && aBTarFile.upStreamBuffer != 0)
        {
            status = BSStorage_PrepareStreamBuffer(&aBTarFile, 8);
            if (status == 0)
            {
                BSStorageDefs_StreamBuffer_141b61e90* streamBuffer = aBTarFile.upStreamBuffer;
                *streamBuffer->writePos = value;
                streamBuffer->writePos += 1;
            }
        }
        else
        {
            status = aBTarFile.vtable[5](&aBTarFile, 8, &value);
        }
        if (status != 0)
            error = 6;
    }

    if (fileSize != 0 && error == 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        buffer.p = (uint8_t*)MemoryManager_Allocate(DAT_1438cc980, 0xa00000, 0, false);
        while (fileSize != 0 && error == 0)
        {
            chunk = 0xa00000;
            if (fileSize < chunk)
                chunk = fileSize;
            error = BSSystemFileStorage_Read(&fileToTar, chunk, buffer.p) != 0 ? 3 : 0;
            if (error == 0)
            {
                if (aBTarFile.vtable[5](&aBTarFile, chunk, buffer.p) != 0)
                    error = 6;
            }
            fileSize -= chunk;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, buffer.p, false);
    }

    BSSystemFileStorage_dtor(&fileToTar);
    return error;
}
}
}   // namespace f4m_141b61e90

// @f4 0x141b62050
// `anonymous namespace'::ReadHeader   bsbtar.cpp:103
namespace f4m_141b62060 {
namespace BTar
{
    enum Result
    {
        kOK = 0,
        kBadFormat = 1,
        kReadError = 3
    };
}

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 aBytes, void* apBuffer) const;
    template <class T> __forceinline BSStorageDefs::ErrorCode ReadT(T& arOut) const
    {
        T value;
        BSStorageDefs::ErrorCode eErr = Read(sizeof(T), &value);
        if (eErr == BSStorageDefs::kSuccess)
            arOut = value;
        return eErr;
    }
};

namespace
{
// src: PC_PDB_2019 0x141b62060
BTar::Result ReadHeader(const BSStorage& aSource, unsigned short& arOutVersion, unsigned short& arOutFileCount)
{
    unsigned int uiMagic = 0;
    BTar::Result eResult = aSource.ReadT(uiMagic) ? BTar::kReadError : BTar::kOK;
    if (eResult == BTar::kOK)
    {
        if (uiMagic != 0x52415442)
            eResult = BTar::kBadFormat;
        else
        {
            if (aSource.ReadT(arOutVersion) == BSStorageDefs::kSuccess)
            {
                if (arOutVersion != 1)
                    eResult = BTar::kBadFormat;
                else
                {
                    if (aSource.ReadT(arOutFileCount))
                        eResult = BTar::kReadError;
                }
            }
            else
                eResult = BTar::kReadError;
        }
    }
    return eResult;
}
}
// Keeps the internal function referenced so it is emitted.
BTar::Result (*g_pfnReadHeader)(const BSStorage&, unsigned short&, unsigned short&) = &ReadHeader;
}   // namespace f4m_141b62060

// @f4 0x141b62110
// `anonymous namespace'::PassesBlacklist   bsbtar.cpp:133
namespace f4m_141b62120 {
// src: PC_PDB_2019 0x141b62120
// BSSystem/BSBTar.cpp

class FixedLengthMemoryManagementPol
{
};

template <int N>
class BSStaticStringT
{
public:
    BSStaticStringT() throw() : pString(0), sLen(0), sMaxLen(0) {}

    char m_buffer[N + 4];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    char m_pad[12];
};

namespace FilePathUtilities
{
    bool SplitExt(char const* apPath, BSStaticStringT<260>& arRoot, BSStaticStringT<260>& arExtension) throw();
}

class BSFixedString
{
public:
    BSFixedString() throw();
    explicit BSFixedString(char const* apString) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString&& arOther) throw();
    char const* QString() const throw();

    bool operator==(BSFixedString const& arOther) const throw() { return pData == arOther.pData; }

    char const* pData;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    T const* GetData() const throw() { return static_cast<T const*>(data); }
};

extern char const DAT_142c4bb83;

namespace
{

    // True when the filename's extension is not in the blacklist (or no blacklist was given).
    bool PassesBlacklist(BSFixedString const& aFilename, BSScrapArray<BSFixedString> const* apExtensionBlacklist) throw()
    {
        bool result = true;
        if (apExtensionBlacklist)
        {
            unsigned int i = 0;
            BSStaticStringT<260> root;
            BSStaticStringT<260> extension;
            BSFixedString extensionCI;

            if (FilePathUtilities::SplitExt(aFilename.QString(), root, extension))
                extensionCI = BSFixedString(extension.pString ? extension.pString : &DAT_142c4bb83);

            unsigned int index = 0xFFFFFFFFu;
            unsigned int count = apExtensionBlacklist->size;
            for (; i < count; ++i)
            {
                if (index != 0xFFFFFFFFu)
                    break;
                if (apExtensionBlacklist->GetData()[i] == extensionCI)
                    index = i;
            }
            result = index == 0xFFFFFFFFu;
        }
        return result;
    }
}
}   // namespace f4m_141b62120

// @f4 0x141b626b0
// BTar::ArchiveInfo::FileInfo::FileInfo   bsbtar.h:69
namespace f4m_141b626c0 {
// The engine's interned string; its copy constructor is in the shared symbol map.
// src: reasoned name (shared symbol map)
class BSFixedString {
public:
    void* data;  // +0x00
    __declspec(nothrow) BSFixedString(const BSFixedString& other);
};

// A named value: a string followed by a pointer payload.
// src: reasoned name
class NamedValue {
public:
    BSFixedString name;  // +0x00
    void* value;         // +0x08

    NamedValue(const BSFixedString& a_name, void* a_value);
};

// Stores a copy of the name and the payload.
// src: reasoned name
NamedValue::NamedValue(const BSFixedString& a_name, void* a_value)
    : name(a_name), value(a_value)
{
}
}   // namespace f4m_141b626c0
