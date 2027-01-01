#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include <string.h>
#include <intrin.h>

// @f4 0x14030bb10
// BSStreamer::BGSFormStreamer::BGSFormStreamer   bgsformstreamer.cpp:36
namespace f4m_14030bb20 {
// addr: 0x14030bb20
// src: reasoned (stream buffer constructor with two array members)

extern "C" void BSStreamer_ScrapAllocator_Allocate(void* self);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct HeapPart_14030bb20
{
    HeapPart_14030bb20() { BSTArrayHeapAllocator_ctor(this); }
    ~HeapPart_14030bb20() { BSTArrayHeapAllocator_dtor(this); }
    void*    data;
    uint32_t capacity;
};

struct BasePart_14030bb20
{
    BasePart_14030bb20() { BSTArrayBase_ctor(this); }
    ~BasePart_14030bb20() { BSTArrayBase_dtor(this); }
    uint32_t size;
};

struct ArrayPart_14030bb20 : HeapPart_14030bb20, BasePart_14030bb20
{
};

struct ScrapPart_14030bb20
{
    ScrapPart_14030bb20(uint32_t a_size)
    {
        size = a_size;
        BSStreamer_ScrapAllocator_Allocate(this);
        flags = 0;
        cursor = buffer;
    }

    void*    buffer;   // 0x00
    uint32_t size;     // 0x08
    void*    cursor;   // 0x10
    uint16_t flags;    // 0x18
};

struct FormStreamer_14030bb20 : ScrapPart_14030bb20
{
    FormStreamer_14030bb20(uint32_t a_size);

    ArrayPart_14030bb20 array1;  // 0x20
    ArrayPart_14030bb20 array2;  // 0x38
    bool      done;    // 0x50
};

FormStreamer_14030bb20::FormStreamer_14030bb20(uint32_t a_size) : ScrapPart_14030bb20(a_size)
{
    done = false;
}
}   // namespace f4m_14030bb20

// @f4 0x14030bb70
// BSStreamer::BGSFormStreamer::WriteHeader   bgsformstreamer.cpp:41
namespace f4m_14030bb80 {
class TESFile;

// The save game's write buffer.
struct SaveBuffer
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;

    void WriteByte(uint8_t value)
    {
        *cursor = value;
        ++cursor;
    }

    void WriteUInt32(uint32_t value)
    {
        const uint8_t* bytes = reinterpret_cast<const uint8_t*>(&value);
        for (int i = 0; i < 4; ++i)
            WriteByte(bytes[i]);
    }
};

// Writes one plugin entry to the save buffer.
struct SaveFileEntryWriter
{
    explicit SaveFileEntryWriter(SaveBuffer* buffer) : buffer(buffer) {}

    SaveBuffer* buffer;
};

// A BSTArray of pointers.
struct PointerArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// The loaded plugins, full and light.  src: modding community
struct TESFileCollection
{
    PointerArray files;
    PointerArray smallFiles;
};

// src: modding community (layout of the game's form data handler)
struct TESDataHandler
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    PointerArray formArrays[0x9F];
    void* regionList;
    uint64_t unkF58;
    uint64_t unkF60;
    uint64_t unkF68;
    uint64_t unkF70;
    uint64_t unkF78;
    uint64_t unkF80;
    uint64_t unkF88;
    uint64_t unkF90;
    uint64_t unkF98;
    uint32_t nextID;
    TESFile* activeFile;
    BSSimpleList<TESFile*> files;
    TESFileCollection compiledFileCollection;
};

extern TESDataHandler* DAT_1458cf080;

void BSTArray_ForEach(PointerArray* files, const SaveFileEntryWriter& writer);
void BSTArray_ForEach_2(PointerArray* files, const SaveFileEntryWriter& writer);

// Writes the version and the names of the loaded plugins, full ones first, then light ones.
void BSStreamer_BGSFormStreamer_WriteHeader(SaveBuffer* buffer)
{
    buffer->WriteUInt32(2);
    TESDataHandler* dataHandler = DAT_1458cf080;

    buffer->WriteUInt32(dataHandler->compiledFileCollection.files.base.size);
    BSTArray_ForEach(&dataHandler->compiledFileCollection.files, SaveFileEntryWriter(buffer));

    buffer->WriteUInt32(dataHandler->compiledFileCollection.smallFiles.base.size);
    BSTArray_ForEach_2(&dataHandler->compiledFileCollection.smallFiles, SaveFileEntryWriter(buffer));
}
}   // namespace f4m_14030bb80

// @f4 0x14030bc70
// BSStreamer::BGSFormStreamer::ReadHeader   bgsformstreamer.cpp:68
namespace f4m_14030bc80 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14030bc80Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A plugin file.  src: f4decomp_symbols.json (TESFile::GetCompileIndex)
class TESFile {
public:
    uint8_t GetCompileIndex();
};

// The loaded plugin files.  src: f4decomp_symbols.json (TESDataHandler::GetListFile)
class TESDataHandler {
public:
    TESFile* GetListFile(const char* apFileName);
};

// The data handler singleton.
extern TESDataHandler* DAT_1458cf080;

// A BSTArray<TESFile*, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (TESFileCollection field types)
class Unknown14030bc80FileArray {
public:
    void Add(TESFile* const& arFile)
    {
        Unknown14030bc80Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(TESFile*));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            TESFile** slot = static_cast<TESFile**>(allocator.data) + index;
            if (slot) {
                *slot = arFile;
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The plugin files a form stream refers to.  src: PC_PDB_2019 TESFileCollection
class TESFileCollection {
public:
    Unknown14030bc80FileArray FileA;
    Unknown14030bc80FileArray SmallFileA;
};

namespace BSStreamer {

// The scrap-heap buffer of a streamer.  src: PC_PDB_2019 BSStreamer::ScrapAllocator
class ScrapAllocator {
public:
    uint8_t* BufferA;
    uint32_t uiSize;
};

// Reads and writes values at a position in a buffer.  src: PC_PDB_2019 BSStreamer::BaseT
template <class Allocator>
class BaseT : public Allocator {
public:
    // Reads a value byte by byte.
    template <class T>
    BaseT& operator>>(T& arValue)
    {
        uint8_t* pValue = reinterpret_cast<uint8_t*>(&arValue);
        for (uint32_t i = 0; i < sizeof(T); ++i) {
            pValue[i] = *pLoc++;
        }
        return *this;
    }

    // Reads a string: its length, then its characters.
    BaseT& operator>>(char* apString)
    {
        uint32_t uiLength;
        *this >> uiLength;
        if (uiLength) {
            strcpy_s(apString, uiLength, reinterpret_cast<const char*>(pLoc));
            pLoc += uiLength;
        }
        return *this;
    }

    uint8_t* pLoc;
    uint16_t usVersion;
};

// src: PC_PDB_2019 BSStreamer::ScrapStreamer
class ScrapStreamer : public BaseT<ScrapAllocator> {
};

// A stream of forms and the plugin files they come from.  src: PC_PDB_2019 BSStreamer::BGSFormStreamer
class BGSFormStreamer {
public:
    void ReadHeader();

    ScrapStreamer Streamer;
    TESFileCollection Files;
    bool bMissingFiles;
};

// Reads the header: the version, then the plugin files (and, from version 2, the small plugin files).
// src: PC_PDB_2019 0x14030bc80
void BGSFormStreamer::ReadHeader()
{
    uint32_t version = 0;
    Streamer >> version;
    Streamer.usVersion = static_cast<uint16_t>(version);
    uint32_t filecount = 0;
    Streamer >> filecount;
    for (uint32_t i = 0; i < filecount; ++i) {
        char pfilename[260];
        memset(pfilename, 0, sizeof(pfilename));
        Streamer >> pfilename;
        TESFile* pFile = DAT_1458cf080->GetListFile(pfilename);
        if (!pFile || pFile->GetCompileIndex() == 0xff) {
            bMissingFiles = true;
        }
        Files.FileA.Add(pFile);
    }
    if (version >= 2) {
        Streamer >> filecount;
        for (uint32_t i = 0; i < filecount; ++i) {
            char pfilename[260];
            memset(pfilename, 0, sizeof(pfilename));
            Streamer >> pfilename;
            TESFile* pFile = DAT_1458cf080->GetListFile(pfilename);
            if (!pFile || pFile->GetCompileIndex() == 0xff) {
                bMissingFiles = true;
            }
            Files.SmallFileA.Add(pFile);
        }
    }
}

}
}   // namespace f4m_14030bc80

// @f4 0x14030bfc0
// BSStreamer::BGSFormStreamer::WriteForm   bgsformstreamer.cpp:116
namespace f4m_14030bfd0 {
struct Writer_14030bfd0 {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;
};

struct Source_14030bfd0 {
    uint8_t unk00[0x14];
    uint32_t value;
};

extern "C" void BSStreamer_BGSFormStreamer_WriteForm(Writer_14030bfd0* self, Source_14030bfd0* src)
{
    uint32_t value = (src != nullptr) ? src->value : 0;
    uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
    self->cursor[0] = bytes[0];
    ++self->cursor;
    self->cursor[0] = bytes[1];
    ++self->cursor;
    self->cursor[0] = bytes[2];
    ++self->cursor;
    self->cursor[0] = bytes[3];
    ++self->cursor;
}
}   // namespace f4m_14030bfd0

// @f4 0x14030c020
// BSStreamer::BGSFormStreamer::ReadForm   bgsformstreamer.cpp:124
namespace f4m_14030c030 {
class TESFile
{
public:
    bool IsCompiledFile() const;
    void AdjustFormIDFileIndex(uint32_t& aiFormID) const;
};

class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t aiFormID);
};

// Array of file pointers as laid out in TESFileCollection.
struct TESFileArray
{
    TESFile** pData;      // +0x00
    uint32_t uiCapacity;  // +0x08
    uint32_t uiPad0c;     // +0x0c
    uint32_t uiSize;      // +0x10
};

struct TESFileCollection
{
    TESFileArray Files;       // +0x00
    TESFileArray SmallFiles;  // +0x18
};

namespace BSStreamer
{
    class ScrapStreamer
    {
    public:
        template <class T>
        void Read(T& arValue) const
        {
            for (uint32_t i = 0; i < sizeof(T); ++i)
                ((uint8_t*)&arValue)[i] = *pCurrent++;
        }

        void* pBuffer;               // +0x00
        uint64_t uiSize;             // +0x08
        mutable uint8_t* pCurrent;   // +0x10
        uint64_t uiUnk18;            // +0x18
    };

    class BGSFormStreamer
    {
    public:
        void ReadForm(TESForm*& arpForm) const;

        ScrapStreamer Streamer;   // +0x00
        TESFileCollection Files;  // +0x20
        bool bMissingFiles;       // +0x50
    };
}

// src: PC_PDB_2019 0x14030c030
void BSStreamer::BGSFormStreamer::ReadForm(TESForm*& arpForm) const
{
    TESForm* pForm = 0;
    uint32_t id = 0;
    Streamer.Read(id);
    if (id) {
        TESFile* pFile = 0;
        uint32_t uiIndex = id >> 24;
        if (uiIndex == 0xFE) {
            uiIndex = (id >> 12) & 0xFFF;
            if (uiIndex < Files.SmallFiles.uiSize)
                pFile = Files.SmallFiles.pData[uiIndex];
        } else if (uiIndex < Files.Files.uiSize) {
            pFile = Files.Files.pData[uiIndex];
        }
        if (pFile && pFile->IsCompiledFile()) {
            pFile->AdjustFormIDFileIndex(id);
            pForm = TESForm::GetFormByNumericID(id);
        }
    }
    arpForm = pForm;
}
}   // namespace f4m_14030c030

// @f4 0x14030c130
// <lambda_401be4320221c121cc874bec0f7a8ef2>::operator()   bgsformstreamer.cpp:52
namespace f4m_14030c140 {
extern "C" {
    void BSStreamer_BaseT_op_shift_left(void* param_rcx, void* param_rdx);
}

int32_t lambda_401be432_op_call(void* param_rcx, void* param_rdx)
{
    void* param_rcx_deref = *(void**)param_rcx;
    void* param_rdx_adj = (void*)((uint8_t*)param_rdx + 0x70);

    BSStreamer_BaseT_op_shift_left(param_rcx_deref, param_rdx_adj);

    return 1;
}
}   // namespace f4m_14030c140

// @f4 0x14030c160
// <lambda_c2f858c9ee0fc38cf651a37b48991cef>::operator()   bgsformstreamer.cpp:60
namespace f4m_14030c170 {
extern "C" {
    void BSStreamer_BaseT_op_shift_left(void* param_rcx, void* param_rdx);
}

int32_t lambda_c2f858c9_op_call(void* param_rcx, void* param_rdx)
{
    void* param_rcx_deref = *(void**)param_rcx;
    void* param_rdx_adj = (void*)((uint8_t*)param_rdx + 0x70);

    BSStreamer_BaseT_op_shift_left(param_rcx_deref, param_rdx_adj);

    return 1;
}
}   // namespace f4m_14030c170

// @f4 0x14030c190
// <lambda_2f5b605ac0eca31b2b15dd53c60c3b83>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14030c1a0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_2f5b605a_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14030c1a0

// @f4 0x14030c220
// <lambda_6d5b45157a87de3be872a49dde05443f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14030c230 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_6d5b4515_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14030c230

// @f4 0x14030c240
// <lambda_6d5b45157a87de3be872a49dde05443f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14030c250 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_6d5b4515(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14030c250

// @f4 0x14030c270
// BSTArray<TESFile *,BSTArrayHeapAllocator>::ForEach<<lambda_401be4320221c121cc874bec0f7a8ef2> >   bstarray.h:712
namespace f4m_14030c280 {
// addr: 0x14030c360
// src: public symbol name, PC_PDB_2019 0x14030c360
// BSTArray<TESFile*>::ForEach with a functor that streams each file name
// as a length prefixed, null terminated string.

struct TESFile_14030c360
{
    char pad00[0x70];
    char cFileName[0x104];   // 0x70
};

struct FormStream_14030c360
{
    char pad00[0x10];
    char* pCursor;           // 0x10

    void WriteBytes(const void* apData, unsigned int auiSize)
    {
        const char* pBytes = (const char*)apData;
        for (unsigned int i = 0; i < auiSize; ++i)
        {
            *pCursor = pBytes[i];
            ++pCursor;
        }
    }
};

struct WriteFileNameFunctor_14030c360
{
    FormStream_14030c360* pStream;   // 0x00

    void operator()(TESFile_14030c360* apFile) const
    {
        FormStream_14030c360* pOut = pStream;
        const char* pName = apFile->cFileName;
        unsigned int uiLength = (unsigned int)strlen(pName) + 1;
        pOut->WriteBytes(&uiLength, sizeof(uiLength));
        pOut->WriteBytes(pName, uiLength);
    }
};

struct FileIterator_14030c360
{
    TESFile_14030c360** pCurrent;

    FileIterator_14030c360(TESFile_14030c360** apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const FileIterator_14030c360& arOther) const { return pCurrent != arOther.pCurrent; }
    FileIterator_14030c360& operator++() { ++pCurrent; return *this; }
    TESFile_14030c360*& operator*() const { return *pCurrent; }
};

struct FileArray_14030c360
{
    TESFile_14030c360** pData;   // 0x00
    unsigned int uiCapacity;     // 0x08
    unsigned int uiPad0C;        // 0x0c
    unsigned int uiSize;         // 0x10

    FileIterator_14030c360 begin() const
    {
        TESFile_14030c360** pResult = 0;
        if (uiSize)
            pResult = pData;
        return FileIterator_14030c360(pResult);
    }

    FileIterator_14030c360 end() const
    {
        TESFile_14030c360** pResult = 0;
        if (uiSize)
            pResult = pData + uiSize;
        return FileIterator_14030c360(pResult);
    }

    int BSTArray_ForEach(const WriteFileNameFunctor_14030c360& arFunctor) const;
};

int FileArray_14030c360::BSTArray_ForEach(const WriteFileNameFunctor_14030c360& arFunctor) const
{
    FileIterator_14030c360 kIter = begin();
    FileIterator_14030c360 kEnd = end();
    for (; kIter != kEnd; ++kIter)
        arFunctor(*kIter);
    return 1;
}
}   // namespace f4m_14030c280

// @f4 0x14030c350
// BSTArray<TESFile *,BSTArrayHeapAllocator>::ForEach<<lambda_c2f858c9ee0fc38cf651a37b48991cef> >   bstarray.h:712
namespace f4m_14030c360 {
// addr: 0x14030c360
// src: public symbol name, PC_PDB_2019 0x14030c360
// BSTArray<TESFile*>::ForEach with a functor that streams each file name
// as a length prefixed, null terminated string.

struct TESFile_14030c360
{
    char pad00[0x70];
    char cFileName[0x104];   // 0x70
};

struct FormStream_14030c360
{
    char pad00[0x10];
    char* pCursor;           // 0x10

    void WriteBytes(const void* apData, unsigned int auiSize)
    {
        const char* pBytes = (const char*)apData;
        for (unsigned int i = 0; i < auiSize; ++i)
        {
            *pCursor = pBytes[i];
            ++pCursor;
        }
    }
};

struct WriteFileNameFunctor_14030c360
{
    FormStream_14030c360* pStream;   // 0x00

    void operator()(TESFile_14030c360* apFile) const
    {
        FormStream_14030c360* pOut = pStream;
        const char* pName = apFile->cFileName;
        unsigned int uiLength = (unsigned int)strlen(pName) + 1;
        pOut->WriteBytes(&uiLength, sizeof(uiLength));
        pOut->WriteBytes(pName, uiLength);
    }
};

struct FileIterator_14030c360
{
    TESFile_14030c360** pCurrent;

    FileIterator_14030c360(TESFile_14030c360** apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const FileIterator_14030c360& arOther) const { return pCurrent != arOther.pCurrent; }
    FileIterator_14030c360& operator++() { ++pCurrent; return *this; }
    TESFile_14030c360*& operator*() const { return *pCurrent; }
};

struct FileArray_14030c360
{
    TESFile_14030c360** pData;   // 0x00
    unsigned int uiCapacity;     // 0x08
    unsigned int uiPad0C;        // 0x0c
    unsigned int uiSize;         // 0x10

    FileIterator_14030c360 begin() const
    {
        TESFile_14030c360** pResult = 0;
        if (uiSize)
            pResult = pData;
        return FileIterator_14030c360(pResult);
    }

    FileIterator_14030c360 end() const
    {
        TESFile_14030c360** pResult = 0;
        if (uiSize)
            pResult = pData + uiSize;
        return FileIterator_14030c360(pResult);
    }

    int BSTArray_ForEach_2(const WriteFileNameFunctor_14030c360& arFunctor) const;
};

int FileArray_14030c360::BSTArray_ForEach_2(const WriteFileNameFunctor_14030c360& arFunctor) const
{
    FileIterator_14030c360 kIter = begin();
    FileIterator_14030c360 kEnd = end();
    for (; kIter != kEnd; ++kIter)
        arFunctor(*kIter);
    return 1;
}
}   // namespace f4m_14030c360

// @f4 0x14030c450
// BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>>   bsbasicstreamer.h:233
namespace f4m_14030c460 {
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* dest, size_t destSize, const char* src);

struct Cls_14030c460 {
    uint8_t unk00[0x10];
    const char* cursor;
};

extern "C" Cls_14030c460* BSStreamer_BaseT_op_shift_right(Cls_14030c460* self, char* dest)
{
    const char* r8 = self->cursor;
    char buf[4];
    buf[0] = *r8;
    ++r8;
    self->cursor = r8;
    ++r8;
    buf[1] = *(r8 - 1);
    self->cursor = r8;
    ++r8;
    buf[2] = *(r8 - 1);
    self->cursor = r8;
    buf[3] = *r8;
    ++r8;
    uint32_t len = *reinterpret_cast<uint32_t*>(buf);
    self->cursor = r8;
    if (len != 0) {
        strcpy_s(dest, len, self->cursor);
        self->cursor += len;
    }
    return self;
}
}   // namespace f4m_14030c460

// @f4 0x14030c4d0
// BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<   bsbasicstreamer.h:213
namespace f4m_14030c4e0 {
// addr: 0x14030c4e0
// src: PC_PDB_2019 0x14030c4e0
// src: public symbols, BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<
struct BaseT_14030c4e0 {
    void* pad0;
    void* pad8;
    unsigned char* pLoc;
    unsigned short usVersion;
};

BaseT_14030c4e0& BSStreamer_BaseT_op_shift_left(BaseT_14030c4e0* self, const char* apValue) {
    unsigned int uilen = (unsigned int)strlen(apValue) + 1;
    const unsigned char* p = (const unsigned char*)&uilen;
    for (unsigned int i = 0; i < sizeof(uilen); ++i) {
        *self->pLoc = *p++;
        ++self->pLoc;
    }
    p = (const unsigned char*)apValue;
    for (unsigned int j = 0; j < uilen; ++j) {
        *self->pLoc = *p++;
        ++self->pLoc;
    }
    return *self;
}
}   // namespace f4m_14030c4e0

// @f4 0x1429c30d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429c30e0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429c30e0

// @f4 0x142b63ab0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b63ac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b63ac0
